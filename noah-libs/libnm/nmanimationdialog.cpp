/*
 * NMAnimationDialog -- see nmanimationdialog.h.
 *
 * Whole class decoded from the vendor libnm.so.1.0.0 (2026-12-18). The private block
 * (0x24 bytes at +0xac) is allocated and filled by init():
 *   [0x00] NMLabel *image     (created by setImage on first use)
 *   [0x04] NMLabel *text      (created by setText on first non-empty text)
 *   [0x08] int      strWidth  (WaitingSet/StrWidth, default 150)
 *   [0x0c] int      interval  (WaitingSet/Interval, default 100 ms)
 *   [0x10] int      count     (WaitingSet/Count, default 6 frames)
 *   [0x14] int      step      (current frame number, starts at 1)
 *   [0x18] QString  name      (WaitingSet/Name, default "sandglass2")
 *   [0x1c] int      delay     (show() closes the dialog after this many ms; -1 = never)
 *   [0x20] QTimer  *timer     ("animtion timer", drives stepAnimation)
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
#include "nmmessagedialog.h"
#include <qapplication.h>
#include <qfontmetrics.h>
#include <qfont.h>
#include <qrect.h>

// The constructor reads the WaitingSet group of the user's "Local" config; the vendor inlines
// it into init() (the config is gone before m_data is set).
struct NMAnimationData
{
    NMAnimationData()
    {
        image = 0;
        text = 0;
        delay = -1;
        timer = 0;
        Config cfg( "Local", Config::User );
        cfg.setGroup( "WaitingSet" );
        name = cfg.readEntry( "Name", "sandglass2" );
        count = cfg.readNumEntry( "Count", 6 );
        interval = cfg.readNumEntry( "Interval", 100 );
        strWidth = cfg.readNumEntry( "StrWidth", 150 );
        step = 1;
    }
    NMLabel *image;
    NMLabel *text;
    int strWidth;
    int interval;
    int count;
    int step;
    QString name;
    int delay;
    QTimer *timer;
};

// The vendor forces the dialog modal: the modal argument is not used.
NMAnimationDialog::NMAnimationDialog( QWidget *parent, const char *name, bool, uint f )
    : NMPopupDialog( parent, name, TRUE, f )
{
    init();
}

NMAnimationDialog::~NMAnimationDialog()
{
    // A virtual call in the vendor (through the vtable slot); a plain close( FALSE ) here
    // compiles to a direct QWidget::close call.
    QWidget *w = this;
    w->close( FALSE );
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
    NMAnimationData *d = new NMAnimationData;
    m_data = d;

    d->timer = new QTimer( this, "animtion timer" );
    connect( m_data->timer, SIGNAL( timeout() ), this, SLOT( stepAnimation() ) );

    QPalette pal( palette() );      // copied and never used (as in the vendor)
    setBackgroundMode( PaletteBase );

    QString path;
    path = path.sprintf( "public/animation/waiting/%s/%02d.png",
                         m_data->name.utf8().data(), m_data->step );
    setImage( path );
    setText( tr( "In process" ) + "..." );
}

void NMAnimationDialog::setTimer( int ms )
{
    m_data->delay = ms;
}

// The delay set by setTimer()/showAnimation() closes the dialog (vendor SLOT "close()").
void NMAnimationDialog::show()
{
    adjustForm();
    QDialog::show();
    if ( m_data->delay > 0 )
        QTimer::singleShot( m_data->delay, this, SLOT( close() ) );
}

void NMAnimationDialog::resetStyle()
{
    NMPopupDialog::resetStyle();
}

void NMAnimationDialog::setImage( const QString &file )
{
    QPixmap pm = Resource::loadPixmap( file );
    if ( m_data->image == 0 ) {
        m_data->image = new NMLabel( this, "image label", 0 );
        QPalette pal( m_data->image->palette() );
        m_data->image->setPalette( pal );
        m_data->image->setBackgroundMode( PaletteBase );
        m_data->image->setAlignment( AlignCenter );
        int s = QMAX( QMAX( pm.width(), pm.height() ), 30 );
        m_data->image->setGeometry( 15, 15, s, s );
    }
    m_data->image->setPixmap( pm );
}

void NMAnimationDialog::setText( const QString &text )
{
    if ( text.isEmpty() )
        return;
    if ( m_data->text == 0 ) {
        m_data->text = new NMLabel( this, 0, 0 );
        m_data->text->setAlignment( AlignLeft | AlignVCenter );
        int x = 15, h = 30, y = 15;
        if ( m_data->image ) {
            h = m_data->image->height();
            x = m_data->image->geometry().right() + 15;
            y = m_data->image->y();
        }
        m_data->text->setGeometry( x, y, 100, h );
        QPalette pal( m_data->text->palette() );
        pal.setColor( QColorGroup::Foreground, QColor( black ) );
        m_data->text->setPalette( pal );
        m_data->text->setBackgroundMode( PaletteBase );
    }
    m_data->text->setText( text );
    if ( isVisible() )
        adjustForm();
}

// Vendor 0x29de0 (112 B): setText(text); setTimer(delay); then the virtual show() (vtable[39])
// as a tail call. The first argument is NOT used (the animation name stays the WaitingSet/Name
// config value).
void NMAnimationDialog::showAnimation( const QString &, const QString &text, int delay )
{
    setText( text );
    setTimer( delay );
    show();
}

// Places the text right of the image and centres the dialog on the desktop. Needs both labels
// (the vendor does not check). A text wider than strWidth is word-wrapped with
// NMMessageDialog::adjustString, but the wrapped string is never put back into the label (as
// in the vendor); only the label width is clamped to strWidth.
void NMAnimationDialog::adjustForm()
{
    QString str( m_data->text->text() );
    QRect r = m_data->image->geometry();
    QFontMetrics fm = m_data->text->fontMetrics();
    int w = fm.width( str );
    if ( w > m_data->strWidth ) {
        str = NMMessageDialog::adjustString( str, font(), m_data->strWidth, r.height() );
        w = m_data->strWidth;
    }
    m_data->text->setGeometry( r.right() + 15, r.top(), w, r.height() );
    int iw = r.width();
    QRect tr = m_data->text->geometry();
    int fw = 15 + iw + 15 + tr.width() + 15;
    int fh = 15 + r.height() + 15;
    QWidget *desk = QApplication::desktop();
    int dw = desk->geometry().right() + 1;
    int dh = desk->geometry().bottom() + 1;
    setGeometry( ( dw - fw ) / 2, ( dh - fh ) / 2, fw, fh );
}

void NMAnimationDialog::stepAnimation()
{
    m_data->step++;
    if ( m_data->step > m_data->count )
        m_data->step = 1;
    QString path;
    path = path.sprintf( "public/animation/waiting/%s/%02d.png",
                         m_data->name.utf8().data(), m_data->step );
    setImage( path );
}

// Takes the focus and starts the animation; no base-class call.
void NMAnimationDialog::showEvent( QShowEvent * )
{
    setFocus();
    if ( m_data->timer )
        m_data->timer->start( m_data->interval );
}

// Vendor 0x2976c (52 B): stop the animation timer if it exists; no base call.
void NMAnimationDialog::hideEvent( QHideEvent * )
{
    if ( m_data->timer )
        m_data->timer->stop();
}

// Vendor quirk: focusOutEvent releases the mouse and then calls the base focusInEvent.
void NMAnimationDialog::focusOutEvent( QFocusEvent *e )
{
    releaseMouse();
    NMPopupDialog::focusInEvent( e );
}

void NMAnimationDialog::focusInEvent( QFocusEvent *e )
{
    grabMouse();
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

// Paint events of the image label pull the focus back to the dialog. The vendor never installs
// this filter in libnm.
bool NMAnimationDialog::eventFilter( QObject *o, QEvent *e )
{
    if ( o == m_data->image ) {
        if ( e->type() == QEvent::Paint && !hasFocus() )
            setFocus();
        return FALSE;
    }
    return QObject::eventFilter( o, e );
}

#include "nmanimationdialog.moc"
