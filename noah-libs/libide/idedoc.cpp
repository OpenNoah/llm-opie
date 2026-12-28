#include "idedoc.h"

int IdeDocList::remove( IdeDoc &doc )
{
    for ( uint i = 0; i < count(); i++ ) {
        if ( m_paths[i] == doc.getPath() ) {
            m_paths.remove( m_paths.at( i ) );
            m_names.remove( m_names.at( i ) );
            m_contents.remove( m_contents.at( i ) );
            m_modified.remove( m_modified.at( i ) );
            return 1;
        }
    }
    return 0;
}

int IdeDocList::add( IdeDoc &doc )
{
    for ( uint i = 0; i < count(); i++ ) {
        if ( m_paths[i] == doc.getPath() )
            return 0;
    }
    m_paths.append( doc.getPath() );
    m_names.append( doc.getName() );
    m_contents.append( doc.getContent() );
    m_modified.append( doc.isModified() );
    return 1;
}

IdeDoc IdeDocList::getByPath( QString path )
{
    IdeDoc doc;
    for ( uint i = 0; i < count(); i++ ) {
        if ( m_paths[i] == path ) {
            doc.set( m_paths[i], m_names[i], m_contents[i] );
            doc.setModified( m_modified[i] );
            return doc;
        }
    }
    return doc;
}

void IdeDocList::update( IdeDoc &doc )
{
    for ( uint i = 0; i < count(); i++ ) {
        if ( m_paths[i] == doc.getPath() ) {
            m_contents[i] = doc.getContent();
            m_modified[i] = doc.isModified();
            return;
        }
    }
}

IdeDoc IdeDocList::getByName( QString name )
{
    IdeDoc doc;
    for ( uint i = 0; i < count(); i++ ) {
        if ( m_names[i] == name ) {
            doc.set( m_paths[i], m_names[i], m_contents[i] );
            doc.setModified( m_modified[i] );
            return doc;
        }
    }
    return doc;
}
