// The gap of a sentence: a tap brings up the input method.

#ifndef WJLABEL_H
#define WJLABEL_H

#include <qlabel.h>

class WJLabel : public QLabel
{
    Q_OBJECT
public:
    WJLabel(QWidget *parent = 0, const char *name = 0);
    ~WJLabel();
protected:
    void mousePressEvent(QMouseEvent *e);
};

#endif // WJLABEL_H
