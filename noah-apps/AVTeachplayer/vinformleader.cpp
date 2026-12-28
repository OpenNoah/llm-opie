#include "vinformleader.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

VInformLeader::VInformLeader(const QString &text, QWidget *parent, const char *name, bool modal, WFlags f)
    : NMQDialog(parent, name, modal, f), view(0), vbox(0)
{
    view = new AVTNoteWidget(this);
    view->view->setTextFormat(Qt::RichText);
    view->view->setFrameStyle(0);
    view->view->setFrameShape(QFrame::NoFrame);
#ifndef NOAH_HOST_RESIZE
    view->view->setFixedWidth(320);
#endif
    view->hideControlButtons();
    view->hideVideoButton();
    view->setText(text);
    vbox = new QVBoxLayout(this, 0, 0);
    vbox->addWidget(view);
    clearWFlags(WStyle_Minimize);
    setName("VInformLeader");
    setCaption(tr("知识导读"));
#ifdef NOAH_HOST_RESIZE
    new NoahPage(this);
#endif
}

VInformLeader::~VInformLeader()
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

void VInformLeader::setText(const QString &text)
{
    view->setText(text);
}
