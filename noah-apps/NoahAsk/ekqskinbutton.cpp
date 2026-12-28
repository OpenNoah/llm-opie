// EKQSkinButton (see ekqskinbutton.h).

#include "ekqskinbutton.h"
#include <qpainter.h>

EKQSkinButton::EKQSkinButton(const QString &text, QWidget *parent, QString normal, QString pressed, QString disabled)
    : QPushButton(parent)
{
    m_text = text;
    m_pressed = QPixmap(pressed);
    m_normal = QPixmap(normal);
    m_disabled = QPixmap(disabled);
    setPixmap(m_normal);
}

EKQSkinButton::EKQSkinButton(const QString &text, QWidget *parent, QPixmap &normal, QPixmap &pressed, QPixmap &disabled)
    : QPushButton(parent)
{
    m_text = text;
    m_pressed = pressed;
    m_normal = normal;
    m_disabled = disabled;
    setPixmap(m_normal);
}

EKQSkinButton::EKQSkinButton(const QString &text, QWidget *parent, const QIconSet &icons)
    : QPushButton(parent)
{
    m_color = colorGroup().foreground();
    m_underline = false;
    m_text = text;
    m_normal = icons.pixmap(QIconSet::Automatic, QIconSet::Normal);
    m_pressed = icons.pixmap(QIconSet::Automatic, QIconSet::Active);
    m_disabled = icons.pixmap(QIconSet::Automatic, QIconSet::Disabled);
    setPixmap(m_normal);
}

EKQSkinButton::~EKQSkinButton()
{
}

void EKQSkinButton::drawButton(QPainter *p)
{
    if (!pixmap() || pixmap()->isNull()) {
        QSize sz(fontMetrics().width(m_text) + 4, fontMetrics().height());
        if (size() != sz) {
            setFixedSize(sz);
            return;
        }
        QPixmap bg(sz);
        bg.fill(parentWidget(), x(), y());
        p->drawPixmap(QPoint(0, 0), bg);
        p->setPen(m_color);
        if (isDown())
            p->drawText(0, 2, sz.width(), sz.height(), AlignCenter, m_text);
        else
            p->drawText(0, 0, width(), height(), AlignCenter, m_text);
        if (m_underline)
            p->drawLine(0, height() - 1, width() - 1, height() - 1);
    } else {
        QPixmap *pm;
        if (isEnabled()) {
            if (!isDown())
                pm = &m_normal;
            else
                pm = &m_pressed;
        } else {
            pm = &m_disabled;
        }
        QSize sz(pm->width() + 4, pixmap()->height() + 4);
        if (size() != sz) {
            setFixedSize(sz);
            return;
        }
        QPixmap bg(sz);
        bg.fill(parentWidget(), x(), y());
        p->drawPixmap(QPoint(0, 0), bg);
        p->drawPixmap((width() - pm->width()) / 2, (height() - pm->height()) / 2, *pm);
    }
}

void EKQSkinButton::drawButtonLabel(QPainter *p)
{
    QPushButton::drawButtonLabel(p);
}

void EKQSkinButton::slotPressed()
{
    setPixmap(m_pressed);
}

void EKQSkinButton::slotReleased()
{
    setPixmap(m_normal);
}

// RE: vendor: the wrong way round, an enabled button gets the picture for a disabled one
void EKQSkinButton::enabledChange(bool b)
{
#ifndef __mips__
    b = !b;
#endif
    if (b)
        setPixmap(m_disabled);
    else
        setPixmap(m_normal);
#ifndef __mips__
    b = !b;
#endif
    QButton::enabledChange(b);
}

void EKQSkinButton::setTextColor(const QColor &color)
{
    m_color = color;
    update();
}

void EKQSkinButton::setTextUnderLine(bool on)
{
    m_underline = on;
    update();
}
