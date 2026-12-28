#include "TestEntryUI.h"

#include <VIcon2Button.h>
#include <VTestButton.h>
#include <qlabel.h>
#include <qpalette.h>
#include <qpixmap.h>

#include "PLCommon.h"
#include "TestControl.h"

struct TestEntryUIPrivate
{
    TestEntryUIPrivate(TestControl *c)
        : back(0), help(0), title(0), ask(0), frame(0), ready(0), abort(0), control(c), unused(0)
    {
    }
    ~TestEntryUIPrivate()
    {
        if (unused)
            delete unused;
        if (abort)
            delete abort;
        if (ready)
            delete ready;
        if (frame)
            delete frame;
        if (ask)
            delete ask;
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
    VIcon2Button *ask;
    QLabel *frame;
    VIcon2Button *ready;
    VIcon2Button *abort;
    TestControl *control;
    QWidget *unused;
};

TestEntryUI::TestEntryUI(List<Word> *words, TestControl *control)
    : NMFullscreenDialog()
{
    setBackgroundColor(QColor(Qt::white));
    setBackgroundPixmap(QPixmap(PL_PIC "pl_winbg.png"));
    clearWFlags(WStyle_Minimize);
    d = new TestEntryUIPrivate(control);
    d->back = new VIcon2Button(PL_PIC "pl_button_back.png", PL_PIC "pl_button_back_on.png", this);
    d->back->move(2, 5);
    d->help = new VIcon2Button(PL_PIC "pl_button_help.png", PL_PIC "pl_button_help_on.png", this);
    d->help->move(288, 5);
    d->ask = new VIcon2Button(PL_PIC "pl_test_text_ruready.png", PL_PIC "pl_test_text_ruready.png", this);
    d->ask->move(21, 69);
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
    d->frame = new QLabel(this, "");
    d->frame->setGeometry(55, 118, 200, 103);
    d->frame->setBackgroundPixmap(QPixmap(PL_PIC "pl_test_readyorabort_frame.png"));
    d->ready = new VIcon2Button(PL_PIC "pl_test_button_ready.png", PL_PIC "pl_test_button_ready_on.png", d->frame);
    d->ready->move(5, 6);
    d->abort = new VIcon2Button(PL_PIC "pl_test_button_abort.png", PL_PIC "pl_test_button_abort_on.png", d->frame);
    d->abort->move(5, 52);
    connect(d->back, SIGNAL(clicked()), this, SLOT(doExit()));
    connect(d->ready, SIGNAL(clicked()), this, SLOT(showTestUI()));
    connect(d->abort, SIGNAL(clicked()), this, SLOT(abort()));
    connect(d->help, SIGNAL(clicked()), this, SLOT(openHelp()));
}

TestEntryUI::~TestEntryUI()
{
    if (d)
        delete d;
}

bool TestEntryUI::event(QEvent *e)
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

void TestEntryUI::showTestUI()
{
    d->control->nextView();
}

void TestEntryUI::abort()
{
    d->control->abort();
}

void TestEntryUI::doExit()
{
    d->control->closeView();
}
