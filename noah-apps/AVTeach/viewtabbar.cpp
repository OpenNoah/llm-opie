#include <qpainter.h>
#include "nk2pub.h"
#include <iostream>
#include "viewtabbar.h"

ViewTabBar::ViewTabBar(QWidget *parent, const char *name)
    : QTabBar(parent, name)
{
    setFocusPolicy(NoFocus);
}

ViewTabBar::~ViewTabBar()
{
}

void ViewTabBar::updateMask()
{
}

void ViewTabBar::paint(QPainter *p, QTab *tab, bool selected) const
{
    paintLabel(p, tab->rect(), tab, selected);
}

void ViewTabBar::paintLabel(QPainter *p, const QRect &r, QTab *tab, bool selected) const
{
    p->fillRect(r, backgroundColor());
    if (!selected) {
        QPen pen = p->pen();
        pen.setColor(Qt::blue);
        p->setPen(pen);
    } else {
        QPen pen = p->pen();
        pen.setColor(Qt::black);
        p->setPen(pen);
    }
    p->drawText(r, Qt::AlignCenter, tab->text());
    if (!selected) {
        QRect br;
        br = p->boundingRect(r, Qt::AlignCenter, tab->text());
        p->drawLine(br.left(), br.bottom() + 4, br.right(), br.bottom() + 4);
    }
}

void ViewTabBar::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.fillRect(rect(), backgroundColor());
    for (int i = 0; i < count(); i++) {
        QTab *t = tab(i);
        if (i != 0) {
            QPen pen = p.pen();
            pen.setColor(Qt::black);
            p.setPen(pen);
            p.drawLine(t->rect().left() - 1, t->rect().top() + 5, t->rect().left() - 1, t->rect().bottom() - 5);
        }
        paint(&p, t, i == currentTab());
    }
}
