/*
 * readafter.cpp: libreadafter, the read-after dialog (see readafter.h).
 * Reconstructed from the vendor library (NP1501); behaviour and layout follow
 * its code.
 *
 * The flow: readWord() resets the dialog and runs it modally; the Show event
 * starts m_speakTimer, whose first tick speaks the word (speakword). While
 * the word plays the bar advances one step per tick; when it has finished,
 * the recording length becomes 3 x the play time and record() records the
 * user to /tmp/readafter.wav. At the end of the recording (procRecordTimeout)
 * playTape() speaks the word again, and after it playRecord() plays the
 * recording; when that ends, stopPlayRecord() -> askAction() -> score()
 * closes the dialog.
 */
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <qapplication.h>
#include <qtimer.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include "readafter.h"
#include "colorprocessbar.h"
#include "speakword.h"
#include <qpe/noahrootfs.h>

extern "C" {
/* librecorder (the WAV player and recorder) and libmadplayer. */
int InitPlayWAV(void);
/* Vendor quirk: librecorder's PlayWAVFile takes (name, loop); the library
   passes only the name, so loop is whatever is in a1. */
#ifdef NOAH_HOST_PORT
int PlayWAVFile(const char *name, int loop = 0);
#else
int PlayWAVFile(const char *name);
#endif
int StopPlayWAV(void);
int DestroyPlayWAV(void);
int IsPlayWAVOnIdle(void);
int InitRecordWAV(void);
int RecordWAVFile(const char *name);
int StopRecordWAV(void);
int DestroyRecordWAV(void);
int StopMp3(void);
}

#define RECORD_FILE "/tmp/readafter.wav"

static bool s_spoken;               /* procSpeakwordCheck has spoken the word */

void ReadAfter::score()
{
    m_state = 4;
    accept();
}

void ReadAfter::askAction()
{
    score();
}

void ReadAfter::cancel()
{
    m_cancelled = TRUE;
}

void ReadAfter::setMode(Mode mode)
{
    m_mode = mode;
}

void ReadAfter::stopPlayRecord()
{
    if (!IsPlayWAVOnIdle())
        StopPlayWAV();
    DestroyPlayWAV();
    usleep(200000);
    askAction();
}

void ReadAfter::procAppQuit()
{
    Speakword_Final();
}

void ReadAfter::procPlaywaveCheck()
{
    if (!m_cancelled && !IsPlayWAVOnIdle())
        return;
    m_playTimer->stop();
    if (m_cancelled)
        accept();
    else
        stopPlayRecord();
}

void ReadAfter::init()
{
    char dir[128] = "";
    strcpy(dir, getenv("OPIEDIR"));
    strcat(dir, "/data/");
    if (!Speakword_Init(dir))
        m_speakInit = FALSE;
    else
        m_speakInit = TRUE;
}

void ReadAfter::accept()
{
    if (m_state == 0) {
        m_speakTimer->stop();
        StopMp3();
        SpeakwordStop();
    } else if (m_state == 1) {
        m_recordTimer->stop();
        StopRecordWAV();
        DestroyRecordWAV();
        usleep(200000);
    } else if (m_state == 2) {
        m_speakTimer->stop();
        SpeakwordStop();
    } else if (m_state == 3) {
        m_playTimer->stop();
        if (!IsPlayWAVOnIdle())
            StopPlayWAV();
        DestroyPlayWAV();
        usleep(200000);
    }
    init();
    QDialog::accept();
}

/* Vendor quirk: no `return` before the last call. The result of NMQDialog::event
   is still in v0 (the call is a jump), so callers get it; other compilers need
   the return. Not identical (10 lines): the vendor has this call a second time
   behind the timer's start. */
bool ReadAfter::event(QEvent *e)
{
    int type = e->type();
    if (type == QEvent::WindowDeactivate || type == QEvent::Close) {
        accept();
    } else if (type == QEvent::Show) {
        m_speakTimer->start(500, TRUE);
    } else if (type == QEvent::Accel) {
        if (((QKeyEvent *)e)->key() == Key_Escape) {
            accept();
            return TRUE;
        }
    }
#if __GNUC__ == 4 && !defined(__clang__)
    NMQDialog::event(e);
#else
    return NMQDialog::event(e);
#endif
}

void ReadAfter::readWord(const QString &word)
{
    m_word = word;
    m_cancelled = FALSE;
    s_spoken = FALSE;
    m_state = 0;
    m_label->setText(QString(""));
    m_bar->reset();
    exec(FALSE);
}

void ReadAfter::readWord(unsigned int index)
{
    m_cancelled = FALSE;
    m_index = index;
    m_mode = MODE_1;
    s_spoken = FALSE;
    m_state = 0;
    m_label->setText(QString(""));
    m_bar->reset();
    exec(FALSE);
}

/* Vendor quirk: deletes only m_recordTimer, the bar and the layout (the
   other timers and the label are children and go with the dialog). */
ReadAfter::~ReadAfter()
{
    if (m_recordTimer) {
        delete m_recordTimer;
        m_recordTimer = 0;
    }
    if (m_bar) {
        delete m_bar;
        m_bar = 0;
    }
    if (m_layout) {
        delete m_layout;
        m_layout = 0;
    }
}

ReadAfter::ReadAfter(QWidget *parent, const char *name, bool modal, WFlags f)
    : NMQDialog(parent, name, modal, f), m_speakInit(FALSE),
      m_mode(MODE_0), m_recordTimer(0), m_speakTimer(0), m_playTimer(0),
      m_progressTimer(0), m_state(0), m_layout(0), m_bar(0), m_label(0)
    /* Vendor quirk: m_time, m_index and m_cancelled are left uninitialized;
       m_time is first set once the word has been spoken. */
{
#ifndef __mips__
    m_time = 0;
    m_index = 0;
    m_cancelled = 0;
#endif
    clearWFlags(WStyle_ContextHelp);
    setFixedSize(200, 123);
    setCaption(tr("Follow Me"));
    m_layout = new QGridLayout(this, 3, 1);
    m_bar = new ColorProcessBar(this);
    m_bar->setFixedSize(100, 20);
    m_label = new QLabel(this);
    m_bar->setFixedSize(width(), height() / 3);
    m_label->setAlignment(AlignCenter);
    m_layout->addWidget(m_bar, 1, 0);
    m_layout->addWidget(m_label, 2, 0);
    m_recordTimer = new QTimer(this);
    connect(m_recordTimer, SIGNAL(timeout()), this, SLOT(procRecordTimeout()));
    m_speakTimer = new QTimer(this);
    connect(m_speakTimer, SIGNAL(timeout()), this, SLOT(procSpeakwordCheck()));
    m_playTimer = new QTimer(this);
    connect(m_playTimer, SIGNAL(timeout()), this, SLOT(procPlaywaveCheck()));
    m_progressTimer = new QTimer(this);
    connect(m_progressTimer, SIGNAL(timeout()), this, SLOT(progProgressChanged()));
    connect(qApp, SIGNAL(aboutToQuit()), this, SLOT(procAppQuit()));
    init();
}

void ReadAfter::record()
{
    m_state = 1;
    m_label->setText(tr("recording..."));
    Speakword_Final();
    usleep(200000);
    if (InitRecordWAV() < 0) {
        accept();
        QMessageBox::information(this, tr("readafter not available"), tr("audio device busy"));
        return;
    }
    remove(NOAH_PATH_C(RECORD_FILE));
    RecordWAVFile(RECORD_FILE);
    usleep(800000);
    m_recordTimer->start(m_time, TRUE);
    m_bar->setTotalSteps(15);
    m_bar->reset();
    m_progressTimer->start(m_time / 30, FALSE);
}

void ReadAfter::speakword()
{
    m_label->setText(tr("speaking..."));
    if (m_mode == MODE_0)
        SpeakwordByHeadword(m_word.ascii());
    else if (m_mode == MODE_2)
        SpeakwordByMp3Name(QTextCodec::codecForName("gbk")->fromUnicode(m_word).data());
    else
        SpeakwordByLongmanIndex(m_index);
    m_bar->setTotalSteps(15);
    m_bar->reset();
    m_speakTimer->start(100, FALSE);
}

void ReadAfter::playRecord()
{
    m_state = 3;
    m_label->setText(tr("playing..."));
    Speakword_Final();
    usleep(200000);
    /* Vendor quirk: on failure the dialog stays open in state 3 with no timer
       running; only Escape, Close or deactivation ends it. */
    if (InitPlayWAV() < 0)
        return;
    PlayWAVFile(RECORD_FILE);
    m_playTimer->start(200, FALSE);
    m_bar->setTotalSteps(15);
    m_bar->reset();
    m_progressTimer->start(m_time / 30, FALSE);
}

void ReadAfter::playTape()
{
    m_state = 2;
    m_label->setText(tr("speaking..."));
    init();
    speakword();
    m_bar->setTotalSteps(15);
    m_bar->reset();
    m_progressTimer->start(m_time / 30, FALSE);
}

void ReadAfter::redo()
{
    m_state = 0;
    speakword();
}

void ReadAfter::stopRecord()
{
    StopRecordWAV();
    DestroyRecordWAV();
    usleep(200000);
    playTape();
}

void ReadAfter::procRecordTimeout()
{
    stopRecord();
}

void ReadAfter::procSpeakwordCheck()
{
    m_speakTimer->stop();
    if (!s_spoken) {
        speakword();
        s_spoken = TRUE;
        return;
    }
    if (m_cancelled || !SpeakwordIsPlaying()) {
        if (m_bar->progress() == m_bar->totalSteps()) {
            if (m_cancelled) {
                m_speakTimer->stop();
                accept();
                return;
            }
            m_time = SpeakwordGetLastPlaytime() * 3;
            if (m_state == 0)
                record();
            else if (m_state == 2)
                playRecord();
            return;
        }
    }
    if (m_bar->progress() != m_bar->totalSteps())
        m_bar->setProgress(m_bar->progress() + 1);
    m_speakTimer->start(100, FALSE);
}

void ReadAfter::progProgressChanged()
{
    if (m_bar->progress() == m_bar->totalSteps())
        m_progressTimer->stop();
    else
        m_bar->setProgress(m_bar->progress() + 1);
}
