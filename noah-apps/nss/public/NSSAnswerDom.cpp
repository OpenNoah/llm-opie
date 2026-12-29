// The answers of a package.
#include <errno.h>
#include <stdio.h>
#include <iostream>
#include <qfile.h>
#include <qobject.h>
#include <qtextstream.h>
#include <qpe/noahrootfs.h>         // NOAH_PATH_C
#include "NSSAnswerDom.h"
#include "NSSDriver.h"
#include "NSSPublic.h"

QList<ExamAnswer> NSSAnswerDom::allAnswerList;

NSSAnswerDom::NSSAnswerDom( QString file )
{
    m_bookFile = file;
    if ( m_bookFile != "" )
        openFile( file );
    allAnswerList.setAutoDelete( true );
}

NSSAnswerDom::~NSSAnswerDom()
{
}

// The file has the number of the book as its name.
bool NSSAnswerDom::openFile( QString file )
{
    CREATEDIR( QString( NSS_SETTINGS ) + "/ans/" );
    NSSDriver driver( file );
    if ( !driver.isOpen() )
        return false;
    QString id = QString::number( driver.m_iBookId );
    m_fileName = QString( NSS_SETTINGS ) + "/ans/" + id + ".anx";
    return loadAnswer();
}

bool NSSAnswerDom::loadAnswer()
{
    QFile file( QObject::tr( m_fileName.latin1() ) );
    if ( !QFile::exists( QObject::tr( m_fileName.latin1() ) ) )
        return false;
    if ( !file.open( IO_ReadWrite ) )
        return false;
    if ( file.size() == 0 ) {
        file.close();
        return false;
    }
    if ( !m_doc.setContent( &file ) ) {
        NSSLOG( 91, ( " load dom:%s failed", m_fileName.latin1() ) )
        file.close();
#ifdef NOAH_HOST_ROOTFS     // a new one is written over it
        nssKeepBad( m_fileName );
#endif
        return false;
    }
    file.close();
    return true;
}

bool NSSAnswerDom::saveAnswer()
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

QDomNode NSSAnswerDom::loadRootNode()
{
    QDomNode node;
    if ( m_doc.isDocument() && !m_doc.isNull() ) {
        if ( m_doc.documentElement().nodeName() == "savedocument" )
            node = m_doc.documentElement();
    }
    return node;
}

QDomNode NSSAnswerDom::loadAnswerNode( QDomNode root )
{
    return root.firstChild();
}

QDomNode NSSAnswerDom::loadPathNode( QDomNode answer, QString path )
{
    QDomNode node;
    if ( path == "" )
        return node;
    node = answer.firstChild();
    while ( !node.isNull() && node.isElement() ) {
        if ( node.nodeName() == "path" ) {      // Vendor bug: another element is an endless loop.
            if ( path.compare( node.toElement().attribute( "typePath", "" ) ) == 0 )
                return node;
            node = node.nextSibling();
        }
#ifndef __mips__
        else
            node = node.nextSibling();
#endif
    }
    return node;
}

QDomElement NSSAnswerDom::createRootNode()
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

QDomElement NSSAnswerDom::createAnswerNode( QDomNode root )
{
    QDomElement node = m_doc.createElement( "answer" );
    root.appendChild( node );
    return node;
}

QDomElement NSSAnswerDom::createPathNode( QDomNode answer, QString path )
{
    QDomElement node = m_doc.createElement( "path" );
    if ( path.compare( "" ) != 0 ) {
        answer.appendChild( node );
        node.setAttribute( "typePath", path );
    }
    return node;
}

// Kept until saveAllAnswerList(), in place of an older one.
bool NSSAnswerDom::addAnswerItem( ExamAnswer answer )
{
    for ( int i = 0; i < (int)allAnswerList.count(); i++ ) {
        if ( allAnswerList.at( i )->file == m_bookFile && allAnswerList.at( i )->path == answer.path
             && allAnswerList.at( i )->directory == answer.directory ) {
            allAnswerList.remove( allAnswerList.at( i ) );
            break;
        }
    }
    ExamAnswer *item = new ExamAnswer;
    item->file = m_bookFile;
    item->path = answer.path;
    item->directory = answer.directory;
    item->id = answer.id;
    item->type = answer.type;
    item->time = answer.time;
    item->state = answer.state;
    item->score = answer.score;
    item->answer = answer.answer;
    allAnswerList.append( item );
    return true;
}

void NSSAnswerDom::addSubElement( QDomNode path, ExamAnswer answer )
{
    if ( path.isNull() )
        return;
    QDomNode sub = path.firstChild();
    bool found = false;
    while ( !sub.isNull() && sub.isElement() ) {
        if ( sub.nodeName() == "sub" && answer.directory.compare( sub.toElement().attribute( "directory", "" ) ) == 0 ) {
            sub.toElement().setAttribute( "type", answer.type );
            sub.toElement().setAttribute( "state", answer.state );
            sub.toElement().setAttribute( "score", answer.score );
            sub.toElement().setAttribute( "answer", answer.answer );
            found = true;
            break;
        }
        sub = sub.nextSibling();
    }
    if ( !found ) {
        if ( answer.directory != "" ) {
            QDomElement e = m_doc.createElement( "sub" );
            path.appendChild( e );
            e.setAttribute( "directory", answer.directory );
            e.toElement().setAttribute( "type", answer.type );
            e.toElement().setAttribute( "state", answer.state );
            e.toElement().setAttribute( "score", answer.score );
            e.toElement().setAttribute( "answer", answer.answer );
        }
    }
}

// each: the answers may be of several packages.
bool NSSAnswerDom::saveAllAnswerList( bool each )
{
    if ( each ) {
        for ( int i = 0; i < (int)allAnswerList.count(); i++ ) {
            openFile( allAnswerList.at( i )->file );
            QDomNode root = loadRootNode();
            if ( root.isNull() )
                root = createRootNode();
            QDomNode answers = loadAnswerNode( root );
            if ( answers.isNull() )
                answers = createAnswerNode( root );
            QDomNode node = loadPathNode( answers, allAnswerList.at( i )->path );
            if ( node.isNull() ) {
                QDomElement p = createPathNode( answers, allAnswerList.at( i )->path );
                addSubElement( p, *allAnswerList.at( i ) );
            } else
                addSubElement( node.toElement(), *allAnswerList.at( i ) );
            saveAnswer();
        }
    } else if ( allAnswerList.count() != 0 ) {
        openFile( allAnswerList.at( 0 )->file );
        QDomNode root = loadRootNode();
        if ( root.isNull() )
            root = createRootNode();
        QDomNode answers = loadAnswerNode( root );
        if ( answers.isNull() )
            answers = createAnswerNode( root );
        for ( int i = 0; i < (int)allAnswerList.count(); i++ ) {
            QDomNode node = loadPathNode( answers, allAnswerList.at( i )->path );
            if ( node.isNull() ) {
                QDomElement p = createPathNode( answers, allAnswerList.at( i )->path );
                addSubElement( p, *allAnswerList.at( i ) );
            } else
                addSubElement( node.toElement(), *allAnswerList.at( i ) );
        }
        saveAnswer();
    }
    allAnswerList.clear();
    return true;
}

bool NSSAnswerDom::getAnswerItem( ExamAnswer &answer )
{
    for ( int i = 0; i < (int)allAnswerList.count(); i++ ) {
        if ( allAnswerList.at( i )->path == answer.path ) {
            if ( allAnswerList.at( i )->directory == answer.directory ) {
                answer.id = allAnswerList.at( i )->id;
                answer.type = allAnswerList.at( i )->type;
                answer.time = allAnswerList.at( i )->time;
                answer.state = allAnswerList.at( i )->state;
                answer.score = allAnswerList.at( i )->score;
                answer.answer = allAnswerList.at( i )->answer;
                return true;
            }
        }
    }
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        return false;
    QDomNode answers = loadAnswerNode( root );
    if ( answers.isNull() )
        return false;
    bool ok = false;
    QDomNode node = answers.firstChild();
    while ( !node.isNull() && node.isElement() && node.nodeName() == "path" ) {
        if ( answer.path == node.toElement().attribute( "typePath", "" ) ) {
            QDomNode sub = node.firstChild();
            if ( !sub.isNull() ) {
                while ( !sub.isNull() && sub.isElement() && sub.nodeName() == "sub" ) {
                    if ( answer.directory == sub.toElement().attribute( "directory", "" ) ) {
                        if ( sub.toElement().hasAttribute( "type" ) )
                            answer.type = sub.toElement().attribute( "type", "0" ).toInt();
                        if ( sub.toElement().hasAttribute( "state" ) )
                            answer.state = sub.toElement().attribute( "state", "0" ).toInt();
                        if ( sub.toElement().hasAttribute( "score" ) )
                            answer.score = sub.toElement().attribute( "score", "0" ).toInt();
                        if ( sub.toElement().hasAttribute( "answer" ) )
                            answer.answer = sub.toElement().attribute( "answer", "" );
                        ok = true;
                        break;
                    }
                    sub = sub.nextSibling();
                }
            }
        }
        node = node.nextSibling();
    }
    return ok;
}

// The points of an exercise; an answer not written yet counts instead of the one in the file.
int NSSAnswerDom::getAnswerScore( QString path )
{
    int score = 0;
    for ( int i = 0; i < (int)allAnswerList.count(); i++ )
        if ( allAnswerList.at( i )->path == path )
            score += allAnswerList.at( i )->score;
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        return score;
    QDomNode answers = loadAnswerNode( root );
    if ( answers.isNull() )
        return score;
    QDomNode node = answers.firstChild();
    while ( !node.isNull() && node.isElement() && node.nodeName() == "path" ) {
        if ( path.compare( node.toElement().attribute( "typePath", "" ) ) == 0 ) {
            QDomNode sub = node.firstChild();
            if ( !sub.isNull() ) {
                while ( !sub.isNull() && sub.isElement() && sub.nodeName() == "sub" ) {
                    bool found = false;
                    for ( int i = 0; i < (int)allAnswerList.count(); i++ ) {
                        if ( allAnswerList.at( i )->path == node.toElement().attribute( "typePath", "" ) ) {
                            if ( allAnswerList.at( i )->directory == sub.toElement().attribute( "directory", "" ) ) {
                                found = true;
                                break;
                            }
                        }
                    }
                    if ( !found && sub.toElement().hasAttribute( "score" ) )
                        score += sub.toElement().attribute( "score", "0" ).toInt();
                    sub = sub.nextSibling();
                }
            }
        }
        node = node.nextSibling();
    }
    return score;
}

// RE: not called.
int NSSAnswerDom::getPathScore( const QString &path )
{
    return getAnswerScore( path );
}

// RE: not called.
bool NSSAnswerDom::isFinished( QString path )
{
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        return false;
    QDomNode answers = loadAnswerNode( root );
    if ( answers.isNull() )
        return false;
    bool ok = false;
    QDomNode node = answers.firstChild();
    while ( !node.isNull() && node.isElement() && node.nodeName() == "path" ) {
        if ( path == node.toElement().attribute( "typePath", "" ) ) {
            QDomNodeList list = node.childNodes();
            int count = node.toElement().attribute( "examCount", 0 ).toInt();
            if ( (uint)count > list.length() )
                break;
            QDomNode sub = node.firstChild();
            while ( !sub.isNull() && sub.isElement() && sub.nodeName() == "sub" ) {
                if ( sub.toElement().attribute( "state" ).toInt() != 2 ) {
                    ok = false;
                    break;
                }
                ok = true;
                sub = sub.nextSibling();
            }
        }
        node = node.nextSibling();
    }
    return ok;
}

// RE: not called.
bool NSSAnswerDom::getPathItem( ExamPath &item )
{
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        return false;
    QDomNode answers = loadAnswerNode( root );
    if ( answers.isNull() )
        return false;
    bool ok = false;
    QDomNode node = answers.firstChild();
    while ( !node.isNull() && node.isElement() && node.nodeName() == "path" ) {
        if ( item.path == node.toElement().attribute( "typePath", "" ) ) {
            if ( node.toElement().hasAttribute( "state" ) )
                item.state = node.toElement().attribute( "state", "0" ).toInt();
            if ( node.toElement().hasAttribute( "time" ) )
                item.time = node.toElement().attribute( "time", "0" ).toInt();
            if ( node.toElement().hasAttribute( "score" ) )
                item.score = node.toElement().attribute( "score", "0" ).toInt();
            if ( node.toElement().hasAttribute( "examCount" ) )
                item.examCount = node.toElement().attribute( "examCount", "0" ).toInt();
            ok = true;
        }
        node = node.nextSibling();
    }
    return ok;
}

// RE: not called.
bool NSSAnswerDom::addPathItem( ExamPath &item )
{
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        root = createRootNode();
    QDomNode answers = loadAnswerNode( root );
    if ( answers.isNull() )
        answers = createAnswerNode( root );
    QDomNode node = loadPathNode( answers, item.path );
    if ( node.isNull() ) {
        QDomElement p = createPathNode( answers, item.path );
        p.setAttribute( "state", item.state );
        p.setAttribute( "time", item.time );
        p.setAttribute( "score", item.score );
        p.setAttribute( "examCount", item.examCount );
    } else {
        node.toElement().setAttribute( "state", item.state );
        node.toElement().setAttribute( "time", item.time );
        node.toElement().setAttribute( "score", item.score );
        node.toElement().setAttribute( "examCount", item.examCount );
    }
    return saveAnswer();
}

// RE: not called.
int NSSAnswerDom::getInfoId( QString path )
{
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        return 0;
    QDomNode answers = loadAnswerNode( root );
    if ( answers.isNull() )
        return 0;
    int id = 0;
    QDomNode node = answers.firstChild();
    while ( !node.isNull() && node.isElement() && node.nodeName() == "path" ) {
        if ( path == node.toElement().attribute( "typePath", "" ) ) {
            if ( node.toElement().hasAttribute( "infoId" ) ) {
                id = node.toElement().attribute( "infoId", "0" ).toInt();
                break;
            }
        }
        node = node.nextSibling();
    }
    return id;
}

// RE: not called.
bool NSSAnswerDom::addInfoId( QString path, int id )
{
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        root = createRootNode();
    QDomNode answers = loadAnswerNode( root );
    if ( answers.isNull() )
        answers = createAnswerNode( root );
    if ( path == "" )
        return false;
    else {
        QDomNode node = loadPathNode( answers, path );
        if ( node.isNull() ) {
            QDomElement p = createPathNode( answers, path );
            p.setAttribute( "infoId", id );
        } else
            node.toElement().setAttribute( "infoId", id );
    }
    return saveAnswer();
}

// RE: not called.
QString NSSAnswerDom::getRawList( QString path, QString directory )
{
    QString value = "";
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        return value;
    QDomNode answers = loadAnswerNode( root );
    if ( answers.isNull() )
        return value;
    QDomNode node = answers.firstChild();
    while ( !node.isNull() && node.isElement() && node.nodeName() == "path" ) {
        if ( path == node.toElement().attribute( "typePath", "" ) ) {
            QDomNode sub = node.firstChild();
            if ( !sub.isNull() ) {
                while ( !sub.isNull() && sub.isElement() && sub.nodeName() == "sub" ) {
                    if ( directory == sub.toElement().attribute( "directory", "" ) ) {
                        if ( sub.toElement().hasAttribute( "rawList" ) )
                            value = sub.toElement().attribute( "rawList", "" );
                        break;
                    }
                    sub = sub.nextSibling();
                }
            }
        }
        node = node.nextSibling();
    }
    return value;
}

// RE: not called.
bool NSSAnswerDom::addRawList( QString path, QString directory, QString list )
{
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        root = createRootNode();
    QDomNode answers = loadAnswerNode( root );
    if ( answers.isNull() )
        answers = createAnswerNode( root );
    QDomNode node = loadPathNode( answers, path );
    if ( node.isNull() ) {
        QDomElement p = createPathNode( answers, path );
        QDomNode sub = p.firstChild();
        bool found = false;
        while ( !sub.isNull() && sub.isElement() ) {
            if ( sub.nodeName() == "sub" && directory.compare( sub.toElement().attribute( "directory", "" ) ) == 0 ) {
                sub.toElement().setAttribute( "rawList", list );
                found = true;
                break;
            }
            sub = sub.nextSibling();
        }
        if ( !found && directory != "" ) {
            QDomElement e = m_doc.createElement( "sub" );
            p.appendChild( e );
            e.toElement().setAttribute( "directory", directory );
            e.toElement().setAttribute( "rawList", list );
        }
    } else {
        QDomNode sub = node.toElement().firstChild();
        bool found = false;
        while ( !sub.isNull() && sub.isElement() ) {
            if ( sub.nodeName() == "sub" && directory.compare( sub.toElement().attribute( "directory", "" ) ) == 0 ) {
                sub.toElement().setAttribute( "rawList", list );
                found = true;
                break;
            }
            sub = sub.nextSibling();
        }
        if ( !found && directory != "" ) {
            QDomElement e = m_doc.createElement( "sub" );
            node.toElement().appendChild( e );
            e.toElement().setAttribute( "directory", directory );
            e.toElement().setAttribute( "rawList", list );
        }
    }
    return saveAnswer();
}

// RE: not called.
int NSSAnswerDom::getReadNumber( QString path, QString directory )
{
    int value = -1;
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        return value;
    QDomNode answers = loadAnswerNode( root );
    if ( answers.isNull() )
        return value;
    QDomNode node = answers.firstChild();
    while ( !node.isNull() && node.isElement() && node.nodeName() == "path" ) {
        if ( path == node.toElement().attribute( "typePath", "" ) ) {
            QDomNode sub = node.firstChild();
            if ( !sub.isNull() ) {
                while ( !sub.isNull() && sub.isElement() && sub.nodeName() == "sub" ) {
                    if ( directory == sub.toElement().attribute( "directory", "" ) ) {
                        if ( sub.toElement().hasAttribute( "number" ) )
                            value = sub.toElement().attribute( "number", "-1" ).toInt();
                        break;
                    }
                    sub = sub.nextSibling();
                }
            }
        }
        node = node.nextSibling();
    }
    return value;
}

bool NSSAnswerDom::addReadNumber( QString path, QString directory, int number )
{
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        root = createRootNode();
    QDomNode answers = loadAnswerNode( root );
    if ( answers.isNull() )
        answers = createAnswerNode( root );
    QDomNode node = loadPathNode( answers, path );
    if ( node.isNull() ) {
        QDomElement p = createPathNode( answers, path );
        QDomNode sub = p.firstChild();
        bool found = false;
        while ( !sub.isNull() && sub.isElement() ) {
            if ( sub.nodeName() == "sub" && directory.compare( sub.toElement().attribute( "directory", "" ) ) == 0 ) {
                sub.toElement().setAttribute( "number", number );
                found = true;
                break;
            }
            sub = sub.nextSibling();
        }
        if ( !found && directory != "" ) {
            QDomElement e = m_doc.createElement( "sub" );
            p.appendChild( e );
            e.toElement().setAttribute( "directory", directory );
            e.toElement().setAttribute( "number", number );
        }
    } else {
        QDomNode sub = node.toElement().firstChild();
        bool found = false;
        while ( !sub.isNull() && sub.isElement() ) {
            if ( sub.nodeName() == "sub" && directory.compare( sub.toElement().attribute( "directory", "" ) ) == 0 ) {
                sub.toElement().setAttribute( "number", number );
                found = true;
                break;
            }
            sub = sub.nextSibling();
        }
        if ( !found && directory != "" ) {
            QDomElement e = m_doc.createElement( "sub" );
            node.toElement().appendChild( e );
            e.toElement().setAttribute( "directory", directory );
            e.toElement().setAttribute( "number", number );
        }
    }
    return saveAnswer();
}

// RE: not called.
bool NSSAnswerDom::delAll()
{
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        return false;
    QDomNode node = root.firstChild();
    while ( !node.isNull() && node.isElement() && node.nodeName() == "answer" ) {
        root.removeChild( node );
        node = node.nextSibling();
    }
    return saveAnswer();
}

// RE: not called.
bool NSSAnswerDom::delPath( QString path )
{
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        return false;
    QDomNode answers = loadAnswerNode( root );
    if ( answers.isNull() )
        return false;
    QDomNode node = answers.firstChild();
    while ( !node.isNull() && node.isElement() ) {
        if ( node.nodeName() == "path" ) {      // Vendor bug: see loadPathNode().
            if ( path.compare( node.toElement().attribute( "typePath", "" ) ) == 0 )
                answers.removeChild( node );
            node = node.nextSibling();
        }
#ifndef __mips__
        else
            node = node.nextSibling();
#endif
    }
    return saveAnswer();
}

bool NSSAnswerDom::delAnswerItemPath( ExamAnswer answer )
{
    allAnswerList.clear();
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        return false;
    QDomNode answers = loadAnswerNode( root );
    if ( answers.isNull() )
        return false;
    QDomNode node = answers.firstChild();
    while ( !node.isNull() && node.isElement() ) {
        if ( node.nodeName() == "path" ) {      // Vendor bug: see loadPathNode().
            if ( answer.path.compare( node.toElement().attribute( "typePath", "" ) ) == 0 )
                node.parentNode().removeChild( node );
            node = node.nextSibling();
        }
#ifndef __mips__
        else
            node = node.nextSibling();
#endif
    }
    return saveAnswer();
}

// RE: not called.
bool NSSAnswerDom::delAnswerItem( ExamAnswer answer )
{
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        return false;
    QDomNode answers = loadAnswerNode( root );
    if ( answers.isNull() )
        return false;
    QDomNode node = answers.firstChild();
    while ( !node.isNull() && node.isElement() ) {
        if ( node.nodeName() == "path" ) {      // Vendor bug: see loadPathNode().
            if ( answer.path.compare( node.toElement().attribute( "typePath", "" ) ) == 0 ) {
                QDomNode sub = node.firstChild();
                while ( !sub.isNull() && sub.isElement() ) {
                    if ( sub.nodeName() == "sub" && answer.directory == sub.toElement().attribute( "directory", "" ) )
                        sub.parentNode().removeChild( sub );
                    sub = sub.nextSibling();
                }
            }
            node = node.nextSibling();
        }
#ifndef __mips__
        else
            node = node.nextSibling();
#endif
    }
    return saveAnswer();
}
