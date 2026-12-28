#include <qpe/qpeapplication.h>
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <qtextcodec.h>
#include <stdio.h>
#include <stdlib.h>
#include "mainwidget.h"

QString g_pPath = getenv( "OPIEDIR" );

void myMessageOutput( QtMsgType type, const char *msg )
{
    switch ( type ) {
    case QtDebugMsg:
        fprintf( stderr, "Debug: %s\n", msg );
        break;
    case QtWarningMsg:
        // RE: vendor quirk: the word for "warning", damaged
        fprintf( stderr, "?\241\245?\271\327 %s\n", msg );
        break;
    case QtFatalMsg:
        fprintf( stderr, "Fatal: %s\n", msg );
        abort();
    }
}

int main( int argc, char **argv )
{
    QPEApplication a( argc, argv );
    qInstallMsgHandler( myMessageOutput );
    a.setDefaultCodec( QTextCodec::codecForName( "Gbk" ) );
    NOAH_STAGE( 320, 240 )
    MainWidget w;
    a.setMainWidget( &w );
    w.show();
    return a.exec();
}
