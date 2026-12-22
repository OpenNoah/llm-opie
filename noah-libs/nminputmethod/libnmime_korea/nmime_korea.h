/*
 * libnmime_korea.so.1 (NP1501): the Korean engine of libtouch-korea.
 * C; the names are the vendor's exports (sic: Kor_ResteBuffer), the header is ours (the
 * library is stripped).
 *
 * The keys typed for the current syllable (Latin letters of the two-set layout, case
 * significant: upper case for the doubled consonants) are kept in the engine, at most 5.
 *
 * Data file $OPIEDIR/3rdParty/Koe_input.bin, read whole (at most 20480 bytes): 26
 * little-endian 16-bit offsets (the lists for a..z; upper case uses the same list), then
 * 7-byte entries (5 bytes of keys, NUL-padded, and a UTF-16LE character), sorted without
 * regard to case. A '\r' ends the file and the last list; the others run on into the next.
 */
#ifndef NMIME_KOREA_H
#define NMIME_KOREA_H

#ifdef __cplusplus
extern "C" {
#endif

/* Does nothing. */
void Kor_UninitDataEngine( void );
/* Forgets the keys typed. */
void Kor_ResteBuffer( void );
/* Loads Koe_input.bin. 1 when loaded. */
int Kor_InitDataEngine( void );
/*
 * One key: a letter, 0x1004 (Enter) or space (ends the syllable), 0x1003 (erases one key)
 * or 0x1007 (erases all).
 *   spell   the keys typed so far, NUL-terminated (may be NULL, but not for 0x1003);
 *   out     the syllables, 8 bytes written per one found: the current syllable at out, or
 *           after a split the finished one at out and the new one at out + 2;
 *   status  0 the syllable goes on, 1 a syllable was finished; else left unchanged.
 */
void Kor_keyProc( int key, char *spell, char *out, int *status );

#ifdef __cplusplus
}
#endif

#endif
