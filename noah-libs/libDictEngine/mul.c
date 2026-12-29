/*
 * mul.c: Mul_*, the engine of the multi-language dictionaries (多国语: Chinese
 * and Japanese, Russian, French, German, ...), files *.lan. A word has its
 * phonetics, an explanation and, for most dictionaries, a sound. The names of
 * the exports and the messages are the vendor's, all others ours.
 *
 * The file (little-endian; every position but those of the three headers is
 * relative to 0x40):
 *   0x40       struct MulNote: the dictionary's ID and the number of words
 *   0x60       struct MulAddr: the positions of the parts
 *   order      the words' numbers (16 bits) in the order of the words
 *   index      a 24-bit offset in entries for each word
 *   aux        offsets in the parts below: of the sounds (32 bits each), or of
 *              the words' plain texts (MUL_ID_4C, 24 bits each)
 *   entries    a 16-bit length in bytes, then the text as a bit stream: the
 *              word, 9, the phonetics, 9, the explanation, 10. The code 2
 *              switches between the two Huffman tables (not for MUL_ID_4C and
 *              MUL_ID_4D, whose text is UTF-16).
 *   sounds     a 16-bit length (including itself), then the sound
 */
#include "engine.h"

#include <ctype.h>
#include <stddef.h>

/* The dictionaries' IDs. They select how words are compared and how an entry
   is laid out. */
enum {
    MUL_ID_4A = 0x4a,
    MUL_ID_4B,
    MUL_ID_4C,          /* 16-bit characters */
    MUL_ID_4D,          /* 16-bit characters, also in the callers' words */
    MUL_ID_4E,
    MUL_ID_4F,          /* Russian */
    MUL_ID_50,
    MUL_ID_51,          /* a tone (?) before the phonetics */
    MUL_ID_52,
    MUL_ID_53
};

struct MulNote {
    unsigned int id;            /* 8 bits in the file */
    char unused[28];
    unsigned int count;         /* +0x20 24 bits in the file */
} __attribute__((packed));

/* The numbers up to aux are 24-bit (positions) and 16-bit (lengths) ones in
   the file, those from entries on 32-bit ones. */
struct MulAddr {
    unsigned int table1;        /* +0x00 */
    unsigned int table1Len;
    unsigned int table2;
    unsigned int table2Len;
    unsigned int table3;        /* +0x10 not used */
    unsigned int table3Len;
    unsigned int unused18;
    unsigned int unused1c;
    unsigned int order;         /* +0x20 */
    unsigned int index;         /* +0x24 */
    unsigned int aux;           /* +0x28 */
    unsigned int entries;       /* +0x2c */
    unsigned int entriesEnd;    /* +0x30 -1: the end of the file */
    unsigned int unused34;
    unsigned int unused38;
    unsigned int sounds1;       /* +0x3c */
    unsigned int sounds2;       /* +0x40 */
    unsigned int sounds3;       /* +0x44 */
} __attribute__((packed));

/* The entry record that was read last. */
struct MulEntry {
    char *data;
    unsigned int bits;          /* +4 its length */
    unsigned int pos;           /* +8 the current bit */
    unsigned char wordOnly;     /* +0x0c not used */
    unsigned char second;       /* +0x0d the second table is in use */
    char endch;                 /* +0x0e */
    char unused[2];
} __attribute__((packed));

struct MulTables {
    char *table1;
    char *table2;
    unsigned int table1Len;
    unsigned int table2Len;
    char sw;                    /* +0x10 the code that switches between them */
} __attribute__((packed));

/* A word of MUL_ID_4D. */
struct MulWord {
    char text[200];             /* UTF-16, little-endian */
    int len;                    /* +0xc8 in characters */
};

/* What Mul_GetDataByIndex fills (0x3381 bytes). */
struct MulData {
    unsigned int id;
    char word[100];             /* +0x004 16-bit ones: the length at the end */
    union {                     /* +0x068 */
        char phonetics[384];
        struct {                /* MUL_ID_51 */
            unsigned char hasTone;
            unsigned char tone;
            char phonetics[382];
        } __attribute__((packed)) t;
        struct {                /* MUL_ID_4C, MUL_ID_4D: lengths in bytes */
            unsigned int wordLen;       /* +0x068 */
            unsigned int textLen;       /* +0x06c */
            unsigned int phoneticsLen;  /* +0x070 */
            char phonetics[372];        /* +0x074 */
        } __attribute__((packed)) w;
    } u;
    char text[12697];           /* +0x1e8 */
} __attribute__((packed));

static struct MulNote *s_mulNote;
static struct MulEntry *s_mulEntry;
static struct MulAddr *s_mulAddr;
static FILE *s_mulFile;
static struct MulTables *s_mulTables;
static unsigned char s_mulInited;

/* All positions in struct MulAddr are relative to this one. */
#define MUL_BASE    0x40

int Mul_WordCmp(const char *a, const char *b);
static int MulReadText(unsigned int addr, unsigned int size, char *buf);
static unsigned short MulReadEntry(unsigned int addr, unsigned char wordOnly);
static int MulDecodeEntry(struct MulEntry *entry, struct MulData *data);
static unsigned int MulGetEntryAddr(int index);
static void MulStripWord51(char *word);
static void MulStripWord53(char *word);
static void MulStripWord4D(char *word);
static void MulStripWord4B(char *word);
static void MulStripWordAsian(char *word);
static void MulStripWord4F(char *word);

static void MulLoadTables(void)
{
    unsigned int pos;
    unsigned int len;

    s_mulTables = malloc(sizeof(*s_mulTables));
    pos = s_mulAddr->table1;
    len = s_mulAddr->table1Len;
    s_mulTables->table1 = malloc(len + 1);
    memset(s_mulTables->table1, 0, len + 1);
    fseek(s_mulFile, pos + MUL_BASE, SEEK_SET);
    fread(s_mulTables->table1, len, 1, s_mulFile);
    s_mulTables->table1Len = len;
    pos = s_mulAddr->table2;
    len = s_mulAddr->table2Len;
    s_mulTables->table2 = malloc(len + 1);
    memset(s_mulTables->table2, 0, len + 1);
    fseek(s_mulFile, pos + MUL_BASE, SEEK_SET);
    fread(s_mulTables->table2, len, 1, s_mulFile);
    s_mulTables->table2Len = len;
    s_mulTables->sw = 2;
}

/* Returns 0 (also if the engine was initialised already) or 1. */
int Mul_EngineInit(const char *file)
{
    printf("==========Mul_EngineInit======07.1015 15:05=====\n");
    if (s_mulInited) {
        /* The multi-language engine is initialised already. */
        printf("=============\xb6\xe0\xb9\xfa\xd3\xef\xd2\xfd\xc7\xe6\xd2\xd1\xbe\xad\xb3\xf5\xca\xbc\xbb\xaf!===========\n");
        return 0;
    }
    if (file == 0) {
        printf("\xc2\xb7\xbe\xb6\xb4\xed\xce\xf3!\n");          /* bad path */
        return 1;
    }
    s_mulFile = fopen(file, "rb");
    if (s_mulFile == 0) {
        printf("\xce\xc4\xbc\xfe\xb4\xed\xce\xf3!\n");          /* file error */
        return 1;
    }
    s_mulNote = malloc(sizeof(*s_mulNote));
    if (s_mulNote == 0) {
        printf("\xc4\xda\xb4\xe6\xb7\xd6\xc5\xe4\xb4\xed\xce\xf3!\n");      /* out of memory */
        fclose(s_mulFile);
        return 1;
    }
    memset(s_mulNote, 0, sizeof(*s_mulNote));
    fseek(s_mulFile, MUL_BASE, SEEK_SET);
    fread(&s_mulNote->id, 1, 1, s_mulFile);
    fread(s_mulNote->unused, 28, 1, s_mulFile);
    fread(&s_mulNote->count, 3, 1, s_mulFile);
    s_mulAddr = malloc(sizeof(*s_mulAddr));
    if (s_mulAddr == 0) {
        printf("\xc4\xda\xb4\xe6\xb7\xd6\xc5\xe4\xb4\xed\xce\xf3!\n");
        free(s_mulNote);
        s_mulNote = 0;
        fclose(s_mulFile);
        return 1;
    }
    memset(s_mulAddr, 0, sizeof(*s_mulAddr));
    fseek(s_mulFile, 0x60, SEEK_SET);
    fread(&s_mulAddr->table1, 3, 1, s_mulFile);
    fread(&s_mulAddr->table1Len, 2, 1, s_mulFile);
    fread(&s_mulAddr->table2, 3, 1, s_mulFile);
    fread(&s_mulAddr->table2Len, 2, 1, s_mulFile);
    fread(&s_mulAddr->table3, 3, 1, s_mulFile);
    fread(&s_mulAddr->table3Len, 2, 1, s_mulFile);
    fseek(s_mulFile, 10, SEEK_CUR);
    fread(&s_mulAddr->unused18, 3, 1, s_mulFile);
    fread(&s_mulAddr->unused1c, 3, 1, s_mulFile);
    fseek(s_mulFile, 4, SEEK_CUR);
    fread(&s_mulAddr->order, 3, 1, s_mulFile);
    fread(&s_mulAddr->index, 3, 1, s_mulFile);
    fread(&s_mulAddr->aux, 3, 1, s_mulFile);
    fseek(s_mulFile, 12, SEEK_CUR);
    fread(&s_mulAddr->entries, 4, 1, s_mulFile);
    fread(&s_mulAddr->entriesEnd, 4, 1, s_mulFile);
    fread(&s_mulAddr->unused34, 4, 1, s_mulFile);
    fread(&s_mulAddr->unused38, 4, 1, s_mulFile);
    fread(&s_mulAddr->sounds1, 4, 1, s_mulFile);
    fread(&s_mulAddr->sounds2, 4, 1, s_mulFile);
    fread(&s_mulAddr->sounds3, 4, 1, s_mulFile);
    s_mulEntry = malloc(sizeof(*s_mulEntry));
    if (s_mulEntry == 0) {
        printf("\xc4\xda\xb4\xe6\xb7\xd6\xc5\xe4\xb4\xed\xce\xf3!\n");
        free(s_mulNote);
        s_mulNote = 0;
        free(s_mulAddr);
        s_mulAddr = 0;
        fclose(s_mulFile);
        return 1;
    }
    memset(s_mulEntry, 0, sizeof(*s_mulEntry));
    s_mulEntry->data = 0;
    /* Vendor quirk: the tables' memory is not checked. */
    MulLoadTables();
    s_mulInited = 1;
    printf("=======Mul_EngineInit is Succeed===%s==\n", file);
    return 0;
}

int Mul_EngineUninit(void)
{
    if (!s_mulInited) {
        /* The engine was not initialised: nothing to unload. */
        printf("=======\xb6\xe0\xb9\xfa\xd3\xef\xd2\xfd\xc7\xe6\xc3\xbb\xd3\xd0\xb3\xf5\xca\xbc\xbb\xaf\xa3\xac\xb2\xbb\xd3\xc3\xd0\xb6\xd4\xd8!=========\n");
        return 0;
    }
    if (s_mulNote) {
        free(s_mulNote);
        s_mulNote = 0;
    }
    if (s_mulAddr) {
        free(s_mulAddr);
        s_mulAddr = 0;
    }
    if (s_mulEntry) {
        if (s_mulEntry->data) {
            free(s_mulEntry->data);
            s_mulEntry->data = 0;
        }
        free(s_mulEntry);
        s_mulEntry = 0;
    }
    if (s_mulTables) {
        if (s_mulTables->table1) {
            free(s_mulTables->table1);
            s_mulTables->table1 = 0;
        }
        if (s_mulTables->table2) {
            free(s_mulTables->table2);
            s_mulTables->table2 = 0;
        }
        free(s_mulTables);
        s_mulTables = 0;
    }
    if (s_mulFile) {
        fclose(s_mulFile);
        s_mulFile = 0;
    }
    s_mulInited = 0;
    return 0;
}

/* The number of words. */
static inline int MulGetCount(void)
{
    if (s_mulNote == 0)
        return 0;
    return s_mulNote->count;
}

/* The index of word; if it is not there, -1 (exact) or the index of the first
   word after it. */
int Mul_GetIndexByWordHead(const char *word, unsigned char exact)
{
    int lo;
    int hi;
    int mid;
    int r;
    unsigned int num = 0;
    unsigned int result = 0;
    unsigned int addr = 0;
    unsigned int textAddr = 0;
    char head[200];
    struct MulWord key;
    struct MulData data;
    const struct MulWord *w = 0;

    if (word == 0) {
        printf("==========WordHead is NULL!====pcWord==%s=====\n", word);
        return -1;
    }
    if (s_mulNote->id == MUL_ID_4D) {
        w = (const struct MulWord *)word;
    } else if (*word == 0) {
        printf("==========WordHead is empty!====pcWord==%s=====\n", word);
        return -1;
    }
    mid = 0;
    r = 0;
    lo = 0;
    hi = s_mulNote->count - 1;
    while (lo <= hi) {
        mid = (lo + hi) / 2;
        if (s_mulNote->id == MUL_ID_4C) {
            fseek(s_mulFile, s_mulAddr->order + MUL_BASE + mid * 2, SEEK_SET);
            fread(&num, 2, 1, s_mulFile);
            fseek(s_mulFile, s_mulAddr->aux + MUL_BASE + num * 3, SEEK_SET);
            textAddr = 0;
            fread(&textAddr, 3, 1, s_mulFile);
            memset(head, 0, sizeof(head));
            MulReadText(textAddr, sizeof(head), head);
            r = Mul_WordCmp(word, head);
        } else {
            fseek(s_mulFile, s_mulAddr->order + MUL_BASE + mid * 2, SEEK_SET);
            fread(&num, 2, 1, s_mulFile);
            fseek(s_mulFile, s_mulAddr->index + MUL_BASE + num * 3, SEEK_SET);
            addr = 0;
            fread(&addr, 3, 1, s_mulFile);
            MulReadEntry(addr, 1);
            memset(&data, 0, sizeof(data));
            MulDecodeEntry(s_mulEntry, &data);
            if (s_mulNote->id == MUL_ID_4D) {
                memset(&key, 0, sizeof(key));
                key.len = data.u.w.wordLen % 2 == 0 ? data.u.w.wordLen / 2 : data.u.w.wordLen / 2 + 1;
                memcpy(key.text, data.word, data.u.w.wordLen);
                r = Mul_WordCmp((const char *)w, (const char *)&key);
            } else {
                memset(head, 0, sizeof(head));
                strcpy(head, data.word);
                r = Mul_WordCmp(word, head);
            }
        }
        if (r < 0)
            hi = mid - 1;
        else if (r == 0)
            break;
        else
            lo = mid + 1;
    }
    if (exact) {
        if (r != 0)
            return -1;
    } else {
        if (r > 0)
            mid++;
    }
    while (r == 0) {
        /* Of equal words, the first. */
        if (s_mulNote->id == MUL_ID_4C) {
            fseek(s_mulFile, (int)s_mulAddr->order + MUL_BASE + mid * 2, SEEK_SET);
            fread(&num, 2, 1, s_mulFile);
            fseek(s_mulFile, s_mulAddr->aux + MUL_BASE + num * 3, SEEK_SET);
            textAddr = 0;
            fread(&textAddr, 3, 1, s_mulFile);
            memset(head, 0, sizeof(head));
            MulReadText(textAddr, sizeof(head), head);
            r = Mul_WordCmp(word, head);
        } else {
            fseek(s_mulFile, s_mulAddr->order + MUL_BASE + mid * 2, SEEK_SET);
            fread(&num, 2, 1, s_mulFile);
            fseek(s_mulFile, s_mulAddr->index + MUL_BASE + num * 3, SEEK_SET);
            fread(&addr, 3, 1, s_mulFile);
            MulReadEntry(addr, 1);
            memset(&data, 0, sizeof(data));
            MulDecodeEntry(s_mulEntry, &data);
            if (s_mulNote->id == MUL_ID_4D) {
                memset(&key, 0, sizeof(key));
                key.len = data.u.w.wordLen % 2 == 0 ? data.u.w.wordLen / 2 : data.u.w.wordLen / 2 + 1;
                memcpy(key.text, data.word, data.u.w.wordLen);
                r = Mul_WordCmp((const char *)w, (const char *)&key);
            } else {
                memset(head, 0, sizeof(head));
                strcpy(head, data.word);
                r = Mul_WordCmp(word, head);
            }
        }
        if (r != 0) {
            mid++;
            break;
        }
        if (mid == 0)
            break;
        mid--;
    }
    fseek(s_mulFile, s_mulAddr->order + MUL_BASE + mid * 2, SEEK_SET);
    addr = ftell(s_mulFile);
    fread(&result, 2, 1, s_mulFile);
    printf("Mul_GetIndexByWordHead=7788=dwCopyRightIndex=%d====\n", result);
    return result;
}

/* Returns 0, or -1 if there is no such word. */
int Mul_GetDataByIndex(unsigned short index, int wordOnly, struct MulData *data)
{
    unsigned int addr;

    if (index >= (unsigned int)MulGetCount())
        return -1;
    addr = MulGetEntryAddr(index);
    MulReadEntry(addr, wordOnly);
    memset(data, 0, sizeof(*data));
    MulDecodeEntry(s_mulEntry, data);
    return 0;
}

/* The num words before index, 100 bytes each; *bufLen is the room in buf, in
   words, and becomes their number, which is also returned. */
unsigned short Mul_GetDataPreByIndex(unsigned short index, unsigned short num, char *buf, int *bufLen)
{
    unsigned int addr;
    int n;
    int i;
    int first;
    unsigned short len;
    struct MulData *data;

    if (index == 0) {
        /* The word's index must not be zero or less. */
        printf("\xca\xe4\xc8\xeb\xb5\xc4\xb5\xa5\xb4\xca\xcb\xf7\xd2\xfd\xba\xc5\xb2\xbb\xbf\xc9\xd2\xd4\xd0\xa1\xd3\xda\xb5\xc8\xd3\xda\xc1\xe3!\n");
        return 0;
    }
    if (index > MulGetCount()) {
        /* The word's index must not be greater than the number of words. */
        printf("\xca\xe4\xc8\xeb\xb5\xc4\xb5\xa5\xb4\xca\xcb\xf7\xd2\xfd\xba\xc5\xb2\xbb\xbf\xc9\xd2\xd4\xb4\xf3\xd3\xda\xb4\xca\xbf\xe2\xd7\xdc\xca\xfd!\n");
        return 0;
    }
    first = index - num;
    if (first < 0)
        first = 0;
    n = index - first;
    addr = MulGetEntryAddr(first);
    if (*bufLen < n) {
        printf("Mul_GetDataPreByIndex:plOutBufLen\xb3\xf5\xca\xbc\xd6\xb5\xb2\xbb\xd5\xfd\xc8\xb7======%d====\n", *bufLen);     /* bad value */
        return 0;
    }
    data = malloc(sizeof(*data));
    memset(data, 0, sizeof(*data));
    for (i = 0; i < n; i++) {
        len = MulReadEntry(addr, 1);
        memset(data, 0, sizeof(*data));
        MulDecodeEntry(s_mulEntry, data);
        memset(buf, 0, sizeof(data->word));
        memcpy(buf, data->word, sizeof(data->word));
        addr += len + 2;
        buf += sizeof(data->word);
    }
    free(data);
    *bufLen = n;
    return n;
}

/* The num words from index on, likewise. */
unsigned short Mul_GetDataNextByIndex(unsigned short index, unsigned short num, char *buf, int *bufLen)
{
    unsigned int addr;
    int n;
    char *p = buf;
    int i;
    int count;
    unsigned short len;
    struct MulData *data;

    count = MulGetCount();
    if (index > count) {
        /* The word's index is greater than the number of words. */
        printf("\xca\xe4\xc8\xeb\xb5\xc4\xb5\xa5\xb4\xca\xcb\xf7\xd2\xfd\xba\xc5\xb4\xf3\xd3\xda\xb4\xca\xbf\xe2\xd7\xdc\xca\xfd!\n");
        return 0;
    }
    if (index + num > count)
        n = count - index;
    else
        n = num;
    addr = MulGetEntryAddr(index);
    if (*bufLen < n) {
        printf("Mul_GetDataPreByIndex:plOutBufLen\xb3\xf5\xca\xbc\xd6\xb5\xb2\xbb\xd5\xfd\xc8\xb7======%d====\n", *bufLen);
        return 0;
    }
    data = malloc(sizeof(*data));
    memset(data, 0, sizeof(*data));
    for (i = 0; i < n; i++) {
        len = MulReadEntry(addr, 1);
        memset(data, 0, sizeof(*data));
        MulDecodeEntry(s_mulEntry, data);
        memset(p, 0, sizeof(data->word));
        memcpy(p, data->word, sizeof(data->word));
        addr += len + 2;
        p += sizeof(data->word);
    }
    free(data);
    *bufLen = n;
    return n;
}

/* Decodes one character of s_mulEntry at *bitpos. Vendor quirk: the length of
   the record is not checked here, only before a character. bitpos is int (the
   caller's variable is unsigned) because that gives the vendor's code. */
static char MulDecode(char *table, int *bitpos)
{
    char c;
    char *data;
    int k;
    unsigned int code;
    unsigned int idx;
    struct HfmNode node;

    data = s_mulEntry->data;
    code = (data[(unsigned int)*bitpos >> 3] >> (~*bitpos & 7)) & 1;
    (*bitpos)++;
    k = 0;
    memcpy(&node, table, sizeof(node));
    while (code < node.first) {
        code = code * 2 + ((data[(unsigned int)*bitpos >> 3] >> (~*bitpos & 7)) & 1);
        (*bitpos)++;
        k++;
        memcpy(&node, table + k * sizeof(node), sizeof(node));
    }
    idx = node.offset + code - node.first;
    c = table[idx];
    return c;
}

static inline void MulGetBit(unsigned char *p, unsigned int *pos, unsigned int *out)
{
    *out = (p[*pos >> 3] >> (~*pos & 7)) & 1;
    (*pos)++;
}
static inline void MulGetByte(unsigned char *p, unsigned int *pos, unsigned int *out)
{
    int i;
    *out = 0;
    for (i = 0; i < 8; i++) {
        *out *= 2;
        *out += (p[*pos >> 3] >> (~*pos & 7)) & 1;
        (*pos)++;
    }
}
static inline void MulReadTone(struct MulEntry *entry, struct MulData *data)
{
    unsigned char *p = (unsigned char *)entry->data;
    unsigned int *pos = &entry->pos;
    unsigned int value;

    MulGetBit(p, pos, &value);
    if (value == 1) {
        data->u.t.hasTone = 1;
        MulGetByte(p, pos, &value);
        memcpy(&data->u.t.tone, &value, 1);
    } else {
        data->u.t.hasTone = 0;
    }
    entry->pos = *pos;
}

/* Decodes the entry that MulReadEntry read, and frees it. Vendor quirk: no
   length is checked. */
/* Residual, 14 lines: the place of the block for the 9 after the phonetics. */
static int MulDecodeEntry(struct MulEntry *entry, struct MulData *data)
{
    int state;
    unsigned int pos;
    unsigned int start;
    char *table;
    char ch[2];
    int haveTone;
    char c;

    if (entry == 0 || data == 0)
        return -1;
    pos = 0;
    pos = s_mulEntry->pos;
    table = s_mulTables->table1;
    memset(data, 0, sizeof(*data));
    haveTone = 0;
    state = 0;
    data->id = s_mulNote->id;
    memset(ch, 0, sizeof(ch));
    while (pos < s_mulEntry->bits) {
        if (state == 1 && data->id == MUL_ID_51 && !haveTone) {
            s_mulEntry->pos = pos;
            MulReadTone(s_mulEntry, data);
            haveTone = 1;
            pos = s_mulEntry->pos;
            continue;
        }
        start = pos;
        c = MulDecode(table, (int *)&pos);
        s_mulEntry->pos = start;
        if (data->id != MUL_ID_4C && data->id != MUL_ID_4D && s_mulTables->sw == c) {
            if (!entry->second) {
                entry->second = 1;
                table = s_mulTables->table2;
            } else {
                entry->second = 0;
                table = s_mulTables->table1;
            }
            continue;
        }
        memset(ch, 0, sizeof(ch));
        ch[0] = c;
        if (state == 0) {
            if (c == 9 && !(data->id == MUL_ID_4C || data->id == MUL_ID_4D)) {
                entry->second = 0;
                table = s_mulTables->table1;
                state = 1;
                continue;
            }
            if (c == 0 && (data->id == MUL_ID_4C || data->id == MUL_ID_4D) && data->u.w.wordLen &&
                data->word[data->u.w.wordLen - 1] == 9) {
                data->word[data->u.w.wordLen - 1] = 0;
                state = 1;
                data->u.w.wordLen--;
                data->word[96] = data->u.w.wordLen >> 24;
                data->word[97] = data->u.w.wordLen >> 16;
                data->word[98] = data->u.w.wordLen >> 8;
                data->word[99] = data->u.w.wordLen;
                continue;
            }
            if (data->id == MUL_ID_4C || data->id == MUL_ID_4D) {
                if (data->u.w.wordLen == 0) {
                    data->word[0] = 0x88;
                    data->word[1] = 8;
                    data->u.w.wordLen = 2;
                }
                data->word[data->u.w.wordLen] = ch[0];
                data->u.w.wordLen++;
            } else {
                strcat(data->word, ch);
            }
        } else if (state == 1) {
            if (data->id == MUL_ID_4D || data->id == MUL_ID_4F) {       /* no phonetics */
                state = 2;
                goto text;
            }
            if (c == 9 && data->id != MUL_ID_4C) {
                state = 2;
                continue;
            }
            if (c == 0 && data->u.w.phoneticsLen &&
                data->u.w.phonetics[data->u.w.phoneticsLen - 1] == 13) {
                data->u.w.phonetics[data->u.w.phoneticsLen - 1] = 0;
                state = 2;
                data->u.w.phoneticsLen--;
                continue;
            }
            if (data->id == MUL_ID_4C) {
                if (data->u.w.phoneticsLen == 0) {
                    data->u.w.phonetics[0] = 0x88;
                    data->u.w.phonetics[1] = 8;
                    data->u.w.phoneticsLen = 2;
                }
                data->u.w.phonetics[data->u.w.phoneticsLen] = ch[0];
                data->u.w.phoneticsLen++;
            } else if (data->id == MUL_ID_51) {
                strcat(data->u.t.phonetics, ch);
            } else {
                strcat(data->u.phonetics, ch);
            }
        } else if (state == 2) {
        text:
            if (c == 0 && data->u.w.textLen && data->text[data->u.w.textLen - 1] == 10) {
                data->text[data->u.w.textLen - 1] = 0;
                data->u.w.textLen--;
                break;
            }
            if (data->id == MUL_ID_4C || data->id == MUL_ID_4D) {
                data->text[data->u.w.textLen] = c;
                data->u.w.textLen++;
            } else {
                strcat(data->text, ch);
            }
        }
        if (data->id != MUL_ID_4C && data->id != MUL_ID_4D && s_mulEntry->endch == c)
            break;
    }
    if (s_mulEntry->data) {
        free(s_mulEntry->data);
        s_mulEntry->data = 0;
    }
    return 0;
}

/* Reads the entry record at addr. Returns its length, 0 on failure. Vendor
   quirk: if the entries are the last part, MUL_BASE is not subtracted from the
   end of the file. */
static unsigned short MulReadEntry(unsigned int addr, unsigned char wordOnly)
{
    unsigned short len = 0;
    unsigned int size;

    if (s_mulAddr->entriesEnd == -1) {
        fseek(s_mulFile, 0, SEEK_END);
        size = ftell(s_mulFile) - s_mulAddr->entries;
    } else {
        size = s_mulAddr->entriesEnd - s_mulAddr->entries;
    }
    if (addr >= size) {
        printf("Address Error!\n");
        return 0;
    }
    fseek(s_mulFile, addr + (s_mulAddr->entries + MUL_BASE), SEEK_SET);
    fread(&len, 2, 1, s_mulFile);
    if (s_mulEntry->data) {
        free(s_mulEntry->data);
        s_mulEntry->data = 0;
    }
    s_mulEntry->data = malloc(len + 2);
    if (s_mulEntry->data == 0) {
        printf("\xc4\xda\xb4\xe6\xb7\xd6\xc5\xe4\xca\xa7\xb0\xdc!\n");      /* out of memory */
        return 0;
    }
    memset(s_mulEntry->data, 0, len + 2);
    fread(s_mulEntry->data, len, 1, s_mulFile);
    s_mulEntry->pos = 0;
    s_mulEntry->bits = len * 8;
    s_mulEntry->second = 1;
    s_mulEntry->endch = 10;
    s_mulEntry->wordOnly = wordOnly;
    return len;
}

/* MUL_ID_4C: reads a word's plain text at addr, at most size bytes. */
static int MulReadText(unsigned int addr, unsigned int size, char *buf)
{
    unsigned int pos;
    unsigned int len;

    fseek(s_mulFile, addr + (s_mulAddr->sounds1 + MUL_BASE), SEEK_SET);
    pos = ftell(s_mulFile);
    fseek(s_mulFile, 0, SEEK_END);
    len = ftell(s_mulFile);
    fseek(s_mulFile, pos, SEEK_SET);
    len = len - pos;
    if (size < len)
        len = size;
    fread(buf, 1, len, s_mulFile);
    return strlen(buf);
}

/* A word's sound; *bufLen is the size of buf and becomes the sound's length.
   Returns 0, or -1 if there is none. Vendor quirk: if buf is too small, the
   whole sound is read into it all the same. */
int Mul_GetSoundDataByIndex(unsigned short index, unsigned int *bufLen, char *buf)
{
    unsigned int addr = 0;
    unsigned int len = 0;
    unsigned int sounds;

    printf("==Mul_GetSoundDataByIndex===wIndex==%d==\n", index);
    if (buf == 0)
        return -1;
    if (index > (int)(s_mulNote->count - 1))
        return -1;
    fseek(s_mulFile, index * 4 + (s_mulAddr->aux + MUL_BASE), SEEK_SET);
    fread(&addr, 4, 1, s_mulFile);
    switch (s_mulNote->id) {
    case MUL_ID_4B:
        sounds = s_mulAddr->sounds1;
        break;
    case MUL_ID_4F:
    case MUL_ID_51:
        sounds = s_mulAddr->sounds3;
        break;
    case MUL_ID_4D:
    case MUL_ID_53:
        sounds = s_mulAddr->sounds2;
        break;
    default:
        return -1;
    }
    fseek(s_mulFile, addr + MUL_BASE + sounds, SEEK_SET);
    fread(&len, 2, 1, s_mulFile);
    len -= 2;
    if (*bufLen < len)
        /* The buffer is too small, reading the sound failed. */
        printf("========\xc7\xeb\xc9\xea\xb5\xc4\xc9\xf9\xd2\xf4\xca\xfd\xbe\xdd\xbb\xba\xb3\xe5\xb2\xbb\xd7\xe3\xa3\xac\xb6\xc1\xc8\xa1\xc9\xf9\xd2\xf4\xca\xfd\xbe\xdd\xca\xa7\xb0\xdc!=========\n");
    else
        *bufLen = len;
    fread(buf, len, 1, s_mulFile);
    printf("==Mul_GetSoundDataByIndex===iSoundStartAddr==%d===dwBufLen==%d==\n", addr, len);
    return 0;
}

/* The offset of an entry in the entries. */
static unsigned int MulGetEntryAddr(int index)
{
    unsigned int addr = 0;

    fseek(s_mulFile, index * 3 + (s_mulAddr->index + MUL_BASE), SEEK_SET);
    fread(&addr, 3, 1, s_mulFile);
    return addr;
}

/* Prepares a word for comparison, as its dictionary needs it. */
static inline void MulStripWord(char *word)
{
    if (s_mulNote->id == MUL_ID_51)
        MulStripWord51(word);
    else if (s_mulNote->id == MUL_ID_4D)
        MulStripWord4D(word);
    else if (s_mulNote->id == MUL_ID_53)
        MulStripWord53(word);
    else if (s_mulNote->id == MUL_ID_4B)
        MulStripWord4B(word);
    else if (s_mulNote->id == MUL_ID_4F)
        MulStripWord4F(word);
    else if (s_mulNote->id == MUL_ID_50 || s_mulNote->id == MUL_ID_4C || s_mulNote->id == MUL_ID_4E ||
             s_mulNote->id == MUL_ID_52 || s_mulNote->id == MUL_ID_4A)
        MulStripWordAsian(word);
}

/* strcmp of two words as MulStripWord leaves them; for MUL_ID_4D the words
   are struct MulWord. */
/* Residual, 2 lines: the operand order of one addu (the address of w1[i]);
   it changes with unrelated edits of the file. */
int Mul_WordCmp(const char *a, const char *b)
{
    char *s1 = 0;
    char *s2 = 0;
    int ret = 0;
    int i;

    if (a == 0) {
        if (b == 0)
            return 0;
        else
            return -1;
    }
    if (b == 0)
        return 1;
    if (s_mulNote->id == MUL_ID_4D) {
        s1 = malloc(sizeof(struct MulWord));
        s2 = malloc(sizeof(struct MulWord));
    } else {
        s1 = malloc(strlen(a) + 1);
        s2 = malloc(strlen(b) + 1);
    }
    if (s1) {
        if (s_mulNote->id == MUL_ID_4D) {
            memset(s1, 0, sizeof(struct MulWord));
            memcpy(s1, a, sizeof(struct MulWord));
        } else {
            memset(s1, 0, strlen(a) + 1);
            memcpy(s1, a, strlen(a));
        }
        MulStripWord(s1);
    }
    if (s2) {
        if (s_mulNote->id == MUL_ID_4D) {
            memset(s2, 0, sizeof(struct MulWord));
            memcpy(s2, b, sizeof(struct MulWord));
        } else {
            memset(s2, 0, strlen(b) + 1);
            memcpy(s2, b, strlen(b));
        }
        MulStripWord(s2);
    }
    if (s1 && s2) {
        if (s_mulNote->id == MUL_ID_4D) {
            const unsigned short *w1 = (const unsigned short *)s1;
            const unsigned short *w2 = (const unsigned short *)s2;

            for (i = 0; i < 100; i++) {
                if (w1[i] != w2[i]) {
                    ret = w1[i] - w2[i];
                    break;
                }
            }
        } else {
            ret = strcmp(s1, s2);
        }
    } else {
        printf("malloc failed, the result is wrong.\n");
    }
    if (s1) {
        free(s1);
        s1 = 0;
    }
    if (s2) {
        free(s2);
        s2 = 0;
    }
    return ret;
}

/* 1 if s starts with prefix, both as MulStripWord leaves them. */
int Mul_StartsWith(const char *s, const char *prefix)
{
    char *s1;
    char *s2;
    unsigned int len1;
    unsigned int len2;
    unsigned int i;
    unsigned char c1;
    unsigned char c2;

    if (s_mulNote->id == MUL_ID_4D) {
        s1 = malloc(sizeof(struct MulWord));
        s2 = malloc(sizeof(struct MulWord));
    } else {
        s1 = malloc(strlen(s) + 1);
        s2 = malloc(strlen(prefix) + 1);
    }
    if (s1) {
        if (s_mulNote->id == MUL_ID_4D) {
            memset(s1, 0, sizeof(struct MulWord));
            memcpy(s1, s, sizeof(struct MulWord));
        } else {
            memset(s1, 0, strlen(s) + 1);
            memcpy(s1, s, strlen(s));
        }
        MulStripWord(s1);
    }
    if (s2) {
        if (s_mulNote->id == MUL_ID_4D) {
            memset(s2, 0, sizeof(struct MulWord));
            memcpy(s2, prefix, sizeof(struct MulWord));
        } else {
            memset(s2, 0, strlen(prefix) + 1);
            memcpy(s2, prefix, strlen(prefix));
        }
        MulStripWord(s2);
    }
    if (s_mulNote->id == MUL_ID_4D) {
        len1 = *(int *)(s1 + offsetof(struct MulWord, len));
        len2 = *(int *)(s2 + offsetof(struct MulWord, len));
        /* Vendor quirks: the first test compares a pointer with a length and
           is never true; the characters are not compared, so any word that is
           at least as long as prefix "starts with" it. */
        if ((char *)(uintptr_t)len1 == s1) {
            free(s1);
            free(s2);
            return 0;
        }
        if (s1 == 0) {
            free(s1);
            free(s2);
            return 1;
        }
        for (i = 0; i < len1 && i < len2; i++)
            ;
        free(s1);
        free(s2);
        return i == len2;
    }
    if (s1 == 0)
        return 0;
    if (s2 == 0)
        return 1;
    len1 = strlen(s1);
    len2 = strlen(s2);
    for (i = 0; i < len1 && i < len2; i++) {
        c1 = s1[i];
        c2 = s2[i];
        if (c1 > 0x80 || c2 > 0x80) {
            if (c1 != c2)
                break;
            i++;
            c1 = s1[i];
            c2 = s2[i];
            if (c1 != c2)
                break;
        }
        if (tolower(s1[i]) != tolower(s2[i]))
            break;
    }
    free(s1);
    free(s2);
    return i == len2;
}

/* The words' preparation for comparison. */

/* MUL_ID_51: the letters with accents (0xa2 and 'A'..0x8d) become '*' and the
   plain letter; lower case; up to the first comma; without punctuation.
   Vendor quirk: a dropped character after 0xa3 moves the end of the result
   back by three, possibly to in front of the buffer. */
static void MulStripWord51(char *word)
{
    unsigned char prev;
    char letters[] = "a*a********ceeee***ii********o***u*u*************123***********************ae";
    int i;
    unsigned char c;
    unsigned char next;
    int n;
    char a[] = "a";
    int len;

    len = strlen(word);
    for (i = 0; i < len - 1; i++) {
        c = word[i];
        next = word[i + 1];
        if (c == 0xa2 && (unsigned char)(next - 'A') <= 0x8d - 'A') {
            word[i] = '*';
            word[i + 1] = letters[next - 'A'];
        }
    }
    for (i = 0; i < len - 1; i++) {
        c = word[i];
        next = word[i + 1];
        if (c == 0xfe && next == 0xa3) {
            word[i] = '*';
            word[i + 1] = 'o';
        }
    }
    /* Vendor quirk: the index is wrong (0xa3 - 0x40 instead of 0): the letter
       is whatever is there on the stack. */
    for (i = 0; i < len - 1; i++) {
        c = word[i];
        next = word[i + 1];
        if (c == 3 && next == 0xa3) {
            word[i] = '*';
            word[i + 1] = a[next - 0x40];
        }
    }
    len = strlen(word);
    for (i = 0; i < len; i++)
        word[i] = tolower(word[i]);
    len = strlen(word);
    for (i = 0; i < len; i++) {
        if (word[i] == ',') {
            word[i] = 0;
            break;
        }
    }
    len = strlen(word);
    prev = 0;
    for (i = 0, n = 0; i < len; i++, n++) {
        c = word[i];
        word[n] = c;
        switch (c) {
        case '!':
        case '(':
        case ')':
        case '*':
        case '-':
        case '.':
        case '?':
        case '[':
        case ']':
            n--;
            /* fall through */
        case 0xdb:
        case 0xdd:
            if (prev == 0xa3)
                n -= 2;
            break;
        }
        prev = c;
    }
    word[n] = 0;
}

/* MUL_ID_53 (German?): the letters with accents become '*' and the plain
   letter; lower case; up to the first comma; without punctuation. */
/* Residual, 2 lines: the operand order of one addu. */
static void MulStripWord53(char *word)
{
    unsigned char lead1[] = { 0xa1, 0 };
    unsigned char next1[] = { 'B', 'k', 'l', 0 };
    unsigned char plain1[] = "UAO";
    unsigned char lead2[] = { 0xa2, 0 };
    unsigned char next2[] = { 'E', 'A', 'e', 'N', 'O', 0 };
    unsigned char plain2[] = "aauee";
    unsigned char lead3[] = { 0xa6, 0 };
    unsigned char next3[] = { 0xc2, 0 };
    unsigned char plain3[] = "b";
    unsigned char lead4[] = { 0xad, 0 };
    unsigned char next4[] = { 0xc8, 0xc9, 0xca, 0 };
    unsigned char plain4[] = "123";
    unsigned char lead5[] = { 0xf9, 0 };
    unsigned char next5[] = { 0xa4, 0 };
    unsigned char plain5[] = "o";
    /* The lead byte, the second bytes, and what they become. */
    unsigned char *letters[5][3] = {
        { lead1, next1, plain1 },
        { lead2, next2, plain2 },
        { lead3, next3, plain3 },
        { lead4, next4, plain4 },
        { lead5, next5, plain5 },
    };
    int len;
    int i;
    int j;
    int k;
    int n;
    int num;
    unsigned char c;
    unsigned char next;
    unsigned char prev;

    len = strlen(word);
    for (i = 0; i < len - 1; i++) {
        c = word[i];
        next = word[i + 1];
        for (j = 0; j < 5; j++) {
            if (letters[j][0][0] == c) {
                num = strlen((char *)letters[j][1]);
                for (k = 0; k < num; k++) {
                    if (letters[j][1][k] == next) {
                        word[i] = '*';
                        word[i + 1] = letters[j][2][k];
                        break;
                    }
                }
                break;
            }
        }
    }
    len = strlen(word);
    for (i = 0; i < len; i++)
        word[i] = tolower(word[i]);
    len = strlen(word);
    for (i = 0; i < len; i++) {
        if (word[i] == ',') {
            word[i] = 0;
            break;
        }
    }
    len = strlen(word);
    prev = 0;
    for (i = 0, n = 0; i < len; i++, n++) {
        c = word[i];
        word[n] = c;
        switch (c) {
        case 8:
        case '!':
        case '(':
        case ')':
        case '*':
        case '-':
        case '.':
        case '`':
            n--;
            break;
        case 0xb2:
        case 0xb3:
            if (prev == 0xa1)
                n -= 2;
            break;
        }
        prev = c;
    }
    word[n] = 0;
}

/* MUL_ID_4D: without the characters 0888, 3014, 3015, 3058..3061 and
   e558..e561, and up to the first pair of 0006. Vendor quirks: a pair of
   bytes is dropped also if it is not aligned; the text between two 0006 is
   meant to be dropped, but what follows ends up behind zeros; only the first
   100 of the 200 bytes are cleared before the result is copied back. */
/* Residual, 2 lines: the operand order of one addu; it changes with unrelated
   edits of the file. */
static void MulStripWord4D(char *word)
{
    int len;
    int i;
    int n;
    int num;
    int in;
    char c;
    char prev;
#ifdef __mips__
    char buf[100];
#else
    char buf[200];
#endif

    len = ((struct MulWord *)word)->len * 2;
#ifndef __mips__
    if (len < 0 || len > 200)           /* the size of text */
        len = 200;
#endif
    prev = -1;
    for (i = 0, n = 0; i < len; i++, n++) {
        c = word[i];
        word[n] = c;
        switch (c) {
        case 8:
            if (prev == (char)0x88)
                n -= 2;
            break;
        case 0x30:
            if ((unsigned char)prev >= 0x14 && (unsigned char)prev <= 0x15)
                n -= 2;
            /* fall through */
        case (char)0xe5:
            if ((unsigned char)prev >= 0x58 && (unsigned char)prev <= 0x61)
                n -= 2;
            break;
        }
        prev = c;
    }
    word[n] = 0;
    len = n;
    num = 0;
    in = 0;
    for (i = 0, n = 0; i < len; i++, n++) {
        c = word[i];
        word[n] = c;
        if (!in) {
            if (prev == 6 && c == 0) {
                num += 2;
                in = 1;
            }
        } else {
            if (prev == 6 && c == 0) {
                n -= num;
                in = 0;
                num = 0;
            }
            word[n] = 0;
            num++;
        }
        prev = c;
    }
    word[n] = 0;
    ((struct MulWord *)word)->len = n / 2;
    memset(buf, 0, sizeof(buf));
    memcpy(buf, word, n);
    memset(word, 0, 100);
    memcpy(word, buf, n);
}

/* MUL_ID_4B: without the characters 8. */
static void MulStripWord4B(char *word)
{
    int len;
    int i;
    int n;
    char c;

    len = strlen(word);
    for (i = 0, n = 0; i < len; i++, n++) {
        c = word[i];
        word[n] = c;
        if (c == 8)
            n--;
    }
    word[n] = 0;
}

/* MUL_ID_4A, 4C, 4E, 50 and 52: without punctuation, and up to the first
   parenthesis that is closed. Vendor quirks: only the text in the parentheses
   is meant to be dropped, but what follows ends up behind a 0; if the word
   ends in the first half of a character, a 0 is written behind the end of the
   caller's buffer. */
/* Residual, 26 lines: the order of the blocks for the second byte after 0xa1
   and 0xa3. Checked: Mul_WordCmp's and Mul_StartsWith's harness output is the
   same for 4000 random pairs with each of these IDs. */
static void MulStripWordAsian(char *word)
{
    int len;
    int i;
    int n;
    int num;
    int in;
    char ch;
    unsigned char c;
    unsigned char next;

    len = strlen(word);
    if (len <= 0)
        word[0] = 0;
    for (i = 0, n = 0; i < len; i++, n++) {
        word[n] = word[i];
        c = word[i];
        if (!(c & 0x80)) {
            switch (c) {
            case 8:
            case '!':
            case '*':
            case '-':
            case '.':
            case '[':
            case ']':
            case '`':
                n--;
                break;
            }
        } else {
            word[n + 1] = word[i + 1];
            next = word[i + 1];
            switch (c) {
            case 0xa1:
                switch (next) {
                case 0xb2:
                case 0xb3:
                    n--;
                    i++;
                    break;
                default:
                    n++;
                    i++;
                }
                break;
            case 0xa3:
                switch (next) {
                case 0xa8:
                case 0xa9:
                case 0xdb:
                case 0xdd:
                    n--;
                    i++;
                    break;
                default:
                    n++;
                    i++;
                }
                break;
            default:
                i++;
                n++;
            }
        }
    }
#ifndef __mips__
    if (n > len)                        /* half a character at the end */
        n = len;
#endif
    word[n] = 0;
    len = n;
    num = 0;
    in = 0;
    for (i = 0, n = 0; i < len; i++, n++) {
        ch = word[i];
        word[n] = ch;
        if (!in) {
            if (ch == '(') {
                num++;
                in = 1;
            }
        } else {
            if (ch == ')') {
                n -= num;
                in = 0;
                num = 0;
            }
            word[n] = 0;
            num++;
        }
    }
    word[n] = 0;
}

/* MUL_ID_4F, Russian in GBK: up to the first comma (vendor quirk: that comma
   is kept), some other characters to letters, small letters, without
   punctuation. */
/* Residual, 2 lines: the operand order of one addu. */
static void MulStripWord4F(char *word)
{
    char letters[] =            /* for 0xa1 and 0x6e..0x85 */
        "\xa7\xe5\xa7\xda\xa7\xe0\xa7\xed\xa7\xf1\xa7\xf0\xa7\xef\xa7\xd3\xa1\x76\xa7\xa1\xa7\xe4\xa7\xdd"
        "\xa7\xe0\xa7\xe3\xa7\xea\xa7\xe2\xa7\xe9\xa7\xde\xa7\xdc\xa7\xe1\xa7\xdf\xa7\xda\xa1\x84\xa7\xd6";
    char next;
    char prev;
    unsigned int n;
    char c;
    unsigned char letter;
    int i;
    int len;

    len = strlen(word) - 1;
    for (i = 0; i < len; i++) {
        if (word[i] == ',') {
            word[i + 1] = 0;
            break;
        }
    }
    len = strlen(word) - 1;
    for (i = 0; i < len; i++) {
        c = word[i];
        next = word[i + 1];
        if (c == (char)0xa1 && (unsigned char)next >= 0x6e && (unsigned char)next <= 0x85) {
            word[i] = letters[((unsigned char)next - 0x6e) * 2];
            word[i + 1] = letters[((unsigned char)next - 0x6e) * 2 + 1];
            i++;
        }
    }
    len = strlen(word) - 1;
    for (i = 0; i < len; i++) {
        c = word[i];
        next = word[i + 1];
        if (c == (char)0xa2 && next == 0x42) {
            word[i] = 0xa7;
            word[i + 1] = 0xd1;
            i++;
        } else if (c == (char)0xa2 && next == 0x4e) {
            word[i] = 0xa7;
            word[i + 1] = 0xd6;
            i++;
        }
    }
    len = strlen(word) - 1;
    for (i = 0; i < len; i++) {
        c = word[i];
        next = word[i + 1];
        if (c == (char)0xa6 && next == (char)0xb5) {
            word[i] = 0xa7;
            word[i + 1] = 0xe6;
            i++;
        }
    }
    len = strlen(word) - 1;
    for (i = 0; i < len; i++) {
        c = word[i];
        next = word[i + 1];
        letter = next - 0xa1;
        if (c == (char)0xa7 && letter <= 0x20) {
            word[i + 1] = letter + 0xd1;
            i++;
        }
    }
    len = strlen(word);
    prev = -1;
    for (i = 0, n = 0; i < len; i++, n++) {
        c = word[i];
        word[n] = c;
        switch (c) {
        case 8:
        case '!':
        case '-':
        case '.':
        case ':':
            n--;
            break;
        case (char)0xc2:
            if (prev == (char)0xa6)
                n -= 2;
            break;
        case (char)0xa8:
        case (char)0xa9:
            if (prev == (char)0xa3)
                n -= 2;
            break;
        case (char)0xf1:
        case (char)0xf2:
        case (char)0xf3:
            if (prev == (char)0xa2)
                n -= 2;
            break;
        }
        prev = c;
    }
    word[n] = 0;
}

/* Vendor quirk: crashes if the engine is not initialised. */
unsigned char Mul_GetDictID(void)
{
#ifndef __mips__
    if (s_mulNote == 0)
        return 0;
#endif
    return s_mulNote->id;
}

unsigned short Mul_GetWordCount(void)
{
    return MulGetCount();
}
