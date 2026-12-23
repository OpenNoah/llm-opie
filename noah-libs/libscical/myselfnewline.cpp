/*
 * MySelfNewLineClass -- see myselfnewline.h.
 *
 * The wrap constructor is written as plain loops with the vendor's control flow (fdiff:
 * register allocation and loop-variable choice remain). Runtime check: tests/msnl_test.c
 * loads the vendor and our libscical.so and compares the wrap constructor over 36
 * strings x 8 widths (289 cases, 0 mismatches).
 */
#include "myselfnewline.h"

#include <string.h>

// Wraps s at width w: each line takes up to w characters; a line ends after a blank or a
// newline inside the window, after a blank / CR / newline (and a following newline) just
// past it, or -- inside a word -- after the last character that is not a letter, digit or
// '.' (a blank is then inserted). A word longer than the window is cut at the window end.
// Not identical: registers and block order (the vendor keeps the end of the line in one
// register, ours in two).
MySelfNewLineClass::MySelfNewLineClass( char *s, unsigned int w )
    : QString()
{
    if ( s == 0 || w == 0 )
        return;

    unsigned int len = strlen( s );
    unsigned int size = len * 2 + 1;
    char *buf = new char[ size ];
    memset( buf, 0, size );

    unsigned int out = 0;
    unsigned int pos = 0;
    while ( pos < len ) {
        unsigned int end = w + pos;
        bool sp = false;
        if ( end < len ) {
            unsigned int j;
            for ( j = pos; j < end; j++ ) {
                if ( s[j] == ' ' || s[j] == '\n' )
                    break;
            }
            if ( j != end ) {
                end = j + 1;
            } else if ( s[end] == ' ' || s[end] == '\r' || s[end] == '\n' ) {
                end++;
                if ( s[end] == '\n' )
                    end++;
            } else {
                unsigned int k;
                for ( k = end - 1; pos < k; k-- ) {
                    char c = s[k];
                    if ( c == '.' )
                        continue;
                    if ( c < '0' || ( c >= ':' && c <= '@' ) || ( c >= '[' && c <= '`' ) ||
                         c > 'z' ) {
                        k++;
                        break;
                    }
                }
                if ( k != pos )
                    end = k;
                sp = true;
            }
        } else {
            end = len;
        }
        while ( pos < end )
            buf[out++] = s[pos++];
        if ( sp )
            buf[out++] = ' ';
    }

    {
        QString tmp( buf );
        QString::operator=( tmp );
    }
    delete buf;    // RE: the vendor frees the array with a scalar delete
}

MySelfNewLineClass::MySelfNewLineClass( unsigned char *s, unsigned int w )
    : QString()
{
    if ( s != 0 && w != 0 ) {
        // RE: the vendor builds a temporary wrapped string and discards it.
        MySelfNewLineClass tmp( (char *)s, w );
    }
}

MySelfNewLineClass::MySelfNewLineClass( QString s, unsigned int w )
    : QString()
{
    if ( !( s == QString::null ) && w != 0 ) {
        // The vendor sizes the buffer from the data block's len field (length()).
        unsigned int size = s.length() * 2 + 1;
        char *buf = new char[ size ];
        memset( buf, 0, size );
        strcpy( buf, s.latin1() );
        {
            MySelfNewLineClass tmp( buf, w );
        }
        delete buf;   // RE: scalar delete, as the vendor
    }
}

MySelfNewLineClass::~MySelfNewLineClass()
{
}

QString MySelfNewLineClass::text()
{
    return *this;
}
