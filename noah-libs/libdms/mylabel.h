#ifndef MYLABEL_H
#define MYLABEL_H

#include <qlabel.h>
#include <qstring.h>

class QMouseEvent;
class QWidget;

class MyLabel : public QLabel
{
    Q_OBJECT
public:
    MyLabel(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    MyLabel(const QString &, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    MyLabel(QWidget *, const QString &, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    virtual ~MyLabel();
    virtual void mousePressEvent(QMouseEvent *);
    virtual void mouseMoveEvent(QMouseEvent *);
};

#endif
