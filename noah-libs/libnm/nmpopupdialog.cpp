/*
 * NMPopupDialog -- see nmpopupdialog.h.
 */
#include "nmpopupdialog.h"

#include <qpainter.h>
#include <qevent.h>

// Audit 2026-12-15 (libnm 6): the vendor adds WStyle_DialogBorder when neither
// WStyle_Customize nor WStyle_NormalBorder is set (0x2b394..0x2b3a4), before
// calling QDialog. Done here in a helper so it applies to the base ctor argument.
static inline uint popupDialogFlags( uint f )
{
    // WStyle_Customize|WStyle_NormalBorder = 0x30, WStyle_DialogBorder = 0x40
    // (numeric, as elsewhere in this library -- e.g. NMDialog's f | 0x10).
    if ( ( f & 0x30 ) == 0 )
        f |= 0x40;
    return f;
}

NMPopupDialog::NMPopupDialog( QWidget *parent, const char *name, bool modal, uint f )
    : QDialog( parent, name, modal, popupDialogFlags( f ) )
{
    init();
}

NMPopupDialog::~NMPopupDialog()
{
    if ( m_flag )
        delete m_flag;
}

void NMPopupDialog::init()
{
    m_flag = new bool( FALSE );
    // Audit 2026-12-15 (libnm 7): the vendor calls setBackgroundMode(PaletteBase)
    // (vtable 0x4c, mode 11, 0x2b2d8..0x2b2fc) after allocating the flag.
    setBackgroundMode( PaletteBase );
}

void NMPopupDialog::initHeader()
{
}

void NMPopupDialog::resetStyle()
{
}

void NMPopupDialog::setTitle( const QString &title )
{
    if ( title.length() == 0 )
        return;
    // Audit 2026-12-15 (libnm 5): the vendor tail-calls vtable slot 30 =
    // QWidget::setCaption(const QString&) with the title (0x2b160..0x2b170);
    // this is not the no-argument redraw the earlier RE note claimed.
    setCaption( title );
}

void NMPopupDialog::title()
{
}

void NMPopupDialog::resizeEvent( QResizeEvent *e )
{
    QDialog::resizeEvent( e );
}

void NMPopupDialog::paintEvent( QPaintEvent *e )
{
    QDialog::paintEvent( e );
}

void NMPopupDialog::keyPressEvent( QKeyEvent *e )
{
    *m_flag = TRUE;
    if ( e->key() == Key_Escape )
        return;
    QDialog::keyPressEvent( e );
}

void NMPopupDialog::keyReleaseEvent( QKeyEvent *e )
{
    if ( *m_flag == 0 ) {
        QDialog::keyReleaseEvent( e );
        return;
    }
    *m_flag = FALSE;
    if ( e->key() != Key_Escape )
        QDialog::keyReleaseEvent( e );
}

QRect NMPopupDialog::bodyRect()
{
    // Audit 2026-12-15 (libnm): the vendor copies the geometry, re-sets it from its own
    // corners, calls isActiveWindow() (result unused) and moves it to (0,0): the result is
    // rect().
    QRect r = geometry();
    r.setRect( r.x(), r.y(), r.width(), r.height() );
    isActiveWindow();
    r.moveTopLeft( QPoint( 0, 0 ) );
    return r;
}

#include "nmpopupdialog.moc"
