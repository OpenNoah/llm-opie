#include <string.h>
#include <fstream>
#include <qpe/noahrootfs.h>
#include <qfileinfo.h>
#include "fileutil.h"
#include "ideglobal.h"
#include "syntaxmgr.h"

using namespace std;

class Syntax
{
public:
    void addExt( QString ext )
    {
        m_exts.append( QString( ext ) );
    }
    void addKeyword( QString word )
    {
        m_keywords.append( QString( word ) );
    }

    QStringList m_exts;
    QStringList m_keywords;
    QString m_slc;
    QString m_smlc;
    QString m_emlc;
};

SyntaxMgr::SyntaxMgr()
{
    QString file = g_ide_cfg_path + "conf" + "/" + "lang.kdf";
    QFileInfo info( file );
    if ( !info.exists() ) {
        QString from = g_ide_cfg_path + "lang.kdf";
        FileUtil::copy( from.latin1(), file.latin1() );
    }
}

int SyntaxMgr::load()
{
    char line[2056];
    QString file = g_ide_cfg_path + "conf" + "/" + "lang.kdf";
    fstream in( NOAH_PATH_C(file.latin1()), ios::in | ios::out );
    if ( in.fail() )
        return 0;
    while ( true ) {
        if ( in.eof() )
            break;
        in.getline( line, sizeof line );
        if ( in.eof() )
            break;
        if ( strstr( line, "[EXT]=" ) ) {
            Syntax *syntax = new Syntax;
            if ( !syntax ) {
                in.close();
                return 0;
            }
            strtok( line, "=" );
            char *p = strtok( 0, ":" );
            while ( p ) {
                syntax->addExt( GBK->toUnicode( p ).stripWhiteSpace() );
                p = strtok( 0, ":" );
            }
            while ( !in.eof() ) {
                if ( strstr( line, "[/KW]" ) )
                    break;
                in.getline( line, sizeof line );
                if ( in.eof() )
                    break;
                if ( strstr( line, "[SLC]=" ) ) {
                    strtok( line, "=" );
                    p = strtok( 0, ":" );
                    if ( p )
                        syntax->m_slc = GBK->toUnicode( p ).stripWhiteSpace();
                } else if ( strstr( line, "[SMLC]=" ) ) {
                    strtok( line, "=" );
                    p = strtok( 0, ":" );
                    if ( p )
                        syntax->m_smlc = GBK->toUnicode( p ).stripWhiteSpace();
                } else if ( strstr( line, "[EMLC]=" ) ) {
                    strtok( line, "=" );
                    p = strtok( 0, ":" );
                    if ( p )
                        syntax->m_emlc = GBK->toUnicode( p ).stripWhiteSpace();
                } else if ( strstr( line, "[KW]" ) ) {
                    memset( line, 0, sizeof line );
                    while ( true ) {
                        in.getline( line, sizeof line );
                        if ( in.eof() || strstr( line, "[/KW]" ) )
                            break;
                        syntax->addKeyword( GBK->toUnicode( line ).stripWhiteSpace() );
                        memset( line, 0, sizeof line );
                    }
                }
            }
        }
    }
    in.close();
    return 1;
}

QString SyntaxMgr::slc( QString ext )
{
    return "";
}

QString SyntaxMgr::smlc( QString ext )
{
    return "";
}

QString SyntaxMgr::emlc( QString ext )
{
    return "";
}

QStringList *SyntaxMgr::keywords( QString ext )
{
    return 0;
}

int SyntaxMgr::save()
{
    return 0;
}

SyntaxMgr::~SyntaxMgr()
{
}
