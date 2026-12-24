#include <qpainter.h>
#include "nk2slider.h"

#define DELETE(p) if (p) { delete p; p = 0; }

NK2Slider::NK2Slider(QPixmap &back, QPixmap &bar, QPixmap &normal, QPixmap &down, QPixmap &disable,
                     QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    state = 0;
    minValue = 0;
    maxValue = 100;
    value = 0;
    knobX = 0;
    knobY = 0;
    reserved = 0;
    disabled = false;
    hidden = new QWidget(this);
    hidden->hide();
    backPixmap = new QPixmap(back);
    barPixmap = new QPixmap(bar);
    normalPixmap = new QPixmap(normal);
    downPixmap = new QPixmap(down);
    disablePixmap = new QPixmap(disable);
}

NK2Slider::~NK2Slider()
{
    // backPixmap is not deleted
    DELETE(barPixmap)
    DELETE(normalPixmap)
    DELETE(downPixmap)
    DELETE(disablePixmap)
}

void NK2Slider::initFrameY(int)
{
    knobY = 0;
}

void NK2Slider::paintEvent(QPaintEvent *)
{
    int w = width();
    int h = height();
    QPainter p(this);
    int bw = backPixmap->width();
    int bh = backPixmap->height();
    int x = w < bw ? 0 : (w - bw) / 2;
    int y = h < bh ? 0 : (h - bh) / 2;
    p.drawPixmap(x, y, *backPixmap);
    if (knobX) {
        bh = barPixmap->height();
        y = h < bh ? 0 : (h - bh) / 2;
        int len;
        if (knobX >= w - normalPixmap->width())
            len = w - normalPixmap->width() / 2;
        else
            len = knobX + normalPixmap->width() / 2;
        p.drawPixmap(0, y, *barPixmap, 1, 0, len, bh);
    }
    if (knobX < width() - normalPixmap->width())
        x = knobX < 0 ? 0 : knobX;
    else
        x = width() - normalPixmap->width();
    if (disabled)
        p.drawPixmap(x, knobY, *disablePixmap);
    else if (state == LeftButton)
        p.drawPixmap(x, knobY, *downPixmap);
    else
        p.drawPixmap(x, knobY, *normalPixmap);
}

void NK2Slider::mouseReleaseEvent(QMouseEvent *e)
{
    if (!disabled && state == LeftButton) {
        knobX = e->x();
        if (knobX <= 0)
            knobX = 0;
        else if (knobX > width())
            knobX = width();
        Pos2Value(knobX);
        update();
    }
    resetState();
}

void NK2Slider::Value2Pos(int v)
{
    v = QMAX(v, minValue);
    v = QMIN(v, maxValue);
    knobX = (backPixmap->width() - normalPixmap->width()) * v / (maxValue - minValue);
}

void NK2Slider::mousePressEvent(QMouseEvent *e)
{
    if (disabled)
        return;
    if (e->button() == LeftButton)
        state = LeftButton;
}

void NK2Slider::setValue(int v)
{
    v = QMAX(v, minValue);
    v = QMIN(v, maxValue);
    if (value != v) {
        value = v;
        Value2Pos(value);
        repaint();
    }
}

void NK2Slider::Pos2Value(int pos)
{
    int w = width() - normalPixmap->width();
    if (pos < 0)
        pos = 0;
    pos = QMIN(pos, w);
    value = minValue + (maxValue - minValue) * pos / w;
    emit valueChanged(value);
    update();
}

void NK2Slider::resizeEvent(QResizeEvent *e)
{
    initFrameY(e->size().height());
}

void NK2Slider::mouseMoveEvent(QMouseEvent *e)
{
    if (disabled || state != LeftButton)
        return;
    knobX = e->x();
    if (knobX <= 0)
        knobX = 0;
    else if (knobX > width())
        knobX = width();
    Pos2Value(knobX);
    update();
}

void NK2Slider::resetState()
{
    state = 0;
}
