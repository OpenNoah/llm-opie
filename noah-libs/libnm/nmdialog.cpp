/*
 * NMDialog -- see nmdialog.h.
 */
#include "nmdialog.h"

#include <qpainter.h>
#include <qpalette.h>
#include <qevent.h>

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
    m_flag = new char;
    *m_flag = 0;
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
    QRect r;
    if ( y() < 28 )
        r.setTop( 28 );
    r.setWidth( width() );
    r.setHeight( height() );
    return r;
}

void NMDialog::keyPressEvent( QKeyEvent *e )
{
    *m_flag = 1;
    // RE open item: the vendor dispatches 0x1000..0x1030 through a jump table; only the
    // default path (clear the 0x100 state bit, then the base handler) is reconstructed.
    *(uint *)( (char *)e + 0x14 ) &= 0xfffffeff;
    QDialog::keyPressEvent( e );
}

void NMDialog::keyReleaseEvent( QKeyEvent *e )
{
    if ( *m_flag == 0 )
        return;
    *m_flag = 0;
    *(uint *)( (char *)e + 0x14 ) &= 0xfffffeff;
    QDialog::keyReleaseEvent( e );
}

#include "nmdialog.moc"
