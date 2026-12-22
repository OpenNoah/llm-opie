// TVSkinButton (see tvskinbutton.h): vendor object 5. The NK2 framework's NK2SkinButton
// renamed (copied from the search apps' revision, noah-apps/nk2public/src/nk2skinbutton.cpp;
// libTxtView's copy differs in drawButton and in the member set, see the header).

#include "tvskinbutton.h"
#include <qpainter.h>
#include <qpopupmenu.h>
#include <qpalette.h>
#include <qimage.h>

const QPixmap *TVSkinButton::pixmap() const
{
    if (!isEnabled())
        return &m_pmDisabled;
    if (isDown())
        return &m_pmPressed;
    return &m_pmNormal;
}

const QPixmap *TVSkinButton::pixmap(E_STATE state) const
{
    if (state == ES_Disabled)
        return &m_pmDisabled;
    if (state == ES_Pressed)
        return &m_pmPressed;
    return &m_pmNormal;
}

void TVSkinButton::setTextUnderLine(bool b)
{
    m_underline = b;
}

void TVSkinButton::setMargin(int m)
{
    m_margin = m;
}

int TVSkinButton::margin() const
{
    return m_margin;
}

void TVSkinButton::setStretch(bool b)
{
    m_stretch = b;
}

bool TVSkinButton::stretch() const
{
    return m_stretch;
}

void TVSkinButton::setCaptionButton(bool b)
{
    m_captionButton = b;
}

bool TVSkinButton::isCaptionButton()
{
    return m_captionButton;
}

void TVSkinButton::slotPressed()
{
    setPixmap(m_pmPressed);
}

void TVSkinButton::slotReleased()
{
    setPixmap(m_pmNormal);
}

void TVSkinButton::hide()
{
    QWidget::hide();
    if (m_captionButton)
        emit repaintTitleBar();
}

void TVSkinButton::show()
{
    QWidget::show();
    if (m_captionButton)
        emit repaintTitleBar();
}

void TVSkinButton::enabledChange(bool enabled)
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

void TVSkinButton::drawButtonLabel(QPainter *p)
{
    QPushButton::drawButtonLabel(p);
}

void TVSkinButton::setTextColor(const QColor &c)
{
    QPalette pal = palette();
    pal.setColor(QColorGroup::Foreground, c);
    setPalette(pal);
}

QString TVSkinButton::text() const
{
    return m_text;
}

void TVSkinButton::setText(const QString &s)
{
    m_text = s;
}

QIconSet TVSkinButton::iconSet() const
{
    QIconSet icons;
    icons.setPixmap(m_pmNormal, QIconSet::Automatic, QIconSet::Normal);
    icons.setPixmap(m_pmPressed, QIconSet::Automatic, QIconSet::Active);
    icons.setPixmap(m_pmDisabled, QIconSet::Automatic, QIconSet::Disabled);
    return icons;
}

void TVSkinButton::setIconSet(const QIconSet &icons)
{
    m_pmNormal = icons.pixmap(QIconSet::Automatic, QIconSet::Normal);
    m_pmPressed = icons.pixmap(QIconSet::Automatic, QIconSet::Active);
    m_pmDisabled = icons.pixmap(QIconSet::Automatic, QIconSet::Disabled);
    if (m_captionButton)
        emit repaintTitleBar();
}

void TVSkinButton::click(QPoint p)
{
    if (!m_captionButton)
        emit clicked();
    else {
        QPopupMenu *menu = popup();
        if (menu)
            menu->exec(p);
        else
            emit clicked();
    }
}

TVSkinButton::~TVSkinButton()
{
}

void TVSkinButton::drawButton(QPainter *p)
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
            s = QSize(pm->width() + m_margin * 2, pm->height() + m_margin * 2);
        }
    }
    if (size() != s)
        setFixedSize(s);
    if (parentWidget()) {
        QPixmap bg(s);
        bg.fill(parentWidget(), x(), y());
        p->drawPixmap(QPoint(0, 0), bg);
    }
    // libTxtView: the picture is scaled to the button (NK2SkinButton draws it as is).
    if (!(!pm || pm->isNull())) {
        QImage img;
        img = *pm;
        img = img.smoothScale(s.width() - m_margin * 2, s.height() - m_margin * 2);
        p->drawImage(m_margin, m_margin, img, 0, 0, -1, -1);
    }
    if (!m_text.isEmpty()) {
        QRect r = rect();
        uint down = isDown() ? 1 : 0;
        QPen pen = p->pen();
        if (!isEnabled())
            p->setPen(Qt::gray);
        p->drawText(0, down * 2, r.width(), r.height() - down * 2, AlignCenter, m_text);
        if (m_underline)
            p->drawLine(0, r.bottom(), r.right(), r.bottom());
        p->setPen(pen);
    }
}

void TVSkinButton::initVar()
{
    setPixmap(m_pmNormal);
    m_margin = 2;
    QSize s(width(), height());
    m_captionButton = FALSE;
    m_underline = FALSE;
    if (m_pmNormal.isNull()) {
        s.setWidth(fontMetrics().width(m_text) + m_margin * 2);
        s.setHeight(fontMetrics().height() + m_margin * 2);
    } else {
        s = QSize(m_pmNormal.width() + m_margin * 2, m_pmNormal.height() + m_margin * 2);
    }
    setFixedSize(s);
}

TVSkinButton::TVSkinButton(QWidget *parent, const QPixmap &normal, const QPixmap &pressed,
                             const QPixmap &disabled, const QString &text, bool stretch,
                             const char *name)
    : QPushButton(parent, name), m_text(text), m_stretch(stretch),
      m_pmNormal(normal), m_pmPressed(pressed), m_pmDisabled(disabled)
{
    initVar();
}

TVSkinButton::TVSkinButton(QWidget *parent, const QIconSet &icons, const QString &text,
                             bool stretch, const char *name)
    : QPushButton(parent, name), m_text(text), m_stretch(stretch)
{
    setIconSet(icons);
    initVar();
}
