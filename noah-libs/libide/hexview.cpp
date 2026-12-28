#include <string.h>
#include <qlayout.h>
#include "hexview.h"
#include "ideglobal.h"

HexView::HexView( QWidget *parent, const char *name, const char *file, const char *data )
    : NMQDialog( parent, name, false, 1, false )
{
    QVBoxLayout *layout = new QVBoxLayout( this, 0, -1, "vbox" );
    m_list = new QListView( this );
    m_list->addColumn( "Offset" );
    m_list->addColumn( "Bytes" );
    m_list->addColumn( "ASCII" );
    m_list->setSorting( -1 );
    m_list->setSelectionMode( QListView::NoSelection );
    m_list->setFont( QFont( "Courier", 14 ) );
    layout->addWidget( m_list );
    resize( 320, 220 );
    display( file, data );
}

// The rows are put together but never inserted: the list stays empty.
void HexView::display( const char *file, const char *data )
{
    QString byte( "" );
    QString offset( "" );
    QString bytes( "" );
    QString ascii( "" );
    QString zeros( "" );
    uint size = strlen( data );

    setCaption( GBK->toUnicode( file ) + tr( " (Hex View)" ) );
    m_list->clear();

    int n = 0;
    int start = 0;
    for ( uint i = 0; i < size; i++ ) {
        n++;
        byte = QString( byte.sprintf( "%x", data[i] ) );
        if ( byte.length() == 1 )
            byte = QString( "0" ) + byte;
        bytes += QString( " " ) + byte;
        if ( data[i] < ' ' || data[i] > '~' )
            ascii += " ";
        else
            ascii += data[i];
        if ( n == 16 ) {
            offset = offset.sprintf( "%x", start );
            for ( uint k = 0; k < 8 - offset.length(); k++ )
                zeros += "0";
            offset = QString( "0x" ) + zeros + offset;
            bytes += " ";
            bytes = ascii = zeros = "";
            start += 16;
            n = 0;
        }
    }
    if ( n != 0 ) {
        offset = offset.sprintf( "%x", start );
        for ( uint k = 0; k < 8 - offset.length(); k++ )
            zeros += "0";
        offset = QString( "0x" ) + zeros + offset;
        bytes += " ";
    }
}

int HexView::exec()
{
    return QDialog::exec();
}
