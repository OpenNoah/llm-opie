/*
 * libnmime_pinyin.so.1 (NP1501), second object: the pinyin and association lookups
 * (nmime_pinyin.h). Reconstructed from the vendor binary; the definitions follow the
 * vendor's .text order.
 *
 * With NMIME_OLD_ENGINE: the older copy in libNMqHWInput.so (../../libNMqHWInput/engine.h),
 * which reads both files into memory from $OPIEDIR/3rdParty, without a reference count,
 * and does not change the association list.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "nmime_pinyin.h"

char ImeLock;
char ImeNo;

#ifndef NMIME_OLD_ENGINE
static int s_refcnt;                    /* NMIME_InitDataEngine/..1 calls not undone */
static int s_lxLen;                     /* the last association string: its length */
static int s_lxOff;                     /* and its offset in lianXiang.mb */
#endif
static unsigned char s_input[10];       /* the typed syllable (or the GBK character) */
static unsigned char s_entry[10];       /* the index entry being compared */
static int s_inCount;                   /* letters in s_input */
static int s_off;                       /* the candidate offset of s_entry */
static unsigned char *s_pyData;         /* quanPin.mb */
static unsigned char *s_lxData;         /* lianXiang.mb */

/* quanPin.mb index entry `i` into s_entry/s_off. */
#define READ_PY_INDEX( i ) \
    { \
        unsigned short pos = 0x42 + ( i ) * 8; \
        memcpy( s_entry, s_pyData + pos, 6 ); \
        memcpy( off, s_pyData + pos + 6, 2 ); \
        s_off = off[0] + ( off[1] << 8 ); \
    }

/* lianXiang.mb entry `i` into s_entry/s_off. */
#define READ_LX_INDEX( i ) \
    { \
        int pos = 0x43 + ( i ) * 5; \
        memcpy( s_entry, s_lxData + pos, 2 ); \
        memcpy( off, s_lxData + pos + 2, 3 ); \
        s_off = off[0] + ( off[1] << 8 ) + ( off[2] << 16 ); \
    }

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

void NMIME_InitAllBuff( void )
{
    int i;
    for ( i = 0; i < 10; i++ ) {
        s_input[i] = 0;
        s_entry[i] = 0;
    }
    s_inCount = 0;
}

/* Binary search of s_input in the quanPin.mb index. Found: the syllable into `py`, its
 * candidates into `cands`. A prefix of syllables (or not found, at the end): only the
 * syllable into `py`.
 * Residual: about 15 instructions, the tests of the state at the end and the place of two
 * blocks. */
static void nmime_search( char *py, char *cands )
{
    unsigned char cnt[2];
    char buf[1024];
    unsigned char off[2];
    unsigned short count, low, high, mid;
    int state = 0;
    unsigned char r;

    memset( buf, 0, sizeof( buf ) );
    memcpy( cnt, s_pyData + 0x40, 2 );
    count = cnt[0] + ( cnt[1] << 8 );
    high = count - 1;
    low = 0;
    while ( low + 1 != high ) {
        mid = ( low + high ) / 2;
        READ_PY_INDEX( mid );
        r = nmime_compare();
        switch ( r ) {
        case 1:
            state = 1;
            break;
        case 2:
            /* a prefix: back to the first syllable it starts */
            while ( nmime_compare() != 4 ) {
                mid--;
                READ_PY_INDEX( mid );
            }
            mid++;
            READ_PY_INDEX( mid );
            r = nmime_compare();
            switch ( r ) {
            case 1:
                state = 1;
                break;
            case 2:
                state = 2;
                break;
            case 3:
                state = 2;
                break;
            }
            break;
        case 3:
            high = mid;
            break;
        case 4:
            if ( mid < count )
                low = mid;
            else
                state = 3;
            break;
        }
        if ( state != 0 )
            break;
    }
    if ( state == 0 ) {
        READ_PY_INDEX( mid + 1 );
        r = nmime_compare();
        if ( r == 1 )
            state = 1;
        else if ( r == 2 )
            state = 2;
        else
            state = 3;
    }
    if ( state == 2 ) {
        strcpy( py, (char *)s_input );
    } else if ( state == 3 ) {
        strcpy( py, (char *)s_input );
    } else if ( state == 1 ) {
        s_off += 0x40;
        memcpy( buf, s_pyData + s_off, 1000 );
        strcpy( cands, buf );
        strcpy( py, (char *)s_input );
    }
}

#ifdef NMIME_OLD_ENGINE
/* Vendor bugs kept: the name to print is missing, and it goes on without the file. */
#define LOAD_FILE( name, buf ) \
    strcpy( path, getenv( "OPIEDIR" ) ); \
    strcat( path, name ); \
    fp = fopen( path, "rb" ); \
    if ( fp == NULL ) \
        printf( "----open %s error!\n " ); \
    fseek( fp, 0, SEEK_END ); \
    size = ftell( fp ); \
    fseek( fp, 0, SEEK_SET ); \
    buf = malloc( size + 4 ); \
    memset( buf, 0, size + 4 ); \
    fread( buf, 1, size, fp ); \
    fclose( fp );

void NMIME_InitDataEngine( void )
{
    char path[512];
    FILE *fp;
    int size;

    memset( path, 0, sizeof( path ) );
    LOAD_FILE( "/3rdParty/quanPin.mb", s_pyData )
    LOAD_FILE( "/3rdParty/lianXiang.mb", s_lxData )
}

void NMIME_UninitDataEngine( void )
{
    free( s_pyData );
    free( s_lxData );
}
#else
/* Vendor quirk kept: frees the quanPin.mb buffer, which NMIME_InitDataEngine1 does not
 * load, and leaves the pointers set. */
void NMIME_UninitDataEngine1( void )
{
    if ( s_refcnt < 2 ) {
        free( s_pyData );
        nmime_munmapfile( s_lxData );
        s_refcnt = 0;
    } else {
        s_refcnt--;
    }
}

void NMIME_UninitDataEngine( void )
{
    free( s_pyData );
    s_pyData = 0;
    if ( s_refcnt < 2 ) {
        nmime_munmapfile( s_lxData );
        s_lxData = 0;
        s_refcnt = 0;
    } else {
        s_refcnt--;
    }
}

void NMIME_InitDataEngine1( void )
{
    char path[512];

    if ( s_refcnt != 0 ) {
        s_refcnt++;
        return;
    }
    memset( path, 0, sizeof( path ) );
    memset( path, 0, sizeof( path ) );  /* vendor quirk: twice */
    strcat( path, "/mnt/Settings/lianXiang.mb" );
    if ( nmime_mmapfile( path, (void **)&s_lxData ) )
        s_refcnt++;
    else
        puts( "NMIME_InitDataEngine fail..." );
}

void NMIME_InitDataEngine( void )
{
    char path[512];
    FILE *fp;
    int size;

    memset( path, 0, sizeof( path ) );
    NMIME_InitAllBuff();
    strcpy( path, getenv( "OPIEDIR" ) );
    strcat( path, "/3rdParty/" );
    strcat( path, "quanPin.mb" );
    fp = fopen( path, "rb" );
    if ( fp == NULL ) {
        printf( "NMIME_InitDataEngine: open %s error!\n ", path );
    } else {
        fseek( fp, 0, SEEK_END );
        size = ftell( fp );
        fseek( fp, 0, SEEK_SET );
        s_pyData = malloc( size + 4 );
        memset( s_pyData, 0, size + 4 );
        fread( s_pyData, 1, size, fp );
        fclose( fp );
    }
    if ( s_refcnt != 0 ) {
        s_refcnt++;
        return;
    }
    memset( path, 0, sizeof( path ) );
    strcat( path, "/mnt/Settings/lianXiang.mb" );
    if ( nmime_mmapfile( path, (void **)&s_lxData ) )
        s_refcnt++;
    else
        puts( "NMIME_InitDataEngine fail..." );
}

void NMIME_UpdateLianXiangLib( int index )
{
    if ( s_refcnt == 0 )
        NMIME_InitDataEngine();
    if ( index > 0 && index < s_lxLen / 2 ) {
        unsigned char tmp[3] = { 0 };
        unsigned char *p = s_lxData + s_lxOff;
        memcpy( tmp, p + index * 2, 2 );
        memmove( p + 2, p, index * 2 );
        memcpy( p, tmp, 2 );
        s_lxLen = 0;
        s_lxOff = 0;
    }
}

#endif

/* Binary search of the character `ch` in lianXiang.mb (nmime_search's shape).
 * Residual: the test of `state` for 2 and 3 at the end (the vendor compares with 0 and 4, here
 * it becomes state - 1 < 3); a switch gives the vendor's test but another place for its block.
 */
void NMIME_LianXiangImeApp( unsigned short ch, char *key, char *cands )
{
    unsigned char cnt[3];
    unsigned char off[3];
    char buf[1024];
    unsigned int count, low, high, mid;
    unsigned char state = 0;
    int r;

    memset( buf, 0, sizeof( buf ) );
#ifndef NMIME_OLD_ENGINE
    if ( s_refcnt == 0 )
        NMIME_InitDataEngine();
#endif
    NMIME_InitAllBuff();
    if ( ch == 0x1003 )
        return;
    memcpy( cnt, s_lxData + 0x40, 3 );
    count = cnt[0] + ( cnt[1] << 8 ) + ( cnt[2] << 16 );
    s_input[0] = ch;
    s_input[1] = ch >> 8;
    high = count - 1;
    low = 0;
#if !defined(NMIME_OLD_ENGINE) || !defined(__mips__)
    mid = 0;                    /* the old engine leaves it unset */
#endif
    while ( low + 1 != high ) {
        mid = ( low + high ) / 2;
        READ_LX_INDEX( mid );
        r = nmime_compare();
        switch ( r ) {
        case 2:
            /* a prefix: back to the first entry it starts */
            while ( 1 ) {
                if ( nmime_compare() == 4 )
                    break;
                mid--;
                READ_LX_INDEX( mid );
            }
            mid++;
            READ_LX_INDEX( mid );
            r = nmime_compare();
            switch ( r ) {
            case 1:
                state = 1;
                break;
            case 2:
                state = 2;
                break;
            case 3:
                state = 2;
                break;
            }
            break;
        case 1:
            state = 1;
            break;
        case 3:
            high = mid;
            break;
        case 4:
            if ( mid < count )
                low = mid;
            else
                state = 3;
            break;
        }
        if ( state != 0 )
            break;
    }
    if ( state == 0 ) {
        mid++;
        /* Vendor bug kept: off[1] where the high byte is meant (READ_LX_INDEX() has it right).
         * So the last entry of the table, which only gets here, has a place far
         * outside it: looking up its character (GBK fb 6e) crashes. */
        {
            int pos = 0x43 + mid * 5;
            memcpy( s_entry, s_lxData + pos, 2 );
            memcpy( off, s_lxData + pos + 2, 3 );
#ifdef __mips__
            s_off = off[0] + ( off[1] << 8 ) + ( off[1] << 16 );
#else
            s_off = off[0] + ( off[1] << 8 ) + ( off[2] << 16 );
#endif
        }
        r = nmime_compare();
        switch ( r ) {
        case 1:
            state = 1;
            break;
        case 2:
            state = 2;
            break;
        default:
            state = 3;
            break;
        }
    }
    if ( state == 1 ) {
        s_off += 0x40;
        memcpy( buf, s_lxData + s_off, 1000 );
#ifndef NMIME_OLD_ENGINE
        s_lxOff = s_off;
        s_lxLen = strlen( buf );
#endif
        strcpy( key, (char *)s_input );
        strcpy( cands, buf );
    } else if ( state != 0 ) {
        if ( state <= 3 )
            NMIME_InitAllBuff();
    }
}

int NMIME_PLianXiangImeKeyApp( unsigned short key, char *py, char *cands )
{
    unsigned char had = s_inCount;

#ifndef NMIME_OLD_ENGINE
    if ( s_refcnt == 0 )
        NMIME_InitDataEngine();
#endif
    if ( (unsigned short)( key - 'a' ) < 26 ) {
        /* the buffer holds a GBK character from an association lookup */
        if ( (signed char)s_input[0] < 0 )
            NMIME_InitAllBuff();
        if ( s_inCount < 6 )
            s_input[s_inCount] = key;
        else
            s_inCount = 5;
        s_inCount++;
        nmime_search( py, cands );
    } else if ( key == 0x1003 ) {
        if ( s_inCount > 0 )
            s_inCount--;
        s_input[s_inCount] = 0;
        if ( s_input[0] != 0 )
            nmime_search( py, cands );
    }
    return had != 0;
}
