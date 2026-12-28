#include "playerprogress.h"

#include <iostream>
#include <qpainter.h>
#include "button3state.h"

void playerProgress::setImage(const QString &normal, const QString &done, const QString &slider)
{
    if (!normal.isEmpty())
        normalImage = QImage(QString(PICTURES) + normal);
    if (!done.isEmpty())
        doneImage = QImage(QString(PICTURES) + done);
    if (!slider.isEmpty())
        sliderImage = QImage(QString(PICTURES) + slider);
    repaint();
}

playerProgress::playerProgress(QWidget *parent, const char *name)
    : QSlider(Horizontal, parent, name), normalImage(""), sliderImage(""), doneImage("")
{
    setWFlags(WRepaintNoErase);
    resetABValue();
    sliderWidth = sliderRect().width();
}

void playerProgress::resetABValue()
{
    aValue = bValue = 0;
}

playerProgress::~playerProgress()
{
}

void playerProgress::paintEvent(QPaintEvent *e)
{
    if (e->rect().width() == sliderWidth) {
        repaint(FALSE);
        return;
    }
    QRect r = sliderRect();
    int x = r.x();
    QPainter p(this);
    int y = 0;
    if (sliderImage.isNull())
        x += (value() - minValue()) * sliderWidth / (maxValue() - minValue());
    else {
        if (x + sliderImage.width() > rect().right())
            x = rect().right() - sliderImage.width();
        y = (sliderImage.height() - doneImage.height()) / 2;
        if (y < 0)
            y = 0;
    }
    if (x < 0)
        x = 0;
    p.drawPixmap(0, 0, *backgroundPixmap());
    p.drawImage(0, y, doneImage, 0, 0, x + 1);
    p.drawImage(x, 0, sliderImage);
    p.drawImage(x + sliderImage.width(), y, normalImage, x + sliderImage.width());
    if (aValue) {
        int a = width() * (aValue - minValue()) / (maxValue() - minValue());
        p.setPen(red);
        p.drawLine(a, y, a, doneImage.height());
        if (bValue) {
            int b = width() * (bValue - minValue()) / (maxValue() - minValue());
            p.drawLine(b, y, b, doneImage.height());
        }
    }
}

void playerProgress::setABValue(int value)
{
    if (!aValue)
        aValue = value;
    else if (!bValue)
        bValue = value;
}

#ifdef NOAH_HOST_PORT
void playerProgress::mousePressEvent(QMouseEvent *e)
{
    // a click goes there, not one page on
    if (e->button() == LeftButton && !sliderRect().contains(e->pos())) {
        QMouseEvent there(e->type(), e->pos(), MidButton, e->state());
        QSlider::mousePressEvent(&there);
        emit sliderPressed();
        return;
    }
    QSlider::mousePressEvent(e);
}
#endif
