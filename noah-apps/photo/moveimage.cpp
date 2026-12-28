#include <qpainter.h>
#include "moveimage.h"

void MoveImage::mousePressEvent(QMouseEvent *e)
{
    *press = e->pos();
}

#ifdef NOAH_HOST_PORT
// Any size of the window; the picture stays where it was moved to, and moves
// as far as the pointer (vendor: every step adds the whole way again).
void MoveImage::mouseMoveEvent(QMouseEvent *e)
{
    movePixmap((QPoint &)e->pos());
    *press = e->pos();
}

void MoveImage::paintEvent(QPaintEvent *)
{
    QPixmap back(size());
    back.fill(colorGroup().base());
    if (!pixmap.isNull()) {
        QPainter p(&back);
        p.drawPixmap(*pos, pixmap);
    }
    bitBlt(this, 0, 0, &back);
}

void MoveImage::resizeEvent(QResizeEvent *)
{
    *pos = QPoint((width() - pixmap.width()) / 2, (height() - pixmap.height()) / 2);
}

void MoveImage::setPixmap(const QPixmap &pm)
{
    pixmap = pm;
    resizeEvent(0);
    repaint(false);
}

void MoveImage::movePixmap(QPoint &to)
{
    const int w = width() - pixmap.width(), h = height() - pixmap.height();
    const QPoint old = *pos;
    if (w < 0)
        pos->setX(QMAX(w, QMIN(0, pos->x() + to.x() - press->x())));
    if (h < 0)
        pos->setY(QMAX(h, QMIN(0, pos->y() + to.y() - press->y())));
    if (*pos != old)
        repaint(false);
}
#else
void MoveImage::mouseMoveEvent(QMouseEvent *e)
{
    QPoint to = e->pos();
    if (to.x() < 0 || to.y() < 0)
        return;
    if (pixmap.width() > 320 || pixmap.height() > 214)
        movePixmap(to);
}

void MoveImage::paintEvent(QPaintEvent *)
{
    if (pixmap.width() == 0 || pixmap.height() == 0)
        return;
    QPainter p(this);
    int x = (width() - pixmap.width()) / 2;
    int y = (height() - pixmap.height()) / 2;
    pos->setX(x);
    pos->setY(y);
    p.drawPixmap(x, y, pixmap);
}
#endif

MoveImage::MoveImage(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    press = new QPoint(0, 0);
    pos = new QPoint(0, 0);
    pixmap = QPixmap();
    showMaximized();
}

MoveImage::~MoveImage()
{
    delete press;
    press = 0;
    delete pos;
    pos = 0;
}

#ifndef NOAH_HOST_PORT
void MoveImage::setPixmap(const QPixmap &pm)
{
    pixmap = pm;
    repaint();
}

void MoveImage::movePixmap(QPoint &to)
{
    int w = width() - pixmap.width();
    int h = height() - pixmap.height();
    int x = pos->x() - (press->x() - to.x());
    int y = pos->y() - (press->y() - to.y());
    if (pos->x() > 0) {
        if (y < h)
            y = h;
        else if (y > 0)
            y = 0;
        pos->setY(y);
        bitBlt(this, pos->x(), pos->y(), &pixmap);
    } else if (pos->y() > 0) {
        if (x < w)
            x = w;
        else if (x > 0)
            x = 0;
        pos->setX(x);
        bitBlt(this, pos->x(), pos->y(), &pixmap);
    } else {
        if (y < h)
            y = h;
        else if (y > 0)
            y = 0;
        if (x < w)
            x = w;
        else if (x > 0)
            x = 0;
        pos->setX(x);
        pos->setY(y);
        bitBlt(this, pos->x(), pos->y(), &pixmap);
    }
}

#endif

void MoveImage::mouseDoubleClickEvent(QMouseEvent *)
{
    emit DoubleClicked();
}
