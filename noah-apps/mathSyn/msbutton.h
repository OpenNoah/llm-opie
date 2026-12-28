#ifndef MSBUTTON_H
#define MSBUTTON_H

#include "nmpushbutton.h"
#include <qstring.h>

class QFocusEvent;
class QMouseEvent;
class QPaintEvent;
class QPainter;
class QWidget;

class MSButton : public NMPushButton
{
public:
    MSButton(QWidget *parent = 0, const char *name = 0);
    MSButton(const QString &, QWidget *parent = 0, const char *name = 0);
    ~MSButton();
    void paintFocus();
    virtual void paintEvent(QPaintEvent *);
    virtual void focusInEvent(QFocusEvent *);
    virtual void mousePressEvent(QMouseEvent *);
    virtual void drawButton(QPainter *);

public:
    bool m_bShowFocus;
};

#endif
