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

#ifdef NOAH_HOST_PORT
// Started with a file, programSalon is not in its main loop yet, and a message that is closed before that ends the
// program: opens the files from the loop of the window.
class IdeStart : public QObject
{
public:
    IdeStart( MainWidget *widget, int argc, char **argv )
        : m_widget( widget ), m_argc( argc ), m_argv( argv ) { startTimer( 0 ); }

protected:
    void timerEvent( QTimerEvent * )
    {
        killTimers();
        if ( m_argc < 2 )
            m_widget->showLastProj();
        else if ( strcmp( m_argv[1], "-p" ) == 0 ) {
            if ( m_argc != 2 )
                m_widget->openProject( GBK->toUnicode( m_argv[2] ) );
        } else {
            for ( int i = 1; i < m_argc; i++ )
                m_widget->fileOpen( GBK->toUnicode( m_argv[i] ) );
        }
    }

private:
    MainWidget *m_widget;
    int m_argc;
    char **m_argv;
};
#endif

extern "C" int ide( int argc, char **argv )
{
    MainWidget widget( 0, "idemainwidget" );
    widget.showMaximized();
#ifdef NOAH_HOST_PORT
    IdeStart start( &widget, argc, argv );
    return widget.exec( false );
#endif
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
