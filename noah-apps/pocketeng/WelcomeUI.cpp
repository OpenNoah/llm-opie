#include "WelcomeUI.h"

#include <VIcon2Button.h>
#include <qlabel.h>
#include <qmovie.h>
#include <qpixmap.h>

#include "PLCommon.h"
#include "WelcomeControl.h"

struct WelcomeUIPrivate
{
    WelcomeUIPrivate() : help(0), history(0), resume(0), face(0), frame(0), arrow(0), text(0), panel(0), control(0) {}
    ~WelcomeUIPrivate()
    {
        if (face)
            delete face;
        if (arrow)
            delete arrow;
        if (text)
            delete text;
        if (frame)
            delete frame;
        if (resume)
            delete resume;
        if (panel)
            delete panel;
        if (history)
            delete history;
        if (help)
            delete help;
    }
    VIcon2Button *help;
    VIcon2Button *history;
    VIcon2Button *resume;
    QLabel *face;
    QLabel *frame;
    QLabel *arrow;
    QLabel *text;
    QLabel *panel;
    WelcomeControl *control;
};

WelcomeUI::WelcomeUI(WelcomeControl *control)
    : NMFullscreenDialog(), m_control(control)
{
    SetTitleVisible(false);
    setBackgroundColor(QColor(Qt::white));
    setBackgroundPixmap(QPixmap(PL_PIC "pl_winbg.png"));
    d = new WelcomeUIPrivate;
    d->help = new VIcon2Button(PL_PIC "pl_button_help.png", PL_PIC "pl_button_help.png", this);
    d->help->move(288, 6);
    d->history = new VIcon2Button(PL_PIC "pl_button_his.png", PL_PIC "pl_button_his_on.png", this);
    d->history->move(208, 6);
    d->panel = new QLabel(this);
    d->panel->setBackgroundColor(QColor(255, 237, 179));
    d->panel->setGeometry(10, 44, 299, 185);
    d->resume = new VIcon2Button(PL_PIC "resume.png", PL_PIC "resumePress.png", d->panel);
    d->resume->move(209, 152);
    d->face = new QLabel(d->panel);
    d->face->setBackgroundColor(QColor(255, 237, 179));
    d->face->setGeometry(-4, 16, 147, 178);
    d->arrow = new QLabel(d->panel);
    d->arrow->setBackgroundColor(QColor(255, 237, 179));
    d->arrow->setBackgroundPixmap(QPixmap(PL_PIC "pl_welcome_frame2.png"));
    d->arrow->setGeometry(127, 47, 13, 11);
    d->frame = new QLabel(d->panel);
    d->frame->setBackgroundColor(QColor(255, 237, 179));
    d->frame->setBackgroundPixmap(QPixmap(PL_PIC "pl_welcome_frame1.png"));
    d->frame->setGeometry(139, 6, 154, 144);
    d->text = new QLabel(d->frame);
    d->text->setBackgroundColor(QColor(255, 255, 255));
    d->text->setFont(QFont("times", 16, QFont::Bold));
    d->text->setAlignment(Qt::AlignLeft);
    d->text->setTextFormat(Qt::RichText);
    d->text->setGeometry(6, 6, 145, 104);
    d->control = control;
    connect(d->resume, SIGNAL(clicked()), this, SLOT(procSkip()));
    connect(d->history, SIGNAL(clicked()), this, SLOT(procStudyRecord()));
    connect(d->help, SIGNAL(clicked()), this, SLOT(openHelp()));
}

WelcomeUI::~WelcomeUI()
{
    StopMp3();
    if (d)
        delete d;
}

void WelcomeUI::updateView(QString text, QString sound, QString emotion)
{
    d->text->setText(QString("&nbsp;&nbsp;&nbsp;&nbsp;<font color = #EA6E00>%1</font>").arg(text));
    d->face->setMovie(QMovie(PL_PIC + emotion));
    // RE: the sound of the greeting is not used
    playmp3(PL_SOUND "pl_sound_resume.mp3");
}

void WelcomeUI::procSkip()
{
    d->control->skip();
    StopMp3();
}

void WelcomeUI::procExit()
{
    d->control->closeView();
}

void WelcomeUI::procStudyRecord()
{
    d->control->viewHistory();
}

bool WelcomeUI::event(QEvent *e)
{
    if (e->type() == QEvent::Accel && ((QKeyEvent *)e)->key() == Qt::Key_Escape)
        d->control->closeView();
    return NMQDialog::event(e);
}
