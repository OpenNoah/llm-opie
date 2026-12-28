#include "StudyUI.h"

#include <VIcon2Button.h>
#include <VRoundcornerLabel.h>
#include <hwpanel.h>
#include <qlabel.h>
#include <qpalette.h>
#include <qpe/global.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <speakword.h>
#include <spellword.h>
#include <stdio.h>

#include "PLCommon.h"
#include "StudyControl.h"

struct StudyUIPrivate
{
    VIcon2Button *back;
    VIcon2Button *help;
    VIcon2Button *sound;
    VIcon2Button *play;
    VIcon2Button *pause;
    VIcon2Button *prev;
    VIcon2Button *next;
    VIcon2Button *prevGrey;
    VIcon2Button *nextGrey;
    VIcon2Button *letter;
    VIcon2Button *pencil;
    QLabel *panel;
    QLabel *buttons;
    QLabel *explain;
    QLabel *group;
    QLabel *number;
    VRoundcornerLabel *title;
    QTimer *autoTimer;
    QTimer *soundTimer;
    bool ready;
};

StudyUI::StudyUI(List<Word> *words, StudyControl *control)
    : NMFullscreenDialog(), m_words(words), m_control(control), d(0)
{
    m_auto = false;
    m_fontSize = 0;
    setBackgroundColor(QColor(Qt::white));
    setBackgroundPixmap(QPixmap(PL_PIC "pl_winbg.png"));
    d = new StudyUIPrivate;
    d->title = new VRoundcornerLabel(this);
    d->title->setGeometry(147, 7, 135, 26);
    d->title->setBackgroundColor(QColor(255, 211, 132));
    d->group = new QLabel("", d->title);
    d->group->setGeometry(11, 5, 87, 18);
    d->group->setBackgroundColor(QColor(255, 211, 132));
    QPalette pal(d->group->palette());
    QColorGroup cg(pal.active());
    cg.setColor(QColorGroup::Foreground, QColor(118, 112, 102));
    cg.setColor(QColorGroup::Text, QColor(118, 112, 102));
    pal.setActive(cg);
    d->group->setPalette(pal);
    d->number = new QLabel("", d->title);
    d->number->setGeometry(90, 5, 38, 18);
    d->number->setBackgroundColor(QColor(255, 211, 132));
    d->back = new VIcon2Button(PL_PIC "pl_button_back.png", PL_PIC "pl_button_back_on.png", this);
    d->back->move(3, 6);
    d->help = new VIcon2Button(PL_PIC "pl_button_help.png", PL_PIC "pl_button_help_on.png", this);
    d->help->move(289, 6);
    d->panel = new QLabel(this);
    d->panel->setGeometry(12, 138, 202, 89);
    d->panel->setBackgroundPixmap(QPixmap(PL_PIC "pl_frame_hw.png"));
    d->buttons = new QLabel(this);
    d->buttons->setGeometry(216, 138, 90, 89);
    d->buttons->setBackgroundPixmap(QPixmap(PL_PIC "pl_exercise_buttonframe.png"));
    d->pencil = new VIcon2Button(PL_PIC "pl_deco_pencil.png", PL_PIC "pl_deco_pencil.png", d->panel);
    d->pencil->move(6, 2);
    d->letter = new VIcon2Button(PL_PIC "pl_letter_e.png", PL_PIC "pl_letter_e.png", d->panel);
    d->letter->move(26, 6);
    d->sound = new VIcon2Button(PL_PIC "pl_exercise_button_pron.png", PL_PIC "pl_exercise_button_pron_on.png", d->buttons);
    d->sound->move(3, 4);
    d->play = new VIcon2Button(PL_PIC "pl_study_button_autoplay.png", PL_PIC "pl_study_button_autoplay_on.png", d->buttons);
    d->play->move(4, 40);
    d->pause = new VIcon2Button(PL_PIC "pl_study_button_pause.png", PL_PIC "pl_study_button_pause_on.png", d->buttons);
    d->pause->move(4, 40);
    d->pause->hide();
    d->prev = new VIcon2Button(PL_PIC "pl_study_button_prevword.png", PL_PIC "pl_study_button_prevword_on.png", d->buttons);
    d->prev->move(4, 64);
    d->next = new VIcon2Button(PL_PIC "pl_study_button_nextword.png", PL_PIC "pl_study_button_nextword_on.png", d->buttons);
    d->next->move(46, 64);
    d->prevGrey = new VIcon2Button(PL_PIC "pl_study_button_prevword_gry.png", PL_PIC "pl_study_button_prevword_gry.png", d->buttons);
    d->prevGrey->move(4, 64);
    d->prevGrey->hide();
    d->nextGrey = new VIcon2Button(PL_PIC "pl_study_button_nextword_gry.png", PL_PIC "pl_study_button_nextword_gry.png", d->buttons);
    d->nextGrey->move(46, 64);
    d->nextGrey->hide();
    m_panel = new HWPanel(this);
    m_panel->setGeometry(17, 155, 194, 68);
    m_word = new spellword(this);
    m_word->setGeometry(12, 46, 296, 46);
    m_word->setPrereveal(true);
    d->explain = new QLabel(this);
    d->explain->setGeometry(12, 96, 296, 40);
    QPalette pal1(d->explain->palette());
    QColorGroup cg1(pal1.active());
    cg1.setColor(QColorGroup::Background, Qt::white);
    cg1.setColor(QColorGroup::Foreground, Qt::black);
    pal1.setActive(cg1);
    d->explain->setPalette(pal1);
    d->autoTimer = new QTimer(this);
    d->soundTimer = new QTimer(this);
    connect(d->back, SIGNAL(clicked()), this, SLOT(procBack()));
    connect(d->help, SIGNAL(clicked()), this, SLOT(openHelp()));
    connect(d->sound, SIGNAL(clicked()), this, SLOT(procSound()));
    connect(d->play, SIGNAL(clicked()), this, SLOT(procAutoPlay()));
    connect(d->pause, SIGNAL(clicked()), this, SLOT(procManualPlay()));
    connect(d->prev, SIGNAL(clicked()), this, SLOT(procPrev()));
    connect(d->next, SIGNAL(clicked()), this, SLOT(procNext()));
    connect(m_panel, SIGNAL(signalSendChar(WORD)), m_word, SLOT(receiveChar(WORD)));
    connect(d->autoTimer, SIGNAL(timeout()), this, SLOT(checkSpeaker()));
    connect(d->soundTimer, SIGNAL(timeout()), this, SLOT(procSound()));
    d->ready = false;
    updateView();
    d->ready = true;
}

StudyUI::~StudyUI()
{
    if (d)
        delete d;
    if (m_panel)
        delete m_panel;
    if (m_word)
        delete m_word;
}

void StudyUI::updateView()
{
    Word *word = m_words->list->current();
    d->group->setText(word->ownerDivision()->ownerGroup()->getName());
    d->number->setText("<font color=#000000>" + QString("%1/%2").arg(m_control->getCurrentWordIndex() + 1).arg((int)m_words->list->count()) +
                       "</font>");
    d->number->setTextFormat(Qt::RichText);
    QString text = word->getHeadword();
    QString explain = word->getExplain();
    if (text.isNull() || text.isEmpty()) {
        printf("word is null or empty error\n");
        QTimer::singleShot(200, this, SLOT(close()));
        return;
    }
    m_word->wordIntroduction(text.latin1());
    m_fontSize = m_word->getFontSize();
    d->explain->setFont(QFont("helvetica", m_fontSize, QFont::Normal));
    d->explain->setText("<font color=#000000>" + explain + "</font>");
    d->explain->setTextFormat(Qt::RichText);
    d->explain->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    if (d->ready)
        d->soundTimer->start(200);
}

void StudyUI::speak()
{
    Word *word = m_words->list->current();
    QByteArray *sound = word->getPronunciation();
    StopMp3();
    SpeakwordStop();
    if (sound)
        PlayMP3_Buf((unsigned char *)sound->data(), sound->size(), 0, 9999, 0);
    else
        SpeakwordByHeadword(word->getHeadword().local8Bit());
    if (m_auto)
        d->autoTimer->start(200);
    if (sound)
        delete sound;
}

void StudyUI::checkSpeaker()
{
    if (IsMp3OnIdle()) {
        d->autoTimer->stop();
        QTimer::singleShot(1000, this, SLOT(procNext()));
    }
}

void StudyUI::procSound()
{
    speak();
    d->soundTimer->stop();
}

void StudyUI::procAutoPlay()
{
    m_auto = true;
    speak();
    d->autoTimer->start(200);
    d->pause->show();
    d->prevGrey->show();
    d->nextGrey->show();
    m_panel->hide();
    d->play->hide();
    d->prev->hide();
    d->next->hide();
    m_control->setAuto();
}

void StudyUI::procManualPlay()
{
    m_auto = false;
    d->autoTimer->stop();
    d->pause->hide();
    d->prevGrey->hide();
    d->nextGrey->hide();
    m_panel->show();
    d->play->show();
    d->prev->show();
    d->next->show();
    m_control->setManual();
}

void StudyUI::procPrev()
{
    m_control->prevWord();
}

void StudyUI::procNext()
{
    d->soundTimer->stop();
    m_control->nextWord();
}

void StudyUI::procBack()
{
    StopMp3();
    SpeakwordStop();
    m_control->closeView();
}

// RE: not connected, the button calls openHelp()
void StudyUI::procHelp()
{
    StopMp3();
    SpeakwordStop();
    Global::execute("helpbrowser", "003.html");
}

bool StudyUI::event(QEvent *e)
{
    if (e->type() == QEvent::Paint) {
        if (m_control->getState() == StudyControl::Check) {
            close();
            return FALSE;
        }
    } else if (e->type() == QEvent::WindowActivate) {
        if (m_control->getState() == StudyControl::Check)
            close();
    } else if (e->type() == QEvent::Show) {
        speak();
    } else if (e->type() == QEvent::WindowDeactivate) {
        StopMp3();
        SpeakwordStop();
    }
    return NMQDialog::event(e);
}
