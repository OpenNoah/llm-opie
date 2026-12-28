#include "StudyUICheck.h"

#include <VIcon2Button.h>
#include <qlabel.h>
#include <qpixmap.h>

#include "PLCommon.h"
#include "StudyControl.h"

struct StudyUICheckPrivate
{
    VIcon2Button *back;
    VIcon2Button *help;
    VIcon2Button *exercise;
    VIcon2Button *finish;
    VIcon2Button *text;
    QLabel *frame;
};

StudyUICheck::StudyUICheck(StudyControl *control)
    : NMFullscreenDialog(), m_control(control)
{
    setBackgroundColor(QColor(Qt::white));
    setBackgroundPixmap(QPixmap(PL_PIC "pl_winbg.png"));
    d = new StudyUICheckPrivate;
    d->back = new VIcon2Button(PL_PIC "pl_button_exit.png", PL_PIC "pl_button_exit_on.png", this);
    d->back->move(3, 6);
    d->help = new VIcon2Button(PL_PIC "pl_button_help.png", PL_PIC "pl_button_help_on.png", this);
    d->help->move(289, 6);
    d->frame = new QLabel(this);
    d->frame->setGeometry(60, 118, 200, 103);
    d->frame->setBackgroundPixmap(QPixmap(PL_PIC "pl_test_readyorabort_frame.png"));
    d->text = new VIcon2Button(PL_PIC "pl_icon_alert.png", PL_PIC "pl_icon_alert.png", this);
    d->text->move(30, 68);
    d->text = new VIcon2Button(PL_PIC "pl_study_text_goexercise.png", PL_PIC "pl_study_text_goexercise.png", this);
    d->text->move(57, 68);
    d->exercise = new VIcon2Button(PL_PIC "pl_study_gotoexercise.png", PL_PIC "pl_study_gotoexercise_on.png", d->frame);
    d->exercise->move(5, 7);
    d->finish = new VIcon2Button(PL_PIC "pl_study_button_finish.png", PL_PIC "pl_study_button_finish_on.png", d->frame);
    d->finish->move(5, 54);
    connect(d->back, SIGNAL(clicked()), this, SLOT(procBack()));
    connect(d->help, SIGNAL(clicked()), this, SLOT(openHelp()));
    connect(d->exercise, SIGNAL(clicked()), this, SLOT(procGotoEex()));
    connect(d->finish, SIGNAL(clicked()), this, SLOT(procExit()));
}

StudyUICheck::~StudyUICheck()
{
    if (d)
        delete d;
}

void StudyUICheck::procHelp()
{
}

void StudyUICheck::procExit()
{
    m_control->closeView();
}

void StudyUICheck::procBack()
{
    m_control->closeView();
}

void StudyUICheck::procGotoEex()
{
    m_control->gotoEexrcise();
}
