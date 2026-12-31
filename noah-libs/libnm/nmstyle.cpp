/*
 * NMStyle -- see nmstyle.h.
 *
 * The drawing bodies marked "RE" below are transcribed from the vendor's disassembly and
 * decompile; the colour roles use QColorGroup's br[role] layout (qpalette.cpp), the point
 * tables of the exclusive indicator are read from the vendor's .rodata. Bodies tagged
 * "decoded 2026-12-18" are instruction-identical to the vendor, or differ only in register
 * or stack-slot allocation (noted per body). No placeholders are left; see
 * np1501/notes/12-libnm.md.
 */
#define INCLUDE_MENUITEM_DEF   // QMenuItem body (qmenudata.h), as Qt's own styles do
#include "nmstyle.h"

#include <qpainter.h>
#include <qpen.h>
#include <qbrush.h>
#include <qpointarray.h>
#include <qregion.h>
#include <qdrawutil.h>
#include <qpushbutton.h>
#include <qbutton.h>
#include <qtoolbutton.h>
#include <qtabbar.h>
#include <qframe.h>
#include <qmenudata.h>
#include <limits.h>
#include <qiconset.h>
#include <qscrollbar.h>
#include <qpalette.h>
#include <qwidget.h>
#include <qpixmap.h>
#include <qdrawutil.h>
#include <qtopia/resource.h>

#include "nmpushbutton.h"

// Points of the exclusive (radio) indicator: outer ring (12), inner ring (12), disc (8).
static const QCOORD kRadioOuter[ 24 ] = {
    1, 9,  1, 8,  0, 7,  0, 4,  1, 3,  1, 2,  2, 1,  3, 1,  4, 0,  7, 0,  8, 1,  9, 1 };
static const QCOORD kRadioInner[ 24 ] = {
    2, 10, 3, 10, 4, 11, 7, 11, 8, 10, 9, 10, 10, 9, 10, 8, 11, 7, 11, 4, 10, 3, 10, 2 };
static const QCOORD kRadioDisc[ 16 ] = {
    4, 2,  7, 2,  9, 4,  9, 7,  7, 9,  4, 9,  2, 7,  2, 4 };

// Used where the vendor ignores a parameter (the compiler warnings are off, but keep it explicit).
#define Q_UNUSED_NMSTYLE( a, b ) (void)(a); (void)(b)

// Subtract the rectangle (x, y, w, h) from a region.
static inline void subtractRect( QRegion &r, int x, int y, int w, int h )
{
    r -= QRegion( QRect( x, y, w, h ), QRegion::Rectangle );
}

int NMStyle::buttonMargin() const
{
    return 2;
}

// Vendor 0x21c70 (28 B): returns QSize(22, 22) through the hidden sret pointer. It shadows
// QStyle's non-virtual QSize scrollBarExtent(); the earlier `int` version had the right
// mangled name but the wrong ABI (callers expect the sret slot). Fixed 2026-12-18.
QSize NMStyle::scrollBarExtent() const
{
    return QSize( 22, 22 );
}

// Vendor 0x21c8c / 0x21c94: both bodies are `jr ra; nop` (8 B) — empty, no base call
// (2026-12-18 review; was: forward to QWindowsStyle).
void NMStyle::polish( QPalette & )
{
}

void NMStyle::polish( QWidget * )
{
}

// RE: vendor drawBevelButton tail-calls the virtual drawButton.
void NMStyle::drawBevelButton( QPainter *p, int x, int y, int w, int h,
                               const QColorGroup &cg, bool sunken, const QBrush *fill )
{
    drawButton( p, x, y, w, h, cg, sunken, fill );
}

void NMStyle::getButtonShift( int &dx, int &dy )
{
    dx = 1;
    dy = 1;
}

int NMStyle::sliderLength() const
{
    return 12;
}

int NMStyle::defaultFrameWidth() const
{
    return 1;
}

int NMStyle::popupPanelFrameWidth()
{
    return 5;
}

// RE: vendor drawSliderGrooveMask: a 4 px groove in colour1 along the slider.
void NMStyle::drawSliderGrooveMask( QPainter *p, int x, int y, int w, int h,
                                    const QColorGroup &cg, int lw, Qt::Orientation o )
{
    (void)cg;
    if ( o == Qt::Horizontal )
        p->fillRect( x, y + lw - 2, w, 4, QBrush( Qt::color1, Qt::SolidPattern ) );
    else
        p->fillRect( x + lw - 2, y, 4, h, QBrush( Qt::color1, Qt::SolidPattern ) );
}

// RE: vendor drawSliderMask: the groove is shortened by 3 px at a tick side and/or an active side.
void NMStyle::drawSliderMask( QPainter *p, int x, int y, int w, int h, Qt::Orientation o,
                              bool tick, bool active )
{
    int t = tick ? 3 : 0;
    int a = active ? 3 : 0;
    if ( o == Qt::Horizontal )
        p->fillRect( x, y + t, w, ( h - t ) - a, QBrush( Qt::color1, Qt::SolidPattern ) );
    else
        p->fillRect( x + t, y, ( w - t ) - a, h, QBrush( Qt::color1, Qt::SolidPattern ) );
}

// RE: vendor drawButton: a flat fill of the button colour, one pixel inside the frame. The
// vendor ignores sunken and fill here.
void NMStyle::drawButton( QPainter *p, int x, int y, int w, int h, const QColorGroup &cg,
                          bool sunken, const QBrush *fill )
{
    Q_UNUSED_NMSTYLE( sunken, fill );
    p->fillRect( x + 1, y + 1, w - 2, h - 2, cg.brush( QColorGroup::Button ) );
}

// Vendor 0x2202c (240 B, 2026-12-18 review): for QListBox/QListView/QPopupMenu/QSpinBox (inherits()
// chain in this order) reset the frame: vtable[100](w, (fstyle@+172 & 0xf0) | 6) =
// setFrameStyle((frameStyle() & MShadow) | StyledPanel), then vtable[101](w, 2) =
// setLineWidth(2). No base call.
void NMStyle::unPolish( QWidget *w )
{
    if ( w->inherits( "QListBox" ) || w->inherits( "QListView" ) ||
         w->inherits( "QPopupMenu" ) || w->inherits( "QSpinBox" ) ) {
        QFrame *f = (QFrame *)w;
        f->setFrameStyle( ( f->frameStyle() & QFrame::MShadow ) | QFrame::StyledPanel );
        f->setLineWidth( 2 );
    }
}

// RE: vendor drawButtonMask: colour1 fill, then the corner marks in colour0.
void NMStyle::drawButtonMask( QPainter *p, int x, int y, int w, int h )
{
    p->fillRect( x, y, w, h, QBrush( Qt::color1, Qt::SolidPattern ) );
    QPen oldPen( p->pen() );
    p->setPen( QPen( Qt::color0, 1, Qt::SolidLine ) );
    p->drawLine( x, y, x + 2, y );
    p->drawLine( x, y, x, y + 2 );
    p->drawLine( x + w - 3, y, x + w - 1, y );
    p->drawLine( x + w - 1, y + 2, x + w - 1, y );
    p->drawLine( x, y + h - 1, x, y + h - 3 );
    p->drawLine( x, y + h - 1, x + 2, y + h - 1 );
    p->drawLine( x + w - 1, y + h - 1, x + w - 1, y + h - 3 );
    p->drawLine( x + w - 1, y + h - 1, x + w - 3, y + h - 1 );
    p->setPen( oldPen );
}

// Vendor 0x223b0 (208 B, 2026-12-18 review): for the RoundedAbove shape (0) the vendor only does
// save()/restore() and draws nothing (its custom drawing is evidently compiled out); every
// other shape tail-calls QWindowsStyle::drawTab.
void NMStyle::drawTab( QPainter *p, const QTabBar *tb, QTab *tab, bool selected )
{
    if ( tb->shape() != QTabBar::RoundedAbove ) {
        QWindowsStyle::drawTab( p, tb, tab, selected );
    } else {
        p->save();
        p->restore();
    }
}

// RE: vendor tabbarMetrics: rounded-above tabs take the TabHMargin metric plus 15.
void NMStyle::tabbarMetrics( const QTabBar *tb, int &a, int &b, int &c )
{
    if ( tb->shape() == QTabBar::RoundedAbove ) {
        a = pixelMetric( TabHMargin ) + 15;
        b = 2;
        c = 0;
        return;
    }
    QWindowsStyle::tabbarMetrics( tb, a, b, c );
}

// Vendor 0x2256c (528 B, decoded 2026-12-18): the handle is a raised button panel (virtual
// drawBevelButton, Button brush), inset by 3 px on each side that carries tick marks, with one
// sunken shade line across its middle (2 px in from the start, 3 px from the end).
void NMStyle::drawSlider( QPainter *p, int x, int y, int w, int h, const QColorGroup &g,
                          Qt::Orientation orient, bool tickAbove, bool tickBelow )
{
    int a = tickAbove ? 3 : 0;
    int b = tickBelow ? 3 : 0;
    if ( orient == Horizontal ) {
        drawBevelButton( p, x, y + a, w, h - a - b, g, FALSE, &g.brush( QColorGroup::Button ) );
        int xm = x + w / 2;
        qDrawShadeLine( p, xm, y + a + 2, xm, y + h - b - 3, g );
    } else {
        drawBevelButton( p, x + a, y, w - a - b, h, g, FALSE, &g.brush( QColorGroup::Button ) );
        int ym = y + h / 2;
        qDrawShadeLine( p, x + a + 2, ym, x + w - b - 3, ym, g );
    }
}

int NMStyle::menuButtonIndicatorWidth( int h )
{
    return QWindowsStyle::menuButtonIndicatorWidth( h );
}

void NMStyle::drawPushButtonLabel( QPushButton *btn, QPainter *p )
{
    QWindowsStyle::drawPushButtonLabel( btn, p );
}

NMStyle::~NMStyle()
{
}

QRect NMStyle::comboButtonFocusRect( int x, int y, int w, int h )
{
    return QRect( x + 1, y + 1, w - 21, h - 2 );
}

QRect NMStyle::comboButtonRect( int x, int y, int w, int h )
{
    return QRect( x + 1, y + 1, w - 21, h - 2 );
}

// RE: vendor rect functions (the frame width is the virtual defaultFrameWidth()).
QRect NMStyle::buttonRect( int x, int y, int w, int h )
{
    int dfw = defaultFrameWidth();
    return QRect( x + dfw, y, w - 2 * dfw, h );
}

void NMStyle::drawPanel( QPainter *p, int x, int y, int w, int h, const QColorGroup &cg,
                         bool sunken, int lw, const QBrush *fill )
{
    qDrawShadePanel( p, QRect( x, y, w, h ), cg, sunken, lw, fill );
}

// RE: vendor drawPopupPanelMask(QRegion&). The mask is the popup rectangle with the corner
// and edge bands cut out. The vendor assigns the rectangle first (operator=), then subtracts
// each band; the bands are listed in the vendor's order.
// Not identical: registers only.
void NMStyle::drawPopupPanelMask( QRegion &mask, int x, int y, int w, int h, bool shadow )
{
    mask = QRegion( QRect( x, y, w, h ), QRegion::Rectangle );
    // The top-left corner is cut for both kinds (vendor 0x22a80..0x22b30, before the shadow
    // test).
    subtractRect( mask, x, y, 3, 1 );
    subtractRect( mask, x, y + 1, 1, 2 );
    if ( shadow ) {
        subtractRect( mask, x + w - 5, y, 5, 1 );
        subtractRect( mask, x + w - 3, y + 1, 3, 2 );
        subtractRect( mask, x + w - 2, y + 3, 2, 13 );
        subtractRect( mask, x + w - 1, y + 16, 1, 2 );
    } else {
        subtractRect( mask, x + w - 3, y, 3, 1 );
        subtractRect( mask, x + w - 1, y + 1, 1, 2 );
    }
    if ( shadow ) {
        subtractRect( mask, x, y + h - 7, 1, 2 );
        subtractRect( mask, x, y + h - 5, 3, 1 );
        subtractRect( mask, x, y + h - 4, 11, 2 );
        subtractRect( mask, x, y + h - 2, 12, 1 );
        subtractRect( mask, x, y + h - 1, 14, 1 );
    } else {
        subtractRect( mask, x, y + h - 3, 1, 2 );
        subtractRect( mask, x, y + h - 1, 3, 1 );
    }
    if ( shadow ) {
        subtractRect( mask, x + w - 1, y + h - 4, 1, 2 );
        subtractRect( mask, x + w - 2, y + h - 2, 2, 1 );
        subtractRect( mask, x + w - 4, y + h - 1, 4, 1 );
    } else {
        subtractRect( mask, x + w - 1, y + h - 3, 1, 2 );
        subtractRect( mask, x + w - 3, y + h - 1, 3, 1 );
    }
}

// Vendor 0x23240 (128 B): copies the painter's pen and sets it back; draws nothing (the panel
// look comes from the popup's mask, drawPopupPanelMask).
void NMStyle::drawPopupPanel( QPainter *p, int, int, int, int, const QColorGroup &,
                              int, const QBrush * )
{
    QPen oldPen( p->pen() );
    p->setPen( oldPen );
}


// Vendor 0x232c0 (564 B, decoded 2026-12-18): two interleaved sets of three 1-px lines
// around a centre `mid` — cg.light() (brush role 2) at mid-4/-1/+2, then cg.dark() (role 4)
// at mid-3/0/+3. mid = start + (len-20)/2 + 10 for len >= 21, start + len/2 for 13..20;
// nothing below 13. !horizontal: horizontal lines x+2..x+w-4 (len = h); horizontal:
// vertical lines y+2..y+h-4 (len = w).
void NMStyle::drawRiffles( QPainter *p, int x, int y, int w, int h, const QColorGroup &g,
                           bool horizontal )
{
    // The source form is Qt's QPlatinumStyle::drawRiffles with the NoMobile constants
    // (n = 3, step 3, threshold 12, ends +2/-4).
    int i;
    if ( !horizontal ) {
        if ( h > 20 ) {
            y += ( h - 20 ) / 2;
            h = 20;
        }
        if ( h > 12 ) {
            int my = y + h / 2 - 4;
            p->setPen( g.light() );
            for ( i = 0; i < 3; i++ )
                p->drawLine( x + 2, my + 3 * i, x + w - 4, my + 3 * i );
            p->setPen( g.dark() );
            my++;
            for ( i = 0; i < 3; i++ )
                p->drawLine( x + 2, my + 3 * i, x + w - 4, my + 3 * i );
        }
    } else {
        if ( w > 20 ) {
            x += ( w - 20 ) / 2;
            w = 20;
        }
        if ( w > 12 ) {
            int mx = x + w / 2 - 4;
            p->setPen( g.light() );
            for ( i = 0; i < 3; i++ )
                p->drawLine( mx + 3 * i, y + 2, mx + 3 * i, y + h - 4 );
            p->setPen( g.dark() );
            mx++;
            for ( i = 0; i < 3; i++ )
                p->drawLine( mx + 3 * i, y + 2, mx + 3 * i, y + h - 4 );
        }
    }
}

// Vendor 0x23500: the base QStyle metrics take this style's own values.
NMStyle::NMStyle()
    : QWindowsStyle()
{
    setButtonMargin( buttonMargin() );
    setScrollBarExtent( scrollBarExtent().width(), scrollBarExtent().height() );
}

// Vendor 0x23670 (520 B, decoded 2026-12-18): QWindowsStyle's algorithm with NoMobile
// constants; the doubled pixmap()/sizeHint() calls in the vendor are the QMAX macro's double
// evaluation, reproduced by using QMAX.
int NMStyle::popupMenuItemHeight( bool, QMenuItem *mi, const QFontMetrics &fm )
{
    int h;
    if ( mi->isSeparator() )
        h = 2;
    else if ( mi->pixmap() )
        h = mi->pixmap()->height();
    else
    {
        h = fm.height() + 3;
        if ( h < 28 )
            h = 28;
    }
    if ( !mi->isSeparator() && mi->iconSet() != 0 )
        h = QMAX( h, mi->iconSet()->pixmap( QIconSet::Small, QIconSet::Normal ).height() );
    if ( mi->custom() )
        h = QMAX( h, mi->custom()->sizeHint().height() + 4 ) - 1;
    return h;
}

// Vendor 0x23880 (596 B, decoded 2026-12-18): QWindowsStyle::scrollBarMetrics with b = 0,
// the extent taken from scrollBarExtent().width() (not the bar's thickness), maxLength
// one pixel longer (+1) and SLIDER_MIN = 9.
void NMStyle::scrollBarMetrics( const QScrollBar *sb, int &sliderMin, int &sliderMax,
                                int &sliderLength, int &buttonDim )
{
    int maxLength;
    int length = sb->orientation() == QScrollBar::Horizontal ? sb->width() : sb->height();
    int extent = scrollBarExtent().width();

    if ( length > ( extent - 1 ) * 2 )
        buttonDim = extent;
    else
        buttonDim = length / 2 - 1;

    sliderMin = buttonDim;
    maxLength = length - buttonDim * 2 + 1;

    if ( sb->maxValue() == sb->minValue() ) {
        sliderLength = maxLength;
    } else {
        sliderLength = ( sb->pageStep() * maxLength ) /
                       ( sb->maxValue() - sb->minValue() + sb->pageStep() );
        uint range = sb->maxValue() - sb->minValue();
        if ( sliderLength < 9 || range > INT_MAX / 2 )
            sliderLength = 9;
        if ( sliderLength > maxLength )
            sliderLength = maxLength;
    }
    sliderMax = sliderMin + maxLength - sliderLength;
}

// Vendor 0x23ad4 (488 B, decoded 2026-12-18): Qt's QStyle::drawToolButton cut down to one
// plain button. "On" counts as sunken only when the button has no off-state icon set; the
// panel is QWindowsStyle::drawButton (a direct, non-virtual call) over the whole button.
void NMStyle::drawToolButton( QToolButton *btn, QPainter *p )
{
    if ( !btn )
        return;
    int w = btn->width();
    int h = btn->height();
    const QColorGroup &g = btn->colorGroup();
    bool sunken = ( btn->isOn() && btn->iconSet( FALSE ).isNull() ) || btn->isDown();
    QBrush fill = btn->colorGroup().brush( btn->backgroundMode() == QToolButton::PaletteBackground ?
                                           QColorGroup::Background : QColorGroup::Button );
    QWindowsStyle::drawButton( p, 0, 0, w, h, g, sunken, &fill );
}

// Vendor 0x23cb0 (416 B, decoded 2026-12-18): flat buttons get rect() inset by the default
// indicator width; other buttons the virtual buttonRect() of the inset area.
QRect NMStyle::pushButtonContentsRect( QPushButton *btn )
{
    int fw = 0;
    if ( btn->isDefault() || btn->autoDefault() )
        fw = buttonDefaultIndicatorWidth();
    QRect r = btn->rect();
    if ( btn->isFlat() )
        r.setRect( r.x() + fw, r.y() + fw, r.width() - 2 * fw, r.height() - 2 * fw );
    else
        r = buttonRect( fw, fw, btn->width() - 2 * fw, btn->height() - 2 * fw );
    return r;
}

// Vendor 0x23e5c (1336 B, decoded 2026-12-18). Fills the button with the Button brush of the
// disabled, active (sunken: down or on) or inactive colour group. Flat and disabled buttons
// get nothing else. Otherwise a dark 1-px border with 2x2 corner squares, and a two-tone
// bevel inside: top/left in midlight and bottom/right in light when sunken, the other way
// round when raised. For an NMPushButton the vendor calls shape() and ignores the result.
void NMStyle::drawPushButton( QPushButton *btn, QPainter *p )
{
    int x2 = btn->width() - 1;
    int y2 = btn->height() - 1;
    bool sunken = btn->isDown() || btn->isOn();
    QColorGroup g( btn->isEnabled() ? ( sunken ? btn->palette().active() : btn->palette().inactive() )
                   : btn->palette().disabled() );
    p->fillRect( 0, 0, x2 + 1, y2 + 1, g.brush( QColorGroup::Button ) );
    if ( btn->isFlat() || !btn->isEnabled() )
        return;
    if ( btn->inherits( "NMPushButton" ) )
        ( (NMPushButton *)btn )->shape();
    QPen oldPen( p->pen() );
    p->setPen( g.dark() );
    p->drawRect( 0, 0, x2 + 1, y2 + 1 );
    p->drawRect( 1, 1, 2, 2 );
    p->drawRect( x2 - 2, 1, 2, 2 );
    p->drawRect( 1, y2 - 2, 2, 2 );
    p->drawRect( x2 - 2, y2 - 2, 2, 2 );
    p->setPen( sunken ? g.midlight() : g.light() );
    p->drawLine( 3, 1, x2 - 3, 1 );
    p->drawLine( 2, 2, x2 - 3, 2 );
    p->drawLine( 1, 3, 1, y2 - 3 );
    p->drawLine( 2, 3, 2, y2 - 2 );
    p->drawPoint( 3, 3 );
    p->setPen( sunken ? g.light() : g.midlight() );
    p->drawLine( x2 - 1, 3, x2 - 1, y2 - 3 );
    p->drawLine( 3, y2 - 1, x2 - 3, y2 - 1 );
    p->drawPoint( x2 - 2, 2 );
    p->drawPoint( x2 - 2, y2 - 2 );
    p->setPen( oldPen );
}

// RE: vendor drawFocusRect. The pen is left set on the painter (as in the vendor).
// Not identical: the order of the loads and subtractions for the two drawRect calls.
void NMStyle::drawFocusRect( QPainter *p, const QRect &r, const QColorGroup &cg,
                             const QColor *bg, bool atBorder )
{
    QPen pen( p->pen() );
    if ( bg )
        pen.setColor( *bg );
    else
        pen.setColor( cg.foreground() );
    p->setPen( pen );
    p->setBrush( Qt::NoBrush );
    if ( !atBorder ) {
        p->drawRect( r.left(), r.top() + 1, r.width(), r.bottom() - 1 - r.top() );
        p->drawRect( r.left() + 1, r.top(), r.right() - 1 - r.left(), r.height() );
    }
}

// RE: vendor drawPopupPanelMask(QPainter*): the area outside the mask is filled with colour0.
void NMStyle::drawPopupPanelMask( QPainter *p, int x, int y, int w, int h, bool shadow )
{
    QRegion mask;
    QRegion area( x, y, w, h, QRegion::Rectangle );
    drawPopupPanelMask( mask, x, y, w, h, shadow );
    area -= mask;
    QArray<QRect> rects = area.rects();
    for ( int i = 0; i < (int)rects.size(); i++ )
        p->fillRect( rects[ i ], QBrush( Qt::color0 ) );
}

// Vendor 0x24748 (1060 B, decoded 2026-12-18). The mask is the whole button. For an
// NMPushButton of shape 1, 2, 3 or 7 the corner pixels are cut out with an 8-point array:
// the four corners always, plus the bottom-left (2, 7) and/or bottom-right (1, 7) inner
// pixels in points 4 and 5. The vendor never sets the remaining points (4..7 for shape 3, 6..7
// otherwise): QPointArray(8) does not initialise them, so drawPoints() also plots whatever the
// heap held there. Reproduced, not fixed. Any other button gets drawButtonMask().
void NMStyle::drawPushButtonMask( QPushButton *btn, QPainter *p )
{
    int w = btn->width() - 1;
    int h = btn->height() - 1;
    p->fillRect( 0, 0, w + 1, h + 1, QBrush( Qt::color1, Qt::SolidPattern ) );
    QPen oldPen( p->pen() );
    p->setPen( QPen( Qt::color0, 1, Qt::SolidLine ) );
    int shape = 0;
    if ( btn && btn->inherits( "NMPushButton" ) )
        shape = ( (NMPushButton *)btn )->shape();
    if ( ( shape >= 1 && shape <= 3 ) || shape == 7 ) {
        QPointArray pts( 8 );
        pts.setPoint( 0, 0, 0 );
        pts.setPoint( 1, w, 0 );
        pts.setPoint( 2, w, h );
        pts.setPoint( 3, 0, h );
        if ( shape == 2 || shape == 7 ) {
            pts.setPoint( 4, 0, h - 1 );
            pts.setPoint( 5, 1, h );
        }
        if ( shape == 1 || shape == 7 ) {
            pts.setPoint( 4, w, h - 1 );
            pts.setPoint( 5, w - 1, h );
        }
#ifdef __mips__
        p->drawPoints( pts, 0, -1 );
#else
        p->drawPoints( pts, 0, shape == 3 ? 4 : 6 );
#endif
    } else {
        drawButtonMask( p, 0, 0, w + 1, h + 1 );
    }
    p->setPen( oldPen );
}

// RE: vendor drawTabMask. Non-rounded-above tabs use the Windows mask; rounded tabs get the
// bevelled corners (outside a QTabWidget) or a flat polygon (inside one).
// Not identical: registers only.
void NMStyle::drawTabMask( QPainter *p, const QTabBar *tb, QTab *tab, bool selected )
{
    if ( tb->shape() != QTabBar::RoundedAbove ) {
        QWindowsStyle::drawTabMask( p, tb, tab, selected );
        return;
    }
    QRect r = tab->rect();
    int x1 = r.left(), y1 = r.top(), x2 = r.right(), y2 = r.bottom();
    p->fillRect( x1, y1, x2 - x1 + 1, y2 - y1 + 1, QBrush( Qt::color1, Qt::SolidPattern ) );

    QPen oldPen( p->pen() );
    QBrush oldBrush( p->brush() );
    QWidget *pw = tb->parentWidget();
    if ( pw && pw->inherits( "QTabWidget" ) ) {
        p->setPen( QPen( Qt::color0, 1, Qt::SolidLine ) );
        p->setBrush( Qt::color0 );
        QPointArray pts;
        pts.setPoints( 3, x1, y1 + 2, x1, y1, x1 + 2, y1 );
        p->drawPolyline( pts, 0, -1 );
        pts.setPoints( 3, x2 - 13, y1, x2, y1, x2, y1 + 13 );
        p->drawPolygon( pts, FALSE, 0, -1 );
    } else {
        p->setPen( QPen( Qt::color0, 1, Qt::SolidLine ) );
        QPointArray pts;
        pts.setPoints( 3, x1, y1 + 4, x1, y1, x1 + 4, y1 );
        p->drawPolyline( pts, 0, -1 );
        pts.setPoints( 3, x2 - 4, y1, x2, y1, x2, y1 + 4 );
        p->drawPolyline( pts, 0, -1 );
        pts.setPoints( 3, x1, y2 - 4, x1, y2, x1 + 4, y2 );
        p->drawPolyline( pts, 0, -1 );
        pts.setPoints( 3, x2 - 4, y2, x2, y2, x2, y2 - 4 );
        p->drawPolyline( pts, 0, -1 );
        pts.setPoints( 3, x1 + 1, y1 + 2, x1 + 1, y1 + 1, x1 + 2, y1 + 1 );
        p->drawPolyline( pts, 0, -1 );
        pts.setPoints( 3, x2 - 2, y1 + 1, x2 - 1, y1 - 1, x2 - 1, y1 + 2 );
        p->drawPolyline( pts, 0, -1 );
        pts.setPoints( 3, x1 + 1, y2 - 2, x1 + 1, y2 - 1, x1 + 2, y2 - 1 );
        p->drawPolyline( pts, 0, -1 );
        pts.setPoints( 3, x2 - 2, y2 - 1, x2 - 1, y2 - 1, x2 - 1, y2 - 2 );
        p->drawPolyline( pts, 0, -1 );
    }
    p->setPen( oldPen );
    p->setBrush( oldBrush );
}

// RE: vendor drawIndicator. The box is drawn through the virtual drawPanel (vendor slot 0x78,
// nine arguments); the check mark is seven line segments. The "on" background handling is
// the vendor's (transparent mode, Qt::green background, dense hatch of the base colour).
// Not identical: registers only.
void NMStyle::drawIndicator( QPainter *p, int x, int y, int w, int h, const QColorGroup &g,
                             int s, bool down, bool enabled )
{
    // The source form is Qt's QWindowsStyle::drawIndicator (qwindowsstyle.cpp), with the
    // virtual drawPanel(..., TRUE, 1, &fill) in place of qDrawWinPanel.
    QBrush fill;
    if ( s == QButton::NoChange ) {
        QBrush b = p->brush();
        QColor c = p->backgroundColor();
        p->setBackgroundMode( TransparentMode );
        p->setBackgroundColor( green );
        fill = QBrush( g.base(), Dense4Pattern );
        p->setBackgroundColor( c );
        p->setBrush( b );
    } else if ( down )
        fill = g.brush( QColorGroup::Button );
    else
        fill = g.brush( enabled ? QColorGroup::Base : QColorGroup::Background );
    drawPanel( p, x, y, w, h, g, TRUE, 1, &fill );
    if ( s != QButton::Off ) {
        QPointArray a( 7 * 2 );
        int i, xx, yy;
        xx = x + 3;
        yy = y + 5;
        for ( i = 0; i < 3; i++ ) {
            a.setPoint( 2 * i, xx, yy );
            a.setPoint( 2 * i + 1, xx, yy + 2 );
            xx++; yy++;
        }
        yy -= 2;
        for ( i = 3; i < 7; i++ ) {
            a.setPoint( 2 * i, xx, yy );
            a.setPoint( 2 * i + 1, xx, yy + 2 );
            xx++; yy--;
        }
        if ( s == QButton::NoChange ) {
            p->setPen( g.dark() );
        } else {
            p->setPen( g.text() );
        }
        p->drawLineSegments( a );
    }
}

// RE: vendor drawExclusiveIndicator: a radio dot made of three point tables.
void NMStyle::drawExclusiveIndicator( QPainter *p, int x, int y, int w, int h,
                                      const QColorGroup &cg, bool on, bool down, bool enabled )
{
    p->fillRect( x, y, w, h, QBrush( p->backgroundColor(), Qt::SolidPattern ) );

    QPointArray pts( 12, kRadioOuter );
    pts.translate( x, y );
    p->setPen( cg.dark() );
    p->drawPolyline( pts, 0, -1 );

    pts.setPoints( 12, kRadioInner );
    pts.translate( x, y );
    p->setPen( cg.light() );
    p->drawPolyline( pts, 0, -1 );

    pts.setPoints( 8, kRadioDisc );
    pts.translate( x, y );
    QColor fill = ( down || !enabled ) ? cg.button()
                                       : cg.base();
    p->setPen( fill );
    p->setBrush( fill );
    p->drawPolygon( pts, FALSE, 0, -1 );

    if ( on ) {
        p->setPen( Qt::NoPen );
        p->setBrush( cg.text() );
        p->drawRect( x + 5, y + 4, 2, 4 );
        p->drawRect( x + 4, y + 5, 4, 2 );
    }
}

// Vendor 0x258f4 (1092 B, decoded 2026-12-18). Draws no text, check mark or pixmap: a
// separator is a dark line over a light line; any other item is filled with the Highlight
// (active) or Button brush and gets a Shadow frame (active) or a Dark bottom line. When mi is
// set, the vendor then also fills the item with the Dark brush and draws a small triangle
// (rows y+7..y+12, centred) in RGB (25,64,85). All colours come from the palette's active
// group; the group picked from `enabled` is copied and never used (as in the vendor).
// Not identical: operand order of five additions and one shared `lw gp`.
void NMStyle::drawPopupMenuItem( QPainter *p, bool, int, int, QMenuItem *mi,
                                 const QPalette &pal, bool act, bool enabled,
                                 int x, int y, int w, int h )
{
    const QColorGroup &cg = pal.active();
    QColorGroup g = enabled ? pal.active() : pal.disabled();
    if ( mi && mi->isSeparator() ) {
        p->setPen( cg.dark() );
        p->drawLine( x, y, x + w, y );
        p->setPen( cg.light() );
        p->drawLine( x, y + 1, x + w, y + 1 );
        return;
    }
    QBrush fill = act ? cg.brush( QColorGroup::Highlight )
                      : cg.brush( QColorGroup::Button );
    if ( fill.pixmap() )
        p->drawTiledPixmap( x, y, w, h, *fill.pixmap() );
    else
        p->fillRect( x, y, w, h, fill );
    if ( act ) {
        p->setPen( cg.color( QColorGroup::Shadow ) );
        p->drawRect( x, y, w, h );
    } else {
        p->setPen( cg.color( QColorGroup::Dark ) );
        p->drawLine( x, y + h - 1, x + w, y + h - 1 );
    }
    if ( mi ) {
        QBrush dark = cg.brush( QColorGroup::Dark );
        if ( dark.pixmap() )
            p->drawTiledPixmap( x, y, w, h, *dark.pixmap() );
        else
            p->fillRect( x, y, w, h, dark );
        p->setPen( QColor( 25, 64, 85 ) );
        int yy = y + 7;
        for ( int i = 1; i < 13; i += 2 ) {
            int xx = x + ( ( w - i ) >> 1 );
            p->drawLine( xx, yy, xx + i, yy );
            yy++;
        }
    }
}

// Vendor 0x25d2c (572 B, decoded 2026-12-18): QWindowsStyle::extraPopupMenuItemWidth with
// the NoMobile constants: border 2, separator 10, tab spacing 12, iconset border 6,
// checkmark width 2, check-column margin 1, right border 23.
int NMStyle::extraPopupMenuItemWidth( bool checkable, int maxpmw, QMenuItem *mi,
                                      const QFontMetrics & )
{
    int w = 2;
    if ( mi->isSeparator() )
        return 10;
    else if ( mi->pixmap() )
        w += mi->pixmap()->width();

    if ( !mi->text().isNull() ) {
        if ( mi->text().find( '\t' ) >= 0 )
            w += 12;
    }
    if ( maxpmw ) {
        w += maxpmw;
        w += 6;
    }
    if ( checkable && maxpmw < 2 )
        w += 2 - maxpmw;
    if ( maxpmw > 0 || checkable )
        w += 1;
    w += 23;
    return w;
}

// RE: vendor drawComboButton: plain frame, the bevel button, and the arrow pixmap at the right
// edge (shifted 1 px down when sunken). editable and enabled are not used by the vendor.
void NMStyle::drawComboButton( QPainter *p, int x, int y, int w, int h, const QColorGroup &cg,
                               bool sunken, bool editable, bool enabled, const QBrush *fill )
{
    Q_UNUSED_NMSTYLE( editable, enabled );
    qDrawPlainRect( p, x, y, w, h, cg.foreground(), 1, 0 );
    QPixmap arrow = Resource::loadPixmap( QString( "public/control/combobox_arrow.png" ) );
    int pw = arrow.width();
    int ph = arrow.height();
    drawBevelButton( p, x, y, w, h, cg, FALSE, fill );
    int ax = x + w - pw;
    drawBevelButton( p, ax - 6, y, pw + 6, h, cg, sunken, fill );
    if ( sunken )
        p->drawPixmap( ax - 3, y + h / 2 - ph / 2 + 1, arrow, 0, 0, -1, -1 );
    else
        p->drawPixmap( ax - 4, y + h / 2 - ph / 2, arrow, 0, 0, -1, -1 );
}

// Vendor 0x261fc (5976 B, decoded 2026-12-18; same size, the remaining 36 diff lines are
// the spill slots of three saved addresses rotating). Pixmap-skinned; the layout part follows
// QWindowsStyle::drawScrollBarControls. Only AddLine, SubLine and Slider are drawn (the
// page areas get no paint, and activeControl is ignored). Vendor quirks reproduced:
// - the Base brush is fetched and never used;
// - the slider rect is 22 pixels thick whatever the extent;
// - vertical: the background top piece is drawn at subB.bottom() (horizontal: right()+1),
//   the bottom pieces use +1/-0 offsets that differ from the horizontal ones;
// - the cramped-arrow source rect for the up arrow uses addB.height();
// - the vertical slider middle length is clamped at 0, the horizontal one is not and
//   has an extra -1.
// Not identical: registers and the order of two argument moves.
#define HORIZONTAL ( sb->orientation() == QScrollBar::Horizontal )
void NMStyle::drawScrollBarControls( QPainter *p, const QScrollBar *sb, int sliderStart,
                                     uint controls, uint )
{
    QColorGroup g = sb->colorGroup();

    int sliderMin, sliderMax, sliderLength, buttonDim;
    scrollBarMetrics( sb, sliderMin, sliderMax, sliderLength, buttonDim );

    if ( sliderStart < sliderMin )
        sliderStart = sliderMin;
    else if ( sliderStart > sliderMax )
        sliderStart = sliderMax;

    int dimB = buttonDim;
    QRect addB;
    QRect subB;
    QRect addPageR;
    QRect subPageR;
    QRect sliderR;
    int addX, addY, subX, subY;
    QBrush fill = sb->colorGroup().brush( QColorGroup::Base );
    int length = HORIZONTAL ? sb->width() : sb->height();
    int extent = scrollBarExtent().width();
    QRect addSrc;
    QRect subSrc;
    bool drawSlider;

    if ( sliderMin == sliderMax && length < extent * 2 ) {
        if ( HORIZONTAL ) {
            addX = length / 2;
            subB.setRect( 0, 0, addX, extent );
            addB.setRect( addX, 0, addX, extent );
            subSrc.setRect( extent - subB.width(), 0, subB.width(), subB.height() );
            addSrc.setRect( 0, 0, addB.width(), addB.height() );
            addY = 0;
        } else {
            addY = length / 2;
            subB.setRect( 0, 0, extent, addY );
            addB.setRect( 0, addY, extent, addY );
            subSrc.setRect( 0, extent - addB.height(), subB.width(), subB.height() );
            addSrc.setRect( 0, 0, addB.width(), addB.height() );
            addX = 0;
        }
        drawSlider = FALSE;
    } else {
        if ( HORIZONTAL ) {
            subY = addY = ( extent - dimB ) / 2;
            subX = 0;
            addX = length - dimB;
        } else {
            subX = addX = ( extent - dimB ) / 2;
            subY = 0;
            addY = length - dimB;
        }
        subB.setRect( subX, subY, dimB, dimB );
        addB.setRect( addX, addY, dimB, dimB );
        addSrc.setRect( 0, 0, dimB, dimB );
        subSrc.setRect( 0, 0, dimB, dimB );
        drawSlider = TRUE;
    }

    int sliderEnd = sliderStart + sliderLength;
    if ( HORIZONTAL ) {
        subPageR.setRect( subB.right() + 1, 0, sliderStart - subB.right() - 1, extent );
        addPageR.setRect( sliderEnd, 0, addX - sliderEnd, extent );
        sliderR.setRect( sliderStart, 0, sliderLength, 22 );
    } else {
        subPageR.setRect( 0, subB.bottom() + 1, extent, sliderStart - subB.bottom() - 1 );
        addPageR.setRect( 0, sliderEnd, extent, addY - sliderEnd );
        sliderR.setRect( 0, sliderStart, 22, sliderLength );
    }

    p->setPen( Qt::black );
    if ( controls & AddLine ) {
        if ( !HORIZONTAL )
            p->drawPixmap( addB.x(), addB.y(),
                           Resource::loadPixmap( "public/control/scrollbar_arrow_down.png" ),
                           addSrc.x(), addSrc.y(), addSrc.width(), addSrc.height() );
        else
            p->drawPixmap( addB.x(), addB.y(),
                           Resource::loadPixmap( "public/control/scrollbar_arrow_right.png" ),
                           addSrc.x(), addSrc.y(), addSrc.width(), addSrc.height() );
    }
    if ( controls & SubLine ) {
        if ( !HORIZONTAL )
            p->drawPixmap( subB.x(), subB.y(),
                           Resource::loadPixmap( "public/control/scrollbar_arrow_up.png" ),
                           subSrc.x(), subSrc.y(), subSrc.width(), subSrc.height() );
        else
            p->drawPixmap( subB.x(), subB.y(),
                           Resource::loadPixmap( "public/control/scrollbar_arrow_left.png" ),
                           subSrc.x(), subSrc.y(), subSrc.width(), subSrc.height() );
    }

    if ( ( controls & Slider ) && drawSlider ) {
        if ( !HORIZONTAL ) {
            QPixmap bottom = Resource::loadPixmap( "public/control/scrollbar_bg_bottom.png" );
            QPixmap top = Resource::loadPixmap( "public/control/scrollbar_bg_top.png" );
            QPixmap mid = Resource::loadPixmap( "public/control/scrollbar_bg_mid.png" );
            p->drawPixmap( 0, subB.bottom(), top );
            p->drawPixmap( 0, addB.top() - bottom.height() + 1, bottom );
            p->drawTiledPixmap( 0, subB.bottom() + top.height(), mid.width(),
                                addY - subB.bottom() - bottom.height() - top.height() + 1,
                                mid );
        } else {
            QPixmap left = Resource::loadPixmap( "public/control/scrollbar_bg_left.png" );
            QPixmap right = Resource::loadPixmap( "public/control/scrollbar_bg_right.png" );
            QPixmap center = Resource::loadPixmap( "public/control/scrollbar_bg_center.png" );
            p->drawPixmap( subB.right() + 1, 0, left );
            p->drawPixmap( addB.left() - right.width(), 0, right );
            p->drawTiledPixmap( subB.right() + 1 + left.width(), 0,
                                addX - subB.right() - right.width() - left.width(),
                                center.height(), center );
        }

        if ( !HORIZONTAL ) {
            QPixmap top = Resource::loadPixmap( "public/control/scrollbar_slider_top.png" );
            QPixmap bottom = Resource::loadPixmap( "public/control/scrollbar_slider_bottom.png" );
            QPixmap mid = Resource::loadPixmap( "public/control/scrollbar_slider_middle.png" );
            int len = sliderR.height() - bottom.height() - top.height();
            if ( len < 0 )
                len = 0;
            if ( mid.height() < len ) {
                for ( int i = 0; i < len; ) {
                    int n = len - i;
                    if ( n > 15 )
                        n = 15;
                    p->drawPixmap( sliderR.x(), sliderR.y() + top.height() + i, mid,
                                   0, mid.height() - 15, sliderR.width(), n );
                    i += n;
                }
                p->drawPixmap( sliderR.x(), sliderR.y() + top.height() + ( len - mid.height() ) / 2,
                               mid );
            } else {
                p->drawPixmap( sliderR.x(), sliderR.y() + top.height(), mid,
                               0, ( mid.height() - len ) / 2, sliderR.width(), len );
            }
            p->drawPixmap( sliderR.x(), sliderR.y(), top, 0, 0, top.width(),
                           QMIN( top.height(), sliderR.height() ) );
            p->drawPixmap( sliderR.x(), sliderR.bottom() - bottom.height(), bottom );
        } else {
            QPixmap left = Resource::loadPixmap( "public/control/scrollbar_slider_left.png" );
            QPixmap right = Resource::loadPixmap( "public/control/scrollbar_slider_right.png" );
            QPixmap center = Resource::loadPixmap( "public/control/scrollbar_slider_center.png" );
            int len = sliderR.width() - right.width() - left.width() - 1;
            if ( center.width() < len ) {
                for ( int i = 0; i < len; ) {
                    int n = len - i;
                    if ( n > 15 )
                        n = 15;
                    p->drawPixmap( sliderR.x() + left.width() + i, sliderR.y(), center,
                                   center.width() - 15, 0, n, sliderR.height() );
                    i += n;
                }
                p->drawPixmap( sliderR.x() + left.width() + ( len - center.width() ) / 2,
                               sliderR.y(), center );
            } else {
                p->drawPixmap( sliderR.x() + left.width(), sliderR.y(), center,
                               ( center.width() - len ) / 2, 0, len, sliderR.height() );
            }
            p->drawPixmap( sliderR.x(), sliderR.y(), left );
            p->drawPixmap( sliderR.right() - right.width(), sliderR.y(), right );
        }
    }

    if ( sb->hasFocus() && ( controls & Slider ) ) {
        QColor c( "#E5E5E5" );
        drawFocusRect( p, QRect( sliderR ), g, &c, TRUE );
    }
}
#undef HORIZONTAL
