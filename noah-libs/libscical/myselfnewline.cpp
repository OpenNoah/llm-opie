/*
 * MySelfNewLineClass -- see myselfnewline.h.
 *
 * The wrap logic follows the vendor's constructor (RE: names are ours; the control flow
 * follows the decompiled code of MySelfNewLineClass::MySelfNewLineClass(char*, uint)).
 * RUNTIME-VERIFIED 2026-12-15 (fix pass round 2c): tests/msnl_test.c dlopen's the
 * vendor and our libscical.so and compares the wrap ctor over 36 strings x 8 widths
 * (289 cases, 0 mismatches; the uchar* ctor spot-checked).  The remaining 860-vs-880
 * byte size delta in the char* ctor is codegen only (callee profile identical: 8/8).
 */
#include "myselfnewline.h"

#include <string.h>

// RE: characters that continue a word when searching backwards for a break point:
// '.', digits, and letters (the vendor's character tests, kept as they are).
// The vendor tests inline (no call); always_inline keeps the call sequence the same.
static inline __attribute__((always_inline)) bool msnlContinueWord( char c )
{
    if ( c == '.' )
        return true;
    if ( !( c > '/' ) )
        return false;
    if ( !( (unsigned char)( c - 0x3a ) > 6 ) )
        return false;
    if ( !( (unsigned char)( c + 0xa5 ) > 5 ) )
        return false;
    return c < '{';
}

MySelfNewLineClass::MySelfNewLineClass( char *s, unsigned int w )
    : QString()
{
    if ( s == 0 || w == 0 )
        return;

    unsigned int len = strlen( s );
    unsigned int size = len * 2 + 1;
    char *buf = new char[ size ];
    memset( buf, 0, size );

    unsigned int out = 0;   // write index into buf
    unsigned int pos = 0;   // start of the next segment in s
    if ( len != 0 ) {
        unsigned int limit = w;     // end of the window for this segment
        do {
            unsigned int end;       // end of the segment to copy
            bool sp;                // a blank is inserted after the segment (line break)

            if ( limit < len ) {
                end = pos;
                // Scan for the first blank or newline inside the window.
                if ( pos < limit && s[pos] != ' ' && s[pos] != '\n' ) {
                    while ( ++end != limit ) {
                        if ( s[end] == ' ' || s[end] == '\n' )
                            break;
                    }
                }
                if ( end == limit ) {
                    // No blank inside the window.
                    char c = s[limit];
                    if ( c == ' ' || c == '\r' || c == '\n' ) {
                        end = limit + 1;
                        if ( s[limit + 1] == '\n' )
                            end = limit + 2;
                        sp = false;
                    } else {
                        // Break after the last non-word character before the window end.
                        unsigned int cand = limit;
                        for ( ;; ) {
                            end = cand;
                            unsigned int cur = end - 1;
                            if ( cur <= pos ) {
                                end = ( cur != pos ) ? cur : limit;
                                break;
                            }
                            if ( !msnlContinueWord( s[cur] ) )
                                break;     // end == cur + 1
                            cand = cur;
                        }
                        sp = true;
                    }
                } else {
                    end = end + 1;
                    sp = false;
                }
            } else {
                sp = false;
                end = len;
            }

            if ( pos < end ) {
                for ( unsigned int i = pos; i < end; ++i )
                    buf[out++] = s[i];
                pos = end;
            }
            if ( sp )
                buf[out++] = ' ';
            limit = w + pos;
        } while ( pos < len );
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
