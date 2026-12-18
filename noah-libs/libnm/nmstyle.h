/*
 * NMStyle -- the NoMobile widget style (libnm.so.1). A QWindowsStyle subclass.
 *
 * Reconstructed from the export list and the vtable of the vendor binary. The overrides cover
 * the QStyle drawing and metrics virtuals (NMPushButton::drawButtonLabel reaches
 * drawPushButtonLabel through the style pointer). The vtable has three NMStyle-own virtuals
 * after the QStyle slots, in this order: drawPushButtonMask, drawPopupPanelMask(QPainter*),
 * drawPopupPanelMask(QRegion&) (vendor slots 0x110, 0x114, 0x118 from the vptr; checked with
 * readelf -r on the vendor vtable). Keep that declaration order.
 */
#ifndef NM_STYLE_H
#define NM_STYLE_H

#include <qwindowsstyle.h>

class NMStyle : public QWindowsStyle
{
public:
    NMStyle();
    ~NMStyle();

    int buttonMargin() const;
    QRect buttonRect( int, int, int, int );
    QRect comboButtonFocusRect( int, int, int, int );
    QRect comboButtonRect( int, int, int, int );
    int defaultFrameWidth() const;
    void drawBevelButton( QPainter *, int, int, int, int, const QColorGroup &, bool,
                          const QBrush * );
    void drawButtonMask( QPainter *, int, int, int, int );
    void drawButton( QPainter *, int, int, int, int, const QColorGroup &, bool,
                     const QBrush * );
    void drawComboButton( QPainter *, int, int, int, int, const QColorGroup &, bool, bool,
                          bool, const QBrush * );
    void drawExclusiveIndicator( QPainter *, int, int, int, int, const QColorGroup &, bool,
                                 bool, bool );
    void drawFocusRect( QPainter *, const QRect &, const QColorGroup &, const QColor *, bool );
    void drawIndicator( QPainter *, int, int, int, int, const QColorGroup &, int, bool,
                        bool );
    void drawPanel( QPainter *, int, int, int, int, const QColorGroup &, bool, int,
                    const QBrush * );
    void drawPopupMenuItem( QPainter *, bool, int, int, QMenuItem *, const QPalette &, bool,
                            bool, int, int, int, int );
    void drawPopupPanel( QPainter *p, int x, int y, int w, int h, const QColorGroup &cg, int,
                         const QBrush * );
    void drawPushButtonLabel( QPushButton *, QPainter * );
    void drawPushButton( QPushButton *, QPainter * );
    void drawRiffles( QPainter *, int, int, int, int, const QColorGroup &, bool );
    void drawScrollBarControls( QPainter *, const QScrollBar *, int, uint, uint );
    void drawSliderGrooveMask( QPainter *, int, int, int, int, const QColorGroup &, int,
                               Qt::Orientation );
    void drawSliderMask( QPainter *, int, int, int, int, Qt::Orientation, bool, bool );
    void drawSlider( QPainter *, int, int, int, int, const QColorGroup &, Qt::Orientation,
                     bool, bool );
    void drawTabMask( QPainter *, const QTabBar *, QTab *, bool );
    void drawTab( QPainter *, const QTabBar *, QTab *, bool );
    void drawToolButton( QToolButton *, QPainter * );
    int extraPopupMenuItemWidth( bool, int, QMenuItem *, const QFontMetrics & );
    void getButtonShift( int &, int & );
    int menuButtonIndicatorWidth( int );
    void polish( QPalette & );
    void polish( QWidget * );
    int popupMenuItemHeight( bool, QMenuItem *, const QFontMetrics & );
    int popupPanelFrameWidth();
    QRect pushButtonContentsRect( QPushButton * );
    QSize scrollBarExtent() const;   // vendor 0x21c70: QSize(22, 22) by sret (not int)
    void scrollBarMetrics( const QScrollBar *, int &, int &, int &, int & );
    int sliderLength() const;
    void tabbarMetrics( const QTabBar *, int &, int &, int & );
    void unPolish( QWidget * );

    // NMStyle-own virtuals (vendor vtable slots after the QStyle ones; keep this order).
    virtual void drawPushButtonMask( QPushButton *, QPainter * );
    virtual void drawPopupPanelMask( QPainter *, int, int, int, int, bool );
    virtual void drawPopupPanelMask( QRegion &, int, int, int, int, bool );
};

#endif // NM_STYLE_H
