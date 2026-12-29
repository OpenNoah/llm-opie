#include "nk2stylebutton.h"

#include <qpainter.h>
#include <qpen.h>
#include <qpixmap.h>

#define SET_IMAGE(member, img)          \
    if (member) {                       \
        delete member;                  \
        member = 0;                     \
    }                                   \
    member = new QImage(img)

#define FREE_IMAGE(member)              \
    if (member) {                       \
        delete member;                  \
        member = 0;                     \
    }

NK2StyleButton::NK2StyleButton(QWidget *parent, const char *name)
    : QButton(parent, name)
{
    init();
}

NK2StyleButton::NK2StyleButton(QString text, QWidget *parent, const char *name)
    : QButton(parent, name)
{
    init();
    setText(text);
}

NK2StyleButton::~NK2StyleButton()
{
    FREE_IMAGE(m_image)
    FREE_IMAGE(m_imageDown)
    FREE_IMAGE(m_normal)
    FREE_IMAGE(m_click)
    FREE_IMAGE(m_disabled)
    FREE_IMAGE(m_focus)
}

void NK2StyleButton::init()
{
    m_transparent = TRUE;
    m_image = 0;
    m_imageDown = 0;
    m_normal = 0;
    m_click = 0;
    m_disabled = 0;
    m_focus = 0;
    m_text = QString::null;
    setBackgroundMode(PaletteButton);
}

QString NK2StyleButton::text()
{
    return m_text;
}

void NK2StyleButton::setText(QString &text)
{
    m_text = text;
    FREE_IMAGE(m_image)
}

void NK2StyleButton::setColor(QColor color)
{
    m_color = color;
    repaint();
}

// Nothing calls these, the names are ours
QColor NK2StyleButton::color()
{
    return m_color;
}

QImage *NK2StyleButton::image()
{
    return m_image;
}

QImage *NK2StyleButton::normalImage()
{
    return m_normal;
}

QImage *NK2StyleButton::clickImage()
{
    return m_click;
}

QImage *NK2StyleButton::disabledImage()
{
    return m_disabled;
}

QImage *NK2StyleButton::focusImage()
{
    return m_focus;
}

void NK2StyleButton::setImage(const QImage &img)
{
    SET_IMAGE(m_image, img);
    m_text = QString::null;
}

void NK2StyleButton::setImageDown(const QImage &img)
{
    SET_IMAGE(m_imageDown, img);
}

void NK2StyleButton::setNormalImage(const QImage &img)
{
    SET_IMAGE(m_normal, img);
}

void NK2StyleButton::setClickImage(const QImage &img)
{
    SET_IMAGE(m_click, img);
}

// Nothing calls these two, the names are ours
void NK2StyleButton::setDisabledImage(const QImage &img)
{
    SET_IMAGE(m_disabled, img);
}

void NK2StyleButton::setFocusImage(const QImage &img)
{
    SET_IMAGE(m_focus, img);
}

void NK2StyleButton::paintEvent(QPaintEvent *e)
{
    QPainter p(this);
    drawButton(&p);
}

void NK2StyleButton::drawButton(QPainter *p)
{
    if (parentWidget() && m_transparent) {
        QWidget *w = parentWidget();
        const QPixmap *bg = w->backgroundPixmap();
        int px = x();
        int py = y();
        while (bg && w->parentWidget() && w->parentWidget()->backgroundPixmap()) {
            px += w->x();
            py += w->y();
            w = w->parentWidget();
            bg = w->backgroundPixmap();
        }
        if (bg) {
            QPixmap pm(width(), height());
            bitBlt(&pm, 0, 0, bg, px, py, width(), height());
            p->drawPixmap(0, 0, pm);
        }
    }
    QImage *img = m_normal;
    if (hasFocus() && m_focus)
        img = m_focus;
    if (isDown() && m_click)
        img = m_click;
    if (!isEnabled() && m_disabled)
        img = m_disabled;
    if (img && !img->isNull())
        p->drawImage(0, 0, img->smoothScale(width(), height()));
    drawButtonLabel(p);
}

void NK2StyleButton::drawButtonLabel(QPainter *p)
{
    if (m_image) {
        QImage *img = m_image;
        if (isDown() && m_imageDown)
            img = m_imageDown;
        int w = img->width();
        int h = img->height();
        if (w > width())
            w = width();
        if (h > height())
            h = height();
        p->drawImage((width() - w) / 2, (height() - h) / 2, img->smoothScale(w, h));
    } else if (text() != QString::null) {
        QRect r = rect();
        if (isDown())
            r.setTop(2);
        QPen pen = p->pen();
        if (!isEnabled())
            p->setPen(Qt::gray);
        else if (hasFocus())
            p->setPen(Qt::blue);
        else
            p->setPen(m_color);
        p->drawText(r, AlignCenter, m_text);
        p->setPen(pen);
    }
}

void NK2StyleButton::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Enter) {
        setDown(TRUE);
        e->ignore();
    } else {
        QButton::keyPressEvent(e);
    }
}

void NK2StyleButton::keyReleaseEvent(QKeyEvent *e)
{
    if (e->key() == Key_Enter) {
        setDown(FALSE);
        emit clicked();
    } else {
        QButton::keyReleaseEvent(e);
    }
}
