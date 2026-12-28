#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <stdlib.h>
#include "alarmsetting.h"

QString g_Path = getenv( "OPIEDIR" );

void myMessageOutput( QtMsgType type, const char *msg )
{
    switch ( type ) {
    case QtDebugMsg:
        fprintf( stderr, "Debug: %s\n", msg );
        break;
    case QtWarningMsg:
        fprintf( stderr, "?ˉ?棺 %s\n", msg );      // RE: broken in the binary too
        break;
    case QtFatalMsg:
        fprintf( stderr, "Fatal: %s\n", msg );
        abort();
    }
}

int main( int argc, char **argv )
{
    QPEApplication a( argc, argv );
#ifdef NOAH_HOST_PORT
    extern bool noahReturnIsEnter;
    noahReturnIsEnter = true;
#endif
    qInstallMsgHandler( myMessageOutput );
    a.setDefaultCodec( QTextCodec::codecForName( "gb2312" ) );
    QApplication::setFont( QFont( QApplication::font().family(), 12 ) );
    QTranslator tNmui( 0 );
    tNmui.load( QPEApplication::qpeDir() + QString( "i18n/" ) + QTextCodec::locale() + "/libnmui.qm" );
    a.installTranslator( &tNmui );
    AlarmSetting w;
    a.setMainWidget( &w );
    w.show();
    int r = a.exec();
    a.removeTranslator( &tNmui );
    return r;
}
