#include <qpe/global.h>
#include "wjlabel.h"

WJLabel::WJLabel(QWidget *parent, const char *name)
    : QLabel(parent, name)
{
}

WJLabel::~WJLabel()
{
}

void WJLabel::mousePressEvent(QMouseEvent *e)
{
    Global::showInputMethod();
    QWidget::mousePressEvent(e);
}
