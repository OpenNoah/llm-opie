#ifndef SRCGEN_H
#define SRCGEN_H

#include <qstring.h>

// Writes new source files
class SrcGen
{
public:
    SrcGen() {}
    SrcGen( const char *file );
    int create( const char *file );
    int create( const char *file, const char *text );
};

class CGen : public SrcGen
{
public:
    CGen() {}
    CGen( const char *file, const char *proj, const char *author );
    int create( const char *file, const char *proj, const char *author );
    virtual int createMainImp( const char *file, const char *proj, const char *author );
    QString head( const char *file, const char *proj, const char *author );
    QString body();
};

class CPPGen : public CGen
{
public:
    CPPGen() {}
    CPPGen( const char *file, const char *proj, const char *author );
    int createMainImp( const char *file, const char *proj, const char *author );
};

class JavaGen : public CGen
{
public:
    JavaGen() {}
    JavaGen( const char *file, const char *proj, const char *author );
    int createMainImp( const char *file, const char *proj, const char *author );
    QString body( const char *proj );
};

#endif
