/*
 * libnmdesktop -- NSDSubIconAreaView / NSDTaskIconAreaView, see nsdsubiconareaview.h.
 * Reconstructed from the vendor plugin (notes 42).
 */
#include "nsdsubiconareaview.h"

#include <qpainter.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Cell positions of the sub-menu grid (3 rows of 4) and of the task grid (2 rows of 4).
static const T_SIconCurxy DIconCur[NSD_SUBICON_MAX] = {
    { 32, 3 }, { 97, 3 }, { 162, 3 }, { 227, 3 },
    { 32, 75 }, { 97, 75 }, { 162, 75 }, { 227, 75 },
    { 32, 147 }, { 97, 147 }, { 162, 147 }, { 227, 147 }
};
static const T_SIconCurxy DTIconCur[8] = {
    { 15, 8 }, { 77, 8 }, { 139, 8 }, { 201, 8 },
    { 15, 80 }, { 77, 80 }, { 139, 80 }, { 201, 80 }
};

// The focus animation: { alpha, zoom } per step.
static const struct { float alpha; float zoom; } DFIconZoom[6] = {
    { 1.0, 1.0 }, { 0.9, 1.05 }, { 0.8, 1.09 }, { 0.7, 1.12 }, { 0.6, 1.15 }, { 0.5, 1.18 }
};

#define ICON_W 60
#define ICON_H 66


void NSDSubIconAreaView::initVariable()
{
    list.setAutoDelete( TRUE );
    list.clear();
    iStart = 0;
    iFocus = 0;
    if ( pArrow_Dn ) {
        delete pArrow_Dn;
        pArrow_Dn = NULL;
    }
    if ( pArrow_Up ) {
        delete pArrow_Up;
        pArrow_Up = NULL;
    }
    pArrow_Dn = new QPixmap( QString( getenv( "OPIEDIR" ) )
                             + "/pics/np1000.bak/system/background/image33.png" );
    pArrow_Up = new QPixmap( QString( getenv( "OPIEDIR" ) )
                             + "/pics/np1000.bak/system/background/image37.png" );
    iZoomStep = 0;
    if ( pFocusImg ) {
        delete pFocusImg;
        pFocusImg = NULL;
    }
    bZoomDir = false;
    ptFocus = iconCur[iFocus];
}

void NSDSubIconAreaView::keyPressEvent( QKeyEvent *e )
{
    int n = list.count() - iStart;
    if ( n > iIconMax )
        n = iIconMax;
    switch ( e->key() ) {
    case Key_Return:
    case Key_Enter:
        if ( pFocusTimer->isActive() ) {
            update();
            clickIcon( iFocus + iStart );
        }
        break;
    case Key_Next:
        setNextPage();
        update();
        break;
    case Key_Down:
        pFocusTimer->stop();
        if ( iFocus >= 0 && iFocus < n - 1 ) {
            iFocus += 4;
            if ( iFocus >= n )
                iFocus = n - 1;
        } else {
            iFocus = 0;
        }
        startIFocusTimer();
        break;
    case Key_Right:
        pFocusTimer->stop();
        iFocus++;
        if ( iFocus < 0 || iFocus >= n )
            iFocus = 0;
        startIFocusTimer();
        break;
    case Key_Up:
        pFocusTimer->stop();
        if ( iFocus >= 0 && iFocus < n ) {
            if ( iFocus == 0 ) {
                iFocus = n - 1;
            } else {
                iFocus -= 4;
                if ( iFocus < 0 )
                    iFocus = 0;
            }
        } else {
            iFocus = 0;
        }
        startIFocusTimer();
        break;
    case Key_Left:
        pFocusTimer->stop();
        iFocus--;
        if ( iFocus < 0 || iFocus >= n )
            iFocus = n - 1;
        startIFocusTimer();
        break;
    case Key_Prior:
        setPrePage();
        update();
        break;
    }
    QWidget::keyPressEvent( e );
}

NSDSubIconAreaView::NSDSubIconAreaView( QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f )
{
    pParent = parent;
    pArrow_Dn = NULL;
    pArrow_Up = NULL;
    pFocusImg = NULL;
    set2ParentBgPix();
    initStaticData();
    initVariable();
    pFocusTimer = new QTimer( this );
    connect( pFocusTimer, SIGNAL( timeout() ), this, SLOT( showFocusIcon() ) );
}

NSDTaskIconAreaView::NSDTaskIconAreaView( QWidget *parent, const char *name, WFlags f )
    : NSDSubIconAreaView( parent, name, f )
{
    initStaticData();
    setIFocusNo( -1 );
}

int NSDSubIconAreaView::pos2iconOff( QPoint &pt )
{
    int x = pt.x();
    int y = pt.y();
    int n = list.count() - iStart;
    if ( n > iIconMax )
        n = iIconMax;
    int iRet = -1;
    for ( int i = 0; i < n; i++ ) {
        if ( x >= iconCur[i].x && x <= iconCur[i].x + ICON_W
             && y >= iconCur[i].y && y <= iconCur[i].y + ICON_H ) {
            iRet = i;
            break;
        }
    }
    return iRet;
}

void NSDSubIconAreaView::mousePressEvent( QMouseEvent *e )
{
    QPoint pt = e->pos();
    int i = pos2iconOff( pt );
    if ( i >= 0 && i < iIconMax ) {
        setFocusIcon( i );
        update();
        startIFocusTimer();
    }
    QWidget::mousePressEvent( e );
}

void NSDSubIconAreaView::addItem( const QString &id, const AppLnk *app )
{
    if ( strId.isNull() ) {
        clear();
        initVariable();
        strId = id;
        setFocusIcon( -1 );
    } else if ( strId != id ) {
        puts( "error: SubMenu ID error!" );
        return;
    }
    if ( app )
        list.append( new NSDIconAreaViewItem( app ) );
}

// state 1: the application started (appended); 0: it ended (removed).
void NSDTaskIconAreaView::setTask( const AppLnk &app, int state )
{
    int n = list.count();
    int i;
    for ( i = 0; i < n; i++ ) {
        if ( list.at( i )->pApp == &app )
            break;
    }
    if ( i == n ) {
        if ( state == 1 ) {
            list.append( new NSDIconAreaViewItem( &app ) );
            if ( n == 0 ) {
                iStart = 0;
                setIFocusNo( -1 );
                setAppListIcon( 1 );
            }
        } else {
            puts( "error: not found the app in applist" );
        }
        return;
    }
    if ( state != 0 )
        return;
    list.remove( i );
    n--;
    if ( n == 0 )
        setAppListIcon( 0 );
    if ( iStart >= n ) {
        iStart -= iIconMax;
        if ( iStart < 0 )
            iStart = 0;
        setIFocusNo( -1 );
    }
    if ( isVisible() )
        update();
}

void NSDSubIconAreaView::mouseReleaseEvent( QMouseEvent *e )
{
    QPoint pt = e->pos();
    int x = pt.x();
    int y = pt.y();
    int i = pos2iconOff( pt );
    if ( i >= 0 && i < iIconMax ) {
        setFocusIcon( i );
        update();
        clickIcon( i + iStart );
    } else {
        int iIconTotal = list.count();
        if ( x >= ptArrowUp.x && x <= ptArrowUp.x + 18 && y >= ptArrowUp.y
             && y <= ptArrowUp.y + 24 && iStart > 0 )
            setPrePage();
        else if ( x >= ptArrowDn.x && x <= ptArrowDn.x + 18 && y >= ptArrowDn.y
                  && y <= ptArrowDn.y + 24 && iStart + iIconMax < iIconTotal )
            setNextPage();
        else
            iFocus = -1;
        update();
        stopIFocusTimer();
    }
    QWidget::mouseReleaseEvent( e );
}

void NSDSubIconAreaView::initStaticData()
{
    iIconMax = NSD_SUBICON_MAX;
    for ( int i = 0; i < NSD_SUBICON_MAX; i++ ) {
        iconCur[i].x = DIconCur[i].x;
        iconCur[i].y = DIconCur[i].y;
    }
    ptArrowUp.x = 300;
    ptArrowUp.y = 5;
    ptArrowDn.x = 300;
    ptArrowDn.y = 187;
}

void NSDSubIconAreaView::setPrePage()
{
    if ( iStart > 0 ) {
        iStart -= iIconMax;
        if ( iStart < 0 )
            iStart = 0;
        setFocusIcon( -1 );
    }
}

void NSDSubIconAreaView::clear()
{
    strId = QString::null;
    list.clear();
    if ( pArrow_Dn ) {
        delete pArrow_Dn;
        pArrow_Dn = NULL;
    }
    if ( pArrow_Up ) {
        delete pArrow_Up;
        pArrow_Up = NULL;
    }
    if ( pFocusImg ) {
        delete pFocusImg;
        pFocusImg = NULL;
    }
}

void NSDSubIconAreaView::setBigZoomIcon( float zoom, float alpha )
{
    int w = (int)( zoom * ICON_W );
    int h = (int)( zoom * ICON_H );
    if ( pFocusImg ) {
        delete pFocusImg;
        pFocusImg = NULL;
    }
    pFocusImg = new QImage( w, h, 32, 0, QImage::IgnoreEndian );
    NSDIconAreaViewItem *item = list.at( iFocus + iStart );
    if ( item ) {
        memcpy( pFocusImg->bits(), item->img.smoothScale( w, h ).bits(), w * 4 * h );
        shrinkTransparentImg( pFocusImg, alpha );
    } else {
        puts( "error:NULL==icontItem!!!!!!" );
    }
    ptFocus.x = iconCur[iFocus].x - (int)( ( zoom - 1 ) * ICON_W / 2 );
    ptFocus.y = iconCur[iFocus].y - (int)( ( zoom - 1 ) * ICON_H / 2 );
}

void NSDSubIconAreaView::setNextPage()
{
    if ( iStart + iIconMax < (int)list.count() ) {
        iStart += iIconMax;
        setFocusIcon( -1 );
    }
}

#ifdef NOAH_HOST_PORT
// The desktop's pictures have the name painted into their last lines. One of
// another device (recite's four, of the np1380) has none: the program's name
// is written there.
static void drawName( QPainter &p, int x, int y, const NSDIconAreaViewItem *item )
{
    const QImage &img = item->img;
    if ( !item->pApp || img.isNull() || img.depth() != 32 || img.width() != ICON_W
         || img.height() != ICON_H )
        return;
    for ( int l = ICON_H - 10; l < ICON_H; l++ ) {
        const QRgb *line = (const QRgb *)img.scanLine( l );
        for ( int i = 0; i < ICON_W; i++ )
            if ( qAlpha( line[i] ) )
                return;
    }
    QFont f( p.font() );
    f.setPixelSize( 12 );
    p.save();
    p.setFont( f );
    p.setPen( Qt::white );
    p.drawText( x - 2, y + ICON_H - 13, ICON_W + 4, 14, Qt::AlignCenter, item->pApp->name() );
    p.restore();
}
#endif

void NSDSubIconAreaView::drawIcons( QPainter &p, int start )
{
    int iIconTotal = list.count();
    if ( 0 == iIconTotal || start >= iIconTotal ) {
        puts( "(0==iIconTotal)||(iStart>=iIconTotal)" );
        return;
    }
    int n = iIconTotal - start;
    if ( n > iIconMax )
        n = iIconMax;
    for ( int i = 0; i < n; i++ ) {
        if ( i != iFocus ) {
            QPoint pt( iconCur[i].x, iconCur[i].y );
            p.drawImage( pt.x(), pt.y(), list.at( start + i )->img );
        }
#ifdef NOAH_HOST_PORT
        drawName( p, iconCur[i].x, iconCur[i].y, list.at( start + i ) );
#endif
    }
    if ( start > 0 ) {
        if ( NULL == pArrow_Up ) {
            pArrow_Up = new QPixmap( QString( getenv( "OPIEDIR" ) )
                                     + "/pics/np1000.bak/system/background/image37.png" );
        }
        if ( NULL != pArrow_Up ) {
            if ( pArrow_Up->isNull() )
                puts( "error: NSDSubIconAreaView::drawIcons; 'pArrow_Up->isNull()'" );
            else
                p.drawPixmap( ptArrowUp.x, ptArrowUp.y, *pArrow_Up );
        } else {
            puts( "error: NSDSubIconAreaView::drawIcons; 'NULL==pArrow_Up'" );
        }
    }
    if ( start + iIconMax < iIconTotal ) {
        if ( NULL == pArrow_Dn ) {
            pArrow_Dn = new QPixmap( QString( getenv( "OPIEDIR" ) )
                                     + "/pics/np1000.bak/system/background/image33.png" );
        }
        if ( NULL != pArrow_Dn ) {
            if ( pArrow_Dn->isNull() )
                puts( "error: NSDSubIconAreaView::drawIcons; 'pArrow_Dn->isNull()'" );
            else
                p.drawPixmap( ptArrowDn.x, ptArrowDn.y, *pArrow_Dn );
        } else {
            puts( "error: NSDSubIconAreaView::drawIcons; 'NULL==pArrow_Dn'" );
        }
    }
    if ( iFocus >= 0 && iFocus < n ) {
        int x, y;
        QImage *img;
        if ( pFocusTimer->isActive() && pFocusImg ) {
            x = ptFocus.x;
            y = ptFocus.y;
            img = pFocusImg;
        } else {
            x = iconCur[iFocus].x;
            y = iconCur[iFocus].y;
            img = &list.at( start + iFocus )->img;
        }
        p.drawImage( x, y, *img );
    }
}

const AppLnk *NSDTaskIconAreaView::getApp( int n )
{
    if ( n >= 0 && n < list.count() ) {
        NSDIconAreaViewItem *item = list.at( n );
        if ( item )
            return item->pApp;
    }
    return NULL;
}

NSDTaskIconAreaView::~NSDTaskIconAreaView()
{
    clear();
}

int NSDTaskIconAreaView::getIFocusNo()
{
    int n = list.count();
    if ( iFocusNo < 0 || iStart < 0 || iStart >= n )
        return -1;
    int iRet = iFocusNo + iStart;
    if ( iRet >= n )
        return -1;
    return iRet;
}

void NSDTaskIconAreaView::keyPressEvent( QKeyEvent *e )
{
    NSDSubIconAreaView::keyPressEvent( e );
    switch ( e->key() ) {
    case Key_Left:
    case Key_Up:
    case Key_Right:
    case Key_Down:
        setIFocusNo( iFocus );
        break;
    }
}

void NSDSubIconAreaView::paintEvent( QPaintEvent *e )
{
    QRect r = e->rect();
    QPixmap pix( r.size() );
    pix.fill( this, r.x(), r.y() );
    QPainter p( &pix );
    p.translate( -r.x(), -r.y() );
    drawIcons( p, iStart );
    p.end();
    bitBlt( this, r.x(), r.y(), &pix );
}

void NSDSubIconAreaView::stopIFocusTimer()
{
    if ( pFocusTimer->isActive() ) {
        pFocusTimer->stop();
        int n = list.count();
        if ( iFocus >= 0 && n >= 0 && iFocus + iStart < n ) {
            setFocusIcon( iFocus );
            update();
        }
    }
}

void NSDSubIconAreaView::clickIcon( int n )
{
    if ( pFocusTimer->isActive() )
        pFocusTimer->stop();
    if ( n < 0 || n >= list.count() )
        return;
    NSDIconAreaViewItem *item = list.at( n );
    if ( !item ) {
        puts( "error: NULL==icontItem" );
        return;
    }
    if ( item->appType() == 1 )
        showSubWindow( item->subDir() );
    else
        item->execute();
}

void NSDSubIconAreaView::showFocusIcon()
{
    int n = list.count();
    if ( iFocus < 0 || n <= 0 || iFocus + iStart >= n )
        return;
    if ( bZoomDir ) {
        iZoomStep--;
        if ( iZoomStep < 0 ) {
            bZoomDir = false;
            iZoomStep = 0;
        }
    } else {
        iZoomStep++;
        if ( iZoomStep >= 6 ) {
            iZoomStep = 5;
            bZoomDir = true;
        }
    }
    setBigZoomIcon( DFIconZoom[iZoomStep].zoom, DFIconZoom[iZoomStep].alpha );
    repaint( FALSE );
}

void NSDTaskIconAreaView::mouseReleaseEvent( QMouseEvent *e )
{
    NSDSubIconAreaView::mouseReleaseEvent( e );
    if ( iFocus != iFocusNo )
        setIFocusNo( iFocus );
}

void NSDTaskIconAreaView::setIFocusNo( int no )
{
    int n = list.count();
    if ( iStart >= n )
        iStart = 0;
    if ( no >= n - iStart )
        no = -1;
    iFocusNo = no;
    if ( no < 0 )
        iFocus = -1;
}

void NSDSubIconAreaView::startIFocusTimer()
{
    if ( !pFocusTimer->isActive() ) {
        bZoomDir = false;
        iZoomStep = 0;
        pFocusTimer->start( 400 );
        showFocusIcon();
    }
}

void NSDSubIconAreaView::focusOutEvent( QFocusEvent *e )
{
    stopIFocusTimer();
    QWidget::focusOutEvent( e );
}

void NSDSubIconAreaView::setFocusIcon( int n )
{
    if ( n >= iIconMax ) {
        puts( "error: iIconMax<=n" );
        return;
    }
    iFocus = n;
    if ( n < 0 )
        return;
    iZoomStep = 0;
    if ( pFocusImg ) {
        delete pFocusImg;
        pFocusImg = NULL;
    }
    ptFocus = iconCur[iFocus];
}

void NSDSubIconAreaView::shrinkTransparentImg( QImage *img, float rate )
{
    if ( !img )
        return;
    if ( rate > 1.0 )
        rate = 1.0;
    else if ( rate < 0.0 )
        rate = 0.0;
    img->setAlphaBuffer( TRUE );
    uchar *p = img->bits();
    int n = img->numBytes();
    for ( int i = 0; i < n; i += 4, p += 4 )
        p[3] = (uint)( rate * p[3] );
}

void NSDSubIconAreaView::resetDesktopBg()
{
    set2ParentBgPix();
    repaint( FALSE );
}

NSDSubIconAreaView::~NSDSubIconAreaView()
{
    clear();
}

void NSDSubIconAreaView::set2ParentBgPix()
{
    const QPixmap *pm;
    if ( pParent && ( pm = pParent->backgroundPixmap() ) ) {
        setBackgroundOrigin( ParentOrigin );
        setBackgroundPixmap( *pm );
    } else {
        setBackgroundColor( Qt::blue );
    }
}

void NSDTaskIconAreaView::clickIcon( int n )
{
    if ( n < 0 || n >= list.count() )
        return;
    NSDIconAreaViewItem *item = list.at( n );
    if ( !item ) {
        puts( "error: NULL==icontItem" );
        return;
    }
    if ( n - iStart != iFocusNo ) {
        iFocusNo = n - iStart;
        startIFocusTimer();
        return;
    }
    if ( item->appType() == 1 )
        showSubWindow( item->subDir() );
    else
        item->execute();
    switchWindow();
}

void NSDTaskIconAreaView::initStaticData()
{
    iIconMax = 8;
    for ( int i = 0; i < 8; i++ ) {
        iconCur[i].x = DTIconCur[i].x;
        iconCur[i].y = DTIconCur[i].y;
    }
    ptArrowUp.x = 261;
    ptArrowUp.y = 5;
    ptArrowDn.x = 260;
    ptArrowDn.y = 131;
}
