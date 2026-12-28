#include "playerprogress.h"

#include <iostream>
#include <qpainter.h>

playerProgress::playerProgress(QWidget *parent, const char *name)
    : QSlider(Horizontal, parent, name), normalPixmap(""), sliderPixmap(""), donePixmap("")
{
    setWFlags(WRepaintNoErase);
    resetABValue();
    enable = true;
    sliderWidth = 9;
    aValue = 0;
    bValue = 0;
}

void playerProgress::setPixmap(const QString &normal, const QString &done, const QString &slider, const QString &mark,
                               int x, int y)
{
    if (!normal.isEmpty())
        normalPixmap = QPixmap(normal);
    if (!done.isEmpty())
        donePixmap = QPixmap(done);
    if (!slider.isEmpty())
        sliderPixmap = QPixmap(slider);
    if (!mark.isEmpty())
        markPixmap = QPixmap(mark);
    markX = x;
    markY = y;
    repaint();
}

playerProgress::~playerProgress()
{
}

void playerProgress::resetABValue()
{
    aValue = bValue = 0;
    repaint();
}

// not called
void playerProgress::setABValue(int value)
{
    if (!enable)
        return;
    int pos = width() * value / (maxValue() - minValue());
    if (aValue == 0) {
        aValue = pos;
        bValue = 0;
    } else if (bValue == 0 || bValue != value)
        bValue = pos;
    repaint();
}

void playerProgress::paintEvent(QPaintEvent *e)
{
    if (sliderWidth == e->rect().width()) {
        repaint(FALSE);
        return;
    }
    QRect r = sliderRect();
    int x = r.x() - (sliderPixmap.width() - sliderWidth) / 2;
    QPainter p(this);
    if (x + sliderPixmap.width() > rect().right())
        x = rect().right() - sliderPixmap.width();
    else if (x < 0)
        x = 0;
    p.drawPixmap(0, 0, *backgroundPixmap());
    p.drawPixmap(0, 0, donePixmap, 0, 0, x + 1);
    p.drawPixmap(x, 0, sliderPixmap);
    p.drawPixmap(x + sliderPixmap.width(), 0, normalPixmap, x + sliderPixmap.width());
    if (aValue) {
        p.drawPixmap(aValue, 0, markPixmap);
        if (bValue)
            p.drawPixmap(bValue, 0, markPixmap);
    }
}

void playerProgress::mousePressEvent(QMouseEvent *e)
{
    if (!enable)
        return;
    emit sliderPressed();
#ifdef NOAH_HOST_PORT               // a click goes there, not one page on
    if (e->button() == LeftButton && !sliderRect().contains(e->pos())) {
        QMouseEvent there(e->type(), e->pos(), MidButton, e->state());
        QSlider::mousePressEvent(&there);
        return;
    }
#endif
    QSlider::mousePressEvent(e);
}

void playerProgress::mouseReleaseEvent(QMouseEvent *e)
{
    if (!enable)
        return;
#ifndef NOAH_HOST_PORT              // QSlider does it, and once is enough
    emit sliderReleased();
#endif
    QSlider::mouseReleaseEvent(e);
}

void playerProgress::mouseMoveEvent(QMouseEvent *e)
{
    if (enable)
        QSlider::mouseMoveEvent(e);
}

void playerProgress::setEnable(bool on)
{
    enable = on;
}

// not called
bool playerProgress::isEnable()
{
    return enable;
}

void playerProgress::keyPressEvent(QKeyEvent *e)
{
    e->ignore();
}
