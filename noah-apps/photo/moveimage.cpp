#include <qpainter.h>
#include "moveimage.h"

void MoveImage::mousePressEvent(QMouseEvent *e)
{
    *press = e->pos();
}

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

void MoveImage::mouseDoubleClickEvent(QMouseEvent *)
{
    emit DoubleClicked();
}
