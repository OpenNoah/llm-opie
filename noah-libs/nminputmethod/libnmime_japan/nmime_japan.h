/*
 * libnmime_japan.so.1 (NP1501): the Japanese (romaji to kana) engine of libtouch-japan.
 * C; the names are the vendor's exports, the header is ours (the library is stripped).
 *
 * The romaji typed are kept in the engine (upper case, at most 6); each key gives a
 * result in `out`: out[0] is a status, out[1..] text (the copy loops do not
 * NUL-terminate it, strcpy does: the caller clears the buffer):
 *   0  still typing: the romaji so far;
 *   1  a syllable completed: its kana (GBK); a doubled consonant ("kk") leaves its
 *      second letter typed (the entry's text then ends in that lower-case letter);
 *   2  the mark first and nothing after it (not reached: a letter has just been
 *      added).
 * Key 0x1020 (Shift) adds the small-kana mark (0x05; not twice in a row), 0x1003 and
 * 0x1007 erase the last byte (0x1007 reports 1 when that empties the romaji); other
 * keys only report the romaji. A romaji not in the table drops everything typed.
 *
 * Data file $OPIEDIR/3rdParty/Japan.txt, read whole into ImeBuffer (at most 5120
 * bytes): 27 little-endian 16-bit offsets (the entries starting with the mark, then
 * with A..Z), then 14-byte entries (JapanEntry), grouped by first letter.
 */
#ifndef NMIME_JAPAN_H
#define NMIME_JAPAN_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    unsigned char romaji[6];    /* upper case, 0x05 first for small kana; NUL-padded */
    unsigned char kana[8];      /* GBK, NUL-terminated */
} JapanEntry;

extern unsigned char ImeBuffer[5120];

/* Clears the romaji and loads Japan.txt. 1 when loaded. */
int InitImeBuff( void );
/* One key (a letter, 0x1020, 0x1003 or 0x1007; others only report the romaji); the
 * result in out (at least 9 bytes). */
void JHImeKeyApp( int key, unsigned char *out );

#ifdef __cplusplus
}
#endif

#endif
