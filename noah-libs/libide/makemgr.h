#ifndef MAKEMGR_H
#define MAKEMGR_H

#include <qstring.h>
#include <qstringlist.h>
#include "ideproj.h"

class MakeType
{
public:
    virtual int create( IdeProj *proj ) = 0;
    int writeFile( QString file, QString text );
};

// The list of the Java files for "javac @jmakefile"
class JMakeMgr : public MakeType
{
public:
    int create( IdeProj *proj );
};

// The makefile of a C or C++ project
class MakeMgr : public MakeType
{
public:
    int create( IdeProj *proj );
    QString getDeps( QString file );
    QString getAllObjs( QStringList *files );
};

#endif
