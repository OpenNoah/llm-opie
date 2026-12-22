/*
 * libnmime_korea.so.1 (NP1501): the Korean input engine (nmime_korea.h).
 * Reconstructed from the vendor binary; the definitions follow the vendor's .text
 * order. The messages are the vendor's.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "nmime_korea.h"

typedef struct {
    char keys[6];
    char code[8];       /* UTF-16LE, 2 bytes used; all 8 are copied out */
} KoreaEntry;

static unsigned char s_tmp[6];                   /* the keys typed, as s_keys; work copy */
static unsigned char s_keys[6];                  /* the keys typed for this syllable */
static unsigned char s_len;             /* their number */
static int s_key;                       /* the key being handled */
static unsigned char s_buf[0x5000];     /* Koe_input.bin */

/*
 * Whether the key is a consonant (two-set layout). The vendor's Kor_keyProc keeps s_key and
 * s_len in registers over the calls, i.e. it was compiled knowing that this function has no
 * side effects; how its source said so is not known, the attribute is our stand-in.
 */
static int __attribute__((const)) isConsonant( int c )
{
    if ( c == 'a' || c == 'A' || ( c >= 'c' && c <= 'g' ) || ( c >= 'C' && c <= 'G' )
         || ( c >= 'q' && c <= 't' ) || ( c >= 'Q' && c <= 'T' )
         || ( c >= 'v' && c <= 'x' ) || ( c >= 'V' && c <= 'X' ) || c == 'z' || c == 'Z' )
        return 1;
    return 0;
}

void Kor_UninitDataEngine( void )
{
}

void Kor_ResteBuffer( void )
{
    memset( s_keys, 0, sizeof( s_keys ) );
    s_len = 0;
}

int Kor_InitDataEngine( void )
{
    char path[2048];
    FILE *fp;
    unsigned int size;

    memset( path, 0, sizeof( path ) );
    s_len = 0;
    s_key = 0;
    strcpy( path, getenv( "OPIEDIR" ) );
    strcat( path, "/3rdParty/" );
    strcat( path, "Koe_input.bin" );
    fp = fopen( path, "rb" );
    if ( fp == NULL ) {
        printf( "KoreaIME:: open %s error!\n", path );
        return 0;
    }
    fseek( fp, 0, SEEK_END );
    size = ftell( fp );
    if ( size > sizeof( s_buf ) ) {
        puts( "KoreaIME:: ime-buffer isn't big enough!" );     /* quirk: fp left open */
        return 0;
    }
    fseek( fp, 0, SEEK_SET );
    if ( fread( s_buf, 1, size, fp ) != size ) {
        puts( "KoreaIME:: read-database error!" );             /* quirk: fp left open */
        return 0;
    }
    fclose( fp );
    return 1;
}

/*
 * strcmp() without regard to case, but -1 (keep looking) for two spellings that differ in
 * case alone.
 */
static __inline__ int compareKeys( const char *s1, const char *s2 )
{
    unsigned char i = 0;
    int cmp = 0;
    int a, b;

    while ( s1[i] != 0 ) {
        if ( s2[i] == 0 )
            return 1;
        a = s1[i];
        b = s2[i];
        if ( a == b ) {
            i++;
        } else if ( a == b + 0x20 || b == a + 0x20 ) {
            i++;
            cmp = -1;
        } else {
            if ( ( a >= 'a' && b >= 'a' ) || ( a <= 'Z' && b <= 'Z' ) )
                ;
            else if ( a >= 'a' )
                a -= 0x20;
            else if ( b >= 'a' )
                b -= 0x20;
            return a > b ? 1 : -1;
        }
    }
    if ( s2[i] != 0 )
        return -1;
    return cmp;
}

/*
 * Looks s_keys up. 0: found, the code copied to out; 1: no syllable is spelt so; -1: the
 * same with no key typed before (or the letter has no list).
 */
static int findSyllable( char *out )
{
    unsigned short off;
    unsigned char *p;
    int cmp;

    if ( s_keys[0] == 0 )
        return -1;
    if ( s_keys[0] >= 'a' && s_keys[0] <= 'z' )
        off = ( s_keys[0] - 'a' ) * 2;
    else
        off = ( s_keys[0] - 'A' ) * 2;
    off = ( s_buf[off + 1] << 8 ) + s_buf[off];
    if ( off == 0 )
        return -1;
    while ( 1 ) {
        KoreaEntry e;

        memset( e.keys, 0, sizeof( e.keys ) );
        memset( e.code, 0, sizeof( e.code ) );
        p = s_buf + off;
        if ( p[0] == '\r' )
            break;
        e.keys[0] = p[0];
        e.keys[1] = p[1];
        e.keys[2] = p[2];
        e.keys[3] = p[3];
        e.keys[4] = p[4];
        e.code[0] = p[5];
        e.code[1] = p[6];
        cmp = compareKeys( (char *)&e, (char *)s_keys );
        if ( cmp == 0 ) {
            memcpy( out, e.code, sizeof( e.code ) );
            return 0;
        } else if ( cmp < 0 ) {
            off += 7;
        } else {
            break;
        }
    }
    if ( s_len == 0 )
        return -1;
    return 1;
}

/*
 * Residue (226 diff lines, 0x444 bytes to the vendor's 0x47c): register allocation. The
 * vendor holds findSyllable's address in a saved register and reloads the address of s_keys,
 * ours the other way round, and it shares the final strcpy tail call where ours repeats it.
 */
void Kor_keyProc( int key, char *spell, char *out, int *status )
{
    int r;
    unsigned char n;

    s_key = key;
    if ( s_len == 0 ) {
        memset( s_tmp, 0, sizeof( s_tmp ) );
        memset( s_keys, 0, sizeof( s_keys ) );
    }
    if ( ( s_key >= 'A' && s_key <= 'Z' ) || ( s_key >= 'a' && s_key <= 'z' ) ) {
        s_keys[s_len] = s_key;
        s_tmp[s_len] = s_key;
        r = findSyllable( out );
        if ( r == -1 ) {
            s_len = 0;
            s_tmp[0] = 0;
            s_keys[0] = 0;
        } else if ( r == 0 ) {
            s_len++;
            *status = 0;
        } else if ( r == 1 ) {
            if ( isConsonant( s_key ) ) {
                /* The consonant starts the next syllable. */
                if ( s_len > 0 ) {
                    s_keys[s_len] = 0;
                    findSyllable( out );
                    memset( s_keys, 0, sizeof( s_keys ) );
                    s_keys[0] = s_key;
                    s_len = 0;
                    findSyllable( out + 2 );
                    s_len++;
                    *status = 1;
                }
            } else if ( s_len > 0 ) {
                    if ( isConsonant( s_keys[s_len - 1] ) ) {
                        /* A vowel takes the final consonant along. */
                        s_len--;
                        s_tmp[0] = s_keys[s_len];
                        s_keys[s_len] = 0;
                        s_tmp[1] = s_key;
                        s_tmp[2] = 0;
                        s_tmp[3] = 0;
                        s_tmp[4] = 0;
                        s_tmp[5] = 0;
                        findSyllable( out );
                        strcpy( (char *)s_keys, (char *)s_tmp );
                        s_len = 1;
                        findSyllable( out + 2 );
                        s_len++;
                        *status = 1;
                    } else {
                        s_keys[s_len] = 0;
                        findSyllable( out );
                        memset( s_keys, 0, sizeof( s_keys ) );
                        s_keys[0] = s_key;
                        s_len = 0;
                        findSyllable( out + 2 );
                        s_len++;
                        *status = 1;
                    }
            }
        }
    } else if ( s_key == 0x1004 || s_key == ' ' ) {
        if ( s_len > 0 ) {
            *status = 1;
            s_len = 0;
            memset( s_tmp, 0, sizeof( s_tmp ) );
            memset( s_keys, 0, sizeof( s_keys ) );
        }
    } else if ( s_key == 0x1003 ) {
        if ( s_len > 0 ) {
            n = s_len - 1;
            s_len = n;
            s_keys[n] = 0;
            s_tmp[n] = 0;
            spell[n] = 0;               /* quirk: no NULL test here */
            if ( n > 0 )
                findSyllable( out );
        }
    } else if ( s_key == 0x1007 ) {
        if ( s_len > 0 ) {
            s_len = 0;
            memset( s_tmp, 0, sizeof( s_tmp ) );
            memset( s_keys, 0, sizeof( s_keys ) );
        }
    }
    if ( spell )
        strcpy( spell, (char *)s_keys );
}
