// The medals, and how often something was read.
#include <stdio.h>
#include <iostream>
#include <qfile.h>
#include <qobject.h>
#include <qtextstream.h>
#include <qpe/noahrootfs.h>         // NOAH_PATH_C
#include "NSSMedalDom.h"
#include "NSSPublic.h"

NSSMedalDom::NSSMedalDom()
{
    m_fileName = QString( NSS_SETTINGS ) + "/medal.mex";
    loadMedal();
}

NSSMedalDom::~NSSMedalDom()
{
}

void NSSMedalDom::loadMedal()
{
    QFile file( QObject::tr( m_fileName.latin1() ) );
    if ( !QFile::exists( QObject::tr( m_fileName.latin1() ) ) )
        return;
    if ( file.open( IO_ReadWrite ) ) {
        if ( file.size() != 0 && !m_doc.setContent( &file ) ) {
            NSSLOG( 70, ( "load dom :%s failed ", m_fileName.latin1() ) )
            file.close();
#ifdef NOAH_HOST_ROOTFS
            nssKeepBad( m_fileName );
#else
            remove( m_fileName.latin1() );
#endif
            return;
        }
        file.close();
    }
}

bool NSSMedalDom::saveMedal()
{
    FILE *fp = fopen( NOAH_PATH_C( m_fileName.latin1() ), "w+" );
    if ( !fp ) {
#ifndef NOAH_HOST_ROOTFS    // host: what is there stays
        if ( QFile::exists( QObject::tr( m_fileName.latin1() ) ) )
            QFile::remove( QObject::tr( m_fileName.latin1() ) );
#endif
        return false;
    }
    QTextStream stream( fp, IO_WriteOnly );
    stream.setEncoding( QTextStream::Latin1 );
    m_doc.save( stream, 4 );
#ifdef NOAH_HOST_PORT
    stream.unsetDevice();       // before fclose()
#endif
    fflush( fp );
    fclose( fp );
    return true;
}

QDomNode NSSMedalDom::loadRootNode()
{
    QDomNode node;
    if ( m_doc.isDocument() && !m_doc.isNull() ) {
        if ( m_doc.documentElement().nodeName() == "savedocument" )
            node = m_doc.documentElement();
    }
    return node;
}

QDomNode NSSMedalDom::loadMedalNode( QDomNode root )
{
    return root.firstChild();
}

QDomNode NSSMedalDom::loadFileNode( QDomNode medal, int file )
{
    QDomNode node = medal.firstChild();
    while ( !node.isNull() && node.isElement() ) {
        if ( node.nodeName() == "file" && node.toElement().attribute( "fileid", "0" ).toInt() == file )
            return node;
        node = node.nextSibling();
    }
    return node;
}

QDomNode NSSMedalDom::loadPathNode( QDomNode file, QString path )
{
    QDomNode node = file.firstChild();
    while ( !node.isNull() && node.isElement() ) {
        if ( node.nodeName() == "path" && path.compare( node.toElement().attribute( "pathname", "0" ) ) == 0 )
            return node;
        node = node.nextSibling();
    }
    return node;
}

QDomElement NSSMedalDom::createRootNode()
{
    QDomElement root;
    if ( !m_doc.isNull() )
        return root;
    m_doc = QDomDocument( "nssxml" );
    QDomNode head = m_doc.createProcessingInstruction( "xml", "version=\"1.0\" encoding=\"unicode\"" );
    root = m_doc.createElement( "savedocument" );
    m_doc.appendChild( head );
    m_doc.appendChild( root );
    return root;
}

QDomElement NSSMedalDom::createMedalNode( QDomNode root )
{
    QDomElement node = m_doc.createElement( "medal" );
    root.appendChild( node );
    return node;
}

QDomElement NSSMedalDom::createFileNode( QDomNode medal, int file )
{
    QDomElement node = m_doc.createElement( "file" );
    medal.appendChild( node );
    node.setAttribute( "fileid", file );
    return node;
}

QDomElement NSSMedalDom::createPathNode( QDomNode file, QString path, int kind, int count )
{
    QDomElement node = m_doc.createElement( "path" );
    file.appendChild( node );
    if ( path != "" ) {
        node.setAttribute( "pathname", path );
        if ( kind == AWARD ) {
            if ( count > 0 )
                node.toElement().setAttribute( "awardCount", count );
        } else {
            if ( count > 0 )
                node.toElement().setAttribute( "readCount", count );
        }
    }
    return node;
}

bool NSSMedalDom::addMedalItem( int file, QString path, int kind, int count )
{
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        root = createRootNode();
    QDomNode medal = loadMedalNode( root );
    if ( medal.isNull() )
        medal = createMedalNode( root );
    QDomNode node = loadFileNode( medal, file );
    if ( node.isNull() ) {
        node = createFileNode( medal, file );
        createPathNode( node, path, kind, count );
    } else {
        QDomNode p = loadPathNode( node, path );
        if ( p.isNull() )
            p = createPathNode( node, path, kind, count );
        else if ( p.toElement().hasAttribute( "pathname" ) ) {
            if ( kind == AWARD ) {
                if ( count > 0 )
                    p.toElement().setAttribute( "awardCount", count );
            } else {
                if ( count > 0 )
                    p.toElement().setAttribute( "readCount", count );
            }
        }
    }
    return saveMedal();
}

// The sum of all whose path begins like this one.
NSSMedal NSSMedalDom::getMedalItem( int file, QString path )
{
    NSSMedal medals;
    medals.readCount = 0;
    medals.awardCount = 0;
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        return medals;
    QDomNode medal = loadMedalNode( root );
    if ( medal.isNull() )
        return medals;
    QDomNode node = loadFileNode( medal, file );
    if ( node.isNull() )
        return medals;
    QDomNode p = node.firstChild();
    int award = 0;
    int read = 0;
    while ( !p.isNull() && p.isElement() ) {
        if ( p.nodeName() == "path" && path == p.toElement().attribute( "pathname", "0" ).left( path.length() ) ) {
            if ( p.toElement().hasAttribute( "awardCount" ) )
                award += p.toElement().attribute( "awardCount", "0" ).toInt();
            if ( p.toElement().hasAttribute( "readCount" ) )
                read += p.toElement().attribute( "readCount", "0" ).toInt();
        }
        p = p.nextSibling();
    }
    medals.awardCount = award;
    medals.readCount = read;
    return medals;
}

bool NSSMedalDom::delMedalItem( int file, QString path )
{
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        return false;
    QDomNode medal = loadMedalNode( root );
    if ( medal.isNull() )
        return false;
    bool ok = false;
    {
        QDomNode node = loadFileNode( medal, file );
        if ( !node.isNull() ) {
            QDomNode p = loadPathNode( node, path );
            if ( !p.isNull() ) {
                node.removeChild( p );
                ok = true;
            }
        }
    }
    if ( ok )
        return saveMedal();
    return false;
}

// RE: not called.
bool NSSMedalDom::delAll()
{
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        return false;
    {
        QDomNode node = root.firstChild();
        while ( !node.isNull() && node.isElement() && node.nodeName() == "medal" ) {
            root.removeChild( node );
            node = node.nextSibling();
        }
    }
    return saveMedal();
}
