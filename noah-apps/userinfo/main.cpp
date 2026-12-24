#include <qmap.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "userinfo.h"

int main( int argc, char **argv )
{
    QPEApplication a( argc, argv );
    a.setDefaultCodec( QTextCodec::codecForName( "gb2312" ) );
    a.setFont( QFont( a.font().family(), 12 ) );
    UserInfo w;
    a.setMainWidget( &w );
    w.showMaximized();
    return a.exec();
}
