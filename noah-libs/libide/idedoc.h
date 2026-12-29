#ifndef IDEDOC_H
#define IDEDOC_H

#include <qfileinfo.h>
#include <qstring.h>
#include <qstringlist.h>
#include <qvaluelist.h>
#ifdef NOAH_HOST_PORT
#include "hostide.h"
#endif

class IdeDoc
{
public:
    IdeDoc()
    {
        m_path = m_name = m_content = "";
        m_modified = false;
    }

    IdeDoc &operator=( IdeDoc doc )
    {
        m_path = doc.getPath();
        m_name = doc.getName();
        m_content = doc.getContent();
        m_modified = doc.m_modified;
        return *this;
    }

    void set( QString path, QString name, QString content )
    {
        m_path = path;
        m_name = name;
        m_content = content;
    }

    QString getPath() { return m_path; }
    QString getName() { return m_name; }
    QString getContent() { return m_content; }
    bool isModified() { return m_modified; }
    void setContent( QString content ) { m_content = content; }
    void setModified( bool modified ) { m_modified = modified; }
    int isReadOnly()
    {
        if ( m_path.compare( "" ) == 0 )
            return true;
#ifdef NOAH_HOST_PORT
        return ideReadOnly( m_path );
#endif
        QFileInfo info;
        info.setFile( m_path );
        return info.permission( QFileInfo::WriteUser | QFileInfo::ReadGroup ) == false;
    }

    QString m_path;
    QString m_name;
    QString m_content;
    bool m_modified;
};

// The open files, one list for each member of IdeDoc
class IdeDocList
{
public:
    IdeDocList() {}

    int add( IdeDoc &doc );
    int remove( IdeDoc &doc );
    void update( IdeDoc &doc );
    IdeDoc getByName( QString name );
    IdeDoc getByPath( QString path );

    uint count() const { return m_paths.count(); }
    QString pathAt( uint i ) const { return m_paths[i]; }

    QStringList m_paths;
    QStringList m_names;
    QStringList m_contents;
    QValueList<bool> m_modified;
};

#endif
