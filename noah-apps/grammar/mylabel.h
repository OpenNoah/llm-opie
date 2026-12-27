// MyLabel: a label that hands the pen's events to its parent.

#ifndef MYLABEL_H
#define MYLABEL_H

#include <qlabel.h>

class MyLabel : public QLabel
{
    Q_OBJECT
public:
    MyLabel(QWidget *parent, const char *name = 0, WFlags f = 0);
    MyLabel(const QString &text, QWidget *parent, const char *name = 0, WFlags f = 0);
    MyLabel(QWidget *buddy, const QString &text, QWidget *parent, const char *name = 0, WFlags f = 0);
    ~MyLabel();

protected:
    void mousePressEvent(QMouseEvent *e);
    void mouseMoveEvent(QMouseEvent *e);
};

#endif
