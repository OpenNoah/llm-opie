#include <stdlib.h>
#include <string.h>
#include "ideglobal.h"
#include "mainwidget.h"

QString g_ide_path = getenv( "OPIEDIR" );
QString g_ide_work_path = GBK->toUnicode( "/mnt/UsrDisk/Noah-IDE/" );
// += : g_ide_path becomes "$OPIEDIR/help/zh_CN/html/ide//pics/np1000/ide/"
QString g_ide_help_path = g_ide_path += "/help/zh_CN/html/ide/";
QString g_ide_cfg_path = GBK->toUnicode( "/Settings/ide/" );
QString g_ide_pics_path = g_ide_path += "/pics/np1000/ide/";

bool g_bEmptyPrj;

extern "C" int ide( int argc, char **argv )
{
    MainWidget widget( 0, "idemainwidget" );
    widget.showMaximized();
    if ( argc < 2 )
        widget.showLastProj();
    else if ( strcmp( argv[1], "-p" ) == 0 ) {
        if ( argc != 2 )
            widget.openProject( GBK->toUnicode( argv[2] ) );
    } else {
        for ( int i = 1; i < argc; i++ )
            widget.fileOpen( GBK->toUnicode( argv[i] ) );
    }
    return widget.exec( false );
}
