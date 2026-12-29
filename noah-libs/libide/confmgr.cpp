#include <stdlib.h>
#include <string.h>
#include <fstream>
#include <qpe/noahrootfs.h>
#include "confmgr.h"

using namespace std;

bool GlobalConfMgr::save()
{
    ofstream out( NOAH_PATH_C(m_file.latin1()) );
    if ( out.fail() )
        return false;
    out << "OPENLASTPROJ=" << m_openLastProj << "\n";
    out << "LASTPROJ=" << m_lastProj.latin1() << "\n";
    out << "EMPTYPROJECT=" << g_bEmptyPrj << "\n";
    out.close();
    return true;
}

bool EditorConfMgr::load()
{
    char line[1024];
    ifstream in( NOAH_PATH_C(m_file.latin1()) );
    if ( in.fail() )
        return false;
    in.getline( line, sizeof line );
    while ( !in.eof() ) {
        if ( strstr( line, "FONTSIZE=" ) ) {
            strtok( line, "=" );
            char *value = strtok( 0, "\n" );
            if ( value )
                m_fontSize = value;
        }
        in.getline( line, sizeof line );
    }
    in.close();
    return true;
}

bool GlobalConfMgr::load()
{
    char line[1024];
    ifstream in( NOAH_PATH_C(m_file.latin1()) );
    if ( in.fail() )
        return false;
    in.getline( line, sizeof line );
    while ( !in.eof() ) {
        if ( strstr( line, "OPENLASTPROJ=" ) ) {
            strtok( line, "=" );
            char *value = strtok( 0, "\n" );
            if ( value )
                m_openLastProj = atoi( value );
        } else if ( strstr( line, "LASTPROJ=" ) ) {
            strtok( line, "=" );
            char *value = strtok( 0, "\n" );
            if ( value )
                m_lastProj = value;
        } else if ( strstr( line, "EMPTYPROJECT=" ) ) {
            strtok( line, "=" );
            char *value = strtok( 0, "\n" );
            if ( value )
                g_bEmptyPrj = atoi( value );
        }
        in.getline( line, sizeof line );
    }
    in.close();
    return true;
}

bool EditorConfMgr::save()
{
    ofstream out( NOAH_PATH_C(m_file.latin1()) );
    if ( out.fail() )
        return false;
    out << "FONTSIZE=" << m_fontSize.latin1() << "\n";
    out.close();
    return true;
}
