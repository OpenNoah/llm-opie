/*
 * libnmime_japan.so.1 (NP1501): the romaji to kana conversion (nmime_japan.h).
 * Reconstructed from the vendor binary; the definitions follow the vendor's .text
 * order. The messages are the vendor's.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "nmime_japan.h"

#define SMALL_MARK  5

static int s_unused1;                   /* cleared, never read */
static unsigned char s_key[6];          /* the romaji typed */
static unsigned char s_len;             /* their number */
static unsigned char s_last;            /* the last letter typed (not read) */
static int s_unused2;                   /* cleared, never read */

unsigned char ImeBuffer[5120];

/*
 * Residue (212 diff lines, the same size as the vendor's): the compare loop (the vendor
 * steps two pointers; the index form here is the only one found that reuses the first
 * letter's register, as the vendor's does, but ivopts then picks an index and a base),
 * the clear loop of a completed syllable (an `sltu` loop with an entry test; the `!=`
 * form the vendor's looks like is worse elsewhere), the shared strcpy tails and register
 * allocation. Every other form tried (pointer loops, switch, the table offset through a
 * pointer or an index) is further off.
 */
void JHImeKeyApp( int key, unsigned char *out )
{
    unsigned char c;
    unsigned short off;
    JapanEntry e;
    unsigned char *p, *q, *o, *src;
    int i;

    if ( key == 0x1020 ) {
        if ( s_len == 0 ) {
            s_key[0] = SMALL_MARK;
            s_len = 1;
            return;
        }
        if ( s_key[s_len - 1] == SMALL_MARK )
            return;
        s_key[s_len] = SMALL_MARK;
        s_len++;
        return;
    }
    if ( key == 0x1007 ) {
        if ( s_len != 0 ) {
            s_len--;
            s_key[s_len] = 0;
            if ( s_key[0] == 0 ) {
                out[0] = 1;
                strcpy( (char *)out + 1, (char *)s_key );
                return;
            }
        } else {
            out[0] = 1;         /* quirk: overwritten below; out[1] by strcpy */
            out[1] = 0;
        }
        out[0] = 0;
        strcpy( (char *)out + 1, (char *)s_key );
        return;
    }
    if ( key == 0x1003 ) {
        if ( s_len != 0 ) {
            s_len--;
            s_key[s_len] = 0;
        } else {
            s_key[0] = 0;
        }
        out[0] = 0;
        strcpy( (char *)out + 1, (char *)s_key );
        return;
    }
    if ( key >= 'a' && key <= 'z' ) {
        s_key[s_len] = key - 0x20;
        s_last = key - 0x20;
        s_len++;
    } else if ( key >= 'A' && key <= 'Z' ) {
        s_key[s_len] = key;
        s_last = key;
        s_len++;
    } else {
        out[0] = 0;
        strcpy( (char *)out + 1, (char *)s_key );
        return;
    }

    c = s_key[0];
    if ( c == SMALL_MARK ) {
        if ( s_key[1] == 0 ) {
            out[0] = 2;
            out[1] = 0;
            return;
        }
        off = ImeBuffer[0] + ( ImeBuffer[1] << 8 );
    } else {
        if ( (unsigned char)( c - 'A' ) >= 26 )
            return;
        off = ImeBuffer[c * 2 - 128] + ( ImeBuffer[c * 2 - 127] << 8 );
    }
    /* The entries of the first letter's group: the first whose romaji start with the
     * ones typed. */
    for ( ;; ) {
        /* Byte by byte: a struct copy or memcpy gives lwl/swl. */
        src = ImeBuffer + off;
        e.romaji[0] = src[0];
        e.romaji[1] = src[1];
        e.romaji[2] = src[2];
        e.romaji[3] = src[3];
        e.romaji[4] = src[4];
        e.romaji[5] = src[5];
        e.kana[0] = src[6];
        e.kana[1] = src[7];
        e.kana[2] = src[8];
        e.kana[3] = src[9];
        e.kana[4] = src[10];
        e.kana[5] = src[11];
        e.kana[6] = src[12];
        e.kana[7] = src[13];
        for ( i = 0; s_key[i] != 0; i++ ) {
            if ( e.romaji[i] == 0 || s_key[i] != e.romaji[i] )
                goto next;
        }
        q = e.romaji + i;
        break;
next:
        if ( e.romaji[0] != c ) {
            /* Not in the table: everything typed is dropped. (The mark branch is not
             * reached: the last byte is the letter just added.) */
            if ( s_key[s_len - 1] != SMALL_MARK ) {
                for ( p = s_key; p != s_key + 6; p++ )
                    *p = 0;
                for ( i = 0; i < 8; i++ )
                    out[i] = 0;
                s_len = 0;
                return;
            }
            s_len--;
            s_key[s_len] = 0;
            out[0] = 0;
            for ( p = s_key, o = out + 1; *p != 0; p++, o++ )
                *o = *p;
            return;
        }
        off += sizeof( JapanEntry );
    }
    if ( *q == 0 ) {
        /* The whole romaji typed: the kana. */
        out[0] = 1;
        for ( p = e.kana, o = out + 1; *p != 0; p++, o++ )
            *o = *p;
        for ( q = s_key; q < s_key + 6; q++ )
            *q = 0;
        s_len = 0;
        /* An odd length: the text ends in a letter (a doubled consonant), which is
         * typed again. */
        if ( ( p - e.kana ) % 2 == 1 ) {
            s_len = 1;
            s_key[0] = p[-1] - 0x20;
        }
    } else {
        out[0] = 0;
        for ( p = s_key, o = out + 1; *p != 0; p++, o++ )
            *o = *p;
    }
}

int InitImeBuff( void )
{
    char path[512];
    FILE *fp;
    unsigned int size;

    memset( path, 0, sizeof( path ) );
    memset( s_key, 0, sizeof( s_key ) );
    s_len = 0;
    s_last = 0;
    s_unused2 = 0;
    s_unused1 = 0;
    strcpy( path, getenv( "OPIEDIR" ) );
    strcat( path, "/3rdParty/" );
    strcat( path, "Japan.txt" );
    fp = fopen( path, "r" );
    if ( fp == NULL ) {
        printf( "JapanIME:: open %s error!\n", path );
        return 0;
    }
    fseek( fp, 0, SEEK_END );
    size = ftell( fp );
    if ( size > sizeof( ImeBuffer ) ) {
        puts( "JapanIME:: ime-buffer isn't big enough!" );     /* quirk: fp left open */
        return 0;
    }
    fseek( fp, 0, SEEK_SET );
    if ( fread( ImeBuffer, 1, size, fp ) != size ) {
        puts( "JapanIME:: read-database error!" );             /* quirk: fp left open */
        return 0;
    }
    fclose( fp );
    return 1;
}
