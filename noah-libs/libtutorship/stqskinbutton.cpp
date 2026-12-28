// STQSkinButton: a button drawn from three pictures (libtutorship.so).
#include "stqskinbutton.h"

#include <qpainter.h>

STQSkinButton::STQSkinButton(const QString &text, QWidget *parent, const QIconSet &icons)
    : QPushButton(parent)
{
    caption = text;
    pmNormal = icons.pixmap(QIconSet::Automatic, QIconSet::Normal);
    pmPressed = icons.pixmap(QIconSet::Automatic, QIconSet::Active);
    pmDisabled = icons.pixmap(QIconSet::Automatic, QIconSet::Disabled);
    setPixmap(pmNormal);
}

STQSkinButton::STQSkinButton(const QString &text, QWidget *parent, QPixmap &normal, QPixmap &pressed, QPixmap &disabled)
    : QPushButton(parent)
{
    caption = text;
    pmPressed = pressed;
    pmNormal = normal;
    pmDisabled = disabled;
    setPixmap(pmNormal);
}

STQSkinButton::STQSkinButton(const QString &text, QWidget *parent, QString normal, QString pressed, QString disabled)
    : QPushButton(parent)
{
    caption = text;
    pmPressed = QPixmap(pressed);
    pmNormal = QPixmap(normal);
    pmDisabled = QPixmap(disabled);
    setPixmap(pmNormal);
}

STQSkinButton::~STQSkinButton()
{
}

void STQSkinButton::drawButton(QPainter *p)
{
    if (!pixmap() || pixmap()->isNull()) {
        QSize sz(fontMetrics().width(caption) + 4, fontMetrics().height());
        if (size() != sz) {
            setFixedSize(sz);
            return;
        }
        QPixmap bg(sz);
        bg.fill(parentWidget(), x(), y());
        p->drawPixmap(QPoint(0, 0), bg);
        if (isEnabled())
            p->setPen(colorGroup().foreground());
        else
            p->setPen(gray);
        if (isDown())
            p->drawText(0, 2, sz.width(), sz.height(), AlignCenter, caption);
        else
            p->drawText(0, 0, width(), height(), AlignCenter, caption);
    } else {
        QPixmap *pm;
        if (isEnabled()) {
            if (!isDown())
                pm = &pmNormal;
            else
                pm = &pmPressed;
        } else {
            pm = &pmDisabled;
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

void STQSkinButton::drawButtonLabel(QPainter *p)
{
    QPushButton::drawButtonLabel(p);
}

void STQSkinButton::slotPressed()
{
    setPixmap(pmPressed);
}

void STQSkinButton::slotReleased()
{
    setPixmap(pmNormal);
}

// RE: vendor: the wrong way round, an enabled button gets the picture for a disabled one
void STQSkinButton::enabledChange(bool b)
{
#ifndef __mips__
    b = !b;
#endif
    if (b)
        setPixmap(pmDisabled);
    else
        setPixmap(pmNormal);
#ifndef __mips__
    b = !b;
#endif
    QButton::enabledChange(b);
}
