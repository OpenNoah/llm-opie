/*
 * RingConfirmBox -- see ringconfirmbox.h.
 *
 * Rewritten 2026-12-18 from the vendor disassembly (libnm.so.1.0.0); each function names its
 * vendor address. Checked with a normalised per-function instruction diff against the
 * vendor; see np1501/notes/12-libnm.md for the per-function status.
 */
#include <qapplication.h>
#include "ringconfirmbox.h"
#include "rcbbutton.h"
#include "nmmessagedialog.h"
#include <qlabel.h>
#include <qtimer.h>
#include <qpainter.h>
#include <qpalette.h>
#include <qbrush.h>
#include <qimage.h>
#include <qbitmap.h>
#include <qmovie.h>
#include <qevent.h>
#include <qsignal.h>
#include <qtopia/resource.h>
#include <qpen.h>
#include <qregion.h>
#include <qcolor.h>

// The private block at +180 (108 bytes in the vendor).
struct RingConfirmBoxPrivate
{
    RingConfirmBoxPrivate()
    {
        timeout = -1;
        ringTimeout = -1;
        timer = 0;
        ringTimer = 0;
        icon = 0;
        extra = 0;
        text = 0;
        image = 0;
        for ( int i = 0; i < 3; i++ ) {
            button[ i ] = 0;
            signal[ i ] = 0;
        }
        buttonCount = 0;
        autoDelete = FALSE;
    }

    QTimer *timer;              // +0   setTimer timeout -> procTimeout (created by show)
    QTimer *ringTimer;          // +4   setRingTimer timeout -> procStopRing (created by show)
    QLabel *icon;               // +8   "icon label" (setIconImage; a child of the box itself)
    QWidget *extra;             // +12  deleted by the destructor, never created
    QLabel *text;               // +16  "mmm text label"
    QLabel *image;              // +20  "mmm image label"
    RCBButton *button[ 3 ];     // +24  "msg button"
    QSignal *signal[ 3 ];       // +36  per-button receiver signal (setButton)
    int timeout;                // +48  ms, -1 = none
    int ringTimeout;            // +52  ms, -1 = none
    int buttonCount;            // +56
    bool autoDelete;            // +60
    int iconType;               // +64  last setIcon value (4 after setIconImage); never initialised
    QPixmap buttonBg;           // +68  the button strip painted by adjustForm
    QPixmap customBg;           // +84  setCustomBgPixmap; replaces msgdlg_bg0.png when not null
    QString imagePath;          // +100 setImage (".gif" files play as a QMovie)
    QString text_;              // +104 setText
};

typedef char RingConfirmBoxPrivateSizeCheck[ sizeof( void * ) != 4 || sizeof( RingConfirmBoxPrivate ) == 108 ? 1 : -1 ];

// Vendor C2 0x2c518 (812 B).
RingConfirmBox::RingConfirmBox( QWidget *parent, const char *name, uint f )
    : QWidget( parent, name, f | WType_TopLevel | WType_Modal | WStyle_Customize ),
      m_unused164( 0 ), m_preShown( FALSE ), m_shown( FALSE ), m_pressed( FALSE )
{
    setBackgroundMode( NoBackground );
    d = new RingConfirmBoxPrivate;
    m_back = new QLabel( this, "mmm back form", 0 );
    setGeometry( 10, 84, 220, 124 );
    m_back->setGeometry( 0, 0, 220, 124 );
    connect( qApp, SIGNAL( applicationActive() ), this, SLOT( procAppActive() ) );
    connect( qApp, SIGNAL( applicationDeActive() ), this, SLOT( procAppDeactive() ) );
    // Written without spaces in the vendor source: the strings are "...(const QCString&)".
    connect( qApp, SIGNAL(sysMessage(const QCString&)), this, SLOT(preClose(const QCString&)) );
}

// Vendor D2 0x2f148 (1148 B). m_back and the other children go with QWidget's destructor.
RingConfirmBox::~RingConfirmBox()
{
    releaseKeyboard();
    releaseMouse();
    RingConfirmBoxPrivate *p = d;
    if ( p ) {
        delete p->icon;
        delete p->timer;
        delete p->ringTimer;
        delete p->extra;
        delete p->text;
        delete p->image;
        for ( int i = 0; i < 3; i++ ) {
            delete p->signal[ i ];
            delete p->button[ i ];
        }
        delete p;
        d = 0;
    }
}

bool RingConfirmBox::isGrabable()
{
    return TRUE;
}

// Vendor 0x2b5d8: empty. The constructor connects qApp's sysMessage() here, and close() and
// the input handlers call it with "stopAudioPlay()"; nothing happens.
void RingConfirmBox::preClose( const QCString & )
{
}

// Vendor 0x2b5e0: the argument is ignored.
void RingConfirmBox::preShow( bool )
{
    m_preShown = TRUE;
}

void RingConfirmBox::procAppActive()
{
}

void RingConfirmBox::procAppDeactive()
{
}

void RingConfirmBox::procAutoDelete()
{
    delete this;
}

void RingConfirmBox::setAutoDelete( bool on )
{
    d->autoDelete = on;
}

void RingConfirmBox::setTimer( int ms )
{
    d->timeout = ms;
}

void RingConfirmBox::setRingTimer( int ms )
{
    d->ringTimeout = ms;
}

// Vendor 0x2b648/0x2b650/0x2b658: empty.
void RingConfirmBox::procStopRing()
{
}

void RingConfirmBox::setAutoStopRing( bool )
{
}

void RingConfirmBox::setAutoClose( bool )
{
}

// Vendor 0x2b660: stored only; nothing plays it.
void RingConfirmBox::setRing( const QString &file, bool loop )
{
    m_ringLoop = loop;
    m_ringFile = file;
}

void RingConfirmBox::setCustomBgPixmap( QPixmap pm )
{
    d->customBg = pm;
}

// Vendor 0x2b69c: keyboard and mouse are grabbed while the box is the active window.
bool RingConfirmBox::event( QEvent *e )
{
    switch ( e->type() ) {
    case QEvent::WindowActivate:
        if ( keyboardGrabber() != this && isGrabable() ) {
            grabKeyboard();
            grabMouse();
        }
        break;
    case QEvent::WindowDeactivate:
        releaseKeyboard();
        releaseMouse();
        break;
    default:
        break;
    }
    return QWidget::event( e );
}

// Vendor 0x2b7a0: only the caller's receiver signal; closing is done by the procOk/procCancel
// connections that setButtons makes.
void RingConfirmBox::procButtonEvent( Button b )
{
    if ( d->signal[ b ] )
        d->signal[ b ]->activate();
}

void RingConfirmBox::procButton2Clicked()
{
    procButtonEvent( Button2 );
}

void RingConfirmBox::procButton1Clicked()
{
    procButtonEvent( Button1 );
}

void RingConfirmBox::procButton0Clicked()
{
    procButtonEvent( Button0 );
}

// Vendor 0x2b82c: NMMessageDialog's word wrap.
QString RingConfirmBox::adjustString( const QString &str, QFont font, int width, int height )
{
    return NMMessageDialog::adjustString( str, font, width, height );
}

// Vendor 0x2c23c. An empty name removes the image label.
void RingConfirmBox::setImage( const QString &file )
{
    if ( file.isEmpty() ) {
        if ( d->image ) {
            delete d->image;
            d->image = 0;
        }
        return;
    }
    if ( !d->image ) {
        d->image = new QLabel( m_back, "mmm image label", 0 );
        d->image->setAlignment( AlignCenter );
    }
    d->imagePath = file;
}

// Vendor 0x2c378.
void RingConfirmBox::setIconImage( const QPixmap &pm )
{
    if ( pm.isNull() )
        return;
    d->iconType = 4;
    if ( !d->icon ) {
        d->icon = new QLabel( this, "icon label", 0 );
        d->icon->setAlignment( AlignCenter );
    }
    d->icon->setPixmap( pm );
}

// Vendor 0x2c48c.
void RingConfirmBox::setIconImage( const QString &file )
{
    QPixmap pm( file );
    setIconImage( pm );
}

// Vendor 0x2cb68. A press inside the box arms the release (any press when there are no
// buttons, else one on a button). Every press asks to stop the ring.
void RingConfirmBox::mousePressEvent( QMouseEvent *e )
{
    if ( !geometry().contains( e->globalPos() ) )
        return;
    preClose( "stopAudioPlay()" );
    if ( d->buttonCount == 0 ) {
        m_pressed = TRUE;
        return;
    }
    for ( int i = 0; i < 3; i++ ) {
        if ( d->button[ i ] && d->button[ i ]->geometry().contains( e->pos() ) ) {
            m_pressed = TRUE;
            return;
        }
    }
}

// Vendor 0x2ccbc. The box closes on its own close(): releases the grabs, asks to stop the
// ring, stops the timeout and hides.
void RingConfirmBox::close()
{
    releaseKeyboard();
    releaseMouse();
    preClose( "stopAudioPlay()" );
    if ( d->timer )
        d->timer->stop();
    hide();
}

// Vendor 0x2cdb4.
void RingConfirmBox::procOk()
{
    close();
    emit accepted();
    if ( d->autoDelete )
        QTimer::singleShot( 0, this, SLOT( procAutoDelete() ) );
}

// Vendor 0x2ce2c.
void RingConfirmBox::procCancel()
{
    close();
    emit rejected();
    if ( d->autoDelete )
        QTimer::singleShot( 0, this, SLOT( procAutoDelete() ) );
}

// Vendor 0x2cec0: a timeout cancels.
void RingConfirmBox::procTimeout()
{
    procCancel();
}

// Vendor 0x2ced8: QCop system messages (connected nowhere in libnm itself).
void RingConfirmBox::procSystemMsg( const QCString &msg, const QByteArray & )
{
    if ( msg.isEmpty() )
        return;
    if ( msg == "SYSCMD_IDX_SCRFLIP0_OUT" ) {
        releaseKeyboard();
        releaseMouse();
    } else if ( msg == "stopAudioPlay()" ) {
    } else if ( msg == "aboutToPoweroff()" ) {
        procCancel();
    } else if ( msg == "SYSCMD_IDX_SCRFLIP0_IN" ) {
        if ( isActiveWindow() ) {
            grabKeyboard();
            grabMouse();
        }
    }
}

// Vendor 0x2d03c. Releasing inside the box after an armed press: without buttons it cancels;
// on button 0 it confirms, on button 1 it cancels.
void RingConfirmBox::mouseReleaseEvent( QMouseEvent *e )
{
    if ( !geometry().contains( e->globalPos() ) )
        return;
    if ( d->buttonCount == 0 ) {
        if ( m_pressed )
            procCancel();
        return;
    }
    if ( !m_pressed )
        return;
    m_pressed = FALSE;
    if ( d->button[ 0 ] && d->button[ 0 ]->geometry().contains( e->pos() ) )
        procOk();
    else if ( d->button[ 1 ] && d->button[ 1 ]->geometry().contains( e->pos() ) )
        procCancel();
}

// Vendor 0x2d154. Every key asks to stop the ring. Return presses the default button
// (button 1 cancels, anything else confirms); F1 confirms; Escape/Backspace/F8 cancel;
// Left/Right move the default button between the first two buttons.
// Not identical: only the place of the procCancel() block.
void RingConfirmBox::keyPressEvent( QKeyEvent *e )
{
    preClose( "stopAudioPlay()" );
    switch ( e->key() ) {
    case Key_Return:
        if ( d->button[ 1 ] && d->button[ 1 ]->isDefault() )
            procCancel();
        else
            procOk();
        break;
    case Key_Escape:
    case Key_Backspace:
    case Key_F8:
        procCancel();
        break;
    case Key_F1:
        procOk();
        break;
    case Key_Left:
    case Key_Right:
        if ( d->buttonCount < 2 ) {
            QWidget::keyPressEvent( e );
        } else {
            bool def = d->button[ 0 ]->isDefault();
            d->button[ 0 ]->setDefault( !def );
            d->button[ 1 ]->setDefault( def );
        }
        break;
    default:
        if ( d->buttonCount == 0 )
            procCancel();
        else
            QWidget::keyPressEvent( e );
        break;
    }
}

// Vendor 0x2d7ac. The text is only laid out here when the box is already shown; otherwise
// show() -> adjustForm does it. Either way the next show() runs in full again.
void RingConfirmBox::setText( const QString &text )
{
    if ( !d->text ) {
        d->text = new QLabel( m_back, "mmm text label", 0 );
        d->text->setAlignment( AlignCenter );
    }
    d->text_ = text;
    if ( m_shown ) {
        QString s = adjustString( d->text_, d->text->font(), d->text->width(),
                                  d->text->height() );
        d->text->setText( s );
    }
    m_shown = FALSE;
    m_preShown = FALSE;
}

// Vendor 0x2d9a8. IconNone removes the icon label.
void RingConfirmBox::setIcon( Icon icon )
{
    QPixmap pm;
    switch ( icon ) {
    case IconInformation:
        pm = Resource::loadPixmap( "public/control/msgdlg_info.png" );
        break;
    case IconQuestion:
        pm = Resource::loadPixmap( "public/control/msgdlg_question.png" );
        break;
    case IconWarning:
        pm = Resource::loadPixmap( "public/control/msgdlg_wrong.png" );
        break;
    default:
        break;
    }
    setIconImage( pm );
    d->iconType = icon;
    if ( icon == IconNone ) {
        if ( d->icon ) {
            delete d->icon;
            d->icon = 0;
        }
    }
}

// Vendor 0x2dc4c (1080 B). As NMMessageDialog::setButton, but the button is an RCBButton on
// the back form, without focus.
void RingConfirmBox::setButton( Button b, const QString &text, const QObject *receiver,
                                const char *member )
{
    if ( text.isEmpty() )
        return;
    if ( !d->button[ b ] ) {
        d->button[ b ] = new RCBButton( m_back, "msg button" );
        d->button[ b ]->setGeometry( 0, 0, 0, 0 );
        d->button[ b ]->setFocusPolicy( NoFocus );
        d->buttonCount++;
    }
    d->button[ b ]->setText( text );
    disconnect( d->button[ b ], SIGNAL( clicked() ), 0, 0 );
    if ( d->signal[ b ] ) {
        delete d->signal[ b ];
        d->signal[ b ] = 0;
    }
    if ( receiver && member ) {
        d->signal[ b ] = new QSignal( d->button[ b ], 0 );
        d->signal[ b ]->connect( receiver, member );
    }
    QString slot = QString( "%1procButton%1Clicked()" ).arg( QString( "1" ) ).arg( b );
    connect( d->button[ b ], SIGNAL( clicked() ), this, slot.latin1() );
}

// Vendor 0x2e084: button 0 confirms; button 1 (only with a text) cancels.
void RingConfirmBox::setButtons( const QString &ok, const QString &cancel )
{
    setButton( Button0, ok, this, SLOT( procOk() ) );
    if ( !cancel.isEmpty() )
        setButton( Button1, cancel, this, SLOT( procCancel() ) );
}

// Layout tables (vendor .rodata 0x3f0d0..0x3f150). The image/text tables are indexed by the
// content flags (1 buttons, 2 text, 4 image), the button tables by the button count.
static const int imageHeight[ 8 ] = { 0, 0, 0, 0, 100, 0, 70, 48 };
static const int textHeight[ 8 ] = { 0, 0, 70, 42, 0, 0, 40, 20 };
static const int textY[ 8 ] = { 0, 0, 48, 48, 0, 0, 80, 61 };
static const int buttonGap[ 4 ] = { 0, 0, 10, 5 };
static const int buttonX[ 4 ] = { 0, 61, 18, 8 };
static const int buttonWidth[ 4 ] = { 0, 98, 85, 65 };

// Vendor 0x2e120 (3200 B).
// Not identical: registers (the vendor spills the button width, ours the background pixmap).
void RingConfirmBox::adjustForm()
{
    QPixmap unused;     // constructed and destroyed, never used (as in the vendor)
    m_back->setGeometry( 0, 0, 220, 124 );
    int layout = ( d->buttonCount != 0 ) | ( d->text != 0 ) << 1 | ( d->image != 0 ) << 2;
    QPixmap bg;
    if ( d->customBg.isNull() )
        bg = Resource::loadPixmap( "public/control/msgdlg_bg0.png" );
    else
        bg = d->customBg;
    m_back->setBackgroundPixmap( bg );
    if ( bg.mask() ) {
        m_back->setMask( *bg.mask() );
        setMask( *bg.mask() );
    }

    if ( layout & 1 ) {
        int n = d->buttonCount;
        QPixmap strip;
        int w;
        if ( n == 1 ) {
            strip = Resource::loadPixmap( "public/control/msgdlg_bg1.png" );
            w = 98;
        } else {
            strip = Resource::loadPixmap( "public/control/msgdlg_bg2.png" );
            w = buttonWidth[ n ];
        }
        d->buttonBg.resize( w, 27 );
        QPainter p;
        p.begin( &d->buttonBg );
        if ( n == 1 )
            p.drawPixmap( 0, 0, strip, 61, 89 );
        else
            p.drawPixmap( 0, 0, strip, 19, 89 );
        p.end();
        int x = buttonX[ n ];
        for ( int i = 0; i < 3; i++ ) {
            if ( d->button[ i ] ) {
                d->button[ i ]->setGeometry( x, 89, w, 27 );
                QPalette pal( d->button[ i ]->palette() );
                pal.setBrush( QColorGroup::Button, QBrush( QColor( 0xe0e8f2 ), d->buttonBg ) );
                pal.setColor( QColorGroup::Shadow, QColor( 0x1679e6 ) );
                pal.setColor( QColorGroup::Light,
                              QColor( d->buttonBg.convertToImage().pixel( 10, 1 ) ) );
                d->button[ i ]->setPalette( pal );
                x += w + buttonGap[ n ];
            }
        }
    }

    if ( layout & 2 ) {
        if ( layout < 8 ) {
            int h = textHeight[ layout ];
            if ( h > 0 ) {
                d->text->setGeometry( 10, textY[ layout ], 200, h );
                QString s = adjustString( d->text_, d->text->font(), 200, h );
                d->text->setText( s );
            }
        }
        QPalette pal( d->text->palette() );
        pal.setColor( QColorGroup::Foreground, Qt::white );
        d->text->setPalette( pal );
        d->text->setBackgroundPixmap( bg );
        d->text->setBackgroundOrigin( ParentOrigin );
    }

    if ( layout & 4 ) {
        if ( layout < 8 ) {
            int h = imageHeight[ layout ];
            if ( h > 0 ) {
                d->image->setGeometry( 50, 10, 120, h );
                d->image->setBackgroundPixmap( bg );
                d->image->setBackgroundOrigin( ParentOrigin );
                if ( d->imagePath.right( 4 ) == ".gif" ) {
                    QString file( d->imagePath );
                    d->image->setMovie( QMovie( file, 1024 ) );
                } else {
                    QPixmap pm = Resource::loadPixmap( d->imagePath );
                    d->image->setPixmap( pm );
                }
            }
        }
    }

    if ( d->icon ) {
        d->icon->setGeometry( 90, 6, 40, 40 );
        d->icon->setBackgroundPixmap( bg );
        d->icon->setBackgroundOrigin( ParentOrigin );
    }
}

// Vendor 0x2eda0 (928 B). Runs once per setText: grabs input, makes button 0 the default,
// lays out, shows and raises, (re)starts both timers and takes the focus.
void RingConfirmBox::show()
{
    if ( !m_preShown )
        preShow( TRUE );
    if ( m_shown )
        return;
    m_shown = TRUE;
    m_pressed = FALSE;
    if ( keyboardGrabber() != this && isGrabable() ) {
        grabKeyboard();
        grabMouse();
    }
    if ( d->buttonCount ) {
        d->button[ 0 ]->setDefault( TRUE );
        for ( int i = 1; i < 3; i++ ) {
            if ( d->button[ i ] )
                d->button[ i ]->setDefault( FALSE );
        }
    }
    adjustForm();
    if ( !isVisible() ) {
        QWidget::show();
        raise();
    }
    if ( d->timeout > 0 ) {
        if ( !d->timer ) {
            d->timer = new QTimer( this, 0 );
            connect( d->timer, SIGNAL( timeout() ), this, SLOT( procTimeout() ) );
        }
        d->timer->stop();
        d->timer->start( d->timeout, TRUE );
    }
    if ( d->ringTimeout > 0 ) {
        if ( !d->ringTimer ) {
            d->ringTimer = new QTimer( this, 0 );
            connect( d->ringTimer, SIGNAL( timeout() ), this, SLOT( procStopRing() ) );
        }
        d->ringTimer->stop();
        d->ringTimer->start( d->ringTimeout, TRUE );
    }
    setFocus();
    setActiveWindow();
}

/*
 * RCBButton -- see rcbbutton.h.
 */

RCBButton::RCBButton( QWidget *parent, const char *name )
    : QPushButton( parent, name )
{
    setFocusPolicy( StrongFocus );
    setAutoDefault( FALSE );
}

void RCBButton::setGeometry( int x, int y, int w, int h )
{
    QPushButton::setGeometry( x, y, w, h );
    if ( w > 6 && h > 6 ) {
        // Cut the four corners: a rectangle minus the stair-step pixels of each corner.
        QRegion region( 0, 0, w, h );
        region -= QRegion( 0, 0, 3, 1 );
        region -= QRegion( 0, 1, 2, 1 );
        region -= QRegion( 0, 2, 1, 1 );
        int bottom = h - 1;
        int bottom2 = h - 2;
        int bottom3 = h - 3;
        region -= QRegion( 0, bottom, 3, 1 );
        region -= QRegion( 0, bottom2, 2, 1 );
        region -= QRegion( 0, bottom3, 1, 1 );
        region -= QRegion( w - 3, 0, 3, 1 );
        region -= QRegion( w - 2, 1, 2, 1 );
        region -= QRegion( w - 1, 2, 1, 1 );
        region -= QRegion( w - 3, bottom, 3, 1 );
        region -= QRegion( w - 2, bottom2, 2, 1 );
        region -= QRegion( w - 1, bottom3, 1, 1 );
        setMask( region );
    }
}

// Not identical: the vendor keeps j, a and b in registers of their own, gcc derives them here
// from i, wm and hm; same coordinates.
void RCBButton::drawButton( QPainter *p )
{
    // Audit 2026-12-15 (libnm, RCBButton lead -- now verified): the vendor's
    // first call is QPushButton::drawButton (GOT -30840 = _ZN11QPushButton10
    // drawButtonEP8QPainter, 0x2befc), not QButton::drawButton. QButton:: skips
    // QPushButton's drawButton (the bevelled/default-button rendering).
    QPushButton::drawButton( p );

    QPen old = p->pen();
    int n;
    if ( isDown() || hasFocus() || isDefault() ) {
        p->setPen( QPen( colorGroup().color( QColorGroup::Shadow ), 1, SolidLine ) );
        n = 3;
    } else {
        p->setPen( QPen( colorGroup().color( QColorGroup::Light ), 1, SolidLine ) );
        n = 1;
    }

    int i = 0;
    int j = 3;
    int wm = rect().right() - rect().left();
    int hm = rect().bottom() - rect().top();
    int a = wm - 3;
    int b = hm - 3;
    while ( i < n ) {
        p->moveTo( j, i );
        p->lineTo( a, i );
        p->lineTo( wm, j );
        p->lineTo( wm, b );
        p->lineTo( a, hm );
        p->lineTo( j, hm );
        p->lineTo( i, b );
        p->lineTo( i, j );
        p->lineTo( j, i );
        i++;
        wm--;
        hm--;
        if ( i < n ) {
            p->drawLine( i, j, j, i );
            p->drawLine( i, b, j, hm );
            p->drawLine( a, i, wm, j );
            p->drawLine( a, hm, wm, b );
        }
        j++;
        a--;
        b--;
    }
    p->setPen( old );
}
