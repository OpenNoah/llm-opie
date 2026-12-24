#include "hintwnd.h"

#include <qpainter.h>
#include <stdio.h>

hintWnd::hintWnd(int time, QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    clearWFlags(WStyle_Minimize);
    startTimer(time);
    clearWFlags(WStyle_ContextHelp);
}

hintWnd::~hintWnd()
{
    printf("==========hintWnd::~hintWnd()================\n");
}

void hintWnd::paintEvent(QPaintEvent *e)
{
    QWidget::paintEvent(e);
    QPainter p(this);
    p.drawText(QRect(textX, textY, width() - textX, height() - textY), WordBreak, text);
}

void hintWnd::timerEvent(QTimerEvent *)
{
    killTimers();
    done(1);
}

void hintWnd::setText(int x, int y, const QString &s)
{
    textX = x;
    textY = y;
    text = s;
    repaint();
}
