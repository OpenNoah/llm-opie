/*
 * libnmdesktop -- NSDIconAreaView, see nsdiconareaview.h. Reconstructed from the vendor
 * plugin (notes 42).
 */
#include "nsdiconareaview.h"

#include <qpainter.h>
#include <qtextcodec.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Cell positions of a page (3 rows of 4).
static const NSDIconAreaView::T_DIconCurxy DIconCur[NSD_ICONTOTAL] = {
    { 3, 4 }, { 65, 4 }, { 127, 4 }, { 189, 4 },
    { 3, 76 }, { 65, 76 }, { 127, 76 }, { 189, 76 },
    { 3, 148 }, { 65, 148 }, { 127, 148 }, { 189, 148 }
};

// The focus animation: { alpha, zoom } per step.
static const struct { float alpha; float zoom; } DIFloatZoom[6] = {
    { 1.0, 1.0 }, { 0.9, 1.05 }, { 0.8, 1.09 }, { 0.7, 1.12 }, { 0.6, 1.15 }, { 0.5, 1.18 }
};

#define ICON_W 60
#define ICON_H 66

NSDIconAreaView::NSDIconAreaView( QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f )
{
    pParent = parent;
    setFixedSize( NSD_IA_W, NSD_IA_H );
    pBufPix = new QPixmap( NSD_IA_W, NSD_IA_H );
    pBgPix = new QPixmap( NSD_IA_W, NSD_IA_H );
    if ( pParent && pParent->backgroundPixmap() ) {
        setBackgroundMode( NoBackground );
        bitBlt( pBgPix, 0, 0, pParent->backgroundPixmap(), 69, 24, NSD_IA_W, NSD_IA_H );
    }
    initVariable();
    pEnterTimer = new QTimer( this );
    connect( pEnterTimer, SIGNAL( timeout() ), this, SLOT( toStartEnterIPressed() ) );
    pBiggerTimer = new QTimer( this );
    connect( pBiggerTimer, SIGNAL( timeout() ), this, SLOT( toBiggerIcon() ) );
    pSmallerTimer = new QTimer( this );
    connect( pSmallerTimer, SIGNAL( timeout() ), this, SLOT( toSmallerIcon() ) );
    pFocusTimer = new QTimer( this );
    connect( pFocusTimer, SIGNAL( timeout() ), this, SLOT( showFocusIcon() ) );
    pWabbleStartTimer = new QTimer( this );
    connect( pWabbleStartTimer, SIGNAL( timeout() ), this, SLOT( toIconWabbleFun() ) );
    pWabbleTimer = new QTimer( this );
    connect( pWabbleTimer, SIGNAL( timeout() ), this, SLOT( wabbleIcons() ) );
    pIconMoveTimer = new QTimer( this );
    connect( pIconMoveTimer, SIGNAL( timeout() ), this, SLOT( iconMovingActive() ) );
    pIAMoveTimer = new QTimer( this );
    connect( pIAMoveTimer, SIGNAL( timeout() ), this, SLOT( IAMoveActive() ) );
}

int NSDIconAreaView::getMoveRate( T_DPgMoveIT start, T_DPgMoveIT end )
{
    int s1 = start.t.second();
    int ms1 = start.t.msec();
    int p1 = start.iPos;
    int s2 = end.t.second();
    int ms2 = end.t.msec();
    int p2 = end.iPos;
    int ds = s2 - s1;
    int d = p2 - p1;
    if ( ds >= 0 && ds < 3 ) {
        if ( d < 0 )
            d = -d;
        if ( d > 0 ) {
            int dms = ( ms2 - ms1 ) + ds * 1000;
            if ( dms < 0 ) {
                puts( "error: idMSec<0" );
                return 0;
            }
            if ( dms == 0 )
                return 1000;
            return d * 100 / dms;
        }
    }
    return 0;
}

void NSDIconAreaView::stopIFocusTimer()
{
    if ( pFocusTimer->isActive() ) {
        pFocusTimer->stop();
        repaint( FALSE );
    }
}

void NSDIconAreaView::setToMoveDownPg()
{
    iPgStep = 10;
    iCurPage++;
    iPgMoveEnd = NSD_IA_H * 2;
    iPgStepCount = ( NSD_IA_H * 2 - iPgMove ) / 10;
    if ( iCurPage >= (int)pageList.count() )
        iCurPage = 0;
}

void NSDIconAreaView::setBigZoomIcon( float zoom, float alpha )
{
    int w = (int)( zoom * ICON_W );
    int h = (int)( zoom * ICON_H );
    int f = iFocusList[iCurPage];
    if ( pFocusImg ) {
        delete pFocusImg;
        pFocusImg = NULL;
    }
    pFocusImg = new QImage( w, h, 32, 0, QImage::IgnoreEndian );
    NSDIconAreaViewItem *item = pageList.at( iCurPage )->list.at( f );
    if ( item ) {
        memcpy( pFocusImg->bits(), item->img.smoothScale( w, h ).bits(), h * w * 4 );
        shrinkTransparentImg( pFocusImg, alpha );
    } else {
        printf( "error: %s 'NULL==icontItem'\n", __PRETTY_FUNCTION__ );
    }
    ptFocus.x = DIconCur[f].x - (int)( ( zoom - 1 ) * ICON_W / 2 );
    ptFocus.y = DIconCur[f].y - (int)( ( zoom - 1 ) * ICON_H / 2 );
}

void NSDIconAreaView::startIFocusTimer()
{
    if ( !pFocusTimer->isActive() ) {
        bZoomDir = false;
        iZoomStep = 0;
        pFocusTimer->start( 400 );
        showFocusIcon();
    }
}

// (&iFocusList[0])[iCurPage] here, not iFocusList[iCurPage]: the vendor's code adds base +
// index in this function (index + base everywhere else); its spelling is not known.
void NSDIconAreaView::keyPressEvent( QKeyEvent *e )
{
    if ( !e )
        return;
    if ( bIconActive || pIAMoveTimer->isActive() || bMoving ) {
        QWidget::keyPressEvent( e );
        return;
    }
    int iCurPgIconTotal = pageList.at( iCurPage )->list.count();
    if ( iCurPgIconTotal > NSD_ICONTOTAL ) {
        puts( "error: iCurPgIconTotal > ICONTOTAL" );
        iCurPgIconTotal = NSD_ICONTOTAL;
    } else if ( iCurPgIconTotal < 0 ) {
        puts( "error: iCurPgIconTotal<0" );
        iCurPgIconTotal = 0;
    }
    int n = iCurPgIconTotal;
    int pg, iPgTotal;
    switch ( e->key() ) {
    case Key_Return:
    case Key_Enter:
        if ( pFocusTimer->isActive() ) {
            stopIconAllActive();
            repaint( FALSE );
            clickIcon( iCurPage );
        }
        break;
    case Key_Left:
        pFocusTimer->stop();
        (&iFocusList[0])[iCurPage]--;
        if ( (&iFocusList[0])[iCurPage] < 0 || (&iFocusList[0])[iCurPage] >= n )
            (&iFocusList[0])[iCurPage] = n - 1;
        startIFocusTimer();
        break;
    case Key_Up:
        pFocusTimer->stop();
        if ( (&iFocusList[0])[iCurPage] >= 0 && (&iFocusList[0])[iCurPage] < n ) {
            if ( (&iFocusList[0])[iCurPage] == 0 ) {
                (&iFocusList[0])[iCurPage] = n - 1;
            } else {
                (&iFocusList[0])[iCurPage] -= 4;
                if ( (&iFocusList[0])[iCurPage] < 0 )
                    (&iFocusList[0])[iCurPage] = 0;
            }
        } else {
            (&iFocusList[0])[iCurPage] = 0;
        }
        startIFocusTimer();
        break;
    case Key_Right:
        pFocusTimer->stop();
        (&iFocusList[0])[iCurPage]++;
        if ( (&iFocusList[0])[iCurPage] < 0 || (&iFocusList[0])[iCurPage] >= n )
            (&iFocusList[0])[iCurPage] = 0;
        startIFocusTimer();
        break;
    case Key_Down:
        pFocusTimer->stop();
        if ( (&iFocusList[0])[iCurPage] >= 0 && (&iFocusList[0])[iCurPage] < n - 1 ) {
            (&iFocusList[0])[iCurPage] += 4;
            if ( (&iFocusList[0])[iCurPage] >= n )
                (&iFocusList[0])[iCurPage] = n - 1;
        } else {
            (&iFocusList[0])[iCurPage] = 0;
        }
        startIFocusTimer();
        break;
    case Key_Prior:
        iPgTotal = pageList.count();
        pg = iCurPage - 1;
        if ( pg < 0 || pg >= iPgTotal )
            pg = iPgTotal - 1;
        bMoveDown = false;
        slotShowIA( pageList.at( pg )->name, bMoveDown );
        break;
    case Key_Next:
    case Key_Menu:
        iPgTotal = pageList.count();
        pg = iCurPage + 1;
        if ( pg < 0 || pg >= iPgTotal )
            pg = 0;
        bMoveDown = true;
        slotShowIA( pageList.at( pg )->name, bMoveDown );
        break;
    }
    QWidget::keyPressEvent( e );
}

void NSDIconAreaView::clickIcon( int pg )
{
    if ( pFocusTimer->isActive() == TRUE )
        pFocusTimer->stop();
    emit focuseOut();
    int iPgTotal = pageList.count();
    if ( pg >= 0 && pg < iPgTotal ) {
        int f = iFocusList[pg];
        NSDIconAreaViewItem *item = pageList.at( pg )->list.at( f );
        if ( !item ) {
            puts( "error: NULL==icontItem" );
            return;
        }
        if ( item->appType() == 1 )
            emit showSubWindow( item->subDir() );
        else
            item->execute();
    }
}

void NSDIconAreaView::toSmallerIcon()
{
}

void NSDIconAreaView::pg_mouseMoveEvent( QMouseEvent *e )
{
    int x = e->x();
    int y = e->y();
    if ( !bMoving ) {
        if ( fabs( y - iLastY ) < 5.0 && fabs( x - iLastX ) < 5.0 )
            return;
        stopIconAllActive();
        initPageMoveBuff();
        iPgMove = NSD_IA_H;
        bMoving = true;
        bMoveDown = y - iPressY < 0;
        pressIT.t = QTime::currentTime();
        pressIT.iPos = iPgMove;
    }
    if ( y == iLastY )
        return;
    // the drag turned back: restart the flick measurement from here
    if ( ( iLastY < y && y < iPressY ) || ( iPressY < y && y < iLastY ) ) {
        if ( fabs( y - iLastY ) >= 5.0 ) {
            iPressY = iLastY;
            bMoveDown = y - iLastY < 0;
            pressIT.t = QTime::currentTime();
            pressIT.iPos = iPgMove;
        }
    }
    iPgMove = iLastY - y + iPgMove;
    if ( iPgMove < 0 )
        iPgMove = 0;
    else if ( iPgMove > NSD_IA_H * 2 )
        iPgMove = NSD_IA_H * 2;
    iLastY = y;
    repaint( FALSE );
}

NSDIconAreaView::~NSDIconAreaView()
{
    if ( pFocusImg ) {
        delete pFocusImg;
        pFocusImg = NULL;
    }
    if ( pPgPix[0] ) {
        delete pPgPix[0];
        pPgPix[0] = NULL;
    }
    if ( pPgPix[1] ) {
        delete pPgPix[1];
        pPgPix[1] = NULL;
    }
    if ( pPgPix[2] ) {
        delete pPgPix[2];
        pPgPix[2] = NULL;
    }
}

void NSDIconAreaView::initPageMoveBuff()
{
    int n = pageList.count();
    int pre = iCurPage - 1;
    if ( pre < 0 )
        pre = n - 1;
    getIAImage( 0, pre );
    getIAImage( 1, iCurPage );
    int next = iCurPage + 1;
    if ( next >= n )
        next = 0;
    getIAImage( 2, next );
}

void NSDIconAreaView::addItem( const QString &id, const AppLnk *app )
{
    int i;
    int n = pageList.count();
    for ( i = 0; i < n; i++ ) {
        if ( id == pageList.at( i )->name )
            break;
    }
    T_DPage *pPage;
    if ( i < n ) {
        pPage = pageList.at( i );
    } else {
        pPage = new T_DPage;
        pageList.append( pPage );
        pPage->name = id;
        pPage->list.setAutoDelete( TRUE );
        pPage->list.clear();
        iFocusList.push_back( -1 );
    }
    if ( app ) {
        pPage->list.append( new NSDIconAreaViewItem( app ) );
        bNeedUpdate = true;
    } else {
        // vendor: a second focus entry for the page
        iFocusList.push_back( -1 );
    }
}

void NSDIconAreaView::fillMoveIA( QPainter &p )
{
    if ( iPgMove < 0 )
        iPgMove = 0;
    else if ( iPgMove > NSD_IA_H * 2 )
        iPgMove = NSD_IA_H * 2;
    int pg = iPgMove / NSD_IA_H;
    int sh = iPgMove % NSD_IA_H;
    int h = NSD_IA_H - sh;
    if ( h > 0 && h <= NSD_IA_H ) {
        if ( pPgPix[pg]->isNull() )
            printf( "pPgPix[%d]->isNull()\n", pg );
        else
            p.drawPixmap( 0, 0, *pPgPix[pg], 0, sh, NSD_IA_W, h );
    } else {
        printf( "error: sh(up)=%d\n", h );
    }
    if ( sh > 0 && sh <= NSD_IA_H ) {
        if ( pPgPix[pg + 1]->isNull() )
            printf( "pPgPix[%d+1]->isNull()\n", pg );
        else
            p.drawPixmap( 0, h, *pPgPix[pg + 1], 0, 0, NSD_IA_W, sh );
    }
}

void NSDIconAreaView::shrinkTransparentImg( QImage *img, float rate )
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

void NSDIconAreaView::moveReleaseIAPage( QMouseEvent * )
{
    stopIconAllActive();
    releaseIT.t = QTime::currentTime();
    releaseIT.iPos = iPgMove;
    int rate = getMoveRate( pressIT, releaseIT );
    if ( rate >= 30 ) {
        if ( bMoveDown )
            setToMoveDownPg();
        else
            setToMoveUpPg();
    } else {
        if ( iPgMove > NSD_IA_H / 2 && iPgMove < NSD_IA_H * 3 / 2 ) {
            // a slow, short drag: back to the current page
            if ( NSD_IA_H - iPgMove > 0 )
                iPgStep = 10;
            else
                iPgStep = -10;
            iPgMoveEnd = NSD_IA_H;
            iPgStepCount = ( NSD_IA_H - iPgMove ) / iPgStep;
            pIAMoveTimer->start( 10 );
            return;
        }
        if ( iPgMove <= NSD_IA_H / 2 )
            setToMoveUpPg();
        else
            setToMoveDownPg();
    }
    pIAMoveTimer->start( 10 );
}

void NSDIconAreaView::iconMovingActive()
{
    iMoveSteps--;
    if ( iMoveSteps <= 0 ) {
        pIconMoveTimer->stop();
        DIconCur2iconsCurxy( iCurPage );
    } else {
        int n = (int)fabs( iMoveTo - iMoveFrom );
        int start = iMoveFrom;
        if ( iMoveTo < iMoveFrom )
            start = iMoveTo + 1;
        for ( int i = 0; i < n; i++ ) {
            iconsCurxy[start + i].x += autoMove[i].x;
            iconsCurxy[start + i].y += autoMove[i].y;
        }
    }
    repaint( FALSE );
}

void NSDIconAreaView::stopIconAllActive()
{
    pEnterTimer->stop();
    pBiggerTimer->stop();
    pSmallerTimer->stop();
    pWabbleStartTimer->stop();
    pWabbleTimer->stop();
    pIconMoveTimer->stop();
    bShowIcon = false;
    bIconActive = false;
}

void NSDIconAreaView::mousePressEvent( QMouseEvent *e )
{
    if ( !e )
        return;
    iPressX = e->x();
    iPressY = e->y();
    iLastX = iPressX;
    iLastY = iPressY;
    bMoving = false;
    int iCurPgIconTotal = pageList.at( iCurPage )->list.count();
    if ( iCurPgIconTotal > NSD_ICONTOTAL ) {
        puts( "error: iCurPgIconTotal > ICONTOTAL" );
        iCurPgIconTotal = NSD_ICONTOTAL;
    } else if ( iCurPgIconTotal < 0 ) {
        puts( "error: iCurPgIconTotal<0" );
        iCurPgIconTotal = 0;
    }
    iFocusList[iCurPage] = -1;
    for ( int i = 0; i < iCurPgIconTotal; i++ ) {
        if ( iPressX >= DIconCur[i].x && iPressX <= DIconCur[i].x + ICON_W
             && iPressY >= DIconCur[i].y && iPressY <= DIconCur[i].y + ICON_H ) {
            iFocusList[iCurPage] = i;
            startIFocusTimer();
            break;
        }
    }
    if ( iFocusList[iCurPage] < 0 )
        stopIFocusTimer();
    else
        pEnterTimer->start( 400, TRUE );
}

void NSDIconAreaView::DIconCur2iconsCurxy( int pg )
{
    int iCurPgIconTotal = pageList.at( pg )->list.count();
    if ( iCurPgIconTotal > NSD_ICONTOTAL ) {
        puts( "error: iCurPgIconTotal > ICONTOTAL" );
        iCurPgIconTotal = NSD_ICONTOTAL;
    } else if ( iCurPgIconTotal < 0 ) {
        puts( "error: iCurPgIconTotal<0" );
        iCurPgIconTotal = 0;
    }
    iconsCurxy.resize( iCurPgIconTotal );
    for ( int i = 0; i < iCurPgIconTotal; i++ ) {
        iconsCurxy[i].x = DIconCur[i].x;
        iconsCurxy[i].y = DIconCur[i].y;
    }
}

void NSDIconAreaView::mouseReleaseEvent( QMouseEvent *e )
{
    if ( !e )
        return;
    if ( pIAMoveTimer->isActive() ) {
        stopIconAllActive();
        return;
    }
    iReleaseX = e->x();
    iReleaseY = e->y();
    if ( !bMoving ) {
        if ( iFocusList[iCurPage] < 0 )
            return;
        if ( !bIconActive && !pBiggerTimer->isActive() ) {
            stopIconAllActive();
            repaint( FALSE );
            clickIcon( iCurPage );
        } else {
            stopIconAllActive();
        }
    } else if ( !bIconActive ) {
        moveReleaseIAPage( e );
    } else {
        moveReleaseIcon( e );
    }
    bMoving = false;
}

void NSDIconAreaView::pg_paintEvent( QPaintEvent * )
{
    bitBlt( pBufPix, 0, 0, pBgPix, 0, 0, NSD_IA_W, NSD_IA_H );
    QPainter p( pBufPix );
    fillMoveIA( p );
    p.end();
    bitBlt( this, 0, 0, pBufPix, 0, 0, NSD_IA_W, NSD_IA_H );
}

void NSDIconAreaView::toBiggerIcon()
{
    if ( iZoomStep >= 6 ) {
        bIconActive = true;
        pBiggerTimer->stop();
        pWabbleStartTimer->start( 400, TRUE );
    } else {
        setBigZoomIcon( DIFloatZoom[iZoomStep].zoom, DIFloatZoom[iZoomStep].alpha );
        iZoomStep++;
        repaint( FALSE );
    }
}

void NSDIconAreaView::moveReleaseIcon( QMouseEvent * )
{
    stopIconAllActive();
    bShowIcon = true;
    getIAImage( 1, iCurPage );
}

void NSDIconAreaView::mouseMoveEvent( QMouseEvent *e )
{
    if ( pIAMoveTimer->isActive() )
        return;
    if ( bIconActive )
        icon_mouseMoveEvent( e );
    else
        pg_mouseMoveEvent( e );
}

void NSDIconAreaView::paintEvent( QPaintEvent *e )
{
    if ( !e )
        return;
    if ( bShowIcon ) {
        icon_paintEvent( e );
    } else {
        if ( bNeedUpdate )
            getIAImage( 1, iCurPage );
        pg_paintEvent( e );
    }
}

void NSDIconAreaView::icon_paintEvent( QPaintEvent * )
{
    bitBlt( pBufPix, 0, 0, pBgPix, 0, 0, NSD_IA_W, NSD_IA_H );
    QPainter p( pBufPix );
    drawIcons( p );
    p.end();
    bitBlt( this, 0, 0, pBufPix, 0, 0, NSD_IA_W, NSD_IA_H );
}

void NSDIconAreaView::focusInEvent( QFocusEvent *e )
{
    QWidget::focusInEvent( e );
}

void NSDIconAreaView::getIAImage( int buf, int pg )
{
    // vendor: buf 3 is past pPgPix (it is iPgMove)
    if ( buf > 3 )
        buf = 0;
    else if ( buf < 0 )
        buf = 3;
    if ( pg < 0 )
        pg = pageList.count() - 1;
    else if ( pg >= (int)pageList.count() )
        pg = 0;
    if ( pPgPix[buf] ) {
        delete pPgPix[buf];
        pPgPix[buf] = NULL;
    }
    pPgPix[buf] = new QPixmap( NSD_IA_W, NSD_IA_H );
    if ( !pPgPix[buf] )
        return;
    QList<NSDIconAreaViewItem> *pList = &pageList.at( pg )->list;
    int iCurPgIconTotal = pList->count();
    if ( iCurPgIconTotal > NSD_ICONTOTAL ) {
        puts( "error: iCurPgIconTotal > ICONTOTAL" );
        iCurPgIconTotal = NSD_ICONTOTAL;
    } else if ( iCurPgIconTotal < 0 ) {
        puts( "error: iCurPgIconTotal<0" );
        iCurPgIconTotal = 0;
    }
    QImage img( NSD_IA_W, NSD_IA_H, 32, 0, QImage::IgnoreEndian );
    memset( img.bits(), 0, NSD_IA_W * NSD_IA_H * 4 );
    img.setAlphaBuffer( TRUE );
    for ( int i = 0; i < iCurPgIconTotal; i++ ) {
        int x = DIconCur[i].x;
        int y = DIconCur[i].y;
        NSDIconAreaViewItem *item = pList->at( i );
        if ( item )
            item->drawImageInTransparentBg( item->img, img, x, y );
    }
    pPgPix[buf]->convertFromImage( img );
    bNeedUpdate = false;
}

void NSDIconAreaView::wabbleIcons()
{
    int iCurPgIconTotal = pageList.at( iCurPage )->list.count();
    if ( iCurPgIconTotal > NSD_ICONTOTAL ) {
        puts( "error: iCurPgIconTotal > ICONTOTAL" );
        iCurPgIconTotal = NSD_ICONTOTAL;
    } else if ( iCurPgIconTotal < 0 ) {
        puts( "error: iCurPgIconTotal<0" );
        iCurPgIconTotal = 0;
    }
    for ( int i = 0; i < iCurPgIconTotal; i++ ) {
        int d = random() % 3 - 1;
        int x = DIconCur[i].x + d;
        if ( x == iconsCurxy[i].x )
            x = DIconCur[i].x - d;
        iconsCurxy[i].x = x;
        d = random() % 3 - 1;
        int y = DIconCur[i].y + d;
        if ( y == iconsCurxy[i].y )
            y = DIconCur[i].y - d;
        iconsCurxy[i].y = y;
    }
    repaint( FALSE );
}

void NSDIconAreaView::icon_mouseMoveEvent( QMouseEvent *e )
{
    if ( pIconMoveTimer->isActive() )
        return;
    int x = e->x();
    int y = e->y();
    if ( !bMoving ) {
        if ( fabs( x - iLastX ) < 5.0 && fabs( y - iLastY ) < 5.0 )
            return;
        if ( pWabbleTimer->isActive() )
            pWabbleTimer->stop();
        if ( pWabbleStartTimer->isActive() )
            pWabbleStartTimer->stop();
        DIconCur2iconsCurxy( iCurPage );
        iOffX = DIconCur[iFocusList[iCurPage]].x - iPressX;
        iOffY = DIconCur[iFocusList[iCurPage]].y - iPressY;
        bMoving = true;
    }
    ptFocus.x = x + iOffX;
    ptFocus.y = y + iOffY;
    iLastX = x;
    iLastY = y;
    QList<NSDIconAreaViewItem> *pList = &pageList.at( iCurPage )->list;
    int iCurPgIconTotal = pList->count();
    if ( iCurPgIconTotal > NSD_ICONTOTAL ) {
        puts( "error: iCurPgIconTotal > ICONTOTAL" );
        iCurPgIconTotal = NSD_ICONTOTAL;
    } else if ( iCurPgIconTotal < 0 ) {
        puts( "error: iCurPgIconTotal<0" );
        iCurPgIconTotal = 0;
    }
    iMoveTo = iFocusList[iCurPage];
    for ( int i = 0; i < iCurPgIconTotal; i++ ) {
        if ( x >= DIconCur[i].x && x <= DIconCur[i].x + ICON_W
             && y >= DIconCur[i].y && y <= DIconCur[i].y + ICON_H ) {
            iMoveTo = i;
            break;
        }
    }
    if ( iMoveTo == iFocusList[iCurPage] ) {
        repaint( FALSE );
        return;
    }
    iMoveFrom = iFocusList[iCurPage];
    NSDIconAreaViewItem *item = pList->take( iMoveFrom );
    if ( !pList->insert( iMoveTo, item ) ) {
        puts( "error: moved and inserted fail!" );
        return;
    }
    iFocusList[iCurPage] = iMoveTo;
    int n = (int)fabs( iMoveTo - iMoveFrom );
    iMoveSteps = 3;
    autoMove.clear();
    autoMove.resize( n );
    int start, dir;
    if ( iMoveTo < iMoveFrom ) {
        dir = 1;
        start = iMoveTo;
    } else {
        start = iMoveFrom + 1;
        dir = -1;
    }
    for ( int i = 0; i < n; i++ ) {
        autoMove[i].x = ( DIconCur[start + i + dir].x - DIconCur[start + i].x ) / iMoveSteps;
        autoMove[i].y = ( DIconCur[start + i + dir].y - DIconCur[start + i].y ) / iMoveSteps;
    }
    for ( int i = iMoveFrom; i != iMoveTo; i -= dir )
        iconsCurxy[i] = iconsCurxy[i - dir];
    pIconMoveTimer->start( 50 );
    iconMovingActive();
}

void NSDIconAreaView::toStartEnterIPressed()
{
    if ( !pIconMoveTimer->isActive() ) {
        bShowIcon = true;
        pFocusTimer->stop();
        iZoomStep = 0;
        pBiggerTimer->start( 50 );
        startIFocusTimer();
    }
}

void NSDIconAreaView::initVariable()
{
    pageList.setAutoDelete( TRUE );
    pageList.clear();
    iCurPage = 3;
    pPgPix[0] = new QPixmap( NSD_IA_W, NSD_IA_H );
    pPgPix[1] = new QPixmap( NSD_IA_W, NSD_IA_H );
    pPgPix[2] = new QPixmap( NSD_IA_W, NSD_IA_H );
    iPgMove = NSD_IA_H;
    iPgMoveEnd = NSD_IA_H;
    iFocusList.clear();
    iconsCurxy.clear();
    autoMove.clear();
    ptFocus.y = 4;
    ptFocus.x = 3;
    iMoveTo = 0;
    iPgStep = 0;
    iPgStepCount = 0;
    iUnused = 0;
    pEnterTimer = NULL;
    pBiggerTimer = NULL;
    pSmallerTimer = NULL;
    pFocusTimer = NULL;
    pWabbleStartTimer = NULL;
    pWabbleTimer = NULL;
    pIconMoveTimer = NULL;
    pIAMoveTimer = NULL;
    bNeedUpdate = false;
    bShowIcon = false;
    bMoving = false;
    bMoveDown = false;
    bIconActive = false;
    bZoomDir = false;
    iZoomStep = 0;
    pFocusImg = NULL;
    iOffX = 0;
    iOffY = 0;
    pressIT.t = QTime::currentTime();
    pressIT.iPos = iPgMove;
    releaseIT.t = QTime::currentTime();
    releaseIT.iPos = iPgMove;
}

void NSDIconAreaView::IAMoveFinish()
{
    int pg = iPgMoveEnd / NSD_IA_H;
    if ( iPgMoveEnd % NSD_IA_H > 0 ) {
        printf( "error: iPgMoveEnd is not pos page start" );
        return;
    }
    for ( int i = 0; i < 3; i++ ) {
        if ( i != pg && pPgPix[i] ) {
            delete pPgPix[i];
            pPgPix[i] = NULL;
        }
    }
    pPgPix[1] = pPgPix[pg];
    if ( pg != 1 )
        pPgPix[pg] = NULL;
    iPgMove = NSD_IA_H;
}

void NSDIconAreaView::toIconWabbleFun()
{
    DIconCur2iconsCurxy( iCurPage );
    pWabbleTimer->start( 40 );
}

void NSDIconAreaView::slotShowIA( const QString &id, bool bDown )
{
    int n = pageList.count();
    int i;
    for ( i = 0; i < n; i++ ) {
        if ( id == pageList.at( i )->name )
            break;
    }
    if ( i >= n ) {
        // vendor: the copy is never freed
        printf( "error: not found '%s'\n",
                qstrdup( QTextCodec::codecForName( "gb2312" )->fromUnicode( id ) ) );
        return;
    }
    if ( iCurPage == i )
        return;
    stopIconAllActive();
    if ( pIAMoveTimer->isActive() ) {
        pIAMoveTimer->stop();
        IAMoveFinish();
    } else if ( !pPgPix[1] || pPgPix[1]->isNull() ) {
        if ( pPgPix[1] ) {
            delete pPgPix[1];
            pPgPix[1] = NULL;
        }
        getIAImage( 1, iCurPage );
    }
    bMoveDown = bDown;
    iCurPage = i;
    if ( !bMoveDown ) {
        getIAImage( 0, i );
        iPgStep = -10;
        iPgStepCount = 21;
        iPgMoveEnd = 0;
    } else {
        getIAImage( 2, i );
        iPgStep = 10;
        iPgStepCount = 21;
        iPgMoveEnd = NSD_IA_H * 2;
    }
    pIAMoveTimer->start( 10 );
}

void NSDIconAreaView::showFocusIcon()
{
    if ( pEnterTimer->isActive() || pBiggerTimer->isActive() || pSmallerTimer->isActive()
         || bIconActive || bMoving || pIAMoveTimer->isActive()
         || iFocusList[iCurPage] < 0 )
        return;
    bShowIcon = true;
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
    setBigZoomIcon( DIFloatZoom[iZoomStep].zoom, DIFloatZoom[iZoomStep].alpha );
    repaint( FALSE );
}

void NSDIconAreaView::resetDesktopBg()
{
    if ( pParent && pParent->backgroundPixmap() && pBgPix ) {
        bitBlt( pBgPix, 0, 0, pParent->backgroundPixmap(), 69, 24, NSD_IA_W, NSD_IA_H );
        repaint( FALSE );
    }
}

void NSDIconAreaView::IAMoveActive()
{
    iPgStepCount--;
    if ( iPgStepCount > 0 ) {
        iPgMove += iPgStep;
    } else {
        pIAMoveTimer->stop();
        IAMoveFinish();
        emit tabChange( pageList.at( iCurPage )->name );
    }
    repaint( FALSE );
}

void NSDIconAreaView::drawIcons( QPainter &p )
{
    QList<NSDIconAreaViewItem> *pList = &pageList.at( iCurPage )->list;
    int iCurPgIconTotal = pList->count();
    if ( iCurPgIconTotal > NSD_ICONTOTAL ) {
        puts( "error: iCurPgIconTotal > ICONTOTAL" );
        iCurPgIconTotal = NSD_ICONTOTAL;
    } else if ( iCurPgIconTotal < 0 ) {
        puts( "error: iCurPgIconTotal<0" );
        return;
    } else if ( iCurPgIconTotal == 0 ) {
        return;
    }
    // vendor: x, y and img keep the previous icon's values when the icons wobble
    // without positions
    int x, y;
    QImage *img;
    for ( int i = 0; i < iCurPgIconTotal; i++ ) {
        if ( iFocusList[iCurPage] != i ) {
            if ( !bIconActive ) {
                x = DIconCur[i].x;
                y = DIconCur[i].y;
                img = &pList->at( i )->img;
            } else if ( iconsCurxy.size() != 0 ) {
                x = iconsCurxy[i].x;
                y = iconsCurxy[i].y;
                img = &pList->at( i )->img;
            }
            p.drawImage( x, y, *img );
        }
    }
    int f = iFocusList[iCurPage];
    if ( f >= 0 && f < iCurPgIconTotal ) {
        if ( !pFocusTimer->isActive() && !pBiggerTimer->isActive()
             && !pSmallerTimer->isActive() ) {
            x = DIconCur[f].x;
            y = DIconCur[f].y;
            img = &pList->at( f )->img;
        } else {
            x = ptFocus.x;
            y = ptFocus.y;
            img = pFocusImg;
        }
        p.drawImage( x, y, *img );
    }
}

void NSDIconAreaView::setToMoveUpPg()
{
    iPgStep = -10;
    iCurPage--;
    iPgMoveEnd = 0;
    iPgStepCount = iPgMove / 10;
    if ( iCurPage < 0 )
        iCurPage = pageList.count() - 1;
}

void NSDIconAreaView::focusOutEvent( QFocusEvent *e )
{
    stopIFocusTimer();
    emit focuseOut();
    QWidget::focusOutEvent( e );
}
