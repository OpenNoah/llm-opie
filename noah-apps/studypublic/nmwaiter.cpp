// nmwaiter.cpp: the "please wait" window
#include "nmwaiter.h"
#include <qapplication.h>
#include <qfile.h>
#include <qmovie.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>

NMWaiter::NMWaiter( QWidget *parent, const char *name, WFlags f )
    : QLabel( parent, name, f | WRepaintNoErase | WType_Popup | WType_Modal ),
      m_step( 0 ), m_limit( 0 ), m_pos( 0 ), m_reserved( TRUE ), m_escapes( 0 ), m_bar( TRUE )
{
    setBackgroundColor( white );
    QString file = QPEApplication::qpeDir() + "pics/np1000/system/progress/progress.gif";
    if ( QFile::exists( file ) ) {
        QMovie movie( file );
        m_bar = FALSE;
        setFixedSize( 32, 32 );
        setMovie( movie );
    } else {
        m_bar = TRUE;
        setFixedSize( 120, 30 );
    }
}

NMWaiter::~NMWaiter()
{
    if ( m_step ) {
        delete m_step;
        m_step = 0;
    }
    if ( m_limit ) {
        delete m_limit;
        m_limit = 0;
    }
}

void NMWaiter::startWait()
{
    m_escapes = 0;
    m_pos = 0;
    if ( !m_step ) {
        m_step = new QTimer( this );
        connect( m_step, SIGNAL( timeout() ), this, SLOT( processOneStep() ) );
    }
    if ( !m_limit ) {
        m_limit = new QTimer( this );
        connect( m_limit, SIGNAL( timeout() ), this, SLOT( stopWait() ) );
    }
    show();
    qApp->installEventFilter( this );
    m_step->start( 300, TRUE );
    m_limit->start( 120000, TRUE );
}

void NMWaiter::stopWait()
{
    m_escapes = 0;
    if ( m_step )
        m_step->stop();
    if ( m_limit )
        m_limit->stop();
    qApp->removeEventFilter( this );
    hide();
}

void NMWaiter::processOneStep()
{
    if ( ++m_pos >= 30 )
        m_pos = 0;
    update();
    if ( m_step )
        m_step->start( 300, TRUE );
}

// While it waits, no key and no click reaches the program.
bool NMWaiter::eventFilter( QObject *, QEvent *e )
{
    if ( e->type() == QEvent::KeyRelease ) {
        if ( ( (QKeyEvent *)e )->key() == Key_Escape ) {
            if ( ++m_escapes > 12 )
                stopWait();
        }
        // Vendor bug: no return. The caller finds 4096 or m_escapes, both true; after stopWait() it is what hide() leaves
#ifndef __mips__
        return TRUE;
#endif
    } else if ( e->type() == QEvent::MouseButtonPress || e->type() == QEvent::MouseButtonRelease
         || e->type() == QEvent::MouseButtonDblClick || e->type() == QEvent::MouseMove )
        return TRUE;
    else
        return e->type() == QEvent::KeyPress;
}

void NMWaiter::paintEvent( QPaintEvent *e )
{
    if ( m_bar ) {
        QRect r = e->rect();
        QPixmap pix( r.size() );
        pix.fill( this, r.x(), r.y() );
        QPainter p( &pix );
        p.translate( -r.x(), -r.y() );
        drawBackground( p );
        p.end();
        bitBlt( this, r.x(), r.y(), &pix );
    } else
        QLabel::paintEvent( e );
}

void NMWaiter::drawBackground( QPainter &p )
{
    int w = width() * m_pos / 30;
    p.fillRect( 0, 0, w, height(), QColor( 0, 128, 192 ) );
    p.fillRect( w, 0, width() - w, height(), QColor( 102, 179, 255 ) );
}
