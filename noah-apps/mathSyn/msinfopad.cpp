#include "msinfopad.h"
#include <qtextbrowser.h>

MSInfoPad::MSInfoPad(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    m_pView = new QTextBrowser(this);
    if (parent)
        setFont(parent->font());
}

MSInfoPad::~MSInfoPad()
{
}

void MSInfoPad::setSize(int w, int h)
{
    setFixedSize(w, h);
    m_pView->setFixedSize(w, h);
    m_pView->move(0, 0);
}

void MSInfoPad::setText(QString text)
{
    m_pView->setText(text);
}
