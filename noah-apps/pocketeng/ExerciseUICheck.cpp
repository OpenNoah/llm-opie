#include "ExerciseUICheck.h"

#include <VIcon2Button.h>
#include <qlabel.h>
#include <qpixmap.h>

#include "ExerciseControl.h"
#include "PLCommon.h"

struct ExerciseUICheckPrivate
{
    VIcon2Button *back;
    VIcon2Button *help;
    VIcon2Button *text;
    VIcon2Button *again;
    VIcon2Button *unfinished;
    VIcon2Button *next;
    QLabel *frame;
};

ExerciseUICheck::ExerciseUICheck(ExerciseControl *control, bool &group)
    : NMFullscreenDialog(), d(0), m_control(control), m_group(group)
{
    setBackgroundColor(QColor(Qt::white));
    setBackgroundPixmap(QPixmap(PL_PIC "pl_winbg.png"));
    d = new ExerciseUICheckPrivate;
    d->back = new VIcon2Button(PL_PIC "pl_button_exit.png", PL_PIC "pl_button_exit_on.png", this);
    d->back->move(3, 6);
    d->help = new VIcon2Button(PL_PIC "pl_button_help.png", PL_PIC "pl_button_help_on.png", this);
    d->help->move(289, 6);
    d->frame = new QLabel(this);
    d->frame->setGeometry(60, 118, 200, 103);
    d->frame->setBackgroundPixmap(QPixmap(PL_PIC "pl_test_readyorabort_frame.png"));
    d->text = new VIcon2Button(PL_PIC "pl_exercise_text_groupdone.png", PL_PIC "pl_exercise_text_groupdone.png", this);
    d->text->move(48, 68);
    d->again = new VIcon2Button(PL_PIC "pl_exercise_button_repeatgrp.png", PL_PIC "pl_exercise_button_repeatgrp_on.png", d->frame);
    d->again->move(5, 7);
    d->unfinished = new VIcon2Button(PL_PIC "pl_exercise_doremaining.png", PL_PIC "pl_exercise_doremaining_remaining.png", d->frame);
    d->unfinished->move(5, 54);
    d->next = new VIcon2Button(PL_PIC "pl_exercise_button_nextgrp.png", PL_PIC "pl_exercise_button_nextgrp_on.png", this);
    d->next->move(52, 128);
    connect(d->help, SIGNAL(clicked()), this, SLOT(openHelp()));
    connect(d->again, SIGNAL(clicked()), this, SLOT(procReEex()));
    connect(d->unfinished, SIGNAL(clicked()), this, SLOT(procUnfinished()));
    connect(d->next, SIGNAL(clicked()), this, SLOT(procEexNext()));
    connect(d->back, SIGNAL(clicked()), this, SLOT(procBack()));
}

ExerciseUICheck::~ExerciseUICheck()
{
    if (d)
        delete d;
}

void ExerciseUICheck::updateView(List<ExerciseRecord> *records)
{
    Group *group = 0;
    for (ExerciseRecord *r = records->list->first(); r; r = records->list->next()) {
        if (group == 0)
            group = r->getWord()->ownerDivision()->ownerGroup();
    }
    // Vendor bug: exercise is not deleted
    GroupExercise *exercise = group->getExerciseStat(gCurrentAccount);
    m_passed = exercise->getPassedCount();
    m_total = exercise->getTotalCount();
#ifndef __mips__
    delete exercise;
#endif
    if (m_group) {
        if (m_total == m_passed) {
            d->unfinished->hide();
            d->again->move(5, 30);
        } else {
            d->unfinished->show();
        }
        d->help->show();
        d->frame->show();
        d->text->show();
        d->again->show();
        d->next->hide();
    } else {
        d->help->hide();
        d->frame->hide();
        d->text->hide();
        d->again->hide();
        d->unfinished->hide();
        d->next->show();
    }
}

void ExerciseUICheck::procHelp()
{
}

void ExerciseUICheck::procEexNext()
{
    m_control->nextExercise();
}

void ExerciseUICheck::procUnfinished()
{
    m_control->unFinshExercise();
}

void ExerciseUICheck::procReEex()
{
    m_control->reExercise();
}

void ExerciseUICheck::procBack()
{
    m_control->closeView();
}
