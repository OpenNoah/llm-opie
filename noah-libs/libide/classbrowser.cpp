#include <ctype.h>
#include <string.h>
#include <qfileinfo.h>
#include <qpixmap.h>
#include "classbrowser.h"
#include "ideglobal.h"
#include "method.xpm"

void ClassBrowser::enumerate( IdeDocList *docs )
{
    IdeDoc doc;
    QFileInfo info;
    CppBrowser cpp( m_view );
    JavaBrowser java( m_view );
    m_view->clear();
    for ( uint i = 0; i < docs->count(); i++ ) {
        doc = docs->getByPath( docs->pathAt( i ) );
        info.setFile( doc.getName() );
        if ( info.extension( false ) == "cpp" || info.extension( false ) == "cc" || info.extension( false ) == "cxx" ||
             info.extension( false ) == "h" || info.extension( false ) == "hpp" || info.extension( false ) == "hxx" )
            cpp.enumerate( doc.getContent().latin1() );
        else if ( info.extension( false ) == "java" )
            java.enumerate( doc.getContent().latin1() );
    }
}

void CppBrowser::parseMethods( const char *text, QListViewItem *parent, const char *name )
{
    char *copy = new char[strlen( text ) + 2];
    int open = 0;
    int closed = 0;
    int depth = 0;
    QPixmap icon( (const char **)private_xpm );
    if ( !copy )
        return;
    strcpy( copy, text );
    char *line = strtok( copy, "\n" );
    while ( line ) {
        int size = strlen( line );
        if ( strchr( line, '{' ) ) {
            open++;
            depth++;
        }
        if ( strchr( line, '}' ) ) {
            closed++;
            depth--;
        }
        if ( open && closed && open == closed )
            break;
        char *p = strstr( line, "//" );
        if ( p )
            *p = 0;
        if ( strstr( line, "public:" ) || strstr( line, "public slots:" ) )
            icon = QPixmap( (const char **)public_xpm );
        else if ( strstr( line, "protected:" ) || strstr( line, "protected slots:" ) )
            icon = QPixmap( (const char **)protected_xpm );
        else if ( strstr( line, "private:" ) || strstr( line, "private slots:" ) )
            icon = QPixmap( (const char **)private_xpm );
        if ( strchr( line, '(' ) && strchr( line, ')' ) && depth == 1 ) {
            char *method = strtok( line, ")" );
            for ( uint i = 0; i < strlen( method ); i++ ) {
                if ( !isspace( method[i] ) )
                    break;
                strcpy( method + i, method + i + 1 );
            }
            QListViewItem *item = new QListViewItem( parent );
            item->setText( 0, GBK->toUnicode( method ) + ")" );
            item->setPixmap( 0, icon );
        }
        line = strtok( line + size + 1, "\n" );
    }
    delete[] copy;
}

void JavaBrowser::parseMethods( const char *text, QListViewItem *parent, const char *name )
{
    char *copy = new char[strlen( text ) + 2];
    int closed = 0;
    int open = 1;
    QPixmap icon( (const char **)private_xpm );
    if ( !copy )
        return;
    strcpy( copy, text );
    char *line = strtok( copy, "\n" );
    while ( line ) {
        int size = strlen( line );
        if ( strchr( line, '{' ) )
            open++;
        if ( strchr( line, '}' ) )
            closed++;
        if ( open && closed && open == closed )
            break;
        char *p = strstr( line, "//" );
        if ( p )
            *p = 0;
        char *found;
        if ( strchr( line, '(' ) && strchr( line, ')' ) &&
             ( ( found = strstr( line, name ) ) || strstr( line, "public" ) || strstr( line, "protected" ) ||
               strstr( line, "private" ) ) ) {
            char *method;
            if ( ( p = strstr( line, "public " ) ) ) {
                icon = QPixmap( (const char **)public_xpm );
                method = strchr( p, ' ' );
                method++;
            } else if ( ( p = strstr( line, "protected " ) ) ) {
                icon = QPixmap( (const char **)protected_xpm );
                method = strchr( p, ' ' );
                method++;
            } else if ( ( p = strstr( line, "private " ) ) ) {
                icon = QPixmap( (const char **)private_xpm );
                method = strchr( p, ' ' );
                method++;
            } else if ( found ) {
                icon = QPixmap( (const char **)public_xpm );
                method = line;
            } else {
                icon = QPixmap( (const char **)private_xpm );
                method = line;
            }
            method = strtok( method, ")" );
            for ( uint i = 0; i < strlen( method ); i++ ) {
                if ( !isspace( method[i] ) )
                    break;
                strcpy( method + i, method + i + 1 );
            }
            QListViewItem *item = new QListViewItem( parent );
            item->setText( 0, GBK->toUnicode( method ) + ")" );
            item->setPixmap( 0, icon );
        }
        line = strtok( line + size + 1, "\n" );
    }
    delete[] copy;
}

void CppBrowser::parse( char *text )
{
    char *line = strtok( text, "\n" );
    while ( line ) {
        int size = strlen( line );
        char *p = strstr( line, "class " );
        if ( p && ( *line == ' ' || *line == 'c' ) && strncmp( line, "//", 2 ) != 0 ) {
            p = strtok( p, " " );
            if ( p ) {
                p = strtok( 0, "" );
                if ( p ) {
                    p = strchr( p, ' ' );
                    if ( p )
                        *p = 0;
                }
            }
        }
        line = strtok( line + size + 1, "\n" );
    }
}

void JavaBrowser::parse( char *text )
{
    char *line = strtok( text, "\n" );
    while ( line ) {
        int size = strlen( line );
        if ( ( strstr( line, "public class " ) || strstr( line, "protected class " ) ||
               strstr( line, "private class " ) || strstr( line, "public static class " ) ||
               strstr( line, "protected static class " ) || strstr( line, "private static class " ) ) &&
             strncmp( line, "//", 2 ) != 0 ) {
            char *p = strstr( line, "class " );
            p = strtok( p, " " );
            if ( p ) {
                p = strtok( 0, "" );
                if ( p ) {
                    p = strchr( p, ' ' );
                    if ( p )
                        *p = 0;
                }
            }
        }
        line = strtok( line + size + 1, "\n" );
    }
}

void ClassBrowser::enumerate( const char *text )
{
    char *copy = new char[strlen( text ) + 2];
    if ( !copy )
        return;
    strcpy( copy, text );
    parse( copy );
    delete[] copy;
}
