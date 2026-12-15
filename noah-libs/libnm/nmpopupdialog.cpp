/*
 * NMPopupDialog -- see nmpopupdialog.h.
 */
#include "nmpopupdialog.h"

#include <qpainter.h>
#include <qevent.h>

NMPopupDialog::NMPopupDialog( QWidget *parent, const char *name, bool modal, uint f )
    : QDialog( parent, name, modal, f )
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
    // RE: the vendor calls a virtual with no arguments here (vtable slot 30); a redraw.
    update();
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
    // RE open item: the vendor sets the rect from the widget's crect, then calls
    // isActiveWindow() and moveTopLeft(); the arguments of the latter are not recovered.
    QRect r = rect();
    r.setRect( r.left(), r.top(), r.width(), r.height() );
    isActiveWindow();
    return r;
}

#include "nmpopupdialog.moc"
