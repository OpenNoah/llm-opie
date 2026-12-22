/*
 * libnmdesktop -- NSDSubIconAreaView (the icon grid of a sub-menu window) and
 * NSDTaskIconAreaView (the same grid listing the running applications, in the task
 * manager window). Reconstructed from the vendor plugin (notes 42).
 *
 * Member offsets on the vendor ABI (MIPS o32, sizeof(QWidget) 156): the comments give
 * them; sizeof 352 / 356 (NSDSubMenuView's and NSDAppListView's operator new).
 */
#ifndef NSDSUBICONAREAVIEW_H
#define NSDSUBICONAREAVIEW_H

#include <qwidget.h>
#include <qlist.h>
#include <qstring.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qtimer.h>
#include <qpe/applnk.h>

#include "nsdiconareaviewitem.h"

// An icon cell's top-left corner (a plain struct: the position tables are const data).
struct T_SIconCurxy
{
    int x;
    int y;
};

#define NSD_SUBICON_MAX 12      // cells of the sub-menu grid (3 rows of 4)

class NSDSubIconAreaView : public QWidget
{
    Q_OBJECT
public:
    NSDSubIconAreaView( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~NSDSubIconAreaView();

    void addItem( const QString &id, const AppLnk *app );
    void clear();
    void resetDesktopBg();
    void setFocusIcon( int n );
    void setNextPage();
    void setPrePage();
    int pos2iconOff( QPoint &pt );
    void stopIFocusTimer();
    void startIFocusTimer();
    void setBigZoomIcon( float zoom, float alpha );
    void shrinkTransparentImg( QImage *img, float rate );
    void drawIcons( QPainter &p, int start );
    void set2ParentBgPix();
    void initStaticData();
    void initVariable();

public slots:
    virtual void clickIcon( int n );

protected slots:
    void showFocusIcon();

signals:
    void showSubWindow( const QString & );

protected:
    void mousePressEvent( QMouseEvent * );
    void mouseReleaseEvent( QMouseEvent * );
    void keyPressEvent( QKeyEvent * );
    void focusOutEvent( QFocusEvent * );
    void paintEvent( QPaintEvent * );

public:
    int iIconMax;                           // 156 cells per page
    T_SIconCurxy iconCur[NSD_SUBICON_MAX];  // 160 cell positions
    T_SIconCurxy ptArrowUp;                 // 256 "previous page" arrow
    T_SIconCurxy ptArrowDn;                 // 264 "next page" arrow
    QString strId;                          // 272 the sub-menu shown
    QList<NSDIconAreaViewItem> list;        // 276 (count() = iIconTotal)
    int iStart;                             // 308 first icon of the page
    int iFocus;                             // 312 focused cell (-1 none)
    QPixmap *pArrow_Dn;                     // 316 image33.png
    QPixmap *pArrow_Up;                     // 320 image37.png
    int iZoomStep;                          // 324 focus animation step (0..5)
    QImage *pFocusImg;                      // 328 the zoomed focus icon
    T_SIconCurxy ptFocus;                   // 332 where it is drawn
    bool bZoomDir;                          // 340 animation direction (true: shrinking)
    QTimer *pFocusTimer;                    // 344 400 ms focus animation
    QWidget *pParent;                       // 348 its background is ours
};

class NSDTaskIconAreaView : public NSDSubIconAreaView
{
    Q_OBJECT
public:
    NSDTaskIconAreaView( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~NSDTaskIconAreaView();

    void initStaticData();
    int getIFocusNo();
    void setIFocusNo( int no );
    const AppLnk *getApp( int n );

public slots:
    void setTask( const AppLnk &app, int state );
    void clickIcon( int n );

signals:
    void setAppListIcon( int );
    void switchWindow();

protected:
    void mouseReleaseEvent( QMouseEvent * );
    void keyPressEvent( QKeyEvent * );

public:
    int iFocusNo;                           // 352 the selected task (page relative)
};

#endif // NSDSUBICONAREAVIEW_H
