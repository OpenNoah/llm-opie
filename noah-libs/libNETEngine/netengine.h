/*
 * netengine.h: the API of libNETEngine_EC.so and libNETEngine_CE.so, the
 * engines of the 专业词典 (prodic) *.dic dictionaries: ECNET_* reads an
 * English-Chinese file, CENET_* a Chinese-English one. prodic opens a file
 * with CENET_DictInit first and falls back to ECNET_DictInit when that
 * returns 2 or more. The vendor ships no header: the signatures follow the
 * libraries' code and prodic's call sites (disassembly); the parameter names
 * are ours. Usable from C and C++.
 *
 * Both engines keep one open dictionary in the global ptDict (one per
 * library). Text is GBK.
 */
#ifndef NETENGINE_H
#define NETENGINE_H

#ifdef __cplusplus
extern "C" {
#endif

/* GetEntryByIndex fills a buffer of this layout (2559 bytes; the library
   clears it first). */
#define NET_ENTRY_HEADWORD_SIZE 0x1ff
#define NET_ENTRY_TEXT_SIZE     0x800
struct NETEntry {
    char headword[NET_ENTRY_HEADWORD_SIZE];     /* +0x000 */
    char text[NET_ENTRY_TEXT_SIZE];             /* +0x1ff */
};

/* GetWordlistByIndex fills consecutive records of this layout (257 bytes,
   no padding): the entry index (low 16 bits, little-endian) and the
   headword, NUL-padded. */
#define NET_WORDLIST_HEADWORD_SIZE 0xff
struct NETWordlistItem {
    unsigned char index[2];                     /* +0x000 index & 0xff, index >> 8 & 0xff */
    char headword[NET_WORDLIST_HEADWORD_SIZE];  /* +0x002 */
};

/* DictInit results. 1 (already open and initialised) and 3 (open, not
   initialised) exist in the code but cannot occur: DictInit clears ptDict
   before testing it (a vendor bug: a second DictInit leaks the first
   dictionary and its FILE). */
#define NET_OK          0
#define NET_OPENED      1
#define NET_NOMEM       2
#define NET_NOTINITED   3
#define NET_NOFILE      4   /* NULL path or fopen failed */
#define NET_SEEKERR     5   /* EC only */
#define NET_READERR     6
#define NET_CLOSEERR    8   /* DictFinal: fclose failed (resources freed anyway) */
#define NET_BADFILE     10  /* wrong magic or type */

/* Opens a dictionary file. prodic compares the result unsigned. */
unsigned int ECNET_DictInit(const char *file);
unsigned int CENET_DictInit(const char *file);

/* Closes it: 0 (also when nothing is open), 3 or 8. */
int ECNET_DictFinal(void);
int CENET_DictFinal(void);

/* Number of entries, 0 when nothing is open. */
unsigned int ECNET_GetEntryCount(void);
unsigned int CENET_GetEntryCount(void);

/* Headword of an entry into buf (cleared first, at most size bytes):
   returns its length, 0 when index is past the count (index == count is
   not rejected) and -1 (EC) or 0 (CE) on other failures. */
int ECNET_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
int CENET_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);

/* Binary search for word (StrCmpIgnoreCase against each headword after
   WipeScript; ECNET's search uses ECNET_WipeScript, its walk back to the
   first equal entry CENET_WipeScript, which libNETEngine_EC imports
   without having libNETEngine_CE in NEEDED). Returns the first matching
   index. Without a match: with nearest == 1 the insertion point, else -1.
   The vendor functions have no return statement: the caller gets whatever
   the search left in v0, which is its result. */
unsigned int ECNET_GetEntryIndexByHeadword(const char *word, int nearest);
unsigned int CENET_GetEntryIndexByHeadword(const char *word, int nearest);

/* Fills buf (size bytes, cleared first) with struct NETWordlistItem records
   for the entries index - before .. index + count - 1 (clamped to the
   dictionary). Returns the number of records, 0 when nothing is open, buf is
   NULL or size < before + count + 1 (sic: the vendor compares the byte size
   with a record count). */
int ECNET_GetWordlistByIndex(unsigned int index, unsigned int before, unsigned int count,
                             unsigned int size, char *buf);
int CENET_GetWordlistByIndex(unsigned int index, unsigned int before, unsigned int count,
                             unsigned int size, char *buf);

/* Headword and text of an entry into buf, a struct NETEntry (cleared
   first). Returns 1 on success, 0 on failure. The EC library returns a
   byte, the CE library an int; prodic stores the result in a byte, and int
   is correct for both. */
int ECNET_GetEntryByIndex(unsigned int index, char *buf);
int CENET_GetEntryByIndex(unsigned int index, char *buf);

/* Meant to cut s at a script mark: CENET_WipeScript writes NUL over the
   first byte pair 0xa2 'r', 0xa2 's' or 0xa2 't' (and every later one).
   ECNET_WipeScript compares the 0xa2 byte itself with 'r', 's' and 't'
   (a vendor bug) and never changes s. */
void ECNET_WipeScript(char *s);
void CENET_WipeScript(char *s);

#ifdef __cplusplus
}
#endif

#endif /* NETENGINE_H */
