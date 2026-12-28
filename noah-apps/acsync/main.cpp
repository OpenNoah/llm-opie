// acsync: texts with sound to listen to, to read after and to act.
//
// The name the program is started with says what it shows: tshow (会话疯狂说), seehear (视听新时空),
// conversation (多国会话).
#include <qmap.h>
#include "nflash.h"
#include "nflashlist.h"
#include "vntplay.h"
#ifdef NOAH_HOST_PORT
#include "acwidget.h"
#endif
#include <qpe/qpeapplication.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <stdio.h>
#include <string.h>

// RE: never used, the name is ours: the three names of the program
int nameCount = 3;

#ifdef NOAH_HOST_PORT
extern bool noahReturnIsEnter;          // libqpe: Return is the device's OK key
#endif

int main( int argc, char **argv )
{
#ifdef NOAH_HOST_PORT
    noahReturnIsEnter = true;
#endif
    QPEApplication a( argc, argv );
#ifdef NOAH_HOST_PORT
    acInit();
#endif
    QTranslator t( 0, 0 );
    QTranslator nmui( 0, 0 );
    QTranslator capture( 0, 0 );
    if ( t.load( QString( "acsync_zh_CN.qm" ), QPEApplication::qpeDir() += QString( "i18n/zh_CN/" ) ) )
        a.installTranslator( &t );
    if ( nmui.load( QPEApplication::qpeDir() + QString( "i18n/" ) + QTextCodec::locale() + "/libnmui.qm" ) )
        a.installTranslator( &nmui );
    if ( capture.load( QPEApplication::qpeDir() + QString( "i18n/" ) + QTextCodec::locale() + "/libCaptureWord.so.qm" ) )
        a.installTranslator( &capture );

    char *name = argv[0];
    if ( !name )
        return 0;
#ifdef NOAH_HOST_PORT
    for ( char *p = name; *p; p++ )     // it may have a path here
        if ( *p == '/' || *p == '\\' )
            name = p + 1;
#endif
    if ( !strcmp( name, "tshow" ) ) {
        NFlash w( 0, SHOW_CRAZY );
        a.setMainWidget( &w );
        w.show();
        a.grabKeyboard();
        return a.exec();
    } else if ( !strcmp( name, "seehear" ) ) {
        NFlash w( 0, SHOW_LISTEN );
        a.setMainWidget( &w );
        w.show();
        a.grabKeyboard();
        return a.exec();
    } else if ( !strcmp( name, "conversation" ) ) {
        NFlashList w;
        a.setMainWidget( &w );
        w.show();
        a.grabKeyboard();
        return a.exec();
    }
    printf( "---------param=%d----------------\n", -1 );
    return 0;
}
