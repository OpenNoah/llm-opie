#include <stdio.h>
#include <stdlib.h>
#include <qdir.h>
#include <qfileinfo.h>
#include "ideglobal.h"
#include "ideproj.h"
#include "vconfig.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#include "hostide.h"
#endif

// The shell gets the path without quotes: a space in it makes "rm -rf" work on other places
int IdeProj::saveAs( QString path )
{
#ifdef NOAH_HOST_PORT
    // Only into a new folder: nothing is deleted
    if ( QFile::exists( path ) || noahMakeDirs( path ) != 0 )
        return 0;
#else
    QString command = "rm -rf " + path + ";mkdir -p " + path;
    if ( system( GBK->fromUnicode( command ) ) == -1 )
        return 0;
#endif
    QStringList dirs;
    QDir dir;
    dir.setPath( m_path );
    while ( !dir.isRoot() ) {
        dirs.append( dir.dirName() );
        dir.cdUp();
    }
    int count = m_files.count();
    int up = 0;
    int i;
    if ( m_files.count() ) {
        for ( i = 0; i < count; i++ ) {
            int n = m_files[i].contains( "../" );
            if ( n > up )
                up = n;
        }
    }
    QString base( "" );
    for ( i = dirs.count() - 1; i >= up; i-- )
        base += "/" + dirs[i];

    QString file = path + "/" + m_name + ".bdp";
    VConfig *conf = new VConfig( file, VConfig::File );
    conf->setGroup( "Attr" );
    conf->writeEntry( "project", m_name );
    conf->writeEntry( "version", m_version );
    conf->writeEntry( "Lang", m_lang );
    conf->writeEntry( "COPT", m_copt );
    conf->writeEntry( "BOPT", m_bopt );
    conf->writeEntry( "autoMake", m_autoMake );
    conf->writeEntry( "Auth", m_auth );
    conf->setGroup( "Files" );
    conf->writeEntry( "count", count );
    if ( m_files.count() ) {
        QString from;
        QString rest;
        QString to;
        QString toDir;
        QString copy;
        for ( i = 0; i < count; i++ ) {
            from = getAbsPath( m_files[i] );
            rest = from;
            rest.remove( 0, base.length() );
            to = path + rest;
            toDir = to.left( to.findRev( '/' ) + 1 );
#ifdef NOAH_HOST_PORT
            // As new files: those of an example may be read-only
            QFile in( from );
            QFile out( to );
            bool copied = false;
            if ( noahMakeDirs( toDir ) == 0 && in.open( IO_ReadOnly ) && out.open( IO_WriteOnly | IO_Truncate ) ) {
                const QByteArray data = in.readAll();
                copied = data.size() == in.size() && out.writeBlock( data.data(), data.size() ) == (int)data.size();
                out.close();
                copied = copied && QFileInfo( to ).size() == data.size();
            }
            if ( !copied )
                ideCannotSave( 0, to );
#else
            copy = "mkdir -p " + toDir + " && cp -rf " + from + " " + toDir + " && chmod 744 " + to;
            system( GBK->fromUnicode( copy ) );
#endif
            conf->writeEntry( "File" + QString::number( i ), "." + rest );
        }
    }
    conf->write();
    delete conf;
    m_path = path;
    return 1;
}

int IdeProj::create( QString name, QString path, QString lang )
{
    QFileInfo info;
    QDir dir;
#ifdef NOAH_HOST_PORT           // else the project before this one is looked for
    m_name = name;
#endif
    QString file = path + "/" + m_name + "/" + m_name + ".bdp";
    info.setFile( file );
    if ( info.exists() ) {
        printf( "Error: project is exists already!\n" );
        return 0;
    }
    reset();
    m_name = name;
    m_path = path + "/" + m_name;
    m_lang = lang;
    dir.mkdir( m_path );
    save();
    return 1;
}

int IdeProj::save()
{
    QString file = m_path + "/" + m_name + ".bdp";
    VConfig *conf = new VConfig( file, VConfig::File );
    conf->setGroup( "Attr" );
    conf->writeEntry( "project", m_name );
    conf->writeEntry( "version", m_version );
    conf->writeEntry( "Lang", m_lang );
    conf->writeEntry( "COPT", m_copt );
    conf->writeEntry( "BOPT", m_bopt );
    conf->writeEntry( "autoMake", m_autoMake );
    conf->writeEntry( "Auth", m_auth );
    conf->setGroup( "Files" );
    int count = m_files.count();
    conf->writeEntry( "count", count );
    if ( m_files.count() ) {
        for ( int i = 0; i < count; i++ )
            conf->writeEntry( "File" + QString::number( i ), m_files[i] );
    }
    conf->write();
    delete conf;
    return 1;
}

int IdeProj::load( QString file )
{
    reset();
    m_path = file.left( file.findRev( '/' ) );
    QString path = file;
    VConfig *conf = new VConfig( path, VConfig::File );
    conf->setGroup( "Attr" );
    m_name = conf->readEntry( "project", "" );
    m_version = conf->readEntry( "version", "1.0" );
    m_pathType = conf->readNumEntry( "pathtype", 1 );
    m_lang = conf->readEntry( "Lang", "C" );
    m_copt = conf->readEntry( "COPT", "" );
    m_bopt = conf->readEntry( "BOPT", "" );
    m_autoMake = conf->readBoolEntry( "autoMake", true );
    m_auth = conf->readEntry( "Auth", "" );
    conf->setGroup( "Files" );
    int count = conf->readNumEntry( "count", 0 );
    QString name;
    for ( int i = 0; i < count; i++ ) {
        name = conf->readEntry( "File" + QString::number( i ), "" );
        if ( !name.isEmpty() )
            m_files.append( name );
    }
    delete conf;
    return 1;
}

int IdeProj::addFile( QString file )
{
    getRelativePath( file );
    for ( uint i = 0; i < m_files.count(); i++ ) {
        if ( m_files[i] == m_relative )
            return 0;
    }
    m_files.append( m_relative );
    return 1;
}

void IdeProj::getRelativePath( QString file )
{
    QStringList project;
    QStringList parts;
    QDir dir;
    dir.setPath( m_path );
    while ( !dir.isRoot() ) {
        project.prepend( dir.dirName() );
        dir.cdUp();
    }
    dir.setPath( file );
    while ( !dir.isRoot() ) {
        parts.prepend( dir.dirName() );
        dir.cdUp();
    }
    int count = QMIN( parts.count(), project.count() );
    int i;
    for ( i = 0; i < count; i++ ) {
        if ( parts[i] != project[i] )
            break;
    }
    m_relative = "";
    if ( (uint)i == project.count() ) {
        m_relative = ".";
        for ( uint k = i; k < parts.count(); k++ )
            m_relative += "/" + parts[k];
    } else {
        uint k;
        m_relative = "..";
        for ( k = i + 1; k < project.count(); k++ )
            m_relative += "/..";
        for ( k = i; k < parts.count(); k++ )
            m_relative += "/" + parts[k];
    }
}

QString IdeProj::getAbsPath( QString file )
{
    QString rest = file;
    QDir dir;
    dir.setPath( m_path );
    while ( rest.left( 3 ) == "../" ) {
        rest = rest.remove( 0, 3 );
        dir.cdUp();
    }
    if ( rest.left( 2 ) == "./" )
        rest = rest.remove( 0, 2 );
    return dir.absPath() + "/" + rest;
}

int IdeProj::isReadOnly()
{
    QString file = m_path + "/" + m_name + ".bdp";
#ifdef NOAH_HOST_PORT           // without a project a single file is built
    return m_path != "" && ideReadOnly( file );
#endif
    QFileInfo info;
    info.setFile( file );
    return info.permission( QFileInfo::WriteUser | QFileInfo::ReadGroup ) == 0;
}

int IdeProj::removeFile( QString file )
{
    for ( uint i = 0; i < m_files.count(); i++ ) {
        if ( m_files[i] == file ) {
            m_files.remove( m_files.at( i ) );
            return 1;
        }
    }
    return 0;
}
