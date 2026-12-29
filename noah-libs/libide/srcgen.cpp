#include <fstream>
#include <qdatetime.h>
#include <qfileinfo.h>
#include "ideglobal.h"
#include "srcgen.h"
#ifdef NOAH_HOST_PORT
#include "hostide.h"
#endif

using namespace std;

CPPGen::CPPGen( const char *file, const char *proj, const char *author )
    : CGen( file, proj, author )
{
}

JavaGen::JavaGen( const char *file, const char *proj, const char *author )
    : CGen( file, proj, author )
{
}

CGen::CGen( const char *file, const char *proj, const char *author )
{
    create( file, proj, author );
}

int CGen::create( const char *file, const char *proj, const char *author )
{
    return SrcGen::create( file, GBK->fromUnicode( head( file, proj, author ) ) );
}

int CPPGen::createMainImp( const char *file, const char *proj, const char *author )
{
    return CGen::createMainImp( file, proj, author );
}

int CGen::createMainImp( const char *file, const char *proj, const char *author )
{
    QString text = head( file, proj, author ) + "\n\n" + body();
    return SrcGen::create( file, GBK->fromUnicode( text ) );
}

int JavaGen::createMainImp( const char *file, const char *proj, const char *author )
{
    QString text = head( file, proj, author ) + "\n\n" + body( proj );
    return SrcGen::create( file, GBK->fromUnicode( text ) );
}

QString CGen::head( const char *file, const char *proj, const char *author )
{
    QString text( "" );
    QString month( "" );
    QString day( "" );
    QString year( "" );
    QFileInfo info;
    QDate date = QDate::currentDate();
    month.setNum( date.month() );
    day.setNum( date.day() );
    year.setNum( date.year() );
    info.setFile( GBK->toUnicode( file ) );
    text = QString( "/**************************************\n" ) + " *FILE    :" + info.fileName() + "\n" +
           " *PROJECT :" + GBK->toUnicode( proj ) + "\n";
    if ( author )
        text += QString( " *AUTHOR  :" ) + GBK->toUnicode( author ) + "\n";
    text += QString( " *CREATED :" ) + month + "/" + day + "/" + year + "\n" +
            "***************************************/";
    return text;
}

QString CGen::body()
{
    return QString( "int main(int argc, char *argv[])\n" ) + "{\n" + "\treturn 0;\n" + "}\n";
}

QString JavaGen::body( const char *proj )
{
    return QString( "public class " ) + proj + " {\n" + "\tpublic static void main(String[] args) {\n\n" + "\t}\n" +
           "}\n";
}

int SrcGen::create( const char *file, const char *text )
{
#ifdef NOAH_HOST_PORT
    QFile::remove( GBK->toUnicode( file ) );        // a new one, in UTF-8
    return ideWrite( GBK->toUnicode( file ), GBK->toUnicode( text ) );
#endif
    ofstream out( file );
    if ( out.fail() )
        return 0;
    out << text;
    out.close();
    return 1;
}

SrcGen::SrcGen( const char *file )
{
    create( file );
}

int SrcGen::create( const char *file )
{
#ifdef NOAH_HOST_PORT
    return create( file, "" );
#endif
    ofstream out( file );
    if ( out.fail() )
        return 0;
    out.close();
    return 1;
}
