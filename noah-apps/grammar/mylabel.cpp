// MyLabel (see mylabel.h).

#include "mylabel.h"
#include <qapplication.h>

MyLabel::MyLabel(QWidget *parent, const char *name, WFlags f)
    : QLabel(parent, name, f)
{
}

MyLabel::MyLabel(const QString &text, QWidget *parent, const char *name, WFlags f)
    : QLabel(text, parent, name, f)
{
}

MyLabel::MyLabel(QWidget *buddy, const QString &text, QWidget *parent, const char *name, WFlags f)
    : QLabel(buddy, text, parent, name, f)
{
}

MyLabel::~MyLabel()
{
}

void MyLabel::mousePressEvent(QMouseEvent *e)
{
    if (parentWidget())
        QApplication::sendEvent(parentWidget(), e);
}

void MyLabel::mouseMoveEvent(QMouseEvent *e)
{
    if (parentWidget())
        QApplication::sendEvent(parentWidget(), e);
}
