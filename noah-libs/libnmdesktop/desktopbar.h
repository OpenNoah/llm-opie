/*
 * libnmdesktop -- DesktopBar: the 320x24 status bar at the top of the desktop (application
 * list button, status icons, clock, battery). Reconstructed from the vendor plugin
 * (notes 42); sizeof 272 on the vendor ABI.
 */
#ifndef DESKTOPBAR_H
#define DESKTOPBAR_H

#include <qwidget.h>
#include <qimage.h>
#include <qpixmap.h>
#include <qstring.h>
// (these includes are not all used here: they reproduce the vendor's local-constant
// numbering in the moc object, notes 42)
#include <qdatetime.h>
#include <qtimer.h>
#include <stdio.h>

class QPainter;
class QTimer;

// Loads a picture: name is a file, else a picture of pics/np1000/system/tray/ (without ".png").
QImage dbLoadImage( const QString &name );
QPixmap dbLoadPixmap( const QString &name );

class DesktopBar : public QWidget
{
    Q_OBJECT
public:
    DesktopBar( QWidget *parent = 0, const char *name = 0 );
    ~DesktopBar();

    void redraw( int );
    void init();
    void drawTime();
    void drawBattery( QPainter *p );
    void biuldBar();
    void readTimeFormat();

public slots:
    // icon: 0..5 TRAY_ICON, 6 wifi, 7 battery level, 8 time format changed
    void setStatusIcon( int icon, int status );
    void setAppListIcon( int show );
    void redrawAll();

private slots:
    void updateDateTime();
    void resetTime();

signals:
    void clickStatusIcon( int icon, int status = 0 );
    void clickAppListIcon();

protected:
    void mousePressEvent( QMouseEvent * );
    void mouseReleaseEvent( QMouseEvent * );
    void paintEvent( QPaintEvent * );
    void resizeEvent( QResizeEvent * );

public:
    QImage *pTrayImg[9];                    // 156 status icons (7 battery, 8 unused)
    QTimer *pTimer;                         // 192 clock, 1 s
    QPixmap *pBgPix;                        // 196 background + menu tab
    QPixmap *pBufPix;                       // 200 double buffer for paintEvent
    QImage taskImg;                         // 204 application list button
    QPixmap barPix;                         // 208 background + icons
    QString strTime;                        // 224
    bool bAmPm;                             // 228 12-hour clock
    int iStatus[9];                         // 232 setStatusIcon's status per icon
    int iAppList;                           // 268 show the application list button
};

#endif // DESKTOPBAR_H
