#include "dsdefs.h"
#include "datesetup.h"
#include "dsdatesetup.h"
#include <qapplication.h>
#include <qfile.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qtranslator.h>

QDate DateSetup::string2Date( const QString &date, QString &sep )
{
    sep = "-";
    QString s = date;
    if ( s.find( "." ) >= 0 ) {
        sep = ".";
        s = s.replace( QRegExp( "\\." ), "-" );
    }
    if ( s.find( "/" ) >= 0 ) {
        sep = "/";
        s = s.replace( QRegExp( "/" ), "-" );
    }
    int first = s.find( "-" );
    int second = s.find( "-", first + 1 );
    int len = s.length();
    if ( first < 0 || second < 0 )
        return QDate();
    return QDate( s.left( first ).toInt(), s.mid( first + 1, second - first - 1 ).toInt(),
                  s.right( len - second - 1 ).toInt() );
}

// The file for the locale, else for the locale without its encoding (zh_CN.GBK).
static bool loadTranslation( QTranslator &translator )
{
    QString lang = QTextCodec::locale();
    QString path = I18N_DIR + lang + "/";
    QString file = I18N_NAME + lang + ".qm";
    qDebug( "path name : " + path + file );
    if ( !QFile::exists( path + file ) ) {
        int dot = lang.findRev( "." );
        if ( dot < 0 )
            return FALSE;
        lang = lang.left( dot );
        path = I18N_DIR + lang + "/";
        file = I18N_NAME + lang + ".qm";
        qDebug( "path name : " + path + file );
    }
    return translator.load( file, path );
}

QString DateSetup::exec( const QString &date, QWidget *parent )
{
    QTranslator translator( 0 );
    if ( loadTranslation( translator ) ) {
        qApp->installTranslator( &translator );
        qDebug( "installTranslator success" );
    }

    QString sep = "";
    QDate d = string2Date( date, sep );
    DSDateSetup dialog( d, parent, 0, TRUE );
    dialog.move( -1, -1 );
    dialog.setFixedSize( 320, 214 );
    dialog.exec( FALSE );
    QString result = "";
    if ( dialog.result() == 1 ) {
        d = dialog.getDate();
        result = QString( "%1%2%3%4%5" ).arg( d.year() ).arg( sep ).arg( d.month() ).arg( sep ).arg( d.day() );
    }
    return result;
}
