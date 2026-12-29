#include <qpe/qpeapplication.h>
#include <qpixmapcache.h>
#include <qtextcodec.h>
#include "NSSMainWindow.h"
#include "NSSPublic.h"

int main( int argc, char *argv[] )
{
    QPEApplication app( argc, argv );
    app.setDefaultCodec( QTextCodec::codecForName( "GBK" ) );
    QString file;
    if ( argc > 1 )
        file = argv[1];
    QPixmapCache::setCacheLimit( 2048 );
    NSSMainWindow window( 0, "nss_mainwindow" );
    app.setMainWidget( &window );
    window.resize( NSSPublic::getDesktopSize() );
    window.show();
    if ( argc > 1 )
        window.setPassFile( argv[1] );
    return app.exec();
}
