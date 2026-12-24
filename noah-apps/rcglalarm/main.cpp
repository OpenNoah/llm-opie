#include <qpe/qpeapplication.h>
#include "rcglalarm.h"

int main( int argc, char **argv )
{
    QPEApplication a( argc, argv );
    RCGLAlarm w;
    return a.exec();
}
