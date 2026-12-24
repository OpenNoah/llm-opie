#include <qfont.h>
#include <qpe/qpeapplication.h>
#include "handwritingsetting.h"

int main( int argc, char **argv )
{
    QPEApplication a( argc, argv );
    a.setFont( QFont( a.font().family(), 12 ) );
    HandWritingSetting w;
    a.setMainWidget( &w );
    w.showMaximized();
    return a.exec();
}
