#include "SetDifficultyUI.h"

#include <VIcon2Button.h>
#include <VMoveButton.h>
#include <VTestButton.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <stdio.h>

#include "PLCommon.h"
#include "TestControl.h"

struct SetDifficultyUIPrivate
{
    SetDifficultyUIPrivate()
        : back(0), help(0), select(0), title(0), easy(0), normal(0), difficult(0), me(0), control(0)
    {
    }
    ~SetDifficultyUIPrivate()
    {
        if (me)
            delete me;
        if (difficult)
            delete difficult;
        if (normal)
            delete normal;
        if (easy)
            delete easy;
        if (title)
            delete title;
        if (select)
            delete select;
        if (help)
            delete help;
        if (back)
            delete back;
    }
    VIcon2Button *back;
    VIcon2Button *help;
    VIcon2Button *select;
    VTestButton *title;
    VMoveButton *easy;
    VMoveButton *normal;
    VMoveButton *difficult;
    VMoveButton *me;
    TestControl *control;
};

SetDifficultyUI::SetDifficultyUI(List<Word> *words, TestControl *control)
    : NMFullscreenDialog()
{
    setBackgroundColor(QColor(Qt::white));
    setBackgroundPixmap(QPixmap(PL_PIC "pl_winbg.png"));
    setFixedSize(320, 240);
    d = new SetDifficultyUIPrivate;
    d->control = control;
    d->control->setCurrentUI(TestControl::Difficulty);
    d->back = new VIcon2Button(PL_PIC "pl_button_exit.png", PL_PIC "pl_button_exit_on.png", this);
    d->back->move(2, 5);
    d->help = new VIcon2Button(PL_PIC "pl_button_help.png", PL_PIC "pl_button_help_on.png", this);
    d->help->move(288, 5);
    d->select = new VIcon2Button(PL_PIC "pl_test_text_selopponent.png", PL_PIC "pl_test_text_selopponent.png", this);
    d->select->move(29, 62);
    QColor color(255, 211, 132);
    QRect rect(153, 5, 130, 26);
    d->title = new VTestButton(&rect, color, this);
    QPalette pal(d->title->palette());
    QColorGroup cg(pal.active());
    cg.setColor(QColorGroup::Text, QColor(97, 97, 97));
    pal.setActive(cg);
    d->title->setPalette(pal);
    d->title->setGeometry(rect);
    d->title->setText(words->list->current()->ownerDivision()->ownerGroup()->getName());
    d->title->setAlignmentFlags(Qt::AlignLeft);
    d->easy = new VMoveButton(PL_PIC "pl_icon_opponent_easy.png", PL_PIC "pl_icon_opponent_easy_on.png", this);
    d->easy->move(13, 114);
    d->normal = new VMoveButton(PL_PIC "pl_icon_opponent_normal.png", PL_PIC "pl_icon_opponent_norma_on.png", this);
    d->normal->move(86, 114);
    d->difficult = new VMoveButton(PL_PIC "pl_icon_opponent_difficult.png", PL_PIC "pl_icon_opponent_difficult_on.png", this);
    d->difficult->move(159, 114);
    d->me = new VMoveButton(PL_PIC "pl_icon_opponent_me.png", PL_PIC "pl_icon_opponent_me_on.png", this);
    d->me->move(232, 114);
    connect(d->back, SIGNAL(clicked()), this, SLOT(doExit()));
    connect(d->easy, SIGNAL(clicked()), this, SLOT(setEasyCpt()));
    connect(d->normal, SIGNAL(clicked()), this, SLOT(setNormalCpt()));
    connect(d->difficult, SIGNAL(clicked()), this, SLOT(setDifficultCpt()));
    connect(d->me, SIGNAL(clicked()), this, SLOT(setMeCpt()));
    connect(d->help, SIGNAL(clicked()), this, SLOT(openHelp()));
}

SetDifficultyUI::~SetDifficultyUI()
{
    if (d)
        delete d;
}

bool SetDifficultyUI::event(QEvent *e)
{
    if (e->type() == QEvent::Paint) {
        if (d->control->getState() == TestControl::Result) {
            close();
            return FALSE;
        }
    } else if (e->type() == QEvent::WindowActivate) {
        if (d->control->getState() == TestControl::Result)
            close();
    } else if (e->type() == QEvent::Accel) {
        if (((QKeyEvent *)e)->key() == Qt::Key_Escape)
            d->control->closeView();
    }
    return NMQDialog::event(e);
}

void SetDifficultyUI::doExit()
{
    d->control->closeView();
}

void SetDifficultyUI::setEasyCpt()
{
    d->control->setRate(5000);
    d->control->setLevel(0);
    d->control->nextView();
}

void SetDifficultyUI::setNormalCpt()
{
    d->control->setRate(3500);
    d->control->setLevel(1);
    d->control->nextView();
}

void SetDifficultyUI::setDifficultCpt()
{
    d->control->setRate(2000);
    d->control->setLevel(2);
    d->control->nextView();
    printf("SetDifficultyUI::setDifficultCpt end\n");
}

void SetDifficultyUI::setMeCpt()
{
#ifdef NOAH_HOST_PORT                   // not set for a level below 0
    int rate = 5000;
#else
    int rate;
#endif
    switch (gCurrentAccount->getLevel() % 3) {
    case 0:
        rate = 5000;
        break;
    case 1:
        rate = 3500;
        break;
    case 2:
        rate = 2000;
        break;
    }
    d->control->setRate(rate);
    d->control->setLevel(3);
    d->control->nextView();
}
