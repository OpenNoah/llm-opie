/*
 * gradeitembtn.cpp: GRADEItembtn (see gradeitembtn.h), a level button of
 * the start window.
 *
 * Reconstructed from the vendor binary. The definition order is the one
 * (found by search, notes 26) that makes gcc emit the functions in the
 * vendor's address order; it is not the address order itself.
 */
#include <qpainter.h>
#include <qfont.h>
#include "gradeitembtn.h"

/* Never called (vendor), like the five functions after setPixmapData and
   the second constructor; the binary has them unexported. */
bool GRADEItembtn::pixmapShown() const
{
    return d->bPixmap;
}

GRADEItembtn::~GRADEItembtn()
{
    if (d)
        delete d;
}

/* Never called (vendor). */
void GRADEItembtn::setPixmapShown(bool shown)
{
    d->bPixmap = shown;
    update();
}

void GRADEItembtn::setActivePixmapPath(const QString &path)
{
    d->active.load(path);
    update();
}

void GRADEItembtn::setActivePixmap(const QPixmap &pixmap)
{
    d->active = pixmap;
    update();
}

void GRADEItembtn::setNormalPixmapPath(const QString &path)
{
    d->normal.load(path);
    update();
}

void GRADEItembtn::setNormalPixmap(const QPixmap &pixmap)
{
    d->normal = pixmap;
    update();
}

QString GRADEItembtn::text() const
{
    return d->text;
}

void GRADEItembtn::init_param(const QString &text, int id, QWidget *parent)
{
    d = new GRADEItembtnPrivate;
    d->parent = parent;
    d->bPixmap = TRUE;
    d->b26 = TRUE;
    d->bPressed = FALSE;
    d->bActive = FALSE;
    d->text = text;
    setFixedWidth(63);
    setFixedHeight(25);
    d->id = id;
}

GRADEItembtn::GRADEItembtn(const QString &text, int id, const QPixmap &normal, const QPixmap &active,
                           QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    init_param(text, id, parent);
    setPixmapData(normal, active);
}

/* The pictures are dir + normal and dir + active. */
void GRADEItembtn::setPixmapPath(const QString &dir, const QString &normal, const QString &active)
{
    d->normal.load(dir + normal);
    d->active.load(dir + active);
    update();
}

void GRADEItembtn::setPixmapData(const QPixmap &normal, const QPixmap &active)
{
    d->active = active;
    d->normal = normal;
    update();
}

void GRADEItembtn::setActive(bool active)
{
    d->bActive = active;
    update();
}

void GRADEItembtn::mousePressEvent(QMouseEvent *e)
{
    d->bPressed = TRUE;
    QWidget::mousePressEvent(e);
}

void GRADEItembtn::mouseReleaseEvent(QMouseEvent *e)
{
    if (d->bPressed) {
        emit clicked(d->id);
        d->bPressed = FALSE;
    }
    QWidget::mouseReleaseEvent(e);
}

GRADEItembtn::GRADEItembtn(const QString &text, int id, const QString &dir, const QString &normal,
                           const QString &active, QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    init_param(text, id, parent);
    setPixmapPath(dir, normal, active);
}

/* The picture (active or normal), the label centred over it in the 12
   point "noah" font. */
void GRADEItembtn::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);
    if (d->bPixmap) {
        if (d->bActive)
            p.drawPixmap(0, 0, d->active);
        else
            p.drawPixmap(0, 0, d->normal);
    }
    p.setFont(QFont(QString("noah"), 12, 50, FALSE));
    p.drawText(0, 0, width(), height(), AlignCenter, d->text);
    p.end();
}
