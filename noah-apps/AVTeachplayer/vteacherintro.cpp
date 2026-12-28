#include "vteacherintro.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

VTeacherIntro::VTeacherIntro(const QString &text, const QString &pic, QWidget *parent, const char *name,
                             bool modal, WFlags f)
    : NMQDialog(parent, name, modal, f), view(0), vbox(0)
{
    view = new PETextView(text, pic, 4, 210, 284, this);
    vbox = new QVBoxLayout(this, 0, 0);
    vbox->addWidget(view);
    setText(text, pic);
    clearWFlags(WStyle_Minimize);
    setName("VTeacherIntro");
    setCaption(tr("教师简介"));
#ifdef NOAH_HOST_RESIZE
    new NoahPage(this);
#endif
}

VTeacherIntro::~VTeacherIntro()
{
    if (view) {
        delete view;
        view = 0;
    }
    if (vbox) {
        delete vbox;
        vbox = 0;
    }
}

void VTeacherIntro::setText(const QString &text, const QString &pic)
{
    view->setText(text, pic, 4, 210, 284);
}
