/*
 * NMStyle -- see nmstyle.h.
 *
 * The drawing bodies marked "RE" below are transcribed from the vendor's disassembly and
 * decompile; the colour roles use QColorGroup's br[role] layout (qpalette.cpp), the point
 * tables of the exclusive indicator are read from the vendor's .rodata. Bodies tagged
 * "decoded 2026-12-18" are instruction-identical to the vendor. Still a placeholder (2026-12-18):
 * drawScrollBarControls; see np1501/notes/12-libnm.md.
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

// Colour roles, as indices into QColorGroup (see QColorGroup::ColorRole).
static const int kButton = QColorGroup::Button;
static const int kLight = QColorGroup::Light;
static const int kDark = QColorGroup::Dark;
static const int kText = QColorGroup::Text;
static const int kBase = QColorGroup::Base;
static const int kBackground = QColorGroup::Background;

// Used where the vendor ignores a parameter (the compiler warnings are off, but keep it explicit).
#define Q_UNUSED_NMSTYLE( a, b ) (void)(a); (void)(b)

// Subtract the rectangle [x1,x2] x [y1,y2] (inclusive corners) from a region.
static inline void subtractBand( QRegion &r, int x1, int y1, int x2, int y2 )
{
    r -= QRegion( QRect( QPoint( x1, y1 ), QPoint( x2, y2 ) ), QRegion::Rectangle );
}

NMStyle::NMStyle()
    : QWindowsStyle()
{
}

NMStyle::~NMStyle()
{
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
    int r = x + w - 1;
    int b = y + h - 1;
    p->drawLine( x, y, x + 2, y );
    p->drawLine( x, y, x, y + 2 );
    p->drawLine( r - 2, y, r, y );
    p->drawLine( r, y + 2, r, y );
    p->drawLine( x, b, x, b - 2 );
    p->drawLine( x, b, x + 2, b );
    p->drawLine( r, b, r, b - 2 );
    p->drawLine( r, b, r - 2, b );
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
void NMStyle::drawPopupPanelMask( QRegion &mask, int x, int y, int w, int h, bool shadow )
{
    int right = x + w - 1;
    int bottom = y + h - 1;
    mask = QRegion( QRect( QPoint( x, y ), QPoint( right, bottom ) ), QRegion::Rectangle );
    if ( shadow ) {
        subtractBand( mask, x, y, x + 2, y );
        subtractBand( mask, x, y + 1, x, y + 2 );
        subtractBand( mask, right - 4, y, right, y );
        subtractBand( mask, right - 2, y + 1, right, y + 2 );
        subtractBand( mask, right - 1, y + 3, right, y + 15 );
        subtractBand( mask, right, y + 16, right, y + 17 );
        subtractBand( mask, x, bottom - 6, x, bottom - 5 );
        subtractBand( mask, x, bottom - 4, x + 2, bottom - 4 );
        subtractBand( mask, x, bottom - 3, x + 10, bottom - 2 );
        subtractBand( mask, x, bottom - 1, x + 11, bottom - 1 );
        subtractBand( mask, x, bottom, x + 13, bottom );
        subtractBand( mask, right, bottom - 3, right, bottom - 2 );
        subtractBand( mask, right - 1, bottom - 1, right, bottom - 1 );
        subtractBand( mask, right - 3, bottom, right, bottom );
    } else {
        subtractBand( mask, right - 2, y, right, y );
        subtractBand( mask, right, y + 1, right, y + 2 );
        subtractBand( mask, x, bottom - 2, x, bottom - 1 );
        subtractBand( mask, x, bottom, x + 2, bottom );
        subtractBand( mask, right, bottom - 2, right, bottom - 1 );
        subtractBand( mask, right - 2, bottom, right, bottom );
    }
}

void NMStyle::drawPopupPanel( QPainter *p, int x, int y, int w, int h, const QColorGroup &cg,
                              int lw, const QBrush *fill )
{
    QWindowsStyle::drawPanel( p, x, y, w, h, cg, FALSE, lw, fill );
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
void NMStyle::drawFocusRect( QPainter *p, const QRect &r, const QColorGroup &cg,
                             const QColor *bg, bool atBorder )
{
    QPen pen( p->pen() );
    if ( bg == 0 )
        bg = &cg.color( QColorGroup::Foreground );
    pen.setColor( *bg );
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
    for ( uint i = 0; i < rects.count(); i++ ) {
        const QRect &r = rects[ i ];
        p->fillRect( r.left(), r.top(), r.width(), r.height(),
                     QBrush( Qt::color0, Qt::SolidPattern ) );
    }
}

// RE: vendor drawPushButtonMask. A push button gets the rounded-corner mask (NMPushButton
// shape 1..7); other buttons get the plain button mask. Unused points are set to the origin
// (the vendor leaves them unset).
void NMStyle::drawPushButtonMask( QPushButton *btn, QPainter *p )
{
    int w = btn->width() - 1;
    int h = btn->height() - 1;
    p->fillRect( 0, 0, w + 1, h + 1, QBrush( Qt::color1, Qt::SolidPattern ) );
    QPen oldPen( p->pen() );
    p->setPen( QPen( Qt::color0, 1, Qt::SolidLine ) );
    if ( btn == 0 || !btn->inherits( "NMPushButton" ) ) {
        drawButtonMask( p, 0, 0, w + 1, h + 1 );
    } else {
        int shape = static_cast<NMPushButton *>( btn )->shape();
        QPointArray pts( 8 );
        int i;
        for ( i = 0; i < 8; i++ )
            pts.setPoint( i, 0, 0 );
        if ( shape >= 1 && shape <= 3 ) {
            pts.setPoint( 0, 0, 0 );
            pts.setPoint( 1, w, 0 );
            pts.setPoint( 2, w, h );
            pts.setPoint( 3, 0, h );
            if ( shape == 2 ) {
                pts.setPoint( 4, 0, h - 1 );
                pts.setPoint( 5, 1, h );
            }
        } else if ( shape == 7 ) {
            pts.setPoint( 0, 0, 0 );
            pts.setPoint( 1, w, 0 );
            pts.setPoint( 2, w, h );
            pts.setPoint( 3, 0, h );
            pts.setPoint( 4, 0, h - 1 );
            pts.setPoint( 5, 1, h );
        } else {
            drawButtonMask( p, 0, 0, w + 1, h + 1 );
            p->setPen( oldPen );
            return;
        }
        if ( shape == 1 || shape == 7 ) {
            pts.setPoint( 4, w, h - 1 );
            pts.setPoint( 5, w - 1, h );
        }
        p->drawPoints( pts, 0, -1 );
    }
    p->setPen( oldPen );
}

// RE: vendor drawTabMask. Non-rounded-above tabs use the Windows mask; rounded tabs get the
// bevelled corners (outside a QTabWidget) or a flat polygon (inside one).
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
    QPointArray pts;
    QWidget *pw = tb->parentWidget();
    if ( pw == 0 || !pw->inherits( "QTabWidget" ) ) {
        p->setPen( QPen( Qt::color0, 1, Qt::SolidLine ) );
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
    } else {
        p->setPen( QPen( Qt::color0, 1, Qt::SolidLine ) );
        p->setBrush( Qt::color0 );
        pts.setPoints( 3, x1, y1 + 2, x1, y1, x1 + 2, y1 );
        p->drawPolyline( pts, 0, -1 );
        pts.setPoints( 3, x2 - 13, y1, x2, y1, x2, y1 + 13 );
        p->drawPolygon( pts, FALSE, 0, -1 );
    }
    p->setPen( oldPen );
    p->setBrush( oldBrush );
}

// RE: vendor drawIndicator. The box is drawn through the virtual drawPanel (vendor slot 0x78,
// nine arguments); the check mark is seven line segments. The "on" background handling is
// the vendor's (transparent mode, Qt::green background, dense hatch of the base colour).
void NMStyle::drawIndicator( QPainter *p, int x, int y, int w, int h, const QColorGroup &cg,
                             int state, bool down, bool enabled )
{
    QBrush fill;
    if ( state == 1 ) {
        QBrush oldBrush( p->brush() );
        QColor oldBg( p->backgroundColor() );
        p->setBackgroundMode( Qt::TransparentMode );
        p->setBackgroundColor( Qt::green );
        QBrush hatch( cg.color( (QColorGroup::ColorRole)kBase ), Qt::Dense4Pattern );
        fill = hatch;
        p->setBackgroundColor( oldBg );
        p->setBrush( oldBrush );
    } else {
        QColorGroup::ColorRole role = down ? (QColorGroup::ColorRole)kButton
                                           : ( enabled ? (QColorGroup::ColorRole)kBase
                                                       : (QColorGroup::ColorRole)kBackground );
        fill = cg.brush( role );
    }
    drawPanel( p, x, y, w, h, cg, TRUE, 1, &fill );

    if ( state == 0 )
        return;

    p->setPen( state == 1 ? cg.color( (QColorGroup::ColorRole)kDark )
                          : cg.color( (QColorGroup::ColorRole)kText ) );
    QPointArray pts( 14 );
    int i;
    for ( i = 0; i < 3; i++ ) {
        pts.setPoint( 2 * i, x + 3 + i, y + 5 + i );
        pts.setPoint( 2 * i + 1, x + 3 + i, y + 7 + i );
    }
    for ( i = 0; i < 4; i++ ) {
        pts.setPoint( 6 + 2 * i, x + 6 + i, y + 6 - i );
        pts.setPoint( 7 + 2 * i, x + 6 + i, y + 8 - i );
    }
    p->drawLineSegments( pts, 0, -1 );
}

// RE: vendor drawExclusiveIndicator: a radio dot made of three point tables.
void NMStyle::drawExclusiveIndicator( QPainter *p, int x, int y, int w, int h,
                                      const QColorGroup &cg, bool on, bool down, bool enabled )
{
    p->fillRect( x, y, w, h, QBrush( p->backgroundColor(), Qt::SolidPattern ) );

    QPointArray pts( 12, kRadioOuter );
    pts.translate( x, y );
    p->setPen( cg.color( (QColorGroup::ColorRole)kDark ) );
    p->drawPolyline( pts, 0, -1 );

    pts.setPoints( 12, kRadioInner );
    pts.translate( x, y );
    p->setPen( cg.color( (QColorGroup::ColorRole)kLight ) );
    p->drawPolyline( pts, 0, -1 );

    pts.setPoints( 8, kRadioDisc );
    pts.translate( x, y );
    QColor fill = ( down || !enabled ) ? cg.color( (QColorGroup::ColorRole)kButton )
                                       : cg.color( (QColorGroup::ColorRole)kBase );
    p->setPen( fill );
    p->setBrush( fill );
    p->drawPolygon( pts, FALSE, 0, -1 );

    if ( on ) {
        p->setPen( Qt::NoPen );
        p->setBrush( cg.color( (QColorGroup::ColorRole)kText ) );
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
    qDrawPlainRect( p, x, y, w, h, cg.color( QColorGroup::Foreground ), 1, 0 );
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

void NMStyle::drawScrollBarControls( QPainter *p, const QScrollBar *sb, int sliderStart,
                                     uint controls, uint activeControls )
{
    QWindowsStyle::drawScrollBarControls( p, sb, sliderStart, controls, activeControls );
}
