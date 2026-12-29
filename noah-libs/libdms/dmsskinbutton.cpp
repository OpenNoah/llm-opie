// Tool button with pictures for its states.

#include <qbutton.h>
#include <qiconset.h>
#include <qimage.h>
#include <qpainter.h>
#include <qpalette.h>
#include <qpen.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <stdlib.h>

#include "dmsgeometry.h"
#include "dmsskinbutton.h"

QImage qembed_findImage_utility(const char *name)
{
    QString path = getenv("OPIEDIR");
    if (path.right(1) != "/")
        path.append("/");
    path = path + "pics/np1000/dms/";
    path = path + name + ".png";
    return QImage(path);
}

void DmsSkinButton::drawButton(QPainter *painter)
{
    if (!painter)
        return;
    QPixmap *pm = pixmap();
    QSize sz = size();
    if (!m_180) {
        if (pm && !pm->isNull()) {
            sz = pm->size() + QSize(m_232 * 2, m_232 * 2);
        } else {
            sz.setWidth(fontMetrics().width(m_176) + m_232 * 2);
            sz.setHeight(fontMetrics().height() + m_232 * 2);
        }
    }
    if (size() != sz) {
        setFixedSize(sz);
        return;
    }
    if (parentWidget()) {
        QPixmap back(sz);
        back.fill(parentWidget(), pos());
        painter->drawPixmap(QPoint(0, 0), back);
    }
    if (pm && !pm->isNull()) {
        QImage image;
        image = *pm;
        image = image.smoothScale(sz.width() - m_232 * 2, sz.height() - m_232 * 2);
        painter->drawImage(m_232, m_232, image);
    }
    if (m_176.length() != 0) {
        bool off = isDown();
        QRect r = rect();
        r.setTop(off ? 2 : 0);
        QPen pen = painter->pen();
        if (!isEnabled())
            painter->setPen(Qt::gray);
        painter->drawText(r, AlignCenter, m_176);
        if (m_237)
            painter->drawLine(r.left(), r.bottom(), r.right(), r.bottom());
        painter->setPen(pen);
    }
}

DmsSkinButton::DmsSkinButton(QWidget *parent, const QIconSet &iconSet, const QString &str, bool ok, const char *name)
    : QPushButton(parent, name), m_176(str), m_180(ok)
{
    setIconSet(iconSet);
    initVar();
}

DmsSkinButton::DmsSkinButton(QWidget *parent, const QPixmap &pixmap, const QPixmap &pixmap2, const QPixmap &pixmap3, const QString &str, bool ok, const char *name)
    : QPushButton(parent, name), m_176(str), m_180(ok), m_184(pixmap), m_200(pixmap2), m_216(pixmap3)
{
    initVar();
}

DmsSkinButton::~DmsSkinButton()
{
}

void DmsSkinButton::click()
{
    clicked();
}

void DmsSkinButton::setIconSet(const QIconSet &set)
{
    m_184 = set.pixmap(QIconSet::Automatic, QIconSet::Normal);
    m_200 = set.pixmap(QIconSet::Automatic, QIconSet::Active);
    m_216 = set.pixmap(QIconSet::Automatic, QIconSet::Disabled);
}

QIconSet DmsSkinButton::iconSet() const
{
    QIconSet set;
    set.setPixmap(m_184, QIconSet::Automatic, QIconSet::Normal);
    set.setPixmap(m_200, QIconSet::Automatic, QIconSet::Active);
    set.setPixmap(m_216, QIconSet::Automatic, QIconSet::Disabled);
    return set;
}

void DmsSkinButton::setText(const QString &str)
{
    m_176 = str;
}

QString DmsSkinButton::text() const
{
    return m_176;
}

void DmsSkinButton::setTextColor(const QColor &color)
{
    QPalette pal = palette();
    pal.setColor(QColorGroup::Foreground, color);
    setPalette(pal);
}

void DmsSkinButton::drawButtonLabel(QPainter *painter)
{
    QPushButton::drawButtonLabel(painter);
}

void DmsSkinButton::initVar()
{
    setPixmap(m_184);
    m_236 = false;
    m_232 = 2;
    m_237 = false;
}

QPixmap *DmsSkinButton::pixmap(DmsSkinButton::E_STATE state) const
{
    if (state == ES_Disabled)
        return (QPixmap *)&m_216;
    else if (state == ES_Pressed)
        return (QPixmap *)&m_200;
    return (QPixmap *)&m_184;
}

void DmsSkinButton::setTextUnderLine(bool ok)
{
    m_237 = ok;
}

void DmsSkinButton::setMargin(int n)
{
    m_232 = n;
}

int DmsSkinButton::margin() const
{
    return m_232;
}

void DmsSkinButton::setStretch(bool ok)
{
    m_180 = ok;
}

bool DmsSkinButton::stretch() const
{
    return m_180;
}

void DmsSkinButton::setCaptionButton(bool ok)
{
    m_236 = ok;
}

bool DmsSkinButton::isCaptionButton()
{
    return m_236;
}

void DmsSkinButton::slotPressed()
{
    setPixmap(m_200);
}

void DmsSkinButton::slotReleased()
{
    setPixmap(m_184);
}

QPixmap *DmsSkinButton::pixmap() const
{
    if (!isEnabled())
        return (QPixmap *)&m_216;
    if (isDown())
        return (QPixmap *)&m_200;
    return (QPixmap *)&m_184;
}

void DmsSkinButton::enabledChange(bool enabled)
{
    if (enabled)
        setPixmap(m_216);
    else
        setPixmap(m_184);
    QButton::enabledChange(enabled);
    if (m_236)
        repaintTitleBar();
}

void DmsSkinButton::show()
{
    QWidget::show();
    if (!m_236)
        return;
    repaintTitleBar();
}

void DmsSkinButton::hide()
{
    QWidget::hide();
    if (!m_236)
        return;
    repaintTitleBar();
}
