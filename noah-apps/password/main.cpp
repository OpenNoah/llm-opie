#include <stdlib.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "mainwidget.h"

QString g_pPath = getenv( "OPIEDIR" );

int main( int argc, char **argv )
{
    QPEApplication a( argc, argv );
    a.setDefaultCodec( QTextCodec::codecForName( "Gbk" ) );
    MainWidget w;
    a.setMainWidget( &w );
    w.show();
    return a.exec();
}
