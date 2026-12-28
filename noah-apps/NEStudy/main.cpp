// NEStudy: the lessons of the learning centre (同步学习, 多科助考, 视频教学, 名校考堂) and, as NEClassical, 经典课件.
//
// The name the program is started with says what it shows: Studysync/Word, Examaid/Math, ..., NEClassical.
#include <qpe/qpeapplication.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <string.h>
#include "nflash.h"

#ifdef NOAH_HOST_PORT
extern bool noahReturnIsEnter;          // libqpe: Return is the device's OK key
#endif

int main( int argc, char **argv )
{
    int type;
    int subject;
    int len;
    char *name = argv[0];
#ifdef NOAH_HOST_PORT
    noahReturnIsEnter = true;
    for ( char *p = name; *p; p++ )     // it may have a path here
        if ( *p == '/' || *p == '\\' )
            name = p + 1;
#endif

    if ( !strncmp( name, "Studysync", 9 ) ) {
        type = STUDY_SYNC;
        len = 9;
    } else if ( !strncmp( name, "Examaid", 7 ) ) {
        type = STUDY_EXAM;
        len = 7;
    } else if ( !strncmp( name, "Videoteach", 10 ) ) {
        type = STUDY_VIDEO;
        len = 10;
    } else if ( !strncmp( name, "Testroom", 8 ) ) {
        type = STUDY_TEST;
        len = 8;
    } else if ( !strcmp( name, "NEClassical" ) ) {
        type = STUDY_CLASSICAL;
        subject = 0;
    } else {
        type = -1;
        subject = -1;
    }
    if ( type == STUDY_SYNC ) {
        name = name + len + 1;
        if ( !strcmp( name, "Word" ) )
            subject = 0;
        else if ( !strcmp( name, "Assist" ) )
            subject = 1;
        else if ( !strcmp( name, "Text" ) )
            subject = 2;
        else if ( !strcmp( name, "Integ" ) )
            subject = 3;
        else if ( !strcmp( name, "Other" ) )
            subject = 4;
        else
            subject = -1;
    } else if ( type >= STUDY_EXAM && type <= STUDY_TEST ) {
        name = name + len + 1;
        if ( !strcmp( name, "Eng" ) )
            subject = 0;
        else if ( !strcmp( name, "Chi" ) )
            subject = 1;
        else if ( !strcmp( name, "Math" ) )
            subject = 2;
        else if ( !strcmp( name, "Phy" ) )
            subject = 3;
        else if ( !strcmp( name, "Chy" ) )
            subject = 4;
        else if ( !strcmp( name, "Pol" ) )
            subject = 5;
        else if ( !strcmp( name, "Bio" ) )
            subject = 6;
        else if ( !strcmp( name, "His" ) )
            subject = 7;
        else if ( !strcmp( name, "Geo" ) )
            subject = 8;
        else if ( !strcmp( name, "Other" ) )
            subject = 9;
        else
            subject = -1;
    }

#ifdef NOAH_HOST_PORT           // vendor: indexes of -1 for an unknown name
    if ( type < 0 || subject < 0 ) {
        type = STUDY_CLASSICAL;
        subject = 0;
    }
#endif

    QPEApplication a( argc, argv );
    QTranslator t( 0, 0 );
    QTranslator nmui( 0, 0 );
    QTranslator capture( 0, 0 );
    t.load( QString( "Neplayer_zh_CH.qm" ), ( QPEApplication::qpeDir() += QString( "i18n/" ) ) + QTextCodec::locale() );
    nmui.load( QPEApplication::qpeDir() + QString( "i18n/" ) + QTextCodec::locale() + "/libnmui.qm" );
    if ( capture.load( QPEApplication::qpeDir() + QString( "i18n/" ) + QTextCodec::locale() + "/libCaptureWord.so.qm" ) )
        a.installTranslator( &capture );
    a.installTranslator( &t );
    a.installTranslator( &nmui );

    NFlash w( 0, type, subject );
    a.setMainWidget( &w );
    w.show();
    a.grabKeyboard();
    return a.exec();
}
