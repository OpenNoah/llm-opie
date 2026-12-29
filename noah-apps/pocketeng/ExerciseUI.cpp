#include "ExerciseUI.h"

#include <VIcon2Button.h>
#include <VRoundcornerLabel.h>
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

#include "ExerciseControl.h"
#include "PLCommon.h"

static char praise[7][256] = {
    PL_SOUND "pl_sound_bingo.mp3",
    PL_SOUND "pl_sound_cool.mp3",
    PL_SOUND "pl_sound_great.mp3",
    PL_SOUND "pl_sound_nice.mp3",
    PL_SOUND "pl_sound_verygood.mp3",
    PL_SOUND "pl_sound_welldone.mp3",
    PL_SOUND "pl_sound_wonderful.mp3",
};

struct ExerciseUIPrivate
{
    ExerciseUIPrivate()
        : title(0), group(0), number(0), back(0), help(0), sound(0), tip(0), answer(0), letter(0), pencil(0), panel(0),
          buttons(0), right(0), wrong(0), rightNext(0), rightFinish(0), wrongNext(0), wrongFinish(0), again(0), good(0),
          bad(0), state(0)
    {
    }
    VRoundcornerLabel *title;
    QLabel *group;
    QLabel *number;
    VIcon2Button *back;
    VIcon2Button *help;
    VIcon2Button *sound;
    VIcon2Button *tip;
    VIcon2Button *answer;
    VIcon2Button *letter;
    VIcon2Button *pencil;
    QLabel *panel;
    QLabel *buttons;
    QLabel *explain;
    QLabel *right;
    QLabel *wrong;
    VIcon2Button *rightNext;
    VIcon2Button *rightFinish;
    VIcon2Button *wrongNext;
    VIcon2Button *wrongFinish;
    VIcon2Button *again;
    VIcon2Button *good;
    VIcon2Button *bad;
    bool ready;
    int state;
};

ExerciseUI::ExerciseUI(List<Word> *words, ExerciseControl *control)
    : NMFullscreenDialog(), m_words(words), m_control(control), d(0), m_panel(0), m_word(0)
{
    setBackgroundColor(QColor(Qt::white));
    setBackgroundPixmap(QPixmap(PL_PIC "pl_winbg.png"));
    d = new ExerciseUIPrivate;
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
    d->number->setGeometry(99, 5, 32, 18);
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
    d->sound->move(4, 4);
    d->tip = new VIcon2Button(PL_PIC "pl_exercise_button_usetips.png", PL_PIC "pl_exercise_button_usetips_on.png", d->buttons);
    d->tip->move(5, 40);
    d->answer = new VIcon2Button(PL_PIC "pl_exercise_button_answer.png", PL_PIC "pl_exercise_button_answer_on.png", d->buttons);
    d->answer->move(5, 64);
    m_panel = new HWPanel(this);
    m_panel->setGeometry(17, 155, 194, 68);
    m_word = new spellword(this);
    m_word->setGeometry(12, 46, 296, 46);
    d->explain = new QLabel(this);
    d->explain->setGeometry(12, 96, 296, 40);
    QPalette pal1(d->explain->palette());
    QColorGroup cg1(pal1.active());
    cg1.setColor(QColorGroup::Background, Qt::white);
    cg1.setColor(QColorGroup::Foreground, Qt::black);
    pal1.setActive(cg1);
    d->explain->setPalette(pal1);
    d->right = new QLabel(this);
    d->right->setGeometry(76, 156, 171, 71);
    d->right->setBackgroundPixmap(QPixmap(PL_PIC "pl_exercise_frame_result.png"));
    d->right->hide();
    d->wrong = new QLabel(this);
    d->wrong->setGeometry(76, 156, 171, 71);
    d->wrong->setBackgroundPixmap(QPixmap(PL_PIC "pl_exercise_frame_result.png"));
    d->wrong->hide();
    d->good = new VIcon2Button(PL_PIC "pl_exercise_deco_good.png", PL_PIC "pl_exercise_deco_good.png", d->right);
    d->good->move(8, 4);
    d->rightNext = new VIcon2Button(PL_PIC "pl_exercise_rightanswer_button_nextword.png",
                                    PL_PIC "pl_exercise_rightanswer_button_nextword_on.png", d->right);
    d->rightNext->move(58, 4);
    d->rightFinish = new VIcon2Button(PL_PIC "pl_exercise_rightanswer_button_groupscore.png",
                                      PL_PIC "pl_exercise_rightanswer_button_groupscore_on.png", d->right);
    d->rightFinish->move(58, 4);
    d->rightFinish->hide();
    d->bad = new VIcon2Button(PL_PIC "pl_exercise_deco_bad.png", PL_PIC "pl_exercise_deco_bad.png", d->wrong);
    d->bad->move(8, 4);
    d->wrongNext = new VIcon2Button(PL_PIC "pl_exercise_wronganswer_button_nextword.png",
                                    PL_PIC "pl_exercise_wronganswer_button_nextword_on.png", d->wrong);
    d->wrongNext->move(58, 1);
    d->wrongFinish = new VIcon2Button(PL_PIC "pl_exercise_wronganswer_button_groupscore.png",
                                      PL_PIC "pl_exercise_wronganswer_button_groupscore_on.png", d->wrong);
    d->wrongFinish->move(58, 1);
    d->wrongFinish->hide();
    d->again = new VIcon2Button(PL_PIC "pl_exercise_button_tryagain_m.png", PL_PIC "pl_exercise_button_tryagain_on.png", d->wrong);
    d->again->move(57, 40);
    connect(d->back, SIGNAL(clicked()), this, SLOT(procBack()));
    connect(d->help, SIGNAL(clicked()), this, SLOT(openHelp()));
    connect(d->sound, SIGNAL(clicked()), this, SLOT(procSound()));
    connect(d->tip, SIGNAL(clicked()), this, SLOT(procTip()));
    connect(d->answer, SIGNAL(clicked()), this, SLOT(procAnswer()));
    connect(d->rightNext, SIGNAL(clicked()), this, SLOT(procNext()));
    connect(d->rightFinish, SIGNAL(clicked()), this, SLOT(procNext()));
    connect(d->wrongNext, SIGNAL(clicked()), this, SLOT(procNext()));
    connect(d->wrongFinish, SIGNAL(clicked()), this, SLOT(procNext()));
    connect(d->again, SIGNAL(clicked()), this, SLOT(procAgain()));
    connect(m_panel, SIGNAL(signalSendChar(WORD)), m_word, SLOT(receiveChar(WORD)));
    connect(m_word, SIGNAL(signalEndOfWord()), this, SLOT(procFinishWord()));
    d->ready = false;
    updateView();
    d->ready = true;
}

ExerciseUI::~ExerciseUI()
{
    StopMp3();
    if (m_panel)
        delete m_panel;
    if (m_word)
        delete m_word;
    printf("about to delete d\n");
    if (d)
        delete d;
    printf("delete d done!\n");
}

void ExerciseUI::updateView()
{
    d->panel->show();
    d->buttons->show();
    d->right->hide();
    d->wrong->hide();
    d->state = 0;
    Word *word = m_words->list->current();
    if (word == 0) {
        printf("word is null error\n");
        return;
    }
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
    if (explain.isNull() || explain.isEmpty())
        printf("WARNING:explain is null or empty\n");
    printf("get headword and explain ok\n");
    m_word->wordIntroduction(text.latin1());
    d->explain->setText("<font color=#000000>" + explain + "</font>");
    d->explain->setTextFormat(Qt::RichText);
    d->explain->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    QFont font(d->explain->font());
    font.setPointSize(m_word->getFontSize());
    d->explain->setFont(font);
    if (d->ready) {
        printf("before speak\n");
        speak();
        printf("after speak\n");
    }
}

void ExerciseUI::speak()
{
    if (m_words == 0 || m_words->list->current() == 0) {
        printf("oops! error in %s\n", __PRETTY_FUNCTION__);
        return;
    }
    Word *word = m_words->list->current();
    printf("before word->getPronunciation in %s\n", __PRETTY_FUNCTION__);
    QByteArray *sound = word->getPronunciation();
    printf("word->getPronunciation ok in %s\n", __PRETTY_FUNCTION__);
    StopMp3();
    SpeakwordStop();
    if (sound) {
        PlayMP3_Buf((unsigned char *)sound->data(), sound->size(), 0, 9999, 0);
    } else {
        printf("before SpeakwordByHeadword:headword=%s\n", (const char *)word->getHeadword().local8Bit());
        SpeakwordByHeadword(word->getHeadword().local8Bit());
        printf("after SpeakwordByHeadword\n");
    }
    if (sound)
        delete sound;
}

// RE: the seventh sound is never played
void ExerciseUI::procFinishWord()
{
    int used = m_word->getTimeUsed();
    int tips = m_word->getTipsUsed();
    if (tips > 0) {
        m_panel->hide();
        d->panel->hide();
        d->buttons->hide();
        d->wrong->show();
        playmp3(PL_SOUND "pl_sound_hiss.mp3");
        if (m_control->getCurrentWordIndex() + 1 == m_words->list->count()) {
            d->wrongNext->hide();
            d->wrongFinish->show();
        }
        d->state = 2;
        m_control->wordComplete(1, used);
    } else {
        m_panel->hide();
        d->panel->hide();
        d->buttons->hide();
        d->right->show();
        srand(time(0));
#ifdef NOAH_HOST_PORT
        playmp3(praise[rand() % 7]);
#else
        playmp3(praise[rand() % 6]);
#endif
        if (m_control->getCurrentWordIndex() + 1 == m_words->list->count()) {
            d->rightNext->hide();
            d->rightFinish->show();
        }
        d->state = 1;
        m_control->wordComplete(0, used);
    }
}

int ExerciseUI::state()
{
    return d->state;
}

void ExerciseUI::procHelp()
{
}

void ExerciseUI::procBack()
{
    m_control->closeView();
}

void ExerciseUI::procSound()
{
    speak();
}

void ExerciseUI::procTip()
{
    m_word->useTip();
}

void ExerciseUI::procAnswer()
{
    m_word->revealAll(true);
}

void ExerciseUI::procNext()
{
    StopMp3();
    m_panel->show();
    m_control->nextWord();
}

void ExerciseUI::procAgain()
{
    StopMp3();
    m_panel->show();
    m_control->redo();
}

bool ExerciseUI::event(QEvent *e)
{
    if (e->type() == QEvent::Show) {
        speak();
    } else if (e->type() == QEvent::WindowDeactivate) {
        StopMp3();
        SpeakwordStop();
    }
    return NMQDialog::event(e);
}
