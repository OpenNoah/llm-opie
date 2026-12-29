#include "nk2skinbutton.h"
#include <qpopupmenu.h>

#include <qpainter.h>
#include <qpen.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qimage.h>
#include <qsize.h>
#include <qnamespace.h>

NK2SkinButton::NK2SkinButton(QWidget* parent, const QPixmap& pm0,
                             const QPixmap& pm1, const QPixmap& pm2,
                             const QString& caption, bool b, const char* name)
    : QPushButton(parent, name),
      m_pmNormal(pm0),
      m_pmPressed(pm1),
      m_pmState2(pm2),
      m_caption(caption),
      m_ctorFlag(b)
{
    initVar();
}

NK2SkinButton::NK2SkinButton(QWidget* parent, const QPixmap& pm0,
                             const QPixmap& pm1, const QPixmap& pm2,
                             const QPixmap& pm3, const QString& caption,
                             bool b, const char* name)
    : QPushButton(parent, name),
      m_pmNormal(pm0),
      m_pmPressed(pm1),
      m_pmState2(pm2),
      m_pmFallback(pm3),
      m_caption(caption),
      m_ctorFlag(b)
{
    initVar();
}

/* Nobody calls it. */
NK2SkinButton::NK2SkinButton(QWidget* parent, const QIconSet& ic,
                             const QString& caption, bool b, const char* name)
    : QPushButton(parent, name),
      m_caption(caption),
      m_ctorFlag(b)
{
    setIconSet(ic);
    initVar();
}

NK2SkinButton::~NK2SkinButton()
{
}

void NK2SkinButton::initVar()
{
    setPixmap(m_pmNormal);
#ifdef NK2_GRAY_TEXT
    m_grayTextColor = Qt::gray;
#endif
    m_margin = 2;
    m_captionButton = 0;
    m_underLine = 0;
    m_frame = 0;
    if (parentWidget() && parentWidget()->backgroundPixmap()) {
        setBackgroundOrigin(ParentOrigin);
        setBackgroundPixmap(*parentWidget()->backgroundPixmap());
    }
#ifdef NK2_GRAY_TEXT
    /* the size at once, not only when it is drawn */
    QPixmap* pm = pixmap();
    if (!m_ctorFlag) {
        QSize sz = size();
        if (pm && !pm->isNull()) {
            sz = pm->size() + QSize(2 * m_margin, 2 * m_margin);
        } else if (!m_caption.isEmpty()) {
            sz.setWidth(fontMetrics().width(m_caption, -1) + 2 * m_margin);
            sz.setHeight(fontMetrics().height() + 2 * m_margin);
        }
        setFixedSize(sz);
    }
#endif
    setFocusPolicy(StrongFocus);
    repaint();
}

void NK2SkinButton::keyPressEvent(QKeyEvent* e)
{
    QButton::keyPressEvent(e);
}

void NK2SkinButton::setTextUnderLine(bool b)
{
    m_underLine = b;
}

void NK2SkinButton::setFrame(bool b)
{
    m_frame = b;
}

#ifdef NK2_GRAY_TEXT
void NK2SkinButton::setGrayTextColor(const QColor& c)
{
    m_grayTextColor = c;
    repaint(FALSE);
}
#endif

void NK2SkinButton::setMargin(int m)
{
    m_margin = m;
}

int NK2SkinButton::margin() const
{
    return m_margin;
}

void NK2SkinButton::setCtorFlag(bool b)
{
    m_ctorFlag = b;
}

bool NK2SkinButton::ctorFlag() const
{
    return m_ctorFlag;
}

void NK2SkinButton::setCaptionButton(bool b)
{
    m_captionButton = (char)b;
}

bool NK2SkinButton::isCaptionButton() const
{
    return m_captionButton;
}

/* The raw reads [pm+12] / [data+4] / [data+8] are QPixmap::isNull()
 * (the vendor's patched header: !data || data->w == 0), width() and
 * height(). */

void NK2SkinButton::drawButton(QPainter* p)
{
    if (!p)
        return;
    /* the vendor's QPixmap* return; its pm-null checks are dead (the
     * member address is never null) but kept, as in the binary */
    QPixmap* pm = pixmap();
    QSize sz = size();                            /* [sp+76]/[sp+80]; its address
                                                     goes to setFixedSize and QPixmap */
    if (!m_ctorFlag) {
        if (pm && !pm->isNull()) {
            /* THE PIXMAP SIZE PATH: size to the pixmap plus the margins. */
            sz = pm->size() + QSize(2 * m_margin, 2 * m_margin);
        } else {
            /* the font size-to-fit: two QWidget::fontMetrics() temporaries
             * (inline QFontMetrics(font()); the QFont copy dies before the
             * width/height call) */
            sz.setWidth(fontMetrics().width(m_caption, -1) + 2 * m_margin);
            sz.setHeight(fontMetrics().height() + 2 * m_margin);
        }
    }

    if (size() != sz) {
        setFixedSize(sz);
        return;
    }

    if (parentWidget()) {                         /* (QWidget*)parentObj@+12, read twice */
        QPixmap bg(sz, -1, QPixmap::DefaultOptim);
    /* The vendor reads fpos (+68/+72). QWidget::x()/y() are the inline
         * fpos.x()/fpos.y() (qwidget.h), but using both accessors changes
         * gcc 4.1's output for this file (the raw read's `(char *)this`
         * temporary goes away and the C1/C2 constructor copies swap), so
         * the 32-bit build keeps the vendor's raw +72 read for y; other
         * builds use y(). */
    bg.fill(parentWidget(), x(),
    sizeof(void *) == 4 ? *(int*)((char*)this + 72) : y());
    p->drawPixmap(QPoint(0, 0), bg);
}
if (pm && !pm->isNull()) {
    /* THE PIXMAP DRAW PATH: a non-null pixmap replaces the text entirely. */
    QImage img;
    if (!isDown() && hasFocus() && !m_pmFallback.isNull()) {
        img = m_pmFallback;
        img = img.smoothScale(sz.width() - 2 * m_margin, sz.height() - 2 * m_margin);
    } else {
        img = *pm;                            /* QImage::operator=(QPixmap const&) */
        img = img.smoothScale(sz.width() - 2 * m_margin, sz.height() - 2 * m_margin);
    }
    p->drawImage(m_margin, m_margin, img);    /* sx/sy/sw/sh = the defaults */
    return;
}
/* the text path */
if (m_caption.isEmpty())
    return;
/* yOff, w and h are read before the pen copy (vendor order) */
QRect r = rect();
r.setTop(isDown() ? 2 : 0);
QPen penTemp = p->pen();                      /* the painter's pen@+32 copy */
if (!isEnabled()) {

#ifdef NK2_GRAY_TEXT
    p->setPen(m_grayTextColor);
#else
    p->setPen(Qt::gray);
#endif
}
p->drawText(r, Qt::AlignCenter,
m_caption, -1, 0, 0);
if (m_underLine)

p->drawLine(0, r.bottom(), r.right(), r.bottom());
if (m_frame)
    p->drawRect(0, 0, width(), height());
p->setPen(penTemp);
}

static inline bool nk2FallbackValid(const QPixmap& pm)
{
    return !pm.isNull();     /* [data] && [data+4]: the patched isNull() */
}

void NK2SkinButton::setIconSet(const QPixmap& normal, const QPixmap& pressed,
                               const QPixmap& state2)
{
    m_pmNormal  = normal;
    m_pmPressed = pressed;
    m_pmState2  = state2;
    if (m_captionButton)
        emit repaintTitleBar();
}

/* click(QPoint): if (m_captionButton) { menu = QPushButton::popup; if (menu) menu->exec(p, 0);
 * else clicked; } else clicked; — i.e. clicked (the signal) only when no popup ran. */
void NK2SkinButton::click(QPoint p)
{

    if (!m_captionButton) {
        clicked();
        return;
    }
    QPopupMenu* menu = popup();
    if (menu)
        menu->exec(p, 0);
    else
        clicked();
}

QPixmap* NK2SkinButton::pixmap(E_STATE state) const
{
    const QPixmap* pm;                  /* single exit (vendor v1) */
    if (state == ES_State2)
        pm = &m_pmState2;
    else if (state == ES_State1)
        pm = &m_pmPressed;
    else if (hasFocus() && nk2FallbackValid(m_pmFallback))
        pm = &m_pmFallback;
    else
        pm = &m_pmNormal;
    return (QPixmap*)pm;
}

QPixmap* NK2SkinButton::pixmap() const
{
    const QPixmap* pm;                  /* single exit (vendor v1) */
    if (!isEnabled())
        pm = &m_pmState2;
    else if (isDown())
        pm = &m_pmPressed;
    else if (hasFocus() && nk2FallbackValid(m_pmFallback))
        pm = &m_pmFallback;
    else
        pm = &m_pmNormal;
    return (QPixmap*)pm;
}

void NK2SkinButton::setIconSet(const QIconSet& iconSet)
{
    m_pmNormal  = iconSet.pixmap(QIconSet::Automatic, QIconSet::Normal);
    m_pmPressed = iconSet.pixmap(QIconSet::Automatic, QIconSet::Active);
    m_pmState2  = iconSet.pixmap(QIconSet::Automatic, QIconSet::Disabled);
    if (m_captionButton)
        emit repaintTitleBar();
}

/* Nobody calls it; the name is ours. */
QIconSet NK2SkinButton::iconSet() const
{
    QIconSet ic;
    ic.setPixmap(m_pmNormal, QIconSet::Automatic, QIconSet::Normal);
    ic.setPixmap(m_pmPressed, QIconSet::Automatic, QIconSet::Active);
    ic.setPixmap(m_pmState2, QIconSet::Automatic, QIconSet::Disabled);
    return ic;
}

void NK2SkinButton::setText(const QString& s)
{
    m_caption = s;
#ifdef NK2_GRAY_TEXT
    update();
#endif
}

QString NK2SkinButton::text() const
{
    return m_caption;
}

/* Nobody calls it; the name is ours. */
void NK2SkinButton::setTextColor(const QColor& c)
{
    QPalette pal = palette();
    pal.setColor(QColorGroup::Foreground, c);
    setPalette(pal);
}

void NK2SkinButton::drawButtonLabel(QPainter* p)
{
    QPushButton::drawButtonLabel(p);
}

void NK2SkinButton::slotPressed()
{
    setPixmap(m_pmPressed);
}

void NK2SkinButton::slotReleased()
{
    setPixmap(m_pmNormal);
}

void NK2SkinButton::enabledChange(bool e)
{
    if (e)          /* if/else, not ?: (the vendor has two setPixmap calls) */
        setPixmap(m_pmState2);
    else
        setPixmap(m_pmNormal);
    QButton::enabledChange(e);
    if (m_captionButton)
        repaintTitleBar();
}

void NK2SkinButton::show()
{
    QWidget::show();
    if (m_captionButton)
        repaintTitleBar();
}

void NK2SkinButton::hide()
{
    QWidget::hide();
    if (m_captionButton)
        repaintTitleBar();
}

