// The calendar of what was learned.
#include <stdio.h>
#include <iostream>
#include <qfile.h>
#include <qobject.h>
#include <qtextstream.h>
#include <qpe/noahrootfs.h>         // NOAH_PATH_C
#include "NSSCalendarDom.h"
#include "NSSPublic.h"

NSSCalendarDom::NSSCalendarDom( QString file )
{
    m_fileName = file;
    QDate date = QDate::currentDate();
    m_date = QString::number( date.year() ) + "." + QString::number( date.month() ) + "." + QString::number( date.day() );
    loadCalendar();
}

NSSCalendarDom::~NSSCalendarDom()
{
}

void NSSCalendarDom::loadCalendar()
{
    QFile file( QObject::tr( m_fileName.latin1() ) );
    if ( !QFile::exists( QObject::tr( m_fileName.latin1() ) ) )
        return;
    if ( file.open( IO_ReadWrite ) ) {
        if ( file.size() == 0 || m_doc.setContent( &file ) )
            file.close();
        else {
            NSSLOG( 74, ( " load dom:%s failed", m_fileName.latin1() ) )
            file.close();
#ifdef NOAH_HOST_ROOTFS     // a new one is written over it
            nssKeepBad( m_fileName );
#endif
        }
    }
}

bool NSSCalendarDom::saveCalendar()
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

QDomNode NSSCalendarDom::loadRootNode()
{
    QDomNode node;
    if ( m_doc.isDocument() && !m_doc.isNull() ) {
        if ( m_doc.documentElement().nodeName() == "savedocument" )
            node = m_doc.documentElement();
    }
    return node;
}

QDomNode NSSCalendarDom::loadCalendarNode( QDomNode root )
{
    return root.firstChild();
}

QDomNode NSSCalendarDom::loadDateNode( QDomNode calendar, QString date )
{
    QDomNode node;
    if ( date == "" )
        return node;
    node = calendar.firstChild();
    while ( !node.isNull() && node.isElement() ) {
        if ( node.nodeName() == "date" && date.compare( node.toElement().attribute( "dateName", "" ) ) == 0 )
            return node;
        node = node.nextSibling();
    }
    return node;
}

// RE: not called.
QDomNode NSSCalendarDom::loadSubjectNode( QDomNode date, QString subject )
{
    QDomNode node;
    if ( subject == "" )
        return node;
    node = date.firstChild();
    while ( !node.isNull() && node.isElement() ) {
        if ( node.nodeName() == "subject" && subject.compare( node.toElement().attribute( "subjectType", "0" ) ) == 0 )
            return node;
        node = node.nextSibling();
    }
    return node;
}

QDomElement NSSCalendarDom::createRootNode()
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

QDomElement NSSCalendarDom::createCalendarNode( QDomNode root )
{
    QDomElement node = m_doc.createElement( "calendar" );
    root.appendChild( node );
    return node;
}

QDomElement NSSCalendarDom::createDateNode( QDomNode calendar, QString date )
{
    QDomElement node = m_doc.createElement( "date" );
    if ( date.compare( "" ) != 0 ) {
        calendar.appendChild( node );
        node.setAttribute( "dateName", date );
    }
    return node;
}

// RE: not called.
QDomElement NSSCalendarDom::createSubjectNode( QDomNode date, QString subject )
{
    QDomElement node = m_doc.createElement( "subject" );
    date.appendChild( node );
    node.setAttribute( "subjectType", subject );
    return node;
}

// RE: not called.
void NSSCalendarDom::addSubElement( QDomNode subject, RZCalendarContent item )
{
    if ( subject.isNull() )
        return;
    if ( subject.toElement().hasAttribute( "captureNum" ) )
        subject.toElement().setAttribute( "captureNum", item.captureNum + subject.toElement().attribute( "captureNum", "0" ).toInt() );
    else
        subject.toElement().setAttribute( "captureNum", item.captureNum );
    QDomNode sub = subject.firstChild();
    bool found = false;
    while ( !sub.isNull() && sub.isElement() ) {
        if ( sub.nodeName() == "sub" && item.path.compare( sub.toElement().attribute( "strPath", "" ) ) == 0 ) {
            sub.toElement().setAttribute( "showType", item.showType );
            sub.toElement().setAttribute( "showContent", item.showContent );
            found = true;
            break;
        }
        sub = sub.nextSibling();
    }
    if ( !found && item.path != "" ) {
        QDomElement e = m_doc.createElement( "sub" );
        subject.appendChild( e );
        e.setAttribute( "strPath", item.path );
        e.toElement().setAttribute( "showType", item.showType );
        e.toElement().setAttribute( "showContent", item.showContent );
    }
}

// RE: does nothing in the vendor's program.
int NSSCalendarDom::addCalendarItem( RZCalendarContent )
{
    return 0;
}

// RE: not called.
int NSSCalendarDom::delCalendarItem( RZCalendarContent )
{
    return 0;
}

bool NSSCalendarDom::addTime( int time )
{
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        root = createRootNode();
    QDomNode calendar = loadCalendarNode( root );
    if ( calendar.isNull() )
        calendar = createCalendarNode( root );
    QDomNode node = loadDateNode( calendar, m_date );
    if ( node.isNull() ) {
        QDomElement e = createDateNode( calendar, m_date );
        e.setAttribute( "time", time );
    } else if ( node.toElement().hasAttribute( "time" ) )
        node.toElement().setAttribute( "time", node.toElement().attribute( "time", "0" ).toInt() + time );
    return saveCalendar();
}

// RE: the points are not written in the vendor's program.
bool NSSCalendarDom::addTimeAddIntegral( int time, int integral, int, int )
{
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        root = createRootNode();
    QDomNode calendar = loadCalendarNode( root );
    if ( calendar.isNull() )
        calendar = createCalendarNode( root );
    QDomNode node = loadDateNode( calendar, m_date );
    if ( node.isNull() ) {
        QDomElement e = createDateNode( calendar, m_date );
        e.setAttribute( "time", time );
    } else if ( node.toElement().hasAttribute( "time" ) )
        node.toElement().setAttribute( "time", node.toElement().attribute( "time", "0" ).toInt() + time );
    return saveCalendar();
}

// RE: not called.
double NSSCalendarDom::getIntegral()
{
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        return 0;
    QDomNode calendar = loadCalendarNode( root );
    if ( calendar.isNull() )
        return 0;
    QDomNode node = calendar.firstChild();
    while ( !node.isNull() && node.isElement() && node.nodeName() == "date" ) {
        if ( m_date == node.toElement().attribute( "dateName", "" ) ) {
            if ( node.toElement().hasAttribute( "integral" ) )
                return node.toElement().attribute( "integral", "0" ).toDouble();
            break;
        }
        node = node.nextSibling();
    }
    return 0;
}

// RE: not called.
double NSSCalendarDom::getIntegral( QDate date )
{
    QString name = QString::number( date.year() ) + "." + QString::number( date.month() ) + "." + QString::number( date.day() );
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        return 0;
    QDomNode calendar = loadCalendarNode( root );
    if ( calendar.isNull() )
        return 0;
    QDomNode node = calendar.firstChild();
    while ( !node.isNull() && node.isElement() && node.nodeName() == "date" ) {
        if ( name == node.toElement().attribute( "dateName", "" ) ) {
            if ( node.toElement().hasAttribute( "integral" ) )
                return node.toElement().attribute( "integral", "0" ).toDouble();
            break;
        }
        node = node.nextSibling();
    }
    return 0;
}

int NSSCalendarDom::getCalendarTime( QDate date )
{
    QString name = QString::number( date.year() ) + "." + QString::number( date.month() ) + "." + QString::number( date.day() );
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        return -1;
    QDomNode calendar = loadCalendarNode( root );
    if ( calendar.isNull() )
        return -1;
    QDomNode node = calendar.firstChild();
    while ( !node.isNull() && node.isElement() && node.nodeName() == "date" ) {
        if ( name == node.toElement().attribute( "dateName", "" ) ) {
            if ( node.toElement().hasAttribute( "time" ) )
                return node.toElement().attribute( "time", "0" ).toInt();
            break;
        }
        node = node.nextSibling();
    }
    return -1;
}

QList<RZCalendarContent> NSSCalendarDom::getCalendarData( QDate date )
{
    QString name = QString::number( date.year() ) + "." + QString::number( date.month() ) + "." + QString::number( date.day() );
    QList<RZCalendarContent> list;
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        return list;
    QDomNode calendar = loadCalendarNode( root );
    if ( calendar.isNull() )
        return list;
    QDomNode node = calendar.firstChild();
    while ( !node.isNull() && node.isElement() && node.nodeName() == "date" ) {
        if ( name == node.toElement().attribute( "dateName", "" ) ) {
            QDomNode subject = node.firstChild();
            while ( !subject.isNull() && subject.isElement() && subject.nodeName() == "subject" ) {
                RZCalendarContent *item = new RZCalendarContent;
                item->date = name;
                if ( node.toElement().hasAttribute( "time" ) )
                    item->time = node.toElement().attribute( "time", "0" ).toInt();
                if ( node.toElement().hasAttribute( "integral" ) )
                    item->integral = node.toElement().attribute( "integral", "0" ).toInt();
                if ( subject.toElement().hasAttribute( "captureNum" ) )
                    item->captureNum = subject.toElement().attribute( "captureNum", "0" ).toInt();
                if ( subject.toElement().hasAttribute( "subjectType" ) )
                    item->subject = subject.toElement().attribute( "subjectType", "0" ).toInt();
                QDomNode sub = subject.firstChild();
                if ( !sub.isNull() ) {
                    while ( !sub.isNull() && sub.isElement() && sub.nodeName() == "sub" ) {
                        if ( sub.toElement().hasAttribute( "showType" ) )
                            item->showType += sub.toElement().attribute( "showType", "0" ) + ";";
                        if ( sub.toElement().hasAttribute( "showContent" ) )
                            item->showContent += sub.toElement().attribute( "showContent", "0" ) + ";";
                        sub = sub.nextSibling();
                    }
                }
                list.append( item );
                subject = subject.nextSibling();
            }
            break;
        }
        node = node.nextSibling();
    }
    return list;
}

// RE: not called.
void NSSCalendarDom::delAll()
{
    QDomNode root = loadRootNode();
    if ( root.isNull() )
        return;
    QDomNode node = root.firstChild();
    while ( !node.isNull() && node.isElement() && node.nodeName() == "calendar" ) {
        root.removeChild( node );
        node = node.nextSibling();
    }
    saveCalendar();
}
