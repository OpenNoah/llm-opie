/*
 * NMDialog -- see nmdialog.h.
 */
#include "nmdialog.h"

#include <qpainter.h>
#include <qpalette.h>
#include <qevent.h>
#include <qapplication.h>

// Dispatch a synthetic Tab key press to this dialog (see NMDialog::keyPressEvent). The vendor
// builds the event inline and calls qApp->notify(this, &event); the QKeyEvent vtable and
// destructors of the vendor come from this code.
static inline void sendTabKey( NMDialog *dialog, int state )
{
    // Audit 2026-12-15 (libnm 12): the vendor's synthetic Tab uses ascii 1
    // (the QKeyEvent `a` uchar field, 0x1fab4/0x1fab8), not 0.
    QKeyEvent ev( QEvent::KeyPress, Qt::Key_Tab, 1, state, QString::null, FALSE, 1 );
    qApp->notify( dialog, &ev );
}

NMDialog::NMDialog( QString &title, QWidget *parent, const char *name, uint f )
    : QDialog( parent, name, TRUE, f | 0x10 )
{
    init();
    if ( title.length() != 0 )
        setTitle( title );
}

NMDialog::NMDialog( QWidget *parent, const char *name, uint f )
    : QDialog( parent, name, TRUE, f | 0x10 )
{
    init();
}

NMDialog::~NMDialog()
{
    delete m_flag;
}

void NMDialog::init()
{
    m_flag = new bool;
    *m_flag = FALSE;
    QPalette pal( palette() );
    setPalette( pal );
    setBackgroundMode( PaletteBase );
}

void NMDialog::setTitle( const QString & )
{
}

void NMDialog::setTitle( QString & )
{
}

void NMDialog::setTitle( const char * )
{
}

void NMDialog::title()
{
}

void NMDialog::setGeometry( int x, int y, int w, int h )
{
    QDialog::setGeometry( x, y, w, h );
}

void NMDialog::resetStyle()
{
    QPalette pal( palette() );
    setPalette( pal );
}

QRect NMDialog::bodyRect()
{
    // Below a top band of 28 pixels: the body starts at y 28 when the dialog sits above it.
    // The height is the dialog height minus that top (vendor 0x1f7f0).
    QRect r;
    if ( y() < 28 )
        r.setTop( 28 );
    else
        r.setTop( 0 );
    r.setWidth( width() );
    r.setHeight( height() - r.top() );
    return r;
}

// Key codes 0x1000..0x1030 go through a jump table in the vendor (decoded from the .rodata
// table; see np1501/notes/12-libnm.md). Escape, Backspace and F1 are ignored; Up and Down send
// a synthetic Tab key press to the dialog (Shift+Tab for Up, Tab for Down) through
// qApp->notify(). Every other key is ignore()d (the accpt bit) and goes to the base handler.
void NMDialog::keyPressEvent( QKeyEvent *e )
{
    int key = e->key();
    *m_flag = TRUE;
    switch ( key ) {
    case Qt::Key_Escape:
    case Qt::Key_Backspace:
    case Qt::Key_F1:
        return;
    case Qt::Key_Up:
        sendTabKey( this, Qt::ShiftButton );
        return;
    case Qt::Key_Down:
        sendTabKey( this, 0 );
        return;
    default:
        break;
    }
    e->ignore();
    QDialog::keyPressEvent( e );
}



void NMDialog::keyReleaseEvent( QKeyEvent *e )
{
    if ( *m_flag == 0 )
        return;
    *m_flag = FALSE;
    e->ignore();
    QDialog::keyReleaseEvent( e );
}

#include "nmdialog.moc"
