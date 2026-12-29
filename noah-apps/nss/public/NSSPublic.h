#ifndef NSSPUBLIC_H
#define NSSPUBLIC_H

#include <stdio.h>
#include <qfont.h>
#include <qlist.h>
#include <qpixmap.h>
#include <qsize.h>
#include <qstring.h>
#include <qstringlist.h>

class QWidget;
class NSSDriver;
class NSSExerciseBase;

// The vendor's line number goes into the text.
#define NSSLOG( line, args )                              \
    {                                                     \
        printf( "[NSS] " );                               \
        printf args;                                      \
        printf( " %s  %d", __FILE__, line );              \
        printf( "\n" );                                   \
    }

#define NSS_SETTINGS  "/Settings/nss"
#define NSS_PIC( name ) ( QString( getenv( "OPIEDIR" ) ) + "/pics/np1000/nss/" + name )

// A widget in a text stands there by its address, see MyCDQTextWigdet.
#ifdef __mips__
#define WIDGETADDRESS( widget ) (int)( widget )
#else
inline QString widgetAddress( void *widget )
{
    char buf[32];
    sprintf( buf, "%p", widget );
    return buf;
}
#define WIDGETADDRESS( widget ) widgetAddress( widget )
#endif

// Where the questions come from
enum NSSIntoType { INTO_LEARN, INTO_ERRORBOOK, INTO_EXAM, INTO_COLLECTION, INTO_CALENDAR };

namespace NSSLIB
{
    // Extensions of the packages
    extern QString SubjectExtension[10];
}

// A parsed question: the kind and its STxxx
struct NSSQuestion
{
    unsigned int type;
    void        *data;
};

class NSSPublic
{
public:
    static int surfaceBookidToLibBookid( int id );
    static int LibBookidTosurfaceBookid( int id );
    static QPixmap catchScreen( int x, int y, int w, int h );
    static QSize getDesktopSize();
    static NSSExerciseBase *CreateExerciseByID( int type, QWidget *parent, bool flag );
    static void delQuestion( NSSQuestion &question );

    static void execute( const QString &app, bool wait, const char *arg, ... );
    static void execute( const QString &app, const QString &arg, bool wait );
    static void runApplication( const char *app, int n, const char *arg, ... );
    static void runDesktop( const char *desktop, int n, const char *arg, ... );
    static bool program_exists( const QString &desktop );
    static bool program_exists_1( const QString &name );

    static QString getShortString( const QString &text, int width, QFont font );
    static QString getSubjectPixmapFileName( const QString &file );
    static QString getAVXfFileNameById( const QString &id );
    static QString dealwithImg( NSSDriver *driver, QString text, const QString &dir );
    static QString string2img( QString text, QString dir, int type );
    static QString dealHtmlSubSup( QString text, const QString &dir );
    static QString setImageContent( QString text, QWidget *parent );

    static int PubIntoType;
};

#ifdef NOAH_HOST_ROOTFS
// Host builds: programs are started as children (one at a time) and asked for.
// The arguments are GBK bytes, one per QChar.
#define NSS_FIRST_LOOK 500
bool nssStart( const QString &program, const QStringList &args );
bool nssRunning();
// A file that cannot be read is kept as <name>.bad, the vendor deletes it.
void nssKeepBad( const QString &name );
#else
#define NSS_FIRST_LOOK 5000
#endif

void checkDisk();
int checkDiskSize( const QString &path, int size );
int getDiskFreeSize( const char *path );
bool CREATEDIR( const QString &dir );
void DELETEDIR( QString dir );
QString getTempFileName( const QString &dir );

// NSSDriver.cpp, NSSCatalog.cpp
QString dealFileAndHtml( NSSDriver *driver, QString text, const QString &dir, bool files );
QString filterPunctuationCh( QString text );
QString string2img( QString text, QString dir, int type );
int getChaptersList( NSSDriver *driver, QList<QString> &list );
int getSectionList( NSSDriver *driver, int chapter, QList<QString> &list );

#endif
