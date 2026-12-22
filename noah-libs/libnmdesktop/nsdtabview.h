/*
 * libnmdesktop -- NSDTabView: the page wheel at the left of the desktop. A 61x203 strip of
 * page captions (wheeltext.png, 7 rows of 29 pixels) scrolls endlessly behind a fixed
 * selection frame; dragging or tapping a row turns the wheel, a click sound plays as each
 * row passes and tabChange() names the page that ends up in the frame. Reconstructed from
 * the vendor plugin (notes 42); sizeof 288 on the vendor ABI.
 */
#ifndef NSDTABVIEW_H
#define NSDTABVIEW_H

#include <qwidget.h>
#include <qlist.h>
#include <qimage.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <qdatetime.h>
#include <qstring.h>

#include "nsdtabviewitem.h"

class QPainter;

class NSDTabView : public QWidget
{
    Q_OBJECT
public:
    NSDTabView( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~NSDTabView();

    void insertTab( const QString &name, const QPixmap &pix, const QString &text );
    void resetDesktopBg();
    void set2ParentBgPix();
    void initVariable();
    void getWheelImage();
    void fillWheelArea( QPainter &p );
    void playSound();
    int getCurPlayItem();
    void adjustiWheelMoveEnd();
    void iWheelMoveEnd2CurItem();
    void WAMousePressRelease();
    void WAMouseMoveRelease();

public slots:
    void slotShowWA( const QString &name );
    void initPlaySound();
    void DestroyPlaySound();

protected slots:
    void WMovingActive();

signals:
    void tabChange( const QString &name, bool down );
    void mousePress();

protected:
    void mousePressEvent( QMouseEvent * );
    void mouseReleaseEvent( QMouseEvent * );
    void mouseMoveEvent( QMouseEvent * );
    void keyPressEvent( QKeyEvent * );
    void paintEvent( QPaintEvent * );

public:
    QList<NSDTabViewItem> tabList;          // 156 auto-delete
    int iCurItem;                           // 188 tabList index in the selection frame
    QImage selImg;                          // 192 the selection frame (69x46)
    QPixmap wheelPix;                       // 196 the caption strip (61x203)
    int iWheelStart;                        // 212 strip row shown at the top (0..202)
    int iWheelMoveEnd;                      // 216 where the wheel stops
    QTime pressT;                           // 220 start of the current drag direction
    QTime releaseT;                         // 224
    int iPressItem;                         // 228 row tapped (0..6, 3 = the frame)
    int iPressX;                            // 232
    int iPressY;                            // 236
    int iLastX;                             // 240
    int iLastY;                             // 244
    int iReleaseX;                          // 248
    int iReleaseY;                          // 252
    int iWStep;                             // 256 +-5 pixels per WMovingActive
    int iWStepCount;                        // 260 steps left
    int iTimerInterval;                     // 264 (set, never read)
    QTimer *pWMoveTimer;                    // 268 wheel animation (10 ms)
    bool bNeedWheelImg;                     // 272 rebuild wheelPix on the next paint
    bool bMoving;                           // 273 dragging
    bool bMoveDown;                         // 274 the wheel turns down
    bool bPressed;                          // 275 the press started on the wheel
    bool bSoundFileExist;                   // 276 IPhone.wav exists
    QTimer *pSoundTimer;                    // 280 close the sound device 2 s after a turn
    QWidget *pParent;                       // 284 whose background the wheel shows
};

#endif // NSDTABVIEW_H
