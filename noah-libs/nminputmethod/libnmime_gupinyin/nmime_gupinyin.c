/*
 * libnmime_gupinyin.so.1 (NP1501): the classical-Chinese pinyin lookup
 * (nmime_gupinyin.h). Reconstructed from the vendor binary; the definitions follow the
 * vendor's .text order. The messages are the vendor's (spelling included).
 * Strict diffs of the static functions (no vendor symbols): fdiff.sh with FD_STRICT=1
 * and FD_ADDR1/FD_ADDR2 set to the vendor's and our address ranges.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "nmime_gupinyin.h"

#define ENTRY_SIZE  9

typedef struct {
    int offset;                 /* of the letter's first entry (relative to 0x40) */
    int count;                  /* its entries */
} LetterIndex;

static int s_count;                     /* letters in s_input */
static int s_ready;                     /* initialised */
static char s_input[7];                 /* the spelling typed */
static char *s_cache;                   /* the entries of one first letter */
static int s_maxCount;                  /* the most entries of a letter */
static FILE *s_fp;
/* Per first letter a..z, then { the end of the entries, 0 } (set, never read). */
static LetterIndex s_index[27];
static int s_total;                     /* the entry count (16 bits read) */

/* Residue: the vendor's loop reloads the constant 6 for its test, ours keeps it in a
 * register (gcc's old loop optimiser; -fno-loop-optimize would match this function but
 * not the others). 160 bytes against the vendor's 152; 22 lines in a strict diff.
 * The spelling `in` against an entry's: 1 equal, 2 `in` is a proper prefix of it, 3
 * `in` sorts before it, 4 after it (or it is a proper prefix of `in`); -1 for NULL. */
static int gupin_compare( const char *in, const char *entry )
{
    int i;

    if ( in == NULL || entry == NULL )
        return -1;
    for ( i = 0; i < 6; i++ ) {
        if ( in[i] == 0 )
            break;
        if ( entry[i] == 0 )
            return 4;
        if ( in[i] != entry[i] )
            return in[i] < entry[i] ? 3 : 4;
    }
    if ( entry[i] == 0 || i == 6 )
        return 1;
    return 2;
}

void GUPIN_ResetStack( void )
{
    if ( !s_ready ) {
        puts( "---guhanyu Engine is NOT initialized!!" );
        return;
    }
    s_count = 0;
    memset( s_input, 0, 6 );
}

/* Residue: register choice, scheduling and some jump threading in the not-found and
 * copy paths (1080 bytes against the vendor's 1104, 128 lines in a strict diff; the frame
 * and the constant-pool word in .data.rel.ro that holds gupin_compare's address are the
 * vendor's). Separate case 2/3 bodies,
 * the gotos and `mid++` before the last probe came out closest.
 * Binary search of s_input among the entries of its first letter (`key`, or spell[0]
 * when set), loaded into s_cache unless they are there already. Found: its characters
 * into `cands`. Found or not, s_input into `spell`. */
static void gupin_search( int key, char *spell, char *cands )
{
    char buf[2048];
    char *table, *entry, *p;
    int count, high, mid, state, len;
    short low;
    unsigned int offset = 0;

    memset( buf, 0, sizeof( buf ) );
    if ( spell[0] != 0 )
        key = spell[0];
    if ( key != s_cache[0] ) {
        memset( s_cache, 0, s_maxCount * ENTRY_SIZE );
        fseek( s_fp, s_index[key - 'a'].offset + 0x40, SEEK_SET );
        fread( s_cache, s_index[key - 'a'].count * ENTRY_SIZE, 1, s_fp );
    }
    count = s_index[key - 'a'].count;
    table = s_cache;
    low = 0;
    high = count - 1;
    state = 0;
#ifndef __mips__
    mid = 0;
#endif
    while ( low + 1 != high ) {
        mid = ( low + high ) / 2;
        entry = table + mid * ENTRY_SIZE;
        switch ( gupin_compare( s_input, entry ) ) {
        case 1:
            /* Vendor quirk kept: the 24-bit offset is read with an unaligned word load
             * (works through the kernel's unaligned-access fixup). */
            offset = *(unsigned int *)( entry + 6 ) & 0xffffff;
            goto found;
        case 2:
            /* A prefix of this entry: back to the first entry it is a prefix of. */
            while ( --mid != -1 && gupin_compare( s_input, table + mid * ENTRY_SIZE ) != 4 )
                ;
            mid++;
            entry = table + mid * ENTRY_SIZE;
            switch ( gupin_compare( s_input, entry ) ) {
            case 1:
                offset = *(unsigned int *)( entry + 6 ) & 0xffffff;
                goto found;
            case 2:
            case 3:
                state = 2;
                break;
            }
            break;
        case 3:
            if ( high == mid )
                state = 3;
            else
                high = mid;
            break;
        case 4:
            if ( mid >= count || low == mid )
                state = 3;
            else
                low = mid;
            break;
        }
        if ( state != 0 )
            break;
    }
    if ( state == 0 ) {
        /* Down to two entries: vendor quirk kept, tries entry mid + 1, mid being the
         * last probe's index (not yet set when a letter has exactly two entries;
         * gupinyin.mb has no such letter). */
        mid++;
        entry = table + mid * ENTRY_SIZE;
        switch ( gupin_compare( s_input, entry ) ) {
        case 1:
            offset = *(unsigned int *)( entry + 6 ) & 0xffffff;
            goto found;
        case 2:
            state = 2;
            break;
        default:
            state = 3;
            break;
        }
    }
    /* Not found, or only a prefix: `cands` is left as it was (vendor behaviour). */
    switch ( state ) {
    case 2:
        strcpy( spell, s_input );
        break;
    case 3:
        strcpy( spell, s_input );
        break;
    case 1:
    found:
        fseek( s_fp, offset + 0x40, SEEK_SET );
        fread( buf, sizeof( buf ), 1, s_fp );
        for ( p = buf; *p != 0; ) {
            if ( *p == (char)0xff )
                p += 3;
            else
                p += 2;
        }
        if ( p == buf ) {
            cands[0] = 0;
        } else {
            len = p - buf;
            memcpy( cands, buf, len );
            cands[len] = 0;
        }
        strcpy( spell, s_input );
        break;
    }
}

int GUPIN_ImeKeyApp( int key, char *spell, char *cands )
{
    int had = s_count;

    if ( !s_ready ) {
        puts( "---guhanyu Engine is NOT initialized!!" );
        return 0;
    }
    if ( (unsigned int)( key - 'a' ) < 26 ) {
        if ( had < 6 )
            s_input[had] = key;
        else
            s_count = 5;
        s_count++;
        strcpy( spell, s_input );
        gupin_search( key, spell, cands );
    } else if ( key == 0x1003 ) {
        if ( had > 0 )
            s_count = had - 1;
        s_input[s_count] = 0;
        if ( s_input[0] == 0 ) {
            cands[0] = 0;
            spell[0] = 0;
        } else {
            strcpy( spell, s_input );
            gupin_search( 0, spell, cands );
        }
    }
    return had > 0;
}

int GUPIN_Uninitialise( void )
{
    if ( s_ready ) {
        if ( s_fp != NULL ) {
            fclose( s_fp );
            s_fp = NULL;
        }
        if ( s_cache != NULL ) {
            free( s_cache );
            s_cache = NULL;
        }
        s_ready = 0;
    }
    return 1;
}

/* Residue: one register copy of the first letter (1084 bytes against the vendor's 1076,
 * 38 lines in a strict diff; the declaration order is the best of the 720). */
int GUPIN_Initialise( void )
{
    char path[512];
    char *buf, *p;
    int c, prev, i, max, pos, run;

    if ( s_ready )
        return 1;
    if ( s_fp != NULL )
        return 1;
    memset( path, 0, sizeof( path ) );
    strcpy( path, getenv( "OPIEDIR" ) );
    strcat( path, "/3rdParty/" );
    strcat( path, "gupinyin.mb" );
    s_fp = fopen( path, "rb" );
    if ( s_fp == NULL ) {
        printf( " Can't open %s!\n", path );
        return 0;
    }
    fseek( s_fp, 0x40, SEEK_SET );
    fread( &s_total, 2, 1, s_fp );
    if ( s_total == 0 ) {
        fclose( s_fp );
        s_fp = NULL;
        puts( " guPinyin database is damaged." );
        return 0;
    }
    buf = (char *)malloc( s_total * ENTRY_SIZE + 10 );
    if ( buf == NULL ) {
        fclose( s_fp );
        s_fp = NULL;
        puts( " Malloc memory fail 1!" );
        return 0;
    }
    memset( buf, 0, s_total * ENTRY_SIZE + 10 );
    fread( buf, s_total * ENTRY_SIZE + 9, 1, s_fp );
    /* Index the entries by first letter (quirk: the first letter is taken to be 'a'). */
    s_index[0].offset = 2;
    prev = buf[0];
    run = 0;
    max = 0;
    pos = 2;
    p = buf;
    for ( i = 0; i < s_total; i++ ) {
        c = *p;
        if ( c != prev ) {
            s_index[prev - 'a'].count = run;
            s_index[c - 'a'].offset = pos;
            if ( run > max )
                max = run;
            run = 0;
        }
        prev = c;
        run++;
        pos += ENTRY_SIZE;
        p += ENTRY_SIZE;
    }
    if ( run > max )
        max = run;
    s_index[prev - 'a'].count = run;
    s_index[26].offset = pos;
    s_maxCount = max;
    s_index[26].count = 0;
    free( buf );
    s_cache = (char *)malloc( s_maxCount * ENTRY_SIZE + 1 );
    if ( s_cache == NULL ) {
        fclose( s_fp );
        s_fp = NULL;
        puts( " Malloc memory fail 2!" );
        return 0;
    }
    memset( s_cache, 0, s_maxCount * ENTRY_SIZE + 1 );
    s_ready = 1;
    return 1;
}
