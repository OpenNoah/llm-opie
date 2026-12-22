/*
 * libnmdesktop -- NSDAnimateView: the full-screen application launch animation (the
 * application's picture from data/system/APWindows/ zoomed in from the centre, then the
 * "starting" frames). Reconstructed from the vendor plugin (notes 42); sizeof 292 on the
 * vendor ABI (NSDesktop::initUI's operator new).
 */
#ifndef NSDANIMATEVIEW_H
#define NSDANIMATEVIEW_H

#include <qlabel.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <qstring.h>
#include <qpe/applnk.h>
// (these includes are not all used here: they reproduce the vendor's local-constant
// numbering in the moc object, notes 42)
#include <qimage.h>

class NSDAnimateView : public QLabel
{
    Q_OBJECT
public:
    NSDAnimateView( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~NSDAnimateView();

    // status: 0 launching, 1 launched (close shortly), 2 this application ended,
    // 3 close now
    void startAnimate( const AppLnk *app, int status );
    void openNewAnimate( const AppLnk *app );
    void get_APPic( const AppLnk *app );
    QString getAPPicFN( const AppLnk *app );
    void startStartingAnimate();
    void toDelAnimate();
    void paintOneStepAF( int step );

protected slots:
    void showAnimate();
    void delAnimate();
    void showStartingAnimate();

protected:
    void paintEvent( QPaintEvent * );
    void keyPressEvent( QKeyEvent * );

public:
    QPixmap *pAnimPix;                      // 228 the application's picture
    QPixmap *pStartPix;                     // 232 a "starting" frame (no picture)
    QTimer *pShowTimer;                     // 236 zoom steps (100 ms)
    QTimer *pDelTimer;                      // 240 give up after 20 s
    QTimer *pToDelTimer;                    // 244 close 300 ms after the launch
    QTimer *pStartingTimer;                 // 248 "starting" frames (200 ms)
    int iAFTotal;                           // 252 zoom steps
    int iAFStep;                            // 256
    int iAFX;                               // 260 the picture's rectangle
    int iAFY;                               // 264
    int iAFW;                               // 268
    int iAFH;                               // 272
    int iStartingTotal;                     // 276 "starting" frames
    int iStartingStep;                      // 280
    bool bOpenApp;                          // 284 the launch came from a desktop icon
    const AppLnk *pCurApp;                  // 288
};

#endif // NSDANIMATEVIEW_H
