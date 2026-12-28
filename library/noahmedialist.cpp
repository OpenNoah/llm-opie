/* noahmedialist.cpp - see noahmedialist.h */
#include "noahmedialist.h"

#ifdef NOAH_HOST_ROOTFS
#include "noahfileops.h"
#include "noahrootfs.h"

#include <qfile.h>
#include <qfileinfo.h>
#include <qtextcodec.h>

#include <stdio.h>

QStringList noahFindMedia( const char *dir, const char *types, const char *word )
{
    QTextCodec *gbk = QTextCodec::codecForName( "GBK" );
    QString in = gbk->toUnicode( dir );
    while ( in.length() > 1 && in.right( 1 ) == "/" )
	in.truncate( in.length() - 1 );
    const QStringList all = noahFind( in, "*.*" );
    const QStringList exts = QStringList::split( ' ', types );
    const QString part = gbk->toUnicode( word );
    QStringList found;
    for ( QStringList::ConstIterator e = exts.begin(); e != exts.end(); ++e )
	for ( QStringList::ConstIterator f = all.begin(); f != all.end(); ++f ) {
	    const QString name = ( *f ).mid( ( *f ).findRev( '/' ) + 1 );
	    if ( name.right( ( *e ).length() + 1 ).lower() == "." + *e
		 && name.find( part, 0, FALSE ) >= 0 && QFileInfo( *f ).isFile() )
		found.append( QString::fromLatin1( gbk->fromUnicode( *f ) ) );
	}
    return found;
}

static void write( const char *listFile, const char *mode, const QStringList &names )
{
    FILE *f = fopen( NOAH_PATH_C( listFile ), mode );
    if ( !f ) {
	perror( listFile );
	return;
    }
    for ( QStringList::ConstIterator n = names.begin(); n != names.end(); ++n )
	fprintf( f, "%s\n", ( *n ).latin1() );
    fclose( f );
}

void noahWriteList( const char *listFile, const QStringList &names )
{
    write( listFile, "w", names );
}

void noahAppendToList( const char *listFile, const QString &name )
{
    write( listFile, "a", QStringList( name ) );
}

void noahRemoveFromList( const char *listFile, const QString &name )
{
    QFile f( QString::fromLatin1( listFile ) );
    if ( !f.open( IO_ReadOnly ) )
	return;
    QByteArray data = f.readAll();
    f.close();
    QStringList names = QStringList::split( '\n', QString::fromLatin1( data.data(), data.size() ) );
    names.remove( name );
    noahWriteList( listFile, names );
}
#endif
