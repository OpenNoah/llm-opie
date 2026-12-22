/*
 * libnmdesktop -- NSDAnimateView, see nsdanimateview.h. Reconstructed from the vendor
 * plugin (notes 42).
 */
#include "nsdanimateview.h"

#include <qpainter.h>
#include <qfile.h>
#include <stdio.h>
#include <stdlib.h>
#include <qtopia/noahstage.h>   /* NOAH_VIEW_SCALED: host builds */

// Set by NSDIconAreaViewItem::execute() when a desktop icon launches an application:
// only then is the application's picture zoomed in (startAnimate).
bool bGDOpenApp;

// The zoom mode: 10 steps, each the picture's top-left corner (it is centred on the
// 320x240 screen). The header's mode field is not read.
static const struct {
    int iTotal;
    int iMode;
    struct { int x; int y; } pt[10];
} AFMode0 = {
    10, 1,
    { { 140, 105 }, { 130, 97 }, { 120, 90 }, { 110, 82 }, { 90, 67 },
      { 70, 52 }, { 50, 37 }, { 30, 22 }, { 10, 7 }, { 0, 0 } }
};


NSDAnimateView::~NSDAnimateView()
{
    delAnimate();
    if ( pAnimPix ) {
        delete pAnimPix;
        pAnimPix = NULL;
    }
}

void NSDAnimateView::paintOneStepAF( int step )
{
    const int *pt = &AFMode0.pt[step].x;
    int x = pt[0];
    int y = pt[1];
    iAFW = 320 - x * 2;
    iAFH = 240 - y * 2;
    iAFX = x;
    iAFY = y;
    repaint();
}

void NSDAnimateView::startAnimate( const AppLnk *app, int status )
{
    bOpenApp = bGDOpenApp;
    bGDOpenApp = false;
    setFocusPolicy( StrongFocus );
    setFocus();
    switch ( status ) {
    case 0:
        pCurApp = app;
        openNewAnimate( app );
        break;
    case 1:
        toDelAnimate();
        break;
    case 2:
        if ( pCurApp == app )
            delAnimate();
        break;
    case 3:
        delAnimate();
        break;
    default:
        puts( "error: iStatus is error!" );
        delAnimate();
        break;
    }
}

void NSDAnimateView::keyPressEvent( QKeyEvent *e )
{
    if ( !e )
        return;
    if ( e->key() == Key_Escape )
        delAnimate();
    QLabel::keyPressEvent( e );
}

void NSDAnimateView::toDelAnimate()
{
    if ( !isVisible() ) {
        delAnimate();
        return;
    }
    if ( pToDelTimer->isActive() )
        pToDelTimer->stop();
    pToDelTimer->start( 300, TRUE );
}

void NSDAnimateView::get_APPic( const AppLnk *app )
{
    if ( !app )
        return;
    QString strFN = getAPPicFN( app );
    if ( pAnimPix ) {
        delete pAnimPix;
        pAnimPix = NULL;
    }
    if ( !strFN.isNull() ) {
        pAnimPix = new QPixmap( strFN );
        if ( pAnimPix && pAnimPix->isNull() ) {
            delete pAnimPix;
            pAnimPix = NULL;
        }
    }
}

void NSDAnimateView::delAnimate()
{
    if ( pShowTimer->isActive() )
        pShowTimer->stop();
    if ( pDelTimer->isActive() )
        pDelTimer->stop();
    if ( pToDelTimer->isActive() )
        pToDelTimer->stop();
    if ( pStartingTimer->isActive() )
        pStartingTimer->stop();
    if ( isVisible() )
        hide();
}

void NSDAnimateView::paintEvent( QPaintEvent *e )
{
    if ( pAnimPix ) {
        if ( !pAnimPix->isNull() )
            bitBlt( this, iAFX, iAFY, pAnimPix, iAFX, iAFY, iAFW, iAFH );
    } else if ( pStartPix && !pStartPix->isNull() ) {
        bitBlt( this, 144, 104, pStartPix, 0, 0, 32, 32 );
    }
    QLabel::paintEvent( e );
}

NSDAnimateView::NSDAnimateView( QWidget *parent, const char *name, WFlags f )
    : QLabel( parent, name, f | WStyle_Customize )
{
    pAnimPix = NULL;
    pStartPix = NULL;
    setBackgroundMode( NoBackground );
    setFixedSize( 320, 240 );
    NOAH_VIEW_SCALED(this)
    iAFTotal = 0;
    iAFStep = 0;
    iAFX = 0;
    iAFY = 0;
    iAFW = 0;
    iAFH = 0;
    pShowTimer = new QTimer( this );
    connect( pShowTimer, SIGNAL( timeout() ), this, SLOT( showAnimate() ) );
    pDelTimer = new QTimer( this );
    connect( pDelTimer, SIGNAL( timeout() ), this, SLOT( delAnimate() ) );
    pToDelTimer = new QTimer( this );
    connect( pToDelTimer, SIGNAL( timeout() ), this, SLOT( delAnimate() ) );
    pStartingTimer = new QTimer( this );
    connect( pStartingTimer, SIGNAL( timeout() ), this, SLOT( showStartingAnimate() ) );
}

void NSDAnimateView::openNewAnimate( const AppLnk *app )
{
    delAnimate();
    if ( !app )
        return;
    if ( !bOpenApp ) {
        if ( pAnimPix ) {
            delete pAnimPix;
            pAnimPix = NULL;
        }
        startStartingAnimate();
        return;
    }
    get_APPic( app );
    if ( pAnimPix && !pAnimPix->isNull() ) {
        iAFTotal = 10;
        iAFStep = 0;
        showAnimate();
        show();
        pShowTimer->start( 100 );
        pDelTimer->start( 20000, TRUE );
    }
}

QString NSDAnimateView::getAPPicFN( const AppLnk *app )
{
    if ( !app )
        return QString::null;
    QString strFN = QString::null;
    QString strName = app->exec() + ".png";
    strFN = QString( getenv( "OPIEDIR" ) ) + "/data/system/APWindows/" + strName;
    if ( !QFile::exists( strFN ) ) {
        QString strType = app->orgType().lower();
        if ( strType.compare( "application" ) == 0 ) {
            strFN = QString( getenv( "OPIEDIR" ) ) + "/data/system/APWindows/" + "def_animate.png";
        } else {
            strFN = QString( getenv( "OPIEDIR" ) ) + "/data/system/APWindows/" + "other_animate.png";
            if ( pAnimPix ) {
                delete pAnimPix;
                pAnimPix = NULL;
            }
            startStartingAnimate();
        }
        if ( !QFile::exists( strFN ) )
            strFN = QString::null;
    }
    return strFN;
}

void NSDAnimateView::showStartingAnimate()
{
    if ( iStartingStep >= iStartingTotal )
        iStartingStep = 0;
    QString strFmt = QString( getenv( "OPIEDIR" ) ) + "/data/system/APWindows/" + "starting%1";
    if ( pAnimPix ) {
        if ( !pAnimPix->isNull() ) {
            QPixmap pix( strFmt.arg( iStartingStep ) + ".png" );
            if ( !pix.isNull() ) {
                QPainter p( pAnimPix );
                p.drawPixmap( 144, 104, pix );
                p.end();
                repaint();
            }
        }
    } else {
        if ( pStartPix ) {
            delete pStartPix;
            pStartPix = NULL;
        }
        pStartPix = new QPixmap( strFmt.arg( iStartingStep ) + ".png" );
        repaint();
    }
    iStartingStep++;
}

void NSDAnimateView::startStartingAnimate()
{
    iStartingTotal = 6;
    iStartingStep = 0;
    pStartingTimer->start( 200 );
    pDelTimer->start( 20000, TRUE );
    showStartingAnimate();
    show();
}

void NSDAnimateView::showAnimate()
{
    if ( iAFStep < iAFTotal ) {
        paintOneStepAF( iAFStep );
        iAFStep++;
    } else {
        pShowTimer->stop();
        startStartingAnimate();
    }
}
