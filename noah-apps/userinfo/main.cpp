#include <qmap.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include "userinfo.h"

int main( int argc, char **argv )
{
    QPEApplication a( argc, argv );
    a.setDefaultCodec( QTextCodec::codecForName( "gb2312" ) );
    a.setFont( QFont( a.font().family(), 12 ) );
#ifdef NOAH_HOST_PORT           // the PC's Return as the device's Enter
    extern bool noahReturnIsEnter;
    noahReturnIsEnter = true;
#endif
    NOAH_STAGE( 320, 240 )
    UserInfo w;
    a.setMainWidget( &w );
    w.showMaximized();
    return a.exec();
}
