#ifndef CLASSBROWSER_H
#define CLASSBROWSER_H

#include <qlistview.h>
#include "idedoc.h"

// Finds the classes in the open files. Nothing uses it: the list is only cleared.
class ClassBrowser
{
public:
    ClassBrowser( QListView *view ) : m_view( view ) {}
    void enumerate( IdeDocList *docs );
    void enumerate( const char *text );
    virtual void parse( char *text ) = 0;
    virtual void parseMethods( const char *text, QListViewItem *parent, const char *name ) = 0;

    QListView *m_view;
};

class JavaBrowser : public ClassBrowser
{
public:
    JavaBrowser( QListView *view ) : ClassBrowser( view ) {}
    void parse( char *text );
    void parseMethods( const char *text, QListViewItem *parent, const char *name );
};

class CppBrowser : public ClassBrowser
{
public:
    CppBrowser( QListView *view ) : ClassBrowser( view ) {}
    void parse( char *text );
    void parseMethods( const char *text, QListViewItem *parent, const char *name );
};

#endif
