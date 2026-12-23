// A label that reports clicks.

#include <qapplication.h>
#include <qlabel.h>

#include "mylabel.h"

MyLabel::~MyLabel()
{
}

MyLabel::MyLabel(QWidget *parent, const QString &str, QWidget *parent2, const char *name, WFlags wFlags)
    : QLabel(parent, str, parent2, name, wFlags)
{
}

MyLabel::MyLabel(const QString &str, QWidget *parent, const char *name, WFlags wFlags)
    : QLabel(str, parent, name, wFlags)
{
}

MyLabel::MyLabel(QWidget *parent, const char *name, WFlags wFlags)
    : QLabel(parent, name, wFlags)
{
}

void MyLabel::mouseMoveEvent(QMouseEvent *e)
{
    if (parent())
        qApp->notify(parent(), e);
}

void MyLabel::mousePressEvent(QMouseEvent *e)
{
    if (parent())
        qApp->notify(parent(), e);
}
