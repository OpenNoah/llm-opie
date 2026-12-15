/*
 * NMStyle -- the NoMobile widget style (libnm.so.1). A QWindowsStyle subclass.
 *
 * Reconstructed from the export list of the vendor binary. The overrides cover the QStyle
 * drawing and metrics virtuals (NMPushButton::drawButtonLabel reaches drawPushButtonLabel
 * through the style pointer). The NMStyle drawing bodies are approximate: each override
 * forwards to the QWindowsStyle drawing unless the NoMobile look is known (see the sources).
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
    void drawPopupPanelMask( QPainter *, int, int, int, int, bool );
    void drawPopupPanelMask( QRegion &, int, int, int, int, bool );
    void drawPopupPanel( QPainter *, int, int, int, int, const QColorGroup &, int,
                         const QBrush * );
    void drawPushButtonLabel( QPushButton *, QPainter * );
    void drawPushButtonMask( QPushButton *, QPainter * );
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
    int scrollBarExtent() const;
    void scrollBarMetrics( const QScrollBar *, int &, int &, int &, int & );
    int sliderLength() const;
    void tabbarMetrics( const QTabBar *, int &, int &, int & );
    void unPolish( QWidget * );
};

#endif // NM_STYLE_H
