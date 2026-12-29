#include <string.h>
#include <fstream>
#include <qpe/noahrootfs.h>
#include "custtoolmgr.h"
#include "ideglobal.h"

using namespace std;

bool CustToolMgr::remove( QString tool )
{
    for ( uint i = 0; i < m_tools.count(); i++ ) {
        if ( tool == m_tools[i] ) {
            m_tools.remove( m_tools.at( i ) );
            m_aliases.remove( m_aliases.at( i ) );
            return true;
        }
    }
    return false;
}

void CustToolMgr::add( QString tool, QString alias )
{
    m_tools.append( tool );
    m_aliases.append( alias );
}

bool CustToolMgr::load( QString file )
{
    char line[2056];
    ifstream in( NOAH_PATH_C(file.latin1()) );
    if ( in.fail() )
        return false;
    m_tools.clear();
    m_aliases.clear();
    while ( !in.eof() ) {
        memset( line, 0, sizeof line );
        in.getline( line, sizeof line );
        if ( in.eof() )
            break;
        char *tool = strtok( line, "=" );
        if ( tool ) {
            m_tools.append( GBK->toUnicode( tool ) );
            m_aliases.append( GBK->toUnicode( strtok( 0, "" ) ) );
        }
    }
    in.close();
    return true;
}

bool CustToolMgr::save( QString file )
{
    ofstream out( NOAH_PATH_C(file.latin1()) );
    if ( out.fail() )
        return false;
    for ( uint i = 0; i < m_tools.count(); i++ ) {
        out << m_tools[i].latin1();
        out << '=';
        out << m_aliases[i].latin1();
        out << '\n';
    }
    out.close();
    return true;
}
