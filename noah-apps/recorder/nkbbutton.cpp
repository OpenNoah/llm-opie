#include <qpainter.h>
#include "nkbbutton.h"

NKBButton::NKBButton(const QPixmap &normal, const QPixmap &down, const QPixmap &disable, const QString &t,
                     QWidget *parent, const char *name)
    : QPushButton(parent, name)
{
    setFocusPolicy(NoFocus);
    flag = 0;
    text = t;
    setPixmapData(normal, down, disable);
}

// not called
NKBButton::NKBButton(const QString &normal, const QString &down, const QString &disable, const QString &t,
                     QWidget *parent, const char *name)
    : QPushButton(parent, name)
{
    setFocusPolicy(NoFocus);
    flag = 0;
    text = t;
    setPixmapPath(normal, down, disable);
}

NKBButton::~NKBButton()
{
}

void NKBButton::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);
    p.setPen(Qt::white);
    if (isEnabled() && isDown()) {
        p.drawPixmap(0, 0, downPixmap);
        p.setPen(Qt::black);
    } else {
        p.drawPixmap(0, 0, isEnabled() ? normalPixmap : disablePixmap);
        p.setPen(Qt::white);
    }
    p.drawText(0, 0, width(), height(), AlignCenter, text);
    p.end();
}

void NKBButton::setPixmapPath(const QString &normal, const QString &down, const QString &disable)
{
    setNormalPixmapPath(normal);
    setDisablePixmapPath(disable);
    setDownPixmapPath(down);
}

void NKBButton::setDownPixmapPath(const QString &path)
{
    downPixmap.load(path);
}

void NKBButton::setDisablePixmapPath(const QString &path)
{
    disablePixmap.load(path);
}

void NKBButton::setNormalPixmapPath(const QString &path)
{
    normalPixmap.load(path);
}

void NKBButton::setPixmapData(const QPixmap &normal, const QPixmap &down, const QPixmap &disable)
{
    setDownPixmapData(down);
    setDisablePixmapData(disable);
    setNormalPixmapData(normal);
    update();
}

void NKBButton::setDownPixmapData(const QPixmap &pixmap)
{
    downPixmap = pixmap;
}

void NKBButton::setDisablePixmapData(const QPixmap &pixmap)
{
    disablePixmap = pixmap;
}

void NKBButton::setNormalPixmapData(const QPixmap &pixmap)
{
    normalPixmap = pixmap;
}

// not called, the names are ours
void NKBButton::setFlag(int f)
{
    flag = f;
}

int NKBButton::getFlag()
{
    return flag;
}
