/*
 * nethelp.h: the helper functions that libNETEngine_EC.so and
 * libNETEngine_CE.so share (headword.c, decode.c, huffman.c; the code is
 * identical in both libraries) and libDictEngine.so also exports. Usable
 * from C and C++. Signatures follow the libraries' code; names of
 * parameters and types are ours.
 */
#ifndef NETHELP_H
#define NETHELP_H

#include <stdint.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

/* headword.c: the sort option bits read by PreprocHeadword (names ours). */
void SetSortHeadWordOption(unsigned int option);
unsigned int GetSortHeadWordOption(void);
/* Normalises a headword in place for sorting and comparison, as the sort
   option says. */
void PreprocHeadword(char *s);
int WordCmp(const char *a, const char *b);
int StrCmpIgnoreCase(const char *a, const char *b);
int StartsWith(const char *s, const char *prefix);
int EndsWith(const char *s, const char *suffix);

/* A wildcard search (FuzzySearchInit); the caller allocates it. Same
   layout as libDictEngine's (277 bytes, packed). */
struct FuzzySearchContext {
    unsigned char active;       /* +0x000 set when the pattern compiled */
    char prefix[255];           /* +0x001 word up to the first wildcard */
    struct real_pcre *re;       /* +0x100 compiled pattern (pcre *) */
    uint32_t total;             /* +0x104 matches found so far */
    uint32_t first;             /* +0x108 entry index of the first match */
    uint32_t current;           /* +0x10c where the search continues */
    unsigned char end;          /* +0x110 no more matches */
    uint32_t highest;           /* +0x111 highest entry index counted */
} __attribute__((packed));

int FuzzySearchInit(const char *word, struct FuzzySearchContext *ctx);
void FuzzySearchFinal(struct FuzzySearchContext *ctx);
int FuzzyMatch(struct FuzzySearchContext *ctx, const char *word);

/* huffman.c: one entry of a byte table, as stored in the files (packed). */
struct HfmCode {
    uint32_t code;      /* +0 */
    char ch;            /* +4 */
} __attribute__((packed));

/* A Huffman table: its entries and their number (packed, as the engines
   keep them). */
struct HfmTable {
    struct HfmCode *codes;
    uint32_t count;
} __attribute__((packed));

/* decode.c: the state of a bit stream read from a file (153 bytes, packed). */
struct DecodeContext {
    unsigned char inited;       /* +0x00 buffer filled and set up */
    int32_t reserved;           /* +0x01 cleared, never read */
    uint32_t size;              /* +0x05 bytes in the stream */
    uint32_t pos;               /* +0x09 current byte in buf */
    int32_t bit;                /* +0x0d current bit of it (7..0, -1: next byte) */
    uint32_t block;              /* +0x11 buffers read before this one */
    uint32_t avail;             /* +0x15 bytes in buf */
    unsigned char buf[0x80];    /* +0x19 */
} __attribute__((packed));

/* Sets up a context from the first buffer (ReadVar's init argument). */
typedef void (*DecodeInitFunc)(unsigned char *buf, struct DecodeContext *ctx);

void ResetDecodeContext(struct DecodeContext *ctx);
int ReadVar(DecodeInitFunc init, FILE *fp, struct HfmCode *table, unsigned int count,
            struct DecodeContext *ctx, char endch, char *out, unsigned int size);
int ReadVarEX(FILE *fp, struct DecodeContext *ctx, struct HfmTable *t0, struct HfmTable *t1,
              struct HfmTable *t2, int sel, char sw[][3][4], unsigned int reenc, char endch,
              char *out, unsigned int size);
int ReencodeChn(FILE *fp, unsigned int base, unsigned short code, unsigned char *out, unsigned int size);
int ReadFlaggedINT(FILE *fp, struct DecodeContext *ctx, unsigned int nbits, unsigned char *out,
                   unsigned int size, unsigned char *flag);
int ReadINT(FILE *fp, struct DecodeContext *ctx, unsigned int nbits, unsigned char *out,
            unsigned int size);
int ReadStr(FILE *fp, char endch, char *out, unsigned int size);
int ReadFlagAndINT(FILE *fp, struct DecodeContext *ctx, unsigned int nbits, unsigned char *flag,
                   unsigned int size, unsigned char *out);
int ReverseBytes(unsigned int bufsize, void *buf, unsigned int n);
int ReadInt24LE(const unsigned char *p, uint32_t *value);
int LoadHfmCodeTable(FILE *fp, unsigned int offset, struct HfmCode **table, unsigned short *size);
int SeedAndRead(FILE *fp, unsigned int offset, size_t size, size_t n, void *buf);

/* The 5-byte header in front of a Huffman table (LoadHfmCodeTable; a
   packed little-endian bitfield record, as the vendor declares it: the
   size is read from bytes 3 and 4 as one field). */
struct HfmTableHeader {
    uint32_t offset : 24;       /* table offset from 0x40 (read with ReadInt24LE) */
    uint32_t size : 16;         /* table size in bytes */
} __attribute__((packed));

/* One entry of a canonical Huffman table (unzip_byte, 6 bytes, packed). */
struct HfmNode {
    uint32_t first;             /* first code of this length */
    uint16_t offset;            /* index of its symbol in the table */
} __attribute__((packed));

char unzip_byte(unsigned char *table, unsigned char *data, unsigned int *bitpos);
int unzip_string(unsigned char *table, unsigned char *data, unsigned int *bitpos, char endch,
                 unsigned int max, char *out);
int unzip_bits(unsigned char *data, unsigned int *bitpos, unsigned int nbits, unsigned int size,
               void *out);
int unzip_mixedstring(unsigned char *t1, unsigned char *t2, char sw, unsigned char *data,
                      unsigned int *bitpos, char endch, unsigned int max, char *out);

int PutCode(struct HfmCode *table, unsigned int count, unsigned int code, char ch,
            unsigned int index);
void SortHuffmantable(struct HfmCode *table, unsigned int count);
int Decode(struct HfmCode *table, unsigned int count, unsigned int code, char *ch);

#ifdef __cplusplus
}
#endif

#endif /* NETHELP_H */
