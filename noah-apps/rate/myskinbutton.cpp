/*
 * myskinbutton.cpp: MySkinButton (see myskinbutton.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpainter.h>
#include <qfontmetrics.h>
#include "myskinbutton.h"

/* This one and the one with file names are not used here. */
MySkinButton::MySkinButton(const QString &text, QWidget *parent, QIconSet &icons)
    : QPushButton(parent, 0)
{
    m_text = text;
    m_normal = icons.pixmap(QIconSet::Automatic, QIconSet::Normal);
    m_pressed = icons.pixmap(QIconSet::Automatic, QIconSet::Active);
    m_disabled = icons.pixmap(QIconSet::Automatic, QIconSet::Disabled);
    setPixmap(m_normal);
}

MySkinButton::MySkinButton(const QString &text, QWidget *parent, QPixmap &normal, QPixmap &pressed,
                           QPixmap &disabled)
    : QPushButton(parent, 0)
{
    m_text = text;
    m_pressed = pressed;
    m_normal = normal;
    m_disabled = disabled;
    setPixmap(m_normal);
}

MySkinButton::MySkinButton(const QString &text, QWidget *parent, const QString &normal,
                           const QString &pressed, const QString &disabled)
    : QPushButton(parent, 0)
{
    m_text = text;
    m_pressed = QPixmap(pressed);
    m_normal = QPixmap(normal);
    m_disabled = QPixmap(disabled);
    setPixmap(m_normal);
}

/* Vendor: while the button does not have the size of its picture (or text) it
   only resizes; the repaint that follows draws it. */
void MySkinButton::drawButton(QPainter *p)
{
    if (pixmap()->isNull()) {
        QSize s(fontMetrics().width(m_text), fontMetrics().height());
        if (size() == s) {
            QPixmap bg(s);
            bg.fill(parentWidget(), x(), y());
            p->drawPixmap(QPoint(0, 0), bg);
            p->setPen(white);
            if (isDown())
                p->drawText(0, 0, s.width(), s.height(), AlignCenter, m_text);
            else
                p->drawText(0, 0, width(), height(), AlignCenter, m_text);
        } else {
            setFixedSize(s);
        }
    } else {
        const QPixmap *pm = isEnabled() ? !isDown() ? &m_normal : &m_pressed : &m_disabled;
        QSize s(pm->width(), pixmap()->height());
        if (size() == s) {
            QPixmap bg(s);
            bg.fill(parentWidget(), x(), y());
            p->drawPixmap(QPoint(0, 0), bg);
            p->drawPixmap((width() - pm->width()) / 2, (height() - pm->height()) / 2, *pm);
        } else {
            setFixedSize(s);
        }
    }
}

void MySkinButton::drawButtonLabel(QPainter *p)
{
    QPushButton::drawButtonLabel(p);
}

/* The vendor sets the disabled picture on an enabled button and the normal one
   on a disabled button (as NK2SkinButton does); drawButton picks the picture by
   state, so it does not show. */
void MySkinButton::enabledChange(bool enabled)
{
    if (enabled)
        setPixmap(m_disabled);
    else
        setPixmap(m_normal);
    QButton::enabledChange(enabled);
}

void MySkinButton::slotPressed()
{
    setPixmap(m_pressed);
}

void MySkinButton::slotReleased()
{
    setPixmap(m_normal);
}
