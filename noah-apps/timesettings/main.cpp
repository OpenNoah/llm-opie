#include <qpe/qpeapplication.h>
#include "timesettings.h"

int main( int argc, char **argv )
{
    QPEApplication a( argc, argv );
    QApplication::setFont( QFont( QApplication::font().family(), 12 ) );
    TimeSettings w;
    a.setMainWidget( &w );
    w.showMaximized();
    return a.exec();
}
