/*
 * libnmdesktop -- NSDIconAreaView: the desktop's icon area (251x216, right of the tab
 * wheel). One page of up to 12 icons per desktop tab; pages scroll vertically (drag or
 * slotShowIA), a long press makes the icons wobble so that they can be dragged to another
 * cell. Reconstructed from the vendor plugin (notes 42); sizeof 388 on the vendor ABI.
 */
#ifndef NSDICONAREAVIEW_H
#define NSDICONAREAVIEW_H

#include <qwidget.h>
#include <qlist.h>
#include <qstring.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qtimer.h>
#include <qdatetime.h>
#include <qpe/applnk.h>
#include <vector>
// (these includes are not all used here: they reproduce the vendor's local-constant
// numbering in the moc object, notes 42)
#include <iostream>
#include <qtextstream.h>
#include <qpe/resource.h>

#include "nsdiconareaviewitem.h"

#define NSD_ICONTOTAL 12        // cells of a page (3 rows of 4)
#define NSD_IA_W 251
#define NSD_IA_H 216            // one page; the page buffers are 3 pages high

class NSDIconAreaView : public QWidget
{
    Q_OBJECT
public:
    // A cell's top-left corner.
    struct T_DIconCurxy
    {
        int x;
        int y;
    };
    // An icon's per-step move while it slides to its new cell.
    struct T_AutoDIconCurxy
    {
        int x;
        int y;
    };
    // A desktop tab's icons.
    struct T_DPage
    {
        QString name;                       // the tab (NSDTabView's item id)
        QList<NSDIconAreaViewItem> list;
    };
    // When and where a page drag was (getMoveRate: the flick speed).
    struct T_DPgMoveIT
    {
        QTime t;
        int iPos;
    };

    NSDIconAreaView( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~NSDIconAreaView();

    void addItem( const QString &id, const AppLnk *app );
    void resetDesktopBg();
    void clickIcon( int pg );
    void stopIconAllActive();
    void IAMoveFinish();
    int getMoveRate( T_DPgMoveIT start, T_DPgMoveIT end );
    void setToMoveDownPg();
    void setToMoveUpPg();
    void moveReleaseIAPage( QMouseEvent *e );
    void moveReleaseIcon( QMouseEvent *e );
    void shrinkTransparentImg( QImage *img, float rate );
    void fillMoveIA( QPainter &p );
    void pg_paintEvent( QPaintEvent *e );
    void drawIcons( QPainter &p );
    void icon_paintEvent( QPaintEvent *e );
    void initVariable();
    void DIconCur2iconsCurxy( int pg );
    void setBigZoomIcon( float zoom, float alpha );
    void getIAImage( int buf, int pg );
    void initPageMoveBuff();
    void startIFocusTimer();
    void icon_mouseMoveEvent( QMouseEvent *e );
    void pg_mouseMoveEvent( QMouseEvent *e );

public slots:
    void slotShowIA( const QString &id, bool bDown );
    void stopIFocusTimer();

protected slots:
    void toStartEnterIPressed();
    void toBiggerIcon();
    void toSmallerIcon();
    void showFocusIcon();
    void toIconWabbleFun();
    void wabbleIcons();
    void iconMovingActive();
    void IAMoveActive();

signals:
    void tabChange( const QString & );
    void showSubWindow( const QString & );
    void focuseIn();
    void focuseOut();

protected:
    void mousePressEvent( QMouseEvent * );
    void mouseReleaseEvent( QMouseEvent * );
    void mouseMoveEvent( QMouseEvent * );
    void keyPressEvent( QKeyEvent * );
    void focusInEvent( QFocusEvent * );
    void focusOutEvent( QFocusEvent * );
    void paintEvent( QPaintEvent * );

public:
    std::vector<T_DIconCurxy> iconsCurxy;   // 156 cell positions while wobbling / moving
    std::vector<T_AutoDIconCurxy> autoMove; // 168 per-step moves of the sliding icons
    int iMoveSteps;                         // 180 steps left of the slide
    QList<T_DPage> pageList;                // 184
    int iCurPage;                           // 216
    QPixmap *pPgPix[3];                     // 220 previous, current and next page
    int iPgMove;                            // 232 scroll position in pPgPix (216: current)
    int iPgMoveEnd;                         // 236 where the scroll stops
    int iPressX;                            // 240
    int iPressY;                            // 244
    int iLastX;                             // 248 last mouse move
    int iLastY;                             // 252
    int iReleaseX;                          // 256
    int iReleaseY;                          // 260
    std::vector<int> iFocusList;            // 264 focused cell per page (-1 none)
    int iMoveFrom;                          // 276 the dragged icon's old cell
    int iMoveTo;                            // 280 and its new cell
    int iPgStep;                            // 284 scroll step (+-10)
    int iPgStepCount;                       // 288 scroll steps left
    int iUnused;                            // 292 (only cleared)
    QTimer *pEnterTimer;                    // 296 long press (400 ms)
    QTimer *pBiggerTimer;                   // 300 zoom the pressed icon (50 ms)
    QTimer *pSmallerTimer;                  // 304 (toSmallerIcon does nothing)
    QTimer *pFocusTimer;                    // 308 focus animation (400 ms)
    QTimer *pWabbleStartTimer;              // 312
    QTimer *pWabbleTimer;                   // 316 wobble (40 ms)
    QTimer *pIconMoveTimer;                 // 320 icon slide (50 ms)
    QTimer *pIAMoveTimer;                   // 324 page scroll (10 ms)
    bool bNeedUpdate;                       // 328 the current page's buffer is stale
    bool bShowIcon;                         // 329 paint icons (else the page buffers)
    bool bMoving;                           // 330 a drag is in progress
    bool bMoveDown;                         // 331 scroll direction
    bool bIconActive;                       // 332 the icons wobble (edit mode)
    bool bZoomDir;                          // 333 focus animation direction (true: shrinking)
    T_DPgMoveIT pressIT;                    // 336
    T_DPgMoveIT releaseIT;                  // 344
    int iZoomStep;                          // 352 focus animation step (0..5)
    QImage *pFocusImg;                      // 356 the zoomed focus icon
    T_DIconCurxy ptFocus;                   // 360 where it is drawn
    int iOffX;                              // 368 dragged icon: cell minus press position
    int iOffY;                              // 372
    QPixmap *pBgPix;                        // 376 the parent's background behind us
    QPixmap *pBufPix;                       // 380 double buffer
    QWidget *pParent;                       // 384
};

#endif // NSDICONAREAVIEW_H
