/*
 * libnmime_gupinyin.so.1 (NP1501): the pinyin engine of libtouch-gupinyin (the vendor's
 * messages call it "guhanyu", 古汉语: classical Chinese). C; the names are the vendor's
 * exports, the header is ours (the library is stripped).
 *
 * Data file $OPIEDIR/3rdParty/gupinyin.mb, kept open between calls. Offsets are relative
 * to 0x40:
 *   0x40  16-bit entry count n;
 *   0x42  n 9-byte entries sorted by spelling (all of a first letter together): the
 *         spelling (6 bytes, NUL-padded) and the 24-bit little-endian offset of its
 *         character list;
 *   then  the character lists, each ended by a 0 byte: GBK characters (2 bytes) or 0xff
 *         and a 2-byte private glyph code.
 */
#ifndef NMIME_GUPINYIN_H
#define NMIME_GUPINYIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Opens gupinyin.mb (once), indexes the entries by first letter and allocates the
 * cache for one letter's entries. Returns 1 when ready, 0 (with a message) if not. */
int GUPIN_Initialise( void );
/* Clears the spelling typed. */
void GUPIN_ResetStack( void );
/* Feeds a key: a-z append to the spelling (at most 6), Key_Backspace 0x1003 removes the
 * last letter. The spelling goes into `spell`; if it is a spelling of the table, its
 * characters (NUL-terminated) go into `cands`; if it is only the start of some, or none,
 * `cands` is left as it was. An empty spelling empties both. Returns whether the
 * spelling was non-empty before the key (0, with a message, if not initialised). */
int GUPIN_ImeKeyApp( int key, char *spell, char *cands );
/* Closes the file and frees the cache. Returns 1. */
int GUPIN_Uninitialise( void );

#ifdef __cplusplus
}
#endif

#endif
