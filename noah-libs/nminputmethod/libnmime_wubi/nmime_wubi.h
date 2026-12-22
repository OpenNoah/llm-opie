/*
 * libnmime_wubi.so.1 (NP1501): the wubi (five-stroke) code engine of libtouch-wubi. C;
 * the names are the vendor's exports, the header is ours (the library is stripped).
 *
 * Data file $OPIEDIR/3rdParty/wubi.mb, read on demand (kept open between calls):
 *   0x40  per first letter a..z: a 16-bit offset and a 16-bit entry count. The offset
 *         is relative to 0x40 and gets bit 16 for the letters l..u and bit 17 for v..z.
 *   then  8-byte entries, sorted by code: the code (6 bytes, NUL-padded) and one GBK
 *         character. The entries of a code are consecutive (one per character).
 */
#ifndef NMIME_WUBI_H
#define NMIME_WUBI_H

#ifdef __cplusplus
extern "C" {
#endif

extern char ImeLock;            /* never used */
extern char ImeNo;              /* never used */

/* Clears the typed code and the comparison buffer. */
void NMIME_WbInitAllBuff( void );
/* Opens wubi.mb (once). */
void NMIME_WbInitDataEngine( void );
void NMIME_WbUninitDataEngine( void );
/* Feeds a key: a-z append to the code (at most 6), Key_Backspace 0x1003 removes the
 * last one. Then looks the code up: found, the code into `code` and its characters
 * (GBK, not NUL-terminated) into `cands`; not found, "" into `code`, "查无此字" (GBK:
 * no such character) into `cands` and the code is cleared. Returns whether the code
 * was non-empty before the key. */
int NMIME_WbImeKeyApp( unsigned short key, char *code, char *cands );

#ifdef __cplusplus
}
#endif

#endif
