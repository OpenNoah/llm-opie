/*
 * libnmime_wubi.so.1 (NP1501): the wubi code lookup (nmime_wubi.h). Reconstructed from
 * the vendor binary; the definitions follow the vendor's .text order. The shape is
 * libnmime_pinyin's (the same binary search), reading the file instead of a copy.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "nmime_wubi.h"

char ImeLock;
char ImeNo;

static int s_open;                      /* wubi.mb is open */
static FILE *s_fp;
static int s_inCount;                   /* letters in s_input */
static unsigned char s_input[10];       /* the typed code */
static unsigned char s_entry[10];       /* the code of the entry being compared */
static unsigned int s_pos;              /* the file position of that entry */

/* s_input against s_entry: 1 equal, 2 s_input is a proper prefix of s_entry, 3 s_input
 * sorts before s_entry, 4 after it (or s_entry is a proper prefix of s_input). */
static unsigned char nmime_compare( void )
{
    unsigned char i;
    for ( i = 0; s_input[i] != 0; i++ ) {
        if ( s_entry[i] == 0 )
            return 4;
        if ( s_input[i] != s_entry[i] )
            return s_input[i] < s_entry[i] ? 3 : 4;
    }
    if ( s_entry[i] == 0 )
        return 1;
    return 2;
}

void NMIME_WbInitAllBuff( void )
{
    int i;
    for ( i = 0; i < 10; i++ ) {
        s_input[i] = 0;
        s_entry[i] = 0;
    }
    s_inCount = 0;
}

void NMIME_WbUninitDataEngine( void )
{
    if ( s_open ) {
        fclose( s_fp );
        s_fp = 0;
        s_open = 0;
    }
}

void NMIME_WbInitDataEngine( void )
{
    char path[512];

    if ( s_open == 0 ) {
        memset( path, 0, sizeof( path ) );
        NMIME_WbInitAllBuff();
        strcpy( path, getenv( "OPIEDIR" ) );
        strcat( path, "/3rdParty/" );
        strcat( path, "wubi.mb" );
        s_fp = fopen( path, "rb" );
        if ( s_fp )
            s_open = 1;
        else
            printf( "NMIME_WbInitDataEngine: open %s error!\n ", path );
    }
}

/* Binary search of s_input among the entries of its first letter. Found: the code into
 * `code`, the characters of all its entries into `cands`. Not found (or only a prefix
 * of codes): "查无此字" (GBK) into `cands` and the code cleared. */
static void nmime_search( char *code, char *cands )
{
    unsigned short idx[2];
    char buf[10];
    unsigned int base, first, last, end;
    unsigned short low, high;
    unsigned int mid;
    int count, len, i;
    char *p;
    FILE *fp;
    unsigned int pos;
    int state = 0;

    fseek( s_fp, ( s_input[0] - 'a' ) * 4 + 0x40, SEEK_SET );
    fread( idx, 4, 1, s_fp );
    count = (short)idx[1];
    base = idx[0];
    if ( s_input[0] >= 'l' && s_input[0] <= 'u' )
        base |= 0x10000;
    else if ( s_input[0] >= 'v' )
        base |= 0x20000;
    low = 0;
    high = count - 1;
    fp = s_fp;
    while ( low < high ) {
        mid = (unsigned int)( low + high ) / 2;
        pos = base + mid * 8 + 0x40;
        fseek( fp, pos, SEEK_SET );
        fread( s_entry, 1, 6, fp );
        fread( &idx[1], 1, 2, fp );     /* the character: not used here */
        s_pos = pos;
        switch ( nmime_compare() ) {
        case 1:
            state = 1;
            break;
        case 2:
        case 3:
            high = mid - 1;
            break;
        case 4:
            if ( mid < count )
                low = mid + 1;
            else
                state = 3;
            break;
        }
        if ( state != 0 )
            break;
    }
    if ( state == 0 ) {
        if ( low > high ) {
            state = 3;
        } else {
            pos = base + 0x40 + low * 8;
            fseek( fp, pos, SEEK_SET );
            fread( s_entry, 1, 6, fp );
            s_pos = pos;
            switch ( nmime_compare() ) {
            case 1:
                state = 1;
                break;
            case 2:
                state = 2;
                break;
            case 3:
            case 4:
                state = 3;
                break;
            }
        }
    }
    if ( state == 2 ) {
        code[0] = 0;
        strcpy( cands, "查无此字" );
        NMIME_WbInitAllBuff();
    } else if ( state == 3 ) {
        code[0] = 0;
        strcpy( cands, "查无此字" );
        NMIME_WbInitAllBuff();
    } else if ( state == 1 ) {
        /* the run of entries with this code: back to its first, on past its last */
        first = s_pos;
        for ( ;; ) {
            first -= 8;
            if ( first < base + 0x40 )
                break;
            fseek( s_fp, first, SEEK_SET );
            fread( buf, 1, 6, s_fp );
            if ( strcmp( buf, (char *)s_input ) != 0 )
                break;
        }
        first += 8;
        end = base + 0x40 + count * 8;
        last = s_pos;
        for ( ;; ) {
            last += 8;
            if ( last > end )
                break;
            fseek( s_fp, last, SEEK_SET );
            fread( buf, 1, 6, s_fp );
            if ( strcmp( buf, (char *)s_input ) != 0 )
                break;
        }
        len = last - first;
        p = malloc( len + 1 );
        memset( p, 0, len + 1 );
        fseek( s_fp, first, SEEK_SET );
        fread( p, 1, len, s_fp );
        for ( i = 0; i < len; i += 8 ) {
            cands[0] = p[i + 6];
            cands[1] = p[i + 7];
            cands += 2;
        }
        strcpy( code, (char *)s_input );
        if ( p )
            free( p );
    }
}

int NMIME_WbImeKeyApp( unsigned short key, char *code, char *cands )
{
    unsigned char had = s_inCount;

    if ( (unsigned short)( key - 'a' ) < 26 ) {
        if ( s_inCount < 6 )
            s_input[s_inCount] = key;
        else
            s_inCount = 5;
        s_inCount++;
        nmime_search( code, cands );
    } else if ( key == 0x1003 ) {
        if ( s_inCount > 0 )
            s_inCount--;
        s_input[s_inCount] = 0;
        if ( s_input[0] != 0 )
            nmime_search( code, cands );
    }
    return had != 0;
}
