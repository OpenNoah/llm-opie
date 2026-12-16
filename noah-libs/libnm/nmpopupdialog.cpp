/*
 * NMPopupDialog -- see nmpopupdialog.h.
 */
#include "nmpopupdialog.h"

#include <qpainter.h>
#include <qevent.h>

// Audit 2026-12-15 (libnm 6): the vendor adds WStyle_DialogBorder when neither
// WStyle_Customize nor WStyle_NormalBorder is set (0x2b394..0x2b3a4), before
// calling QDialog. Done here in a helper so it applies to the base ctor argument.
static uint popupDialogFlags( uint f )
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
    delete m_flag;
}

void NMPopupDialog::init()
{
    m_flag = new char;
    *m_flag = 0;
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
    *m_flag = 1;
    if ( e->key() == Key_Escape )
        return;
    QDialog::keyPressEvent( e );
}

void NMPopupDialog::keyReleaseEvent( QKeyEvent *e )
{
    if ( *m_flag != 0 ) {
        int key = e->key();
        *m_flag = 0;
        if ( key == Key_Escape )
            return;
    }
    QDialog::keyReleaseEvent( e );
}

QRect NMPopupDialog::bodyRect()
{
    // Audit 2026-12-15 (libnm): the open item is RESOLVED -- the vendor (0x2b260..0x2b280)
    // sets the rect from crect, calls isActiveWindow() (result unused) and then
    // moveTopLeft(QPoint(0,0)) (0x2b278/0x2b280 store zeros), giving QRect(0,0,w,h),
    // which equals rect() for this widget -- the source result is the same, so the
    // body below is behaviour-identical (the vendor's extra moveTopLeft is cosmetic).
    QRect r = rect();
    r.setRect( r.left(), r.top(), r.width(), r.height() );
    isActiveWindow();
    return r;
}

#include "nmpopupdialog.moc"
