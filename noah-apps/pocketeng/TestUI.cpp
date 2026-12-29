#include "TestUI.h"

#include <VIcon2Button.h>
#include <VProcessButton.h>
#include <VTestButton.h>
#include <hwpanel.h>
#include <qlabel.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <speakword.h>
#include <spellword.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "PLCommon.h"
#include "TestControl.h"

static char praise[7][256] = {
    PL_SOUND "pl_sound_bingo.mp3",
    PL_SOUND "pl_sound_cool.mp3",
    PL_SOUND "pl_sound_great.mp3",
    PL_SOUND "pl_sound_nice.mp3",
    PL_SOUND "pl_sound_verygood.mp3",
    PL_SOUND "pl_sound_welldone.mp3",
    PL_SOUND "pl_sound_wonderful.mp3",
};

struct TestUIPrivate
{
    TestUIPrivate()
        : back(0), help(0), title(0), number(0), progress(0), sound(0), soundGrey(0), next(0), nextGrey(0), buttons(0),
          panel(0), explain(0), pencil(0), letter(0), win(0), lose(0), level(0), timer(0)
    {
    }
    ~TestUIPrivate()
    {
        if (level)
            delete level;
        if (lose)
            delete lose;
        if (win)
            delete win;
        if (letter)
            delete letter;
        if (pencil)
            delete pencil;
        if (explain)
            delete explain;
        // Vendor bug: the children of panel are deleted before it, those of buttons here one by one
        if (panel)
            delete panel;
        if (finish)
            delete finish;
        if (nextGrey)
            delete nextGrey;
        if (next)
            delete next;
        if (soundGrey)
            delete soundGrey;
        if (sound)
            delete sound;
        if (buttons)
            delete buttons;
        if (progress)
            delete progress;
        if (number)
            delete number;
        if (title)
            delete title;
        if (help)
            delete help;
        if (back)
            delete back;
    }
    VIcon2Button *back;
    VIcon2Button *help;
    VTestButton *title;
    VTestButton *number;
    VProcessButton *progress;
    VIcon2Button *sound;
    VIcon2Button *soundGrey;
    VIcon2Button *next;
    VIcon2Button *nextGrey;
    VIcon2Button *finish;
    QLabel *buttons;
    QLabel *panel;
    QLabel *explain;
    VIcon2Button *pencil;
    VIcon2Button *letter;
    VIcon2Button *win;
    VIcon2Button *lose;
    QLabel *level;
    QTimer *timer;
    bool m_bDone;
    int m_iLen;
    int m_iUnused;
    int m_iSoundCount;
    bool m_bRunning;
    bool m_bSound;
    bool m_bShowEvent;
    bool m_bWait;
    QString text;
};

TestUI::TestUI(List<Word> *words, TestControl *control)
    : NMFullscreenDialog(), m_words(words), m_control(control), d(0)
{
    setBackgroundColor(QColor(Qt::white));
    setBackgroundPixmap(QPixmap(PL_PIC "pl_winbg.png"));
    d = new TestUIPrivate;
    d->timer = new QTimer(this, "");
    connect(d->timer, SIGNAL(timeout()), this, SLOT(checkSpeaker()));
    d->m_bDone = false;
    d->m_iUnused = 0;
    d->m_iSoundCount = 0;
    d->text = "";
    d->m_bSound = false;
    d->m_bRunning = false;
    d->m_bShowEvent = false;
    d->m_bWait = false;
    d->back = new VIcon2Button(PL_PIC "pl_button_back.png", PL_PIC "pl_button_back_on.png", this);
    d->back->move(2, 5);
    d->help = new VIcon2Button(PL_PIC "pl_button_help.png", PL_PIC "pl_button_help_on.png", this);
    d->help->move(288, 5);
    QColor color(255, 211, 132);
    QRect rect(153, 5, 94, 26);
    d->title = new VTestButton(&rect, color, this);
    QPalette pal(d->title->palette());
    QColorGroup cg(pal.active());
    cg.setColor(QColorGroup::Text, QColor(97, 97, 97));
    pal.setActive(cg);
    d->title->setPalette(pal);
    d->title->setGeometry(rect);
    d->title->setText(words->list->current()->ownerDivision()->ownerGroup()->getName());
    d->title->setAlignmentFlags(Qt::AlignLeft);
    QRect rect1(247, 5, 36, 26);
    d->number = new VTestButton(&rect1, color, this);
    d->number->setGeometry(rect1);
    d->number->setAlignmentFlags(Qt::AlignRight);
    d->level = new QLabel(this);
    d->level->setGeometry(14, 50, 54, 20);
    d->progress = new VProcessButton(this);
    d->progress->move(72, 50);
    d->panel = new QLabel(this);
    d->panel->setBackgroundPixmap(QPixmap(PL_PIC "pl_test_frame_hw.png"));
    d->panel->setGeometry(12, 135, 203, 90);
    m_word = new spellword(this);
    m_word->setGeometry(10, 73, 280, 28);
    d->explain = new QLabel(this);
    d->explain->setGeometry(12, 102, 294, 32);
    QPalette pal1(d->explain->palette());
    QColorGroup cg1(pal1.active());
    cg1.setColor(QColorGroup::Background, Qt::white);
    cg1.setColor(QColorGroup::Foreground, Qt::black);
    pal1.setActive(cg1);
    d->explain->setPalette(pal1);
    m_panel = new HWPanel(d->panel);
    m_panel->setGeometry(5, 18, 193, 68);
    d->win = new VIcon2Button(PL_PIC "pl_test_text_youwin_s.png", PL_PIC "pl_test_text_youwin_s.png", this);
    d->win->move(16, 152);
    d->win->hide();
    d->lose = new VIcon2Button(PL_PIC "pl_test_text_youlose_s.png", PL_PIC "pl_test_text_youlose_s.png", this);
    d->lose->move(16, 152);
    d->lose->hide();
    d->buttons = new QLabel(this);
    d->buttons->setGeometry(217, 137, 90, 88);
    d->buttons->setBackgroundPixmap(QPixmap(PL_PIC "pl_test_buttonframe.png"));
    d->sound = new VIcon2Button(PL_PIC "pl_test_button_pron.png", PL_PIC "pl_test_button_pron_on.png", d->buttons);
    d->sound->move(4, 6);
    d->soundGrey = new VIcon2Button(PL_PIC "pl_test_button_pron_gry.png", PL_PIC "pl_test_button_pron_gry.png", d->buttons);
    d->soundGrey->move(4, 6);
    d->soundGrey->hide();
    d->next = new VIcon2Button(PL_PIC "pl_test_button_nextword_on.png", PL_PIC "pl_test_button_nextword_gry.png", d->buttons);
    d->next->move(4, 46);
    d->nextGrey = new VIcon2Button(PL_PIC "pl_test_button_nextword_gry.png", PL_PIC "pl_test_button_nextword_gry.png", d->buttons);
    d->nextGrey->move(4, 46);
    d->nextGrey->show();
    d->finish = new VIcon2Button(PL_PIC "pl_test_button_competitionresult.png",
                                 PL_PIC "pl_test_button_competitionresult_on.png", d->buttons);
    d->finish->move(4, 46);
    d->finish->hide();
    d->pencil = new VIcon2Button(PL_PIC "pl_deco_pencil.png", PL_PIC "pl_deco_pencil.png", d->panel);
    d->pencil->move(4, 2);
    d->letter = new VIcon2Button(PL_PIC "pl_letter_e.png", PL_PIC "pl_letter_e.png", d->panel);
    d->letter->move(23, 5);
    connect(d->progress, SIGNAL(signalTimerStop()), this, SLOT(procTimerOver()));
    connect(d->sound, SIGNAL(clicked()), this, SLOT(procButtonSound()));
    connect(d->next, SIGNAL(clicked()), this, SLOT(procNextWord()));
    connect(d->finish, SIGNAL(clicked()), this, SLOT(procNextWord()));
    connect(m_panel, SIGNAL(signalSendChar(WORD)), m_word, SLOT(receiveChar(WORD)));
    connect(m_word, SIGNAL(signalEndOfWord()), this, SLOT(procFinishWord()));
    connect(m_word, SIGNAL(signalBeginOfWord()), this, SLOT(procStartWord()));
    connect(d->back, SIGNAL(clicked()), this, SLOT(doExit()));
    connect(d->help, SIGNAL(clicked()), this, SLOT(openHelp()));
}

TestUI::~TestUI()
{
    if (d->timer) {
        delete d->timer;
        d->timer = 0;
    }
    if (d)
        delete d;
}

void TestUI::initParameter()
{
    d->m_bDone = false;
    d->m_iUnused = 0;
    d->m_iSoundCount = 0;
    d->text = "";
    d->m_bSound = false;
    d->m_bRunning = false;
    d->m_bShowEvent = false;
    d->next->hide();
    d->nextGrey->show();
    d->finish->hide();
    d->lose->hide();
    d->win->hide();
    d->progress->refreshProcesser();
    m_control->setCurrentWordIndex();
    m_words->list->first();
    updateView();
}

void TestUI::updateView()
{
    Word *word = m_words->list->current();
    QString text = word->getHeadword();
    QString explain = word->getExplain();
    QByteArray *sound = word->getPronunciation();
    if (text.isNull() || text.isEmpty()) {
        printf("word is null or empty error\n");
        m_control->setCurrentUI(TestControl::Entry);
        QTimer::singleShot(200, this, SLOT(close()));
        return;
    }
    d->text = text;
    calcuLen(text);
    m_word->wordIntroduction(text.local8Bit());
    m_word->getFontSize();
    d->explain->setFont(QFont("helvetica", 12, QFont::Normal));
    d->explain->setText("<font color=#000000>" + explain + "</font>");
    d->explain->setTextFormat(Qt::RichText);
    d->explain->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    d->number->setText(QString("%1/%2").arg(m_control->getCurrentWordIndex()).arg((int)m_words->list->count()));
    if (sound)
        delete sound;
}

void TestUI::calcuLen(QString text)
{
    d->m_iLen = 0;
    text = text.lower();
    for (unsigned int i = 0; i < text.length(); i++)
        d->m_iLen++;
}

void TestUI::componnentTxt()
{
    if (m_control->getLevel() == 0)
        d->level->setBackgroundPixmap(QPixmap(PL_PIC "pl_test_text_easy.png"));
    else if (m_control->getLevel() == 1)
        d->level->setBackgroundPixmap(QPixmap(PL_PIC "pl_test_text_normal.png"));
    else if (m_control->getLevel() == 2)
        d->level->setBackgroundPixmap(QPixmap(PL_PIC "pl_test_text_difficult.png"));
    else if (m_control->getLevel() == 3)
        d->level->setBackgroundPixmap(QPixmap(PL_PIC "pl_test_text_me.png"));
}

bool TestUI::event(QEvent *e)
{
    if (e->type() == QEvent::Paint) {
        if (m_control->getState() == TestControl::Result) {
            close();
            return FALSE;
        }
    } else if (e->type() == QEvent::WindowActivate) {
        if (m_control->getState() == TestControl::Result)
            close();
        printf("%s;%s line %d ::d->m_bShowEvent)=%d \n", "TestUI.cpp", __FUNCTION__, 242, d->m_bShowEvent);
        if (!d->m_bShowEvent) {
            d->m_bShowEvent = true;
            return FALSE;
        }
        d->progress->continueTimer();
    } else if (e->type() == QEvent::WindowDeactivate) {
        d->progress->stopTimer();
    } else if (e->type() == QEvent::Show) {
        d->m_bRunning = true;
        printf("%s;%s line %d \n", "TestUI.cpp", __FUNCTION__, 257);
        procSound();
    } else if (e->type() == QEvent::Accel) {
        if (((QKeyEvent *)e)->key() == Qt::Key_Escape) {
            StopMp3();
            m_control->closeView();
        }
    }
    return NMQDialog::event(e);
}

void TestUI::doTimerDelay()
{
    d->m_bRunning = true;
    d->m_bDone = false;
    d->m_iSoundCount = 0;
    d->m_bSound = false;
    d->m_bWait = false;
    StopMp3();
    if (m_control->getCurrentWordIndex() == m_words->list->count()) {
        d->m_bRunning = false;
        m_control->nextWord();
        return;
    }
    m_control->nextWord();
    if (m_control->getCurrentWordIndex() == m_words->list->count()) {
        d->finish->show();
        d->nextGrey->hide();
    }
    d->progress->refreshProcesser();
    m_panel->update();
    procSound();
}

void TestUI::procButtonSound()
{
    if (d->m_bRunning)
        d->m_bSound = true;
    else
        d->m_bSound = false;
    procSound();
}

void TestUI::procSound()
{
    m_panel->hide();
    d->progress->stopTimer();
    d->nextGrey->show();
    d->next->hide();
    speak();
    printf("%s;%s line %d  \n", "TestUI.cpp", __FUNCTION__, 420);
    d->timer->start(200);
}

void TestUI::speak()
{
    Word *word = m_words->list->current();
    QByteArray *sound = word->getPronunciation();
    if (sound) {
        PlayMP3_Buf((unsigned char *)sound->data(), sound->size(), 0, 9999, 0);
    } else {
        SpeakwordByHeadword(word->getHeadword().local8Bit());
    }
    if (sound)
        delete sound;
}

// Waits for the end of the word
void TestUI::checkSpeaker()
{
    printf("%s;%s line %d  \n", "TestUI.cpp", __FUNCTION__, 470);
    if (d->m_bWait)
        return;
    if (IsMp3OnIdle()) {
        printf("%s;%s line %d  \n", "TestUI.cpp", __FUNCTION__, 477);
        d->timer->stop();
        QTimer::singleShot(200, this, SLOT(procShowHWFrame()));
    }
}

void TestUI::procShowHWFrame()
{
    m_panel->show();
    if (d->m_bRunning) {
        if (d->m_bSound) {
            d->m_iSoundCount++;
            d->progress->doAccelProcess();
        }
        printf("%s;%s line %d  \n", "TestUI.cpp", __FUNCTION__, 493);
        d->progress->startTimer(d->text, m_control->getRate());
    } else {
        d->nextGrey->hide();
        d->next->show();
    }
}

void TestUI::procStartWord()
{
    d->nextGrey->show();
    d->next->hide();
}

void TestUI::procFinishWord()
{
    if (d->m_bDone)
        return;
    d->m_bSound = false;
    d->m_bRunning = false;
    d->progress->stopTimer();
    d->progress->refreshProcesser();
    d->m_bDone = true;
    d->win->show();
    d->soundGrey->hide();
    d->nextGrey->hide();
    d->next->show();
    playTestResultMP3();
    m_control->setWinNum();
    int time = m_word->getTimeUsed() + d->m_iSoundCount * m_control->getRate();
    m_control->wordCompleted(0, time);
}

void TestUI::procTimerOver()
{
    if (d->m_bDone)
        return;
    m_word->revealAll(false);
    playmp3(PL_SOUND "pl_sound_hiss.mp3");
    d->m_bRunning = false;
    d->lose->show();
    d->soundGrey->hide();
    d->nextGrey->hide();
    d->next->show();
    m_control->wordCompleted(2, 0);
    d->m_bDone = true;
}

void TestUI::procNextWord()
{
    if (!d->m_bDone)
        return;
    d->m_bWait = true;
    d->lose->hide();
    d->win->hide();
    d->nextGrey->show();
    d->next->hide();
    QTimer::singleShot(900, this, SLOT(doTimerDelay()));
}

int TestUI::getRndNum()
{
    srand(time(0));
#ifdef NOAH_HOST_PORT
    return rand() % 7;
#else
    return rand() % 6;
#endif
}

// RE: the seventh sound is never played
void TestUI::playTestResultMP3()
{
    playmp3(praise[getRndNum()]);
}

void TestUI::doExit()
{
    StopMp3();
    m_control->closeView();
}
