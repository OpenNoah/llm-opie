#include "SelectFunctionUI.h"

#include <VIcon2Button.h>
#include <qpixmap.h>

#include "ClearHistoryControl.h"
#include "PLCommon.h"
#include "SelectFunctionControl.h"

struct SelectFunctionUIPrivate
{
    VIcon2Button *back;
    VIcon2Button *help;
    VIcon2Button *exercise;
    VIcon2Button *study;
    VIcon2Button *test;
    VIcon2Button *clear;
    void *unused;
};

SelectFunctionUI::SelectFunctionUI(SelectFunctionControl *control)
    : NMFullscreenDialog(), m_control(control), d(0)
{
    setBackgroundColor(QColor(Qt::white));
    setBackgroundPixmap(QPixmap(PL_PIC "pl_winbg.png"));
    d = new SelectFunctionUIPrivate;
    d->back = new VIcon2Button(PL_PIC "pl_button_back.png", PL_PIC "pl_button_back_on.png", this);
    d->back->move(2, 5);
    d->help = new VIcon2Button(PL_PIC "pl_button_help.png", PL_PIC "pl_button_help_on.png", this);
    d->help->move(288, 5);
    d->exercise = new VIcon2Button(PL_PIC "pl_button_exercise.png", PL_PIC "pl_button_exercise_on.png", this);
    d->exercise->move(14, 112);
    d->study = new VIcon2Button(PL_PIC "pl_button_study.png", PL_PIC "pl_button_study_on.png", this);
    d->study->move(14, 53);
    d->test = new VIcon2Button(PL_PIC "pl_button_test.png", PL_PIC "pl_button_test_on.png", this);
    d->test->move(14, 171);
    d->clear = new VIcon2Button(PL_PIC "pl_button_clearhis.png", PL_PIC "pl_button_clearhis_on.png", this);
    d->clear->move(170, 5);
    connect(d->back, SIGNAL(clicked()), this, SLOT(procClose()));
    connect(d->exercise, SIGNAL(clicked()), this, SLOT(gotoExercise()));
    connect(d->study, SIGNAL(clicked()), this, SLOT(gotoStudy()));
    connect(d->test, SIGNAL(clicked()), this, SLOT(gotoTest()));
    connect(d->help, SIGNAL(clicked()), this, SLOT(openHelp()));
    connect(d->clear, SIGNAL(clicked()), this, SLOT(procClearHistoryClick()));
}

SelectFunctionUI::~SelectFunctionUI()
{
    delete d;
    d = 0;
}

void SelectFunctionUI::procClose()
{
    m_control->closeView();
}

void SelectFunctionUI::procClearHistoryClick()
{
    ClearHistoryControl control;
    control.showView();
}

void SelectFunctionUI::gotoExercise()
{
    m_control->gotoExercise();
}

void SelectFunctionUI::gotoStudy()
{
    m_control->gotoStudy();
}

void SelectFunctionUI::gotoTest()
{
    m_control->gotoTest();
}

void SelectFunctionUI::mouseMoveEvent(QMouseEvent *)
{
}
