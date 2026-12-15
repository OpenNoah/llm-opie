/*
 * NMStyle -- see nmstyle.h.
 *
 * RE: the vendor's NoMobile drawing (drawScrollBarControls alone is 5976 bytes) is not
 * reconstructed. The overrides here forward to QWindowsStyle, so the class has the vendor's
 * export names and the QStyle slots the vendor's widgets call; the look is the Qt default.
 * Metrics that the vendor returns as constants are returned as constants (see below).
 */
#include "nmstyle.h"

#include <qpainter.h>
#include <qpushbutton.h>
#include <qtoolbutton.h>
#include <qtabbar.h>
#include <qscrollbar.h>
#include <qpalette.h>

NMStyle::NMStyle()
    : QWindowsStyle()
{
}

NMStyle::~NMStyle()
{
}

int NMStyle::buttonMargin() const
{
    return 0;
}

QRect NMStyle::buttonRect( int x, int y, int w, int h )
{
    return QRect( x, y, w, h );
}

QRect NMStyle::comboButtonFocusRect( int x, int y, int w, int h )
{
    return QRect( x, y, w, h );
}

QRect NMStyle::comboButtonRect( int x, int y, int w, int h )
{
    return QRect( x, y, w, h );
}

int NMStyle::defaultFrameWidth() const
{
    return 1;
}

void NMStyle::drawBevelButton( QPainter *p, int x, int y, int w, int h,
                               const QColorGroup &cg, bool sunken, const QBrush *fill )
{
    QWindowsStyle::drawButton( p, x, y, w, h, cg, sunken, fill );
}

void NMStyle::drawButtonMask( QPainter *p, int x, int y, int w, int h )
{
    QWindowsStyle::drawButtonMask( p, x, y, w, h );
}

void NMStyle::drawButton( QPainter *p, int x, int y, int w, int h, const QColorGroup &cg,
                          bool sunken, const QBrush *fill )
{
    QWindowsStyle::drawButton( p, x, y, w, h, cg, sunken, fill );
}

void NMStyle::drawComboButton( QPainter *p, int x, int y, int w, int h, const QColorGroup &cg,
                               bool sunken, bool editable, bool enabled, const QBrush *fill )
{
    QWindowsStyle::drawComboButton( p, x, y, w, h, cg, sunken, editable, enabled, fill );
}

void NMStyle::drawExclusiveIndicator( QPainter *p, int x, int y, int w, int h,
                                      const QColorGroup &cg, bool on, bool down, bool enabled )
{
    QWindowsStyle::drawExclusiveIndicator( p, x, y, w, h, cg, on, down, enabled );
}

void NMStyle::drawFocusRect( QPainter *p, const QRect &r, const QColorGroup &cg,
                             const QColor *bg, bool atBorder )
{
    QWindowsStyle::drawFocusRect( p, r, cg, bg, atBorder );
}

void NMStyle::drawIndicator( QPainter *p, int x, int y, int w, int h, const QColorGroup &cg,
                             int state, bool down, bool enabled )
{
    QWindowsStyle::drawIndicator( p, x, y, w, h, cg, state, down, enabled );
}

void NMStyle::drawPanel( QPainter *p, int x, int y, int w, int h, const QColorGroup &cg,
                         bool sunken, int lw, const QBrush *fill )
{
    QWindowsStyle::drawPanel( p, x, y, w, h, cg, sunken, lw, fill );
}

void NMStyle::drawPopupMenuItem( QPainter *p, bool checkable, int maxpmw, int tab,
                                 QMenuItem *mi, const QPalette &pal, bool act, bool enabled,
                                 int x, int y, int w, int h )
{
    QWindowsStyle::drawPopupMenuItem( p, checkable, maxpmw, tab, mi, pal, act, enabled,
                                      x, y, w, h );
}

void NMStyle::drawPopupPanelMask( QPainter *, int, int, int, int, bool )
{
}

void NMStyle::drawPopupPanelMask( QRegion &, int, int, int, int, bool )
{
}

void NMStyle::drawPopupPanel( QPainter *p, int x, int y, int w, int h, const QColorGroup &cg,
                              int lw, const QBrush *fill )
{
    QWindowsStyle::drawPanel( p, x, y, w, h, cg, FALSE, lw, fill );
}

void NMStyle::drawPushButtonLabel( QPushButton *btn, QPainter *p )
{
    QWindowsStyle::drawPushButtonLabel( btn, p );
}

void NMStyle::drawPushButtonMask( QPushButton *, QPainter * )
{
    // RE open item: the vendor draws the rounded mask of the button; not reconstructed.
}

void NMStyle::drawPushButton( QPushButton *btn, QPainter *p )
{
    QWindowsStyle::drawPushButton( btn, p );
}

void NMStyle::drawRiffles( QPainter *, int, int, int, int, const QColorGroup &, bool )
{
}

void NMStyle::drawScrollBarControls( QPainter *p, const QScrollBar *sb, int sliderStart,
                                     uint controls, uint activeControls )
{
    QWindowsStyle::drawScrollBarControls( p, sb, sliderStart, controls, activeControls );
}

void NMStyle::drawSliderGrooveMask( QPainter *p, int x, int y, int w, int h,
                                    const QColorGroup &cg, int lw, Qt::Orientation o )
{
    QWindowsStyle::drawSliderGroove( p, x, y, w, h, cg, lw, o );
}

void NMStyle::drawSliderMask( QPainter *p, int x, int y, int w, int h, Qt::Orientation o,
                              bool tick, bool active )
{
    QWindowsStyle::drawSliderMask( p, x, y, w, h, o, tick, active );
}

void NMStyle::drawSlider( QPainter *p, int x, int y, int w, int h, const QColorGroup &cg,
                          Qt::Orientation o, bool tick, bool active )
{
    QWindowsStyle::drawSlider( p, x, y, w, h, cg, o, tick, active );
}

void NMStyle::drawTabMask( QPainter *p, const QTabBar *tb, QTab *tab, bool selected )
{
    QWindowsStyle::drawTabMask( p, tb, tab, selected );
}

void NMStyle::drawTab( QPainter *p, const QTabBar *tb, QTab *tab, bool selected )
{
    QWindowsStyle::drawTab( p, tb, tab, selected );
}

void NMStyle::drawToolButton( QToolButton *btn, QPainter *p )
{
    QWindowsStyle::drawToolButton( btn, p );
}

int NMStyle::extraPopupMenuItemWidth( bool checkable, int maxpmw, QMenuItem *mi,
                                      const QFontMetrics &fm )
{
    return QWindowsStyle::extraPopupMenuItemWidth( checkable, maxpmw, mi, fm );
}

void NMStyle::getButtonShift( int &dx, int &dy )
{
    dx = 0;
    dy = 0;
}

int NMStyle::menuButtonIndicatorWidth( int h )
{
    return QWindowsStyle::menuButtonIndicatorWidth( h );
}

void NMStyle::polish( QPalette &pal )
{
    QWindowsStyle::polish( pal );
}

void NMStyle::polish( QWidget *w )
{
    QWindowsStyle::polish( w );
}

int NMStyle::popupMenuItemHeight( bool checkable, QMenuItem *mi, const QFontMetrics &fm )
{
    return QWindowsStyle::popupMenuItemHeight( checkable, mi, fm );
}

int NMStyle::popupPanelFrameWidth()
{
    return 1;
}

QRect NMStyle::pushButtonContentsRect( QPushButton *btn )
{
    return QWindowsStyle::pushButtonContentsRect( btn );
}

int NMStyle::scrollBarExtent() const
{
    return 16;  // RE: the vendor's scroll bar extent (constant in this build; approximate)
}

void NMStyle::scrollBarMetrics( const QScrollBar *sb, int &a, int &b, int &c, int &d )
{
    QWindowsStyle::scrollBarMetrics( sb, a, b, c, d );
}

int NMStyle::sliderLength() const
{
    return QWindowsStyle::sliderLength();
}

void NMStyle::tabbarMetrics( const QTabBar *tb, int &a, int &b, int &c )
{
    QWindowsStyle::tabbarMetrics( tb, a, b, c );
}

void NMStyle::unPolish( QWidget *w )
{
    QWindowsStyle::unPolish( w );
}

