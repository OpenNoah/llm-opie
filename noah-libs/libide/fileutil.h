#ifndef FILEUTIL_H
#define FILEUTIL_H

#include <fstream>
#include <qpe/noahrootfs.h>

class FileUtil
{
public:
    static int size( const char *file )
    {
        int size = 0;
        char c = 0;
        std::ifstream in( NOAH_PATH_C(file), std::ios::in | std::ios::binary );
        if ( in.fail() )
            return size;
        for ( int i = 0; !in.eof(); i++ ) {
            size = i;
            in.get( c );
        }
        in.close();
        return size;
    }

    static bool copy( const char *from, const char *to )
    {
        std::ofstream out;
        std::ifstream in;
        int n = size( from );
        char *data = new char[n];
        if ( !data )
            return false;
        in.open( NOAH_PATH_C(from), std::ios::in | std::ios::binary );
        if ( in.fail() ) {
            delete[] data;
            return false;
        }
        in.read( data, n );
        in.close();
        out.open( NOAH_PATH_C(to), std::ios::out | std::ios::binary );
        if ( out.fail() ) {
            delete[] data;
            return false;
        }
        out.write( data, n );
        out.close();
        delete[] data;
        return true;
    }
};

#endif
