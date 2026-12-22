/*
 * libnmime_pinyin.so.1 (NP1501): the pinyin dictionary engine of libtouch-pinyin (and
 * the association list libtouch-handpanal uses). C; the names are the vendor's
 * exports, the header is ours (the library is stripped).
 *
 * Data files:
 *   $OPIEDIR/3rdParty/quanPin.mb      read into memory (NMIME_InitDataEngine). A 0x40-byte
 *       header, a little-endian 16-bit entry count at 0x40, then 8-byte index entries
 *       from 0x42: the pinyin syllable (6 bytes, NUL-padded, sorted) and a 16-bit offset
 *       of its candidate string (GBK, NUL-terminated, at most 1000 bytes) relative to 0x40.
 *   /mnt/Settings/lianXiang.mb        mapped read/write (NMIME_InitDataEngine and ..1).
 *       A 0x40-byte header, a 24-bit entry count at 0x40, then 5-byte entries from 0x43:
 *       a GBK character (2 bytes, sorted) and the 24-bit offset (relative to 0x40) of the
 *       characters that follow it (its associations). NMIME_UpdateLianXiangLib moves the
 *       chosen association to the front, in the file.
 */
#ifndef NMIME_PINYIN_H
#define NMIME_PINYIN_H

#ifdef __cplusplus
extern "C" {
#endif

extern char ImeLock;            /* never used */
extern char ImeNo;              /* never used */

int nmime_mmapfile( char *file, void **addr );
int nmime_munmapfile( void *addr );

/* Clears the typed syllable and the comparison buffer. */
void NMIME_InitAllBuff( void );
/* Loads quanPin.mb and maps lianXiang.mb (reference counted on the mapping). */
void NMIME_InitDataEngine( void );
void NMIME_UninitDataEngine( void );
/* The same for lianXiang.mb alone. */
void NMIME_InitDataEngine1( void );
void NMIME_UninitDataEngine1( void );
/* Moves association `index` of the last NMIME_LianXiangImeApp lookup to the front. */
void NMIME_UpdateLianXiangLib( int index );
/* The associations of the GBK character `ch` (Key_Backspace 0x1003: none): the character
 * into `key`, the associations into `cands`. */
void NMIME_LianXiangImeApp( unsigned short ch, char *key, char *cands );
/* Feeds a key: a-z append to the syllable (at most 6), Key_Backspace 0x1003 removes the
 * last one; the syllable into `py`, its candidates into `cands`. Returns whether the
 * syllable was non-empty before the key. */
int NMIME_PLianXiangImeKeyApp( unsigned short key, char *py, char *cands );

#ifdef __cplusplus
}
#endif

#endif
