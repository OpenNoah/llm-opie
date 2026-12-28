#include <qpainter.h>
#include "nkbbutton.h"

NKBButton::NKBButton(const QPixmap &normal, const QPixmap &down, const QPixmap &disable, const QString &t,
                     QWidget *parent, const char *name)
    : QPushButton(parent, name)
{
    setFocusPolicy(ClickFocus);
    flag = 0;
    text = t;
    back = parent;
    setPixmapData(normal, down, disable);
    textColor = white;
}

NKBButton::NKBButton(const QString &normal, const QString &down, const QString &disable, const QString &t,
                     QWidget *parent, const char *name)
    : QPushButton(parent, name)
{
    setFocusPolicy(ClickFocus);
    flag = 0;
    text = t;
    back = parent;
    setPixmapPath(normal, down, disable);
    textColor = white;
}

NKBButton::~NKBButton()
{
}

void NKBButton::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);
    p.setPen(textColor);
    p.drawPixmap(0, 0, isEnabled() ? (isDown() ? downPixmap : normalPixmap) : disablePixmap);
    p.drawText(0, 0, width(), height(), AlignCenter, text);
    p.end();
}

void NKBButton::resizeEvent(QResizeEvent *e)
{
    if (!e)
        return;
    drawButtonBackground();
}

void NKBButton::drawButtonBackground()
{
    QPixmap pixmap(width(), height());
    pixmap.fill(back, x(), y());
    setBackgroundPixmap(pixmap);
}

void NKBButton::setTextColor(const QColor &color)
{
    textColor = color;
    update();
}

void NKBButton::setPixmapPath(const QString &normal, const QString &down, const QString &disable)
{
    setNormalPixmapPath(normal);
    setDisablePixmapPath(disable);
    setDownPixmapPath(down);
    update();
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
