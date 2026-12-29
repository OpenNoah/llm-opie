#include "TestResultUI.h"

#include <VIcon2Button.h>
#include <qlabel.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <stdio.h>

#include "PLCommon.h"
#include "TestControl.h"

static char levels[12][256] = {
    PL_PIC "pl_test_leveld2.png",
    PL_PIC "pl_test_leveld3.png",
    PL_PIC "pl_test_leveld1.png",
    PL_PIC "pl_test_levelc2.png",
    PL_PIC "pl_test_levelc3.png",
    PL_PIC "pl_test_levelc1.png",
    PL_PIC "pl_test_levelb2.png",
    PL_PIC "pl_test_levelb3.png",
    PL_PIC "pl_test_levelb1.png",
    PL_PIC "pl_test_levela2.png",
    PL_PIC "pl_test_levela3.png",
    PL_PIC "pl_test_levela1.png",
};

static char opponents[4][256] = {
    PL_PIC "pl_icon_opponent_easy.png",
    PL_PIC "pl_icon_opponent_normal.png",
    PL_PIC "pl_icon_opponent_difficult.png",
    PL_PIC "pl_icon_opponent_me.png",
};

struct TestResultUIPrivate
{
    TestResultUIPrivate(TestControl *c)
        : level(0), back(0), help(0), win(0), lose(0), tie(0), opponent(0), me(0), right(0), wrong(0), control(c)
    {
    }
    ~TestResultUIPrivate()
    {
        if (wrong)
            delete wrong;
        if (right)
            delete right;
        if (me)
            delete me;
        if (opponent)
            delete opponent;
        if (tie)
            delete tie;
        if (lose)
            delete lose;
        if (win)
            delete win;
        if (help)
            delete help;
        if (back)
            delete back;
        if (level)
            delete level;
    }
    QWidget *level;
    VIcon2Button *back;
    VIcon2Button *help;
    VIcon2Button *win;
    VIcon2Button *lose;
    VIcon2Button *tie;
    QLabel *opponent;
    VIcon2Button *me;
    VIcon2Button *again;
    QLabel *right;
    QLabel *wrong;
    TestControl *control;
};

TestResultUI::TestResultUI(TestControl *control)
    : NMFullscreenDialog(), m_control(control)
{
    setBackgroundColor(QColor(Qt::white));
    setBackgroundPixmap(QPixmap(PL_PIC "pl_winbg.png"));
    setFixedSize(320, 240);
    d = new TestResultUIPrivate(control);
    d->level = new QWidget(this);
    d->level->setBackgroundColor(QColor(Qt::white));
    d->level->setBackgroundMode(FixedColor);
    d->level->setGeometry(121, 126, 91, 60);
    d->back = new VIcon2Button(PL_PIC "pl_button_exit.png", PL_PIC "pl_button_exit_on.png", this);
    d->back->move(2, 5);
    d->help = new VIcon2Button(PL_PIC "pl_button_help.png", PL_PIC "pl_button_help_on.png", this);
    d->help->move(288, 5);
    d->win = new VIcon2Button(PL_PIC "pl_test_text_youwin.png", PL_PIC "pl_test_text_youwin.png", this);
    d->win->move(92, 70);
    d->win->hide();
    d->lose = new VIcon2Button(PL_PIC "pl_test_text_youlose.png", PL_PIC "pl_test_text_youlose.png", this);
    d->lose->move(92, 70);
    d->lose->hide();
    d->tie = new VIcon2Button(PL_PIC "pl_test_text_youtie.png", PL_PIC "pl_test_text_youtie.png", this);
    d->tie->move(92, 70);
    d->tie->hide();
    d->me = new VIcon2Button(PL_PIC "pl_icon_opponent_me.png", PL_PIC "pl_icon_opponent_me.png", this);
    d->me->move(22, 72);
    d->opponent = new QLabel(this);
    d->opponent->setGeometry(234, 75, 68, 109);
    d->again = new VIcon2Button(PL_PIC "pl_button_redefy.png", PL_PIC "pl_button_redefy_on.png", this);
    d->again->move(180, 5);
    QPalette pal(d->opponent->palette());
    QColorGroup cg(pal.active());
    cg.setColor(QColorGroup::Background, Qt::white);
    cg.setColor(QColorGroup::Foreground, Qt::black);
    pal.setActive(cg);
    d->opponent->setPalette(pal);
    QColor color(255, 255, 255);        // RE: not used
    QRect rect(46, 193, 20, 20);
    d->right = new QLabel(this);
    d->right->setGeometry(rect);
    d->right->setAlignment(Qt::AlignHCenter);
    QPalette pal1(d->right->palette());
    QColorGroup cg1(pal1.active());
    cg1.setColor(QColorGroup::Background, Qt::white);
    cg1.setColor(QColorGroup::Foreground, Qt::black);
    pal1.setActive(cg1);
    d->right->setPalette(pal1);
    QRect rect1(260, 193, 20, 20);
    d->wrong = new QLabel(this);
    d->wrong->setGeometry(rect1);
    d->wrong->setAlignment(Qt::AlignHCenter);
    QPalette pal2(d->wrong->palette());
    QColorGroup cg2(pal2.active());
    cg2.setColor(QColorGroup::Background, Qt::white);
    cg2.setColor(QColorGroup::Foreground, Qt::black);
    pal2.setActive(cg2);
    d->wrong->setPalette(pal2);
    connect(d->back, SIGNAL(clicked()), this, SLOT(doExit()));
    connect(d->help, SIGNAL(clicked()), this, SLOT(openHelp()));
    connect(d->again, SIGNAL(clicked()), this, SLOT(doReDefy()));
}

// Vendor bug: again is not in the list, it goes with the page's children
TestResultUI::~TestResultUI()
{
    if (d)
        delete d;
    StopMp3();
}

// Vendor bug: what an earlier result showed (won, lost, drawn) stays there after another try
void TestResultUI::updateView(int level, int right, int wrong)
{
    printf("%s %d::iRightNum = %d  iErrorNum =%d\n ", __PRETTY_FUNCTION__, level, right, wrong);
#ifdef NOAH_HOST_PORT
    d->win->hide();
    d->lose->hide();
    d->tie->hide();
#endif
    if (right > wrong)
        d->win->show();
    else if (right < wrong)
        d->lose->show();
    else
        d->tie->show();
    d->level->setBackgroundPixmap(QPixmap(levels[level]));
    d->right->setText(QString("%1").arg(right));
    d->wrong->setText(QString("%1").arg(wrong));
    d->level->update();
    int opponent = d->control->getLevel();
    d->opponent->setBackgroundPixmap(QPixmap(opponents[opponent]));
    d->opponent->update();
    playmp3(PL_SOUND "pl_sound_result.mp3");
}

bool TestResultUI::event(QEvent *e)
{
    if (e->type() == QEvent::Show) {
        d->level->update();
        d->opponent->update();
    } else if (e->type() == QEvent::Accel) {
        if (((QKeyEvent *)e)->key() == Qt::Key_Escape) {
            m_control->abort();
            StopMp3();
        }
    }
    return NMQDialog::event(e);
}

void TestResultUI::doExit()
{
    m_control->closeView();
    StopMp3();
}

void TestResultUI::doReDefy()
{
    m_control->doReDefy();
}
