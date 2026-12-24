#include <qfont.h>
#include <qpe/qpeapplication.h>
#include "orgsettings.h"

int main( int argc, char **argv )
{
    QPEApplication a( argc, argv );
    a.setFont( QFont( a.font().family(), 12 ) );
    OrgSettings w;
    a.setMainWidget( &w );
    w.showMaximized();
    return a.exec();
}
