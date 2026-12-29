#ifndef NOAH_HOST_PORT          // hostide.cpp
#include <fcntl.h>
#include <pty.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include <iostream>
#include <qdir.h>
#include <qfileinfo.h>
#include "buildmgr.h"
#include "ideglobal.h"
#include "mkctrl.h"
#include "mkdesktop.h"

void ReapChild( int )
{
    int status;
    wait( &status );
}

BuildMgr::BuildMgr( QMultiLineEdit *output )
{
    m_data = new BuildMgrData( output );
    m_data->m_timer = new QTimer( this );
    m_data->m_timer->start( 10 );
    connect( m_data->m_timer, SIGNAL( timeout() ), this, SLOT( runTimeout() ) );
}

int BuildMgr::make( QString dir, QString opt, uint type )
{
    QString s( "" );
    if ( type & IDE_JAVA ) {
        m_command = "javac ";
        if ( opt == "" )
            m_command += QString( "-verbose -d " ) + dir + " @" + dir + "/" + "jmakefile";
        else
            m_command += QString( opt ) + " @" + dir + "/" + "jmakefile";
    } else
        m_command = "cd " + dir + "; make &";
    forken( 1 );
    return 1;
}

// Commands with fixed places: rm -rf and mkdir of /tmp/ipkg, cp and mv into it, ipkg-build on it
void BuildMgr::ipkg( IdeProj proj )
{
    MkCtrl ctrl;
    QString control = ctrl.getCtrlFile( proj );
    if ( control.isNull() )
        return;
    MkDesktop desktop( proj );
    QString entry = desktop.getDeskTopFile();
    m_command = "cd " + proj.getPath();
    m_command += ";rm -rf /tmp/ipkg;mkdir -p /tmp/ipkg/opt/QtPalmtop/apps2/expandapps/";
    m_command += " && ";
    m_command += GBK->toUnicode( "mkdir -p /tmp/ipkg/opt/QtPalmtop/bin/" );
    m_command += " && ";
    m_command += "mkdir -p  /tmp/ipkg/CONTROL/";
    m_command += " && ";
    m_command += "mv ";
    m_command += control;
    m_command += " /tmp/ipkg/CONTROL/";
    m_command += " && ";
    m_command += "mv ";
    m_command += entry;
    m_command += " /tmp/ipkg/opt/QtPalmtop/apps2/expandapps/";
    m_command += " && ";
    m_command += "/bin/cp -rf ";
    m_command += proj.getPath() + "/" + proj.getName();
    m_command += GBK->toUnicode( " /tmp/ipkg/opt/QtPalmtop/bin/" );
    if ( desktop.iconFile() != "" ) {
        m_command += " && ";
        m_command += GBK->toUnicode( "mkdir -p /tmp/ipkg/opt/QtPalmtop/pics/static/desktop/" );
        m_command += " && ";
        m_command += "/bin/cp -rf ";
        m_command += proj.getPath() + "/" + desktop.iconFile() + ".png";
        m_command += GBK->toUnicode( " /tmp/ipkg/opt/QtPalmtop/pics/static/desktop/" );
    }
    m_command += " && ";
    m_command += "ipkg-build /tmp/ipkg";
    forken( 10 );
}

int BuildMgr::run( QString dir, QString prog, QString args, uint type )
{
    if ( !( type & IDE_JAVA ) )
        m_command = "cd " + dir + "; embeddedkonsole ./" + prog + " " + args;
    forken( 2 );
    return 1;
}

int BuildMgr::hasMakefile( QString dir )
{
    QFileInfo info;
    QStringList names;
    names << "makefile" << "Makefile" << "GNUmakefile";
    for ( uint i = 0; i < 3; i++ ) {
        info.setFile( dir + "/" + names[i] );
        if ( info.exists() )
            return 1;
    }
    return 0;
}

int BuildMgr::compile( QString file, QString dir, QString opt, uint type )
{
    QString compiler( "" );
    QString s( "" );
    QFileInfo info;
    info.setFile( file );
    if ( type & IDE_C )
        compiler = "gcc";
    else if ( type & IDE_CPP )
        compiler = "g++";
    else if ( type & IDE_JAVA )
        compiler = "javac";
    else
        return 0;
    m_command = compiler + " ";
    if ( opt == "" ) {
        if ( compiler == "gcc" || compiler == "g++" )
            m_command += "-c -o ";
        else if ( compiler == "javac" )
            m_command += "-d ";
    } else {
        if ( compiler == "gcc" || compiler == "g++" )
            m_command += opt + " -c -o ";
        else if ( compiler == "javac" )
            m_command += opt + " -d ";
    }
    if ( dir == "" ) {
        if ( compiler == "gcc" || compiler == "g++" )
            m_command += "\"" + info.dirPath( true ) + "/" + info.baseName() + ".o\" \"" + file + "\"";
        else if ( compiler == "javac" )
            m_command += QString( "\"" ) + info.dirPath( true ) + "/" + "\" \"" + file + "\"";
    } else {
        if ( compiler == "gcc" || compiler == "g++" )
            m_command += "\"" + dir + "/" + info.baseName() + ".o\" \"" + file + "\"";
        else if ( compiler == "javac" )
            m_command += "\"" + dir + "/" + "\" \"" + file + "\"";
    }
    printf( "command:%s\n", m_command.latin1() );
    forken( 0 );
    return 1;
}

int BuildMgr::biuld( QString file, QString dir, QString opt, uint type )
{
    QString compiler( "" );
    QString s( "" );
    QFileInfo info;
    info.setFile( file );
    if ( type & IDE_C )
        compiler = "gcc";
    else if ( type & IDE_CPP )
        compiler = "g++";
    else if ( type & IDE_JAVA )
        compiler = "javac";
    else
        return 0;
    m_command = compiler + " ";
    if ( opt == "" ) {
        if ( compiler == "gcc" || compiler == "g++" )
            m_command += "-o ";
        else if ( compiler == "javac" )
            m_command += "-d ";
    } else {
        if ( compiler == "gcc" || compiler == "g++" )
            m_command += opt + " -o ";
        else if ( compiler == "javac" )
            m_command += QString( opt ) + " -d ";
    }
    if ( dir == "" ) {
        if ( compiler == "gcc" || compiler == "g++" )
            m_command += "\"" + info.dirPath( true ) + "/" + info.baseName() + "\" \"" + file + "\"";
        else if ( compiler == "javac" )
            m_command += QString( "\"" ) + info.dirPath( true ) + "/" + "\" \"" + file + "\"";
    } else {
        if ( compiler == "gcc" || compiler == "g++" )
            m_command += "\"" + dir + "/" + info.baseName() + "\" \"" + file + "\"";
        else if ( compiler == "javac" )
            m_command += "\"" + dir + "/" + "\" \"" + file + "\"";
    }
    printf( "command:%s\n", m_command.latin1() );
    forken( 0 );
    return 1;
}

void BuildMgr::runTimeout()
{
    char text[4096] = "";
    if ( read( m_data->m_master, text, sizeof text ) > 0 ) {
        QString s = GBK->toUnicode( text );
        m_data->m_output->setText( m_data->m_output->text() + s );
    }
}

void BuildMgr::tar( IdeProj proj )
{
    QString path = proj.getPath();
    QStringList files;
    QString file;
    int up = 0;
    int count = proj.m_files.count();
    for ( int i = 0; i < count; i++ ) {
        file = proj.m_files[i];
        int n = file.contains( "../" );
        file = proj.getAbsPath( file );
        files.append( file );
        if ( n > up )
            up = n;
    }
    file = path + "/" + proj.getName() + ".bdp";
    files.append( file );

    QDir dir;
    dir.setPath( path );
    while ( up > 0 ) {
        dir.cdUp();
        up--;
    }
    path = dir.absPath();
    m_command = "cd " + proj.getPath();
    m_command += ";tar -zvcf " + proj.getName() + ".tar.gz";
    m_command += " -C " + path;
    for ( uint k = 0; k < files.count(); k++ ) {
        QString name = files[k];
        name = name.remove( 0, path.length() + 1 );
        m_command += " " + name;
    }
    printf( "%s\n", (const char *)GBK->fromUnicode( m_command ) );
    forken( 10 );
}

int BuildMgr::cmd( QString command )
{
    QString s( "" );
    m_command = command;
    forken( 10 );
    return 1;
}

int BuildMgr::forken( int kind )
{
    signal( SIGCHLD, ReapChild );
    if ( openpty( &m_data->m_master, &m_data->m_slave, 0, 0, 0 ) < 0 ) {
        qWarning( "error: openpty() failed!" );
        return -3;
    }
    int flags = fcntl( m_data->m_master, F_GETFL, 0 );
    if ( fcntl( m_data->m_master, F_SETFL, flags | O_NONBLOCK ) != 0 ) {
        qWarning( "error: fcntl() failed!" );
        return -2;
    }
    m_data->m_pid = fork();
    if ( m_data->m_pid == 0 ) {
        dup2( m_data->m_slave, 0 );
        dup2( m_data->m_slave, 1 );
        dup2( m_data->m_slave, 2 );
        printf( "command: %s\n", (const char *)GBK->fromUnicode( m_command ) );
        printf( "============ %s ============\n", (const char *)GBK->fromUnicode( tr( "ready" ) ) );
        system( GBK->fromUnicode( m_command ) );
        kill( getpid(), SIGKILL );
        exit( -1 );
    }
    // Sent at once, not when the command has ended
    switch ( kind ) {
    case 0:
        emit compileDone();
        break;
    case 1:
        emit makeDone();
        break;
    case 10:
        emit cmdDone();
        break;
    }
    return 0;
}

void BuildMgr::retCompileDone()
{
    emit compileDone();
}

void BuildMgr::retMakeDone()
{
    emit makeDone();
}

void BuildMgr::retCmdDone()
{
    emit cmdDone();
}
#endif
