#ifndef CUSTTOOLMGR_H
#define CUSTTOOLMGR_H

#include <qstring.h>
#include <qstringlist.h>

// Own commands of the user: lines "tool=name in the menu"
class CustToolMgr
{
public:
    bool load( QString file );
    bool save( QString file );
    void add( QString tool, QString alias );
    bool remove( QString tool );

    QStringList m_tools;
    QStringList m_aliases;
};

#endif
