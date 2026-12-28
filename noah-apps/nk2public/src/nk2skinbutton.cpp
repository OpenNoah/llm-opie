// NK2SkinButton (see nk2skinbutton.h). Vendor object 3 (0x423cd0..0x425060).

#include "nk2skinbutton.h"
#include <qpainter.h>
#include <qimage.h>	// as in the VLE copy; also gives the vendor's QGList vtable copy
#include <qpopupmenu.h>
#include <qpalette.h>

const QPixmap *NK2SkinButton::pixmap() const
{
    if (!isEnabled())
        return &m_pmDisabled;
    if (isDown())
        return &m_pmPressed;
    return &m_pmNormal;
}

const QPixmap *NK2SkinButton::pixmap(E_STATE state) const
{
    if (state == ES_Disabled)
        return &m_pmDisabled;
    if (state == ES_Pressed)
        return &m_pmPressed;
    return &m_pmNormal;
}

void NK2SkinButton::setTextUnderLine(bool b)
{
    m_underline = b;
}

void NK2SkinButton::setMargin(int m)
{
    m_margin = m;
}

int NK2SkinButton::margin() const
{
    return m_margin;
}

void NK2SkinButton::setStretch(bool b)
{
    m_stretch = b;
}

bool NK2SkinButton::isCaptionButton() const
{
    return m_captionButton;
}

void NK2SkinButton::setCaptionButton(bool b)
{
    m_captionButton = b;
}

bool NK2SkinButton::stretch() const
{
    return m_stretch;
}

void NK2SkinButton::slotPressed()
{
    setPixmap(m_pmPressed);
}

void NK2SkinButton::slotReleased()
{
    setPixmap(m_pmNormal);
}

NK2SkinButton::NK2SkinButton(QWidget *parent, const QIconSet &icons, const QString &text,
                             bool stretch, const char *name)
    : QPushButton(parent, name), m_text(text), m_stretch(stretch)
{
#ifdef NOAH_HOST_PORT
    m_captionButton = false;            // vendor: set only after setIconSet(), which tests it
#endif
    setIconSet(icons);
    initVar();
}

NK2SkinButton::~NK2SkinButton()
{
}

QString NK2SkinButton::text() const
{
    return m_text;
}

#ifndef NK2_EARLY                   // came later: sdzs has no such function
void NK2SkinButton::setIconSet(const QPixmap &normal, const QPixmap &pressed,
                               const QPixmap &disabled)
{
    m_pmNormal = normal;
    m_pmPressed = pressed;
    m_pmDisabled = disabled;
    if (m_captionButton)
        emit repaintTitleBar();
}
#endif

void NK2SkinButton::click(QPoint p)
{
    if (!m_captionButton) {
        emit clicked();
        return;
    }
    QPopupMenu *menu = popup();
    if (menu)
        menu->exec(p);
    else
        emit clicked();
}

void NK2SkinButton::drawButton(QPainter *p)
{
    if (!p)
        return;
    const QPixmap *pm = pixmap();
    QSize s(width(), height());
    if (!m_stretch) {
        if (!pm || pm->isNull()) {
            s.setWidth(fontMetrics().width(m_text) + m_margin * 2);
            s.setHeight(fontMetrics().height() + m_margin * 2);
        } else {
            s = pm->size() + QSize(m_margin * 2, m_margin * 2);
        }
    }
    if (size() != s) {
        setFixedSize(s);
#ifdef NK2_SCALED
        return;
#endif
    }
    if (parentWidget()) {
        QPixmap bg(s);
        bg.fill(parentWidget(), x(), y());
        p->drawPixmap(QPoint(0, 0), bg);
    }
#ifdef NK2_SCALED                   // ebook: the picture fills the button
    if (!(!pm || pm->isNull())) {
        QImage image;
        image = *pm;
        image = image.smoothScale(s.width() - m_margin * 2, s.height() - m_margin * 2);
        p->drawImage(m_margin, m_margin, image);
    }
#else
    if (!(!pm || pm->isNull()))
        p->drawPixmap(m_margin, m_margin, *pm, 0, 0, -1, -1);
#endif
    if (!m_text.isEmpty()) {
        QRect r = rect();
        r.setTop(isDown() ? 2 : 0);
        QPen pen = p->pen();
        if (!isEnabled())
            p->setPen(Qt::gray);
        p->drawText(r.x(), r.y(), r.width(), r.height(), AlignCenter, m_text);
        if (m_underline)
            p->drawLine(0, r.bottom(), r.right(), r.bottom());
        p->setPen(pen);
    }
}

void NK2SkinButton::setIconSet(const QIconSet &icons)
{
    m_pmNormal = icons.pixmap(QIconSet::Automatic, QIconSet::Normal);
    m_pmPressed = icons.pixmap(QIconSet::Automatic, QIconSet::Active);
    m_pmDisabled = icons.pixmap(QIconSet::Automatic, QIconSet::Disabled);
    if (m_captionButton)
        emit repaintTitleBar();
}

QIconSet NK2SkinButton::iconSet() const
{
    QIconSet icons;
    icons.setPixmap(m_pmNormal, QIconSet::Automatic, QIconSet::Normal);
    icons.setPixmap(m_pmPressed, QIconSet::Automatic, QIconSet::Active);
    icons.setPixmap(m_pmDisabled, QIconSet::Automatic, QIconSet::Disabled);
    return icons;
}

void NK2SkinButton::setText(const QString &s)
{
    m_text = s;
}

void NK2SkinButton::initVar()
{
    setPixmap(m_pmNormal);
    m_margin = 2;
#ifndef NK2_SCALED
    QSize s(width(), height());
#endif
    m_captionButton = FALSE;
    m_underline = FALSE;
#ifndef NK2_SCALED
    if (m_pmNormal.isNull()) {
        s.setWidth(fontMetrics().width(m_text) + m_margin * 2);
        s.setHeight(fontMetrics().height() + m_margin * 2);
    } else {
        s = QSize(m_pmNormal.width() + m_margin * 2, m_pmNormal.height() + m_margin * 2);
    }
    setFixedSize(s);
#endif
}

NK2SkinButton::NK2SkinButton(QWidget *parent, const QPixmap &normal, const QPixmap &pressed,
                             const QPixmap &disabled, const QString &text, bool stretch,
                             const char *name)
    : QPushButton(parent, name), m_text(text), m_stretch(stretch),
      m_pmNormal(normal), m_pmPressed(pressed), m_pmDisabled(disabled)
{
    initVar();
}

void NK2SkinButton::setTextColor(const QColor &c)
{
    QPalette pal = palette();
    pal.setColor(QColorGroup::Foreground, c);
    setPalette(pal);
}

void NK2SkinButton::drawButtonLabel(QPainter *p)
{
    QPushButton::drawButtonLabel(p);
}

void NK2SkinButton::enabledChange(bool enabled)
{
    // Vendor: an enabled button gets the disabled picture and a disabled one the normal
    // picture (drawButton paints pixmap(), which picks by state, so it does not show).
    if (enabled)
        setPixmap(m_pmDisabled);
    else
        setPixmap(m_pmNormal);
    QButton::enabledChange(enabled);
    if (m_captionButton)
        emit repaintTitleBar();
}

void NK2SkinButton::show()
{
    QWidget::show();
    if (m_captionButton)
        emit repaintTitleBar();
}

void NK2SkinButton::hide()
{
    QWidget::hide();
    if (m_captionButton)
        emit repaintTitleBar();
}
