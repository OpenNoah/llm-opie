// AskButton (see askbutton.h).

#include "askbutton.h"
#include <qpainter.h>

AskButton::AskButton(const QString &text, QWidget *parent, QString normal, QString pressed, QString disabled)
    : QPushButton(parent)
{
    m_text = text;
    m_pressed = QPixmap(pressed);
    m_normal = QPixmap(normal);
    m_disabled = QPixmap(disabled);
    QFont f(font());
    f.setPointSize(16);
    setFont(f);
    setPixmap(m_normal);
}

AskButton::AskButton(const QString &text, QWidget *parent, QPixmap &normal, QPixmap &pressed, QPixmap &disabled)
    : QPushButton(parent)
{
    m_text = text;
    m_pressed = pressed;
    m_normal = normal;
    m_disabled = disabled;
    QFont f(font());
    f.setPointSize(16);
    setFont(f);
    setPixmap(m_normal);
}

AskButton::AskButton(const QString &text, QWidget *parent, const QIconSet &icons)
    : QPushButton(parent)
{
    m_text = text;
    QFont f(font());
    f.setPointSize(16);
    setFont(f);
    m_normal = icons.pixmap(QIconSet::Automatic, QIconSet::Normal);
    m_pressed = icons.pixmap(QIconSet::Automatic, QIconSet::Active);
    m_disabled = icons.pixmap(QIconSet::Automatic, QIconSet::Disabled);
    setPixmap(m_normal);
}

void AskButton::drawButton(QPainter *p)
{
    if (pixmap()->isNull()) {
        QSize sz(fontMetrics().width(m_text) + 8, fontMetrics().height() + 8);
        if (size() != sz) {
            setFixedSize(sz);
            return;
        }
        QPixmap bg(sz);
        bg.fill(parentWidget(), x(), y());
        p->drawPixmap(QPoint(0, 0), bg);
        p->drawRect(0, 0, width(), height());
        if (isDown())
            p->drawText(0, 2, sz.width(), sz.height(), AlignCenter, m_text);
        else
            p->drawText(0, 0, width(), height(), AlignCenter, m_text);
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
        QSize sz(pm->width(), pixmap()->height());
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

void AskButton::drawButtonLabel(QPainter *p)
{
    QPushButton::drawButtonLabel(p);
}

void AskButton::slotPressed()
{
    setPixmap(m_pressed);
}

void AskButton::slotReleased()
{
    setPixmap(m_normal);
}

// RE: vendor: the wrong way round, an enabled button gets the picture for a disabled one
void AskButton::enabledChange(bool b)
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
