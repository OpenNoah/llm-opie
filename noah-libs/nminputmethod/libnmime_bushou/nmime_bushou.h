/*
 * libnmime_bushou.so.1 (NP1501): the bushou (部首, radical) engine of libtouch-bushou.
 * C; the names are the vendor's exports, the header is ours (the library is stripped).
 *
 * The user picks a stroke count, then a radical ("part") with that many strokes, then
 * the number of remaining strokes; the engine gives the characters with that radical
 * and that many more strokes.
 *
 * Data file $OPIEDIR/3rdParty/bushou.mb, kept open between calls. Offsets are relative
 * to 0x40:
 *   0x40  16-bit count of stroke counts N (the most strokes a radical has), then N
 *         16-bit offsets: the part entries of the radicals with 1..N strokes (0: none).
 *   then  the part entries (BushouPart, 8 bytes), grouped by stroke count, each group
 *         ended by an all-zero entry; then the tables and character lists they point
 *         to. The first table's offset (the end of the part entries) ends the index.
 * A part entry points to a table of `count` 3-byte offsets, one per remaining stroke
 * count 0..count-1 (0: no characters); each points to a list of 3-byte characters
 * ended by a 0 byte: a GBK character and a filler byte, or 0xff and a 2-byte private
 * glyph code.
 */
#ifndef NMIME_BUSHOU_H
#define NMIME_BUSHOU_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    unsigned char glyph[3];     /* the radical: GBK + ' ', or 0xff + a private code */
    unsigned char offset[3];    /* 24-bit little-endian offset of its table */
    unsigned short count;       /* remaining stroke counts in the table */
} BushouPart;

/* Opens bushou.mb and loads the stroke-count index (once). 1 when open. */
int BUSHOU_Initialise( void );
/* Closes the file and frees the index. Returns 1. */
int BUSHOU_Uninitialise( void );
/* N: the largest stroke count of a radical. */
unsigned short BUSHOU_GetPartMaxNum( void );
/* The bytes of the part entries for radicals with `strokes` strokes (1..N), the zero
 * entry included. */
int BUSHOU_GetPartBufSizeByStrokeCnt( int strokes );
/* The number of those part entries (the zero entry included). */
int BUSHOU_GetPartNumByStrokeCnt( int strokes );
/* Reads those part entries into `parts` (BUSHOU_GetPartBufSizeByStrokeCnt bytes);
 * returns the number of radicals (without the zero entry; 0 when there are none). */
int BUSHOU_GetPartByStrokeCount( int strokes, BushouPart *parts );
/* The bytes of the character list of `part` with `rest` remaining strokes, the end
 * byte included (3 per character); 0 when there are none. */
int BUSHOU_GetCharsBufferSize( BushouPart *part, int rest );
/* Writes those characters to `out` (GBK pairs, or 0xff + code triples; then zeros)
 * and returns their number (0 when there are none). No `out` is only reported. */
int BUSHOU_GetCharsByRestCount( BushouPart *part, int rest, char *out );

#ifdef __cplusplus
}
#endif

#endif
