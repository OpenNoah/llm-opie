#include <stdlib.h>
#include <qdatetime.h>
#include <qfile.h>
#include <qlabel.h>
#include <qmovie.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>
#include "nk2recoderdialog.h"
#include "nk2recordthread.h"

#define REC_PIC_PATH QString(getenv("OPIEDIR")) + "/pics/np1000/bokepic/bokepic/record/"

NK2RecoderDialog::NK2RecoderDialog(int &sampleRate, QWidget *parent, const char *name, bool modal, WFlags f,
                                   bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    clearWFlags(WStyle_ContextHelp);
    seconds = 0;
    setCaption(tr("录音中..."));
    clearWFlags(WStyle_Minimize);
    setFont(QFont("times", 16));
    setFixedSize(199, 107);
    initUI();
    fileName = getRecordFileName();
    thread = 0;
    char *file = qstrdup(QTextCodec::codecForName("gb2312")->fromUnicode(fileName));
    thread = new NK2RecordThread(file, sampleRate);
    if (thread->isReady() && thread) {
        maxSeconds = thread->getRecordMaxTimeSec();
        if (maxSeconds > 120) {
            maxSeconds -= 120;
            timer->start(1000);
            thread->recordFile();
            state = 0;
        } else {
            state = 2;
            fileName = "";
        }
    } else {
        state = 1;
        fileName = "";
    }
    delete[] file;
    QPEApplication::grabKeyboard();
}

void NK2RecoderDialog::initUI()
{
    QPixmap back(REC_PIC_PATH + "recorddlgback.png");
    setBackgroundPixmap(back);

    movieLabel = new QLabel(this);
    movieLabel->setBackgroundOrigin(ParentOrigin);
    movieLabel->setBackgroundPixmap(back);
    movieLabel->setGeometry(39, 20, 118, 32);
    QMovie movie(REC_PIC_PATH + "recordmoive.gif");
    movieLabel->setMovie(movie);

    textLabel = new QLabel(tr("长度:"), this);
    textLabel->setBackgroundOrigin(ParentOrigin);
    textLabel->setBackgroundPixmap(back);
    textLabel->setGeometry(9, 81, 48, 16);

    timeLabel = new QLabel(tr("00:00:00"), this);
    timeLabel->setBackgroundOrigin(ParentOrigin);
    timeLabel->setBackgroundPixmap(back);
    timeLabel->setGeometry(57, 81, 64, 16);

    QPixmap stop(REC_PIC_PATH + "recordStop.png");
    stopBtn = new QPushButton(this);
    stopBtn->setPixmap(stop);
    stopBtn->setGeometry(144, 73, 40, 29);
    connect(stopBtn, SIGNAL(clicked()), this, SLOT(clickedStopBtn()));

    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(timeout()));
}

QString NK2RecoderDialog::getRecordFileName()
{
    QDateTime now = QDateTime::currentDateTime();
    QDate date = now.date();
    QTime time = now.time();
    fileName = QString::number(date.year());
    if (date.month() < 10)
        fileName += "0";
    fileName += QString::number(date.month());
    if (date.day() < 10)
        fileName += "0";
    fileName += QString::number(date.day());
    if (time.hour() < 10)
        fileName += "0";
    fileName += QString::number(time.hour());
    if (time.minute() < 10)
        fileName += "0";
    fileName += QString::number(time.minute());
    fileName = tr("/mnt/UsrDisk/娱乐/诺亚博客/") + fileName;
    char c = 'a';
    while (QFile::exists(fileName + ".wav"))
        fileName += c++;
    fileName += ".wav";
    return fileName;
}

NK2RecoderDialog::~NK2RecoderDialog()
{
    if (thread)
        delete thread;
    QPEApplication::ungrabKeyboard();
}

void NK2RecoderDialog::timeout()
{
    seconds++;
    QTime time(0, 0, 0);
    QTime now = time.addSecs(seconds);
    QTime show = now;
    timeLabel->setText(show.toString());
    if (maxSeconds <= seconds)
        clickedStopBtn();
}

void NK2RecoderDialog::clickedStopBtn()
{
    if (thread) {
        thread->stopFile();
        timer->stop();
    }
    accept();
}

void NK2RecoderDialog::keyPressEvent(QKeyEvent *e)
{
    if (!e || e->key() == Key_F4 || e->key() == Key_Menu)
        return;
    QDialog::keyPressEvent(e);
}
