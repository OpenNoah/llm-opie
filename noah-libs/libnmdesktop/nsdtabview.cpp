/*
 * libnmdesktop -- NSDTabView, see nsdtabview.h. Reconstructed from the vendor plugin
 * (notes 42).
 */
#include "nsdtabview.h"

#include <qpainter.h>
#include <qfile.h>
#include <qtextcodec.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

// librecorder (WAV playback through /dev/dsp)
extern "C" {
int InitPlayWAV( void );
int PlayWAVFile( const char *name, int loop );
int StopPlayWAV( void );
int DestroyPlayWAVfast( void );
int IsPlayWAVOnIdle( void );
}

// Defined by qpe (core/launcher): the desktop holds the sound device open.
extern bool B_IS_SXC_DESKTOP_SOUND_OPENG;

#define NSD_WA_W        69                      // the widget
#define NSD_WA_H        216
#define NSD_WHEEL_W     61                      // the caption strip
#define NSD_WHEEL_H     203
#define NSD_WA_ITEM_H   29                      // one caption row (7 rows)
#define NSD_WA_STEP     5                       // pixels per animation step
#define NSD_WA_MOVE_MIN 5.0                     // a drag starts after 5 pixels


void NSDTabView::insertTab( const QString &name, const QPixmap &pix, const QString &text )
{
    tabList.append( new NSDTabViewItem( name, pix, text ) );
    bNeedWheelImg = true;
}

void NSDTabView::initVariable()
{
    tabList.setAutoDelete( TRUE );
    tabList.clear();
    iCurItem = 3;
    selImg = QImage( QString( getenv( "OPIEDIR" ) )
                     + "/pics/np1000.bak/system/background/select.png" ).smoothScale( 69, 46 );
    wheelPix = QPixmap( NSD_WHEEL_W, NSD_WHEEL_H, 32 );
    iPressItem = 3;
    bSoundFileExist = true;
    iWheelStart = 0;
    iWheelMoveEnd = 0;
    iWStep = 0;
    iWStepCount = 0;
    iTimerInterval = 0;
    bNeedWheelImg = false;
    bPressed = false;
    pSoundTimer = new QTimer( this );
    connect( pSoundTimer, SIGNAL( timeout() ), this, SLOT( DestroyPlaySound() ) );
    if ( QFile::exists( QString( getenv( "OPIEDIR" ) )
                        + "/pics/np1000.bak/system/background/IPhone.wav" ) ) {
        bSoundFileExist = true;
    } else {
        bSoundFileExist = false;
        puts( "error: not exist sound file" );
    }
}

NSDTabView::NSDTabView( QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f )
{
    pParent = parent;
    setFixedSize( NSD_WA_W, NSD_WA_H );
    set2ParentBgPix();
    initVariable();
    pWMoveTimer = new QTimer( this );
    connect( pWMoveTimer, SIGNAL( timeout() ), this, SLOT( WMovingActive() ) );
}

void NSDTabView::paintEvent( QPaintEvent *e )
{
    if ( !e )
        return;
    if ( bNeedWheelImg )
        getWheelImage();
    QRect r = e->rect();
    QPixmap pix( r.size() );
    pix.fill( this, r.x(), r.y() );
    QPainter p( &pix );
    p.translate( -r.x(), -r.y() );
    fillWheelArea( p );
    p.end();
    bitBlt( this, r.x(), r.y(), &pix );
}

void NSDTabView::adjustiWheelMoveEnd()
{
    int n = iWheelMoveEnd / NSD_WA_ITEM_H * NSD_WA_ITEM_H;
    if ( iWheelMoveEnd % NSD_WA_ITEM_H > 0 ) {
        if ( bMoveDown )
            iWheelMoveEnd = n + NSD_WA_ITEM_H;
        else
            iWheelMoveEnd = n;
    }
}

void NSDTabView::resetDesktopBg()
{
    set2ParentBgPix();
    repaint( 0, 0, width(), height(), FALSE );
}

// Snap the wheel to the nearest row in the drag direction.
void NSDTabView::WAMouseMoveRelease()
{
    iWheelMoveEnd = iWheelStart;
    bMoving = false;
    adjustiWheelMoveEnd();
    int d = iWheelMoveEnd - iWheelStart;
    if ( d > 0 )
        iWStep = NSD_WA_STEP;
    else
        iWStep = -NSD_WA_STEP;
    iWStepCount = d / iWStep;
    if ( iWheelMoveEnd < 0 )
        iWheelMoveEnd += NSD_WHEEL_H;
    else if ( iWheelMoveEnd >= NSD_WHEEL_H )
        iWheelMoveEnd -= NSD_WHEEL_H;
    iTimerInterval = 10;
    pWMoveTimer->start( 10 );
}

void NSDTabView::mousePressEvent( QMouseEvent *e )
{
    if ( !e )
        return;
    emit mousePress();
    bPressed = false;
    if ( pWMoveTimer->isActive() )
        return;
    bMoving = false;
    iPressX = e->x();
    iPressY = e->y();
    iLastX = iPressX;
    iLastY = iPressY;
    if ( iPressX >= 4 && iPressX < 4 + 62 && iPressY > 5 && iPressY < 210 ) {
        bPressed = true;
        iPressItem = ( iPressY - 6 ) / NSD_WA_ITEM_H;
        if ( pSoundTimer->isActive() )
            pSoundTimer->stop();
        if ( !B_IS_SXC_DESKTOP_SOUND_OPENG )
            initPlaySound();
    }
}

void NSDTabView::DestroyPlaySound()
{
    if ( B_IS_SXC_DESKTOP_SOUND_OPENG ) {
        DestroyPlayWAVfast();
#ifndef NOAH_HOST_SOUND
        system( "echo 0 > /proc/jz/amp" );
#endif
        B_IS_SXC_DESKTOP_SOUND_OPENG = false;
    }
}

void NSDTabView::mouseReleaseEvent( QMouseEvent *e )
{
    if ( !e || pWMoveTimer->isActive() || !bPressed )
        return;
    bPressed = false;
    if ( bMoving ) {
        iReleaseX = e->x();
        iReleaseY = e->y();
        releaseT = QTime::currentTime();
        WAMouseMoveRelease();
    } else {
        WAMousePressRelease();
    }
    iWheelMoveEnd2CurItem();
}

// Turn the tapped row (iPressItem) into the selection frame (row 3).
void NSDTabView::WAMousePressRelease()
{
    int d = iPressItem * NSD_WA_ITEM_H - 3 * NSD_WA_ITEM_H;
    bMoveDown = iPressItem > 3;
    if ( d > 0 ) {
        iWStep = NSD_WA_STEP;
    } else if ( d == 0 ) {
        iWheelMoveEnd = iWheelStart;
        pSoundTimer->start( 2000, TRUE );
        return;
    } else {
        iWStep = -NSD_WA_STEP;
    }
    iWheelMoveEnd = d + iWheelStart;
    iWStepCount = d / iWStep;
    adjustiWheelMoveEnd();
    if ( iWheelMoveEnd < 0 )
        iWheelMoveEnd += NSD_WHEEL_H;
    else if ( iWheelMoveEnd >= NSD_WHEEL_H )
        iWheelMoveEnd -= NSD_WHEEL_H;
    iTimerInterval = 10;
    pWMoveTimer->start( 10 );
}

NSDTabView::~NSDTabView()
{
    tabList.clear();
    StopPlayWAV();
    DestroyPlayWAVfast();
}

// The click as a row passes the frame.
void NSDTabView::playSound()
{
    if ( bSoundFileExist ) {
        if ( !B_IS_SXC_DESKTOP_SOUND_OPENG ) {
            initPlaySound();
            if ( !B_IS_SXC_DESKTOP_SOUND_OPENG )
                return;
        }
        // vendor: the result is narrowed to a byte before the compare (andi 0xff)
        if ( (unsigned char)IsPlayWAVOnIdle() == 1 ) {
            if ( PlayWAVFile( ( QString( getenv( "OPIEDIR" ) )
                                + "/pics/np1000.bak/system/background/IPhone.wav" ).latin1(), 0 ) < 0 )
                puts( "error: play sound failure" );
        }
    } else {
        puts( "error: not exist file" );
    }
}

// The strip from iWheelStart down, then its top again below it (endless wheel).
void NSDTabView::fillWheelArea( QPainter &p )
{
    int sh = NSD_WHEEL_H - iWheelStart;
    if ( sh > 0 && sh <= NSD_WHEEL_H )
        p.drawPixmap( 4, 6, wheelPix, 0, iWheelStart, NSD_WHEEL_W, sh );
    else
        printf( "error: sh(up)<=0; iWheelStart=%d\n", iWheelStart );
    if ( iWheelStart > 0 && iWheelStart <= NSD_WHEEL_H )
        p.drawPixmap( 4, 6 + sh, wheelPix, 0, 0, NSD_WHEEL_W, iWheelStart );
    p.drawImage( 0, 85, selImg, 0, 0, 69, 46 );
}

// Opens the sound device (and the amplifier) and plays the wheel's start sound; while
// pSoundTimer runs the device is still open, so just keep it.
void NSDTabView::initPlaySound()
{
    if ( pSoundTimer->isActive() ) {
        pSoundTimer->stop();
        return;
    }
    if ( InitPlayWAV() >= 0 ) {
#ifndef NOAH_HOST_SOUND
        system( "echo 1 > /proc/jz/amp" );
#endif
        B_IS_SXC_DESKTOP_SOUND_OPENG = true;
        PlayWAVFile( ( QString( getenv( "OPIEDIR" ) )
                       + "/pics/np1000.bak/system/background/static_2.wav" ).latin1(), 0 );
    } else {
        B_IS_SXC_DESKTOP_SOUND_OPENG = false;
        puts( "error: Init play fail" );
    }
}

void NSDTabView::keyPressEvent( QKeyEvent *e )
{
    if ( !e )
        return;
    if ( e->key() == Key_Escape )
        close();
    QWidget::keyPressEvent( e );
}

void NSDTabView::getWheelImage()
{
    wheelPix.convertFromImage( QImage( QString( getenv( "OPIEDIR" ) )
                               + "/pics/np1000.bak/system/background/wheeltext.png" )
                               .smoothScale( NSD_WHEEL_W, NSD_WHEEL_H ) );
    bNeedWheelImg = false;
}

// The parent's background behind the wheel frame (wheel.png).
void NSDTabView::set2ParentBgPix()
{
    QPixmap pix( NSD_WA_W, NSD_WA_H );
    if ( pParent ) {
        const QPixmap *bg = pParent->backgroundPixmap();
        if ( bg && !bg->isNull() )
            bitBlt( &pix, 0, 0, bg, 0, 24, NSD_WA_W, NSD_WA_H );
    }
    QPainter p( &pix );
    QPixmap wheel( QString( getenv( "OPIEDIR" ) ) + "/pics/np1000.bak/system/background/wheel.png" );
    p.drawPixmap( 4, 3, wheel );
    p.end();
    setBackgroundPixmap( pix );
}

// Turn the wheel to the page called name.
void NSDTabView::slotShowWA( const QString &name )
{
    if ( pWMoveTimer->isActive() )
        return;
    int n = tabList.count();
    for ( int i = 0; i < n; i++ ) {
        if ( name == tabList.at( i )->name ) {
            int d = i - iCurItem;
            if ( d == 0 )
                return;
            if ( pSoundTimer->isActive() )
                pSoundTimer->stop();
            if ( !B_IS_SXC_DESKTOP_SOUND_OPENG )
                initPlaySound();
            iPressItem = d + 3;
            if ( iPressItem >= n )
                iPressItem -= n;
            else if ( iPressItem < 0 )
                iPressItem = -iPressItem;   // vendor: not += n
            if ( iPressItem == 3 )
                iPressItem = 4;
            WAMousePressRelease();
            iWheelMoveEnd2CurItem();
            return;
        }
    }
    // vendor: the qstrdup() copy is never freed
    printf( "error: not found '%s'\n",
            qstrdup( QTextCodec::codecForName( "gb2312" )->fromUnicode( name ) ) );
}

void NSDTabView::WMovingActive()
{
    iWStepCount--;
    if ( iWStepCount > 0 ) {
        int item = getCurPlayItem();
        iWheelStart += iWStep;
        if ( iWheelStart < 0 )
            iWheelStart += NSD_WHEEL_H;
        else if ( iWheelStart >= NSD_WHEEL_H )
            iWheelStart -= NSD_WHEEL_H;
        if ( item != iWheelStart / NSD_WA_ITEM_H )
            playSound();
        repaint( 0, 0, width(), height(), FALSE );
    } else {
        pWMoveTimer->stop();
        iWheelStart = iWheelMoveEnd;
        emit tabChange( tabList.at( iCurItem )->name, bMoveDown );
        repaint( 0, 0, width(), height(), FALSE );
        pSoundTimer->start( 2000, TRUE );
    }
}

void NSDTabView::iWheelMoveEnd2CurItem()
{
    iCurItem = iWheelMoveEnd / NSD_WA_ITEM_H + 3;
    int n = tabList.count();
    if ( iCurItem >= n )
        iCurItem -= n;
    else if ( iCurItem < 0 )
        iCurItem += n;
}

void NSDTabView::mouseMoveEvent( QMouseEvent *e )
{
    if ( pWMoveTimer->isActive() || !bPressed )
        return;
    int y = e->y();
    if ( y == iLastY )
        return;
    if ( !bMoving ) {
        if ( fabs( y - iPressY ) < NSD_WA_MOVE_MIN )
            return;
        bMoving = true;
        bMoveDown = y - iPressY < 0;
        pressT = QTime::currentTime();
    }
    // the drag turned back: restart the direction from the last point
    if ( ( y > iLastY && y < iPressY ) || ( y > iPressY && y < iLastY ) ) {
        if ( fabs( y - iLastY ) >= NSD_WA_MOVE_MIN ) {
            iPressY = iLastY;
            bMoveDown = y - iLastY < 0;
            pressT = QTime::currentTime();
        }
    }
    int item = getCurPlayItem();
    iWheelStart = iLastY - y + iWheelStart;
    if ( iWheelStart < 0 )
        iWheelStart += NSD_WHEEL_H;
    else if ( iWheelStart >= NSD_WHEEL_H )
        iWheelStart -= NSD_WHEEL_H;
    if ( item != getCurPlayItem() )
        playSound();
    iLastY = y;
    repaint( 0, 0, width(), height(), FALSE );
}

int NSDTabView::getCurPlayItem()
{
    if ( bMoveDown ) {
        int s = iWheelStart - 1;
        if ( s < 0 )
            s = NSD_WHEEL_H;
        return s / NSD_WA_ITEM_H;
    }
    return iWheelStart / NSD_WA_ITEM_H;
}
