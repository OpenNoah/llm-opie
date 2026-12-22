/*
 * libnmime_bihua.so.1 (NP1501): the bihua (笔画, stroke count) engine of libtouch-bihua.
 * C; the names are the vendor's exports, the header is ours (the library is stripped).
 *
 * The user types a stroke count; the engine gives the characters with that many strokes.
 *
 * Data file $OPIEDIR/3rdParty/bihua.mb, kept open between calls. Offsets are relative
 * to 0x40:
 *   0x40  16-bit count of stroke counts N, then the 16-bit offsets of the character
 *         lists of the characters with 1..N strokes (0: none); the first offset is the
 *         size of this header (so the index ends there).
 *   then  the character lists, back to back to the end of the file: 3-byte records, a
 *         GBK character and a filler byte, or 0xff and a 2-byte private glyph code.
 */
#ifndef NMIME_BIHUA_H
#define NMIME_BIHUA_H

#ifdef __cplusplus
extern "C" {
#endif

/* Opens bihua.mb and loads the index (once). 1 when open. */
int BIHUA_Initialize( void );
/* Closes the file and frees the index. Returns 1. */
int BIHUA_Uninitialize( void );
/* N: the largest stroke count. */
int bihua_getMaxStrokeCount( void );
/* The bytes of the list of the characters with `strokes` strokes (1..N); 0 when none. */
int bihua_getCharsBufferSize( int strokes );
/* Writes those characters to `out` (GBK pairs, or 0xff + code triples, then a 0 byte)
 * and returns the record count less one. */
int BIHUA_GetCharsByStrokeCnt( int strokes, char *out );

#ifdef __cplusplus
}
#endif

#endif
