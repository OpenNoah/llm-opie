// EZItembtn (see ezitembtn.h).

#include "ezitembtn.h"
#include <qpainter.h>

EZItembtn::EZItembtn(const QString &text, int id, const QString &path, const QString &normal,
                     const QString &active, QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    init_param(text, id, parent);
    setPixmapPath(path, normal, active);
    setFixedWidth(63);
    setFixedHeight(25);
}

EZItembtn::~EZItembtn()
{
    delete d;
}

void EZItembtn::setPixmapPath(const QString &path, const QString &normal, const QString &active)
{
    d->normalPic.load(path + normal);
    d->activePic.load(path + active);
    update();
}

EZItembtn::EZItembtn(const QString &text, int id, const QPixmap &normal, const QPixmap &active,
                     QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    init_param(text, id, parent);
    setPixmapData(normal, active);
}

void EZItembtn::init_param(const QString &text, int id, QWidget *parent)
{
    d = new EZItembtnData;
    d->parent = parent;
    d->pressed = FALSE;
    d->active = FALSE;
    d->text = text;
    d->id = id;
}

QString EZItembtn::text()
{
    return d->text;
}

void EZItembtn::setActivePixmapFile(const QString &file)
{
    d->activePic.load(file);
    update();
}

void EZItembtn::setNormalPixmapFile(const QString &file)
{
    d->normalPic.load(file);
    update();
}

void EZItembtn::setActivePixmap(const QPixmap &pixmap)
{
    d->activePic = pixmap;
    update();
}

void EZItembtn::setNormalPixmap(const QPixmap &pixmap)
{
    d->normalPic = pixmap;
    update();
}

void EZItembtn::setPixmapData(const QPixmap &normal, const QPixmap &active)
{
    d->activePic = active;
    d->normalPic = normal;
    update();
}

void EZItembtn::setActive(bool active)
{
    d->active = active;
    update();
}

void EZItembtn::mousePressEvent(QMouseEvent *e)
{
    d->pressed = TRUE;
    QWidget::mousePressEvent(e);
}

void EZItembtn::mouseReleaseEvent(QMouseEvent *e)
{
    if (d->pressed) {
        emit clicked(d->id);
        d->pressed = FALSE;
    }
    QWidget::mouseReleaseEvent(e);
}

void EZItembtn::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);
    if (d->active)
        p.drawPixmap(0, 0, d->activePic);
    else
        p.drawPixmap(0, 0, d->normalPic);
    p.setFont(QFont(QString("noah"), 12));
    p.drawText(0, 0, width(), height(), AlignCenter, d->text);
    p.end();
}
