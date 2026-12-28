#include <qpe/qpeapplication.h>
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include "timesettings.h"

int main( int argc, char **argv )
{
    QPEApplication a( argc, argv );
    QApplication::setFont( QFont( QApplication::font().family(), 12 ) );
#ifdef NOAH_HOST_PORT           // the PC's Return as the device's Enter
    extern bool noahReturnIsEnter;
    noahReturnIsEnter = true;
#endif
    NOAH_STAGE( 320, 240 )
    TimeSettings w;
    a.setMainWidget( &w );
    w.showMaximized();
    return a.exec();
}
