/*
 * NMAnimationDialog -- see nmanimationdialog.h.
 *
 * RE: the state block (0x24 bytes at +0xac), as written by init():
 *   [0x00] NMLabel *image     (created by setImage on first use)
 *   [0x04] void    *text      (not reconstructed)
 *   [0x08] int      strWidth  (WaitingSet/StrWidth, default 150)
 *   [0x0c] int      interval  (WaitingSet/Interval, default 100 ms)
 *   [0x10] int      count     (WaitingSet/Count, default 6 frames)
 *   [0x14] int      step      (current frame number, starts at 1)
 *   [0x18] QString  name      (WaitingSet/Name, default "sandglass2")
 *   [0x1c] int      delay     (single-shot delay of show(); -1 = none)
 *   [0x20] QTimer  *timer     ("animtion timer")
 */
#include "nmanimationdialog.h"
#include "nmlabel.h"

#include <qtopia/config.h>
#include <qtopia/resource.h>
#include <qtimer.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <qevent.h>
#include <qcstring.h>
#include <stdio.h>

struct NMAnimationData
{
    NMLabel *image;
    void *text;
    int strWidth;
    int interval;
    int count;
    int step;
    QString name;
    int delay;
    QTimer *timer;
};

NMAnimationDialog::NMAnimationDialog( QWidget *parent, const char *name, bool modal, uint f )
    : NMPopupDialog( parent, name, modal, f )
{
    init();
}

NMAnimationDialog::~NMAnimationDialog()
{
    close( FALSE );
    NMAnimationData *d = m_data;
    if ( d ) {
        delete d->image;
        delete d->text;
        delete d->timer;
        delete d;
    }
}

void NMAnimationDialog::init()
{
    m_data = new NMAnimationData;
    m_data->image = 0;
    m_data->text = 0;
    m_data->timer = 0;
    m_data->delay = -1;
    m_data->step = 1;

    Config cfg( "Local", Config::User );
    cfg.setGroup( "WaitingSet" );
    m_data->name = cfg.readEntry( "Name", "sandglass2" );
    m_data->count = cfg.readNumEntry( "Count", 6 );
    m_data->interval = cfg.readNumEntry( "Interval", 100 );
    m_data->strWidth = cfg.readNumEntry( "StrWidth", 150 );

    m_data->timer = new QTimer( this, "animtion timer" );
    connect( m_data->timer, SIGNAL( timeout() ), this, SLOT( stepAnimation() ) );

    setBackgroundMode( PaletteBase );

    QCString utf = m_data->name.utf8();
    char path[ 128 ];
    sprintf( path, "public/animation/waiting/%s/%02d.png", utf.data(), m_data->step );
    setImage( QString( path ) );
    setText( tr( "In process" ) + QString( "..." ) );
}

void NMAnimationDialog::setTimer( int ms )
{
    m_data->delay = ms;
}

void NMAnimationDialog::show()
{
    adjustForm();
    NMPopupDialog::show();
    if ( m_data->delay >= 1 )
        QTimer::singleShot( m_data->delay, this, SLOT( adjustForm() ) );
}

void NMAnimationDialog::resetStyle()
{
    NMPopupDialog::resetStyle();
}

void NMAnimationDialog::setImage( const QString &path )
{
    QPixmap pm = Resource::loadPixmap( path );
    if ( m_data->image == 0 ) {
        NMLabel *label = new NMLabel( this, "image label", 0 );
        m_data->image = label;
        QPalette pal( label->palette() );
        label->setPalette( pal );
        label->setBackgroundMode( PaletteBase );
        label->setAlignment( 0x24 );
        int w = pm.width();
        int h = pm.height();
        int s = w < h ? h : w;
        if ( s < 0x1f )
            s = 0x1e;
        label->setGeometry( 0xf, 0xf, s, s );
    }
    m_data->image->setPixmap( pm );
}

void NMAnimationDialog::setText( const QString &text )
{
    // RE open item: the vendor lays the text out next to the image (adjustForm); only the
    // text is kept here.
    setCaption( text );
}

// Vendor 0x29de0 (112 B, 2026-12-18 review): setText(text); setTimer(delay); then the virtual show()
// (vtable[39]) as a tail call. The first argument is NOT used (the animation name stays the
// WaitingSet/Name config value).
void NMAnimationDialog::showAnimation( const QString &, const QString &text, int delay )
{
    setText( text );
    setTimer( delay );
    show();
}

void NMAnimationDialog::adjustForm()
{
    // RE open item: the vendor sizes the image and the text from the strWidth setting;
    // approximate here.
    if ( m_data->image )
        m_data->image->setGeometry( 0xf, 0xf, m_data->strWidth, m_data->strWidth );
}

void NMAnimationDialog::stepAnimation()
{
    m_data->step++;
    if ( m_data->count < m_data->step )
        m_data->step = 1;
    QCString utf = m_data->name.utf8();
    char path[ 128 ];
    sprintf( path, "public/animation/waiting/%s/%02d.png", utf.data(), m_data->step );
    setImage( QString( path ) );
}

void NMAnimationDialog::showEvent( QShowEvent *e )
{
    m_data->timer->start( m_data->interval );
    NMPopupDialog::showEvent( e );
}

// Vendor 0x2976c (52 B, 2026-12-18 review): stop the animation timer if it exists; no base call.
void NMAnimationDialog::hideEvent( QHideEvent * )
{
    if ( m_data->timer )
        m_data->timer->stop();
}

void NMAnimationDialog::focusOutEvent( QFocusEvent *e )
{
    NMPopupDialog::focusOutEvent( e );
}

void NMAnimationDialog::focusInEvent( QFocusEvent *e )
{
    NMPopupDialog::focusInEvent( e );
}

void NMAnimationDialog::mouseReleaseEvent( QMouseEvent *e )
{
    NMPopupDialog::mouseReleaseEvent( e );
}

void NMAnimationDialog::mousePressEvent( QMouseEvent *e )
{
    NMPopupDialog::mousePressEvent( e );
}

void NMAnimationDialog::keyReleaseEvent( QKeyEvent *e )
{
    NMPopupDialog::keyReleaseEvent( e );
}

void NMAnimationDialog::keyPressEvent( QKeyEvent *e )
{
    NMPopupDialog::keyPressEvent( e );
}

void NMAnimationDialog::paintEvent( QPaintEvent *e )
{
    NMPopupDialog::paintEvent( e );
}

bool NMAnimationDialog::eventFilter( QObject *o, QEvent *e )
{
    return NMPopupDialog::eventFilter( o, e );
}

#include "nmanimationdialog.moc"
