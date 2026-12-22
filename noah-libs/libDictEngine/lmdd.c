/*
 * lmdd.c: the 朗文当代 (Longman) engine over longmandd.bin (lmdd_dict): Lmdd*.
 * C, reconstructed from the vendor library; the names of the exports,
 * s_fileheader, IllusLibOffAddr, libOffset and WORD_DATA_ILLUS are the
 * vendor's, all others ours.
 *
 * The file (little-endian). Positions marked * are from 0x40:
 *   0x5d  3 bytes   the number of entries
 *   0x60  3 bytes   Huffman table 1 *, then 2 bytes its size
 *   0x65  3 bytes   Huffman table 2 *, then 2 bytes its size
 *   0x7f  4 bytes   more positions *; there: 0xffffffff, 16 bits 1, 16 bits
 *                   2, a position * (not used) and the pictures *
 *   0x83  3 bytes   the entries *: a 24-bit offset each, from the records
 *   0x98  4 bytes   the records *, then 4 bytes each: usage *, explanations *,
 *                   examples *, phrases *, derived words *, word roots *,
 *                   comparisons *, antonyms *, one that is not used *
 * A record is a 16-bit length in bytes and a bit stream of codes; the code 2
 * switches between the two tables, 9 ends a field, 10 the record. After the
 * second field come, as plain bits, the offsets of the entry's parts: a bit
 * and, if it is set, 24 bits.
 */
#include "engine.h"

#define LMDD_WORD_SIZE  120
#define LMDD_BASE       0x40
#define LMDD_TEXT_SIZE  4000    /* read of usage and explanations */
#define LMDD_NONE       0xffffffff

/* What the file's header says. */
struct LmddHeader {
    unsigned int count;
    unsigned int table1;
    unsigned int table1Size;
    unsigned int table2;
    unsigned int table2Size;
    unsigned int index;
    unsigned int data;
    unsigned int yongf;
    unsigned int shiy;
    unsigned int lij;
    unsigned int piany;
    unsigned int pais;
    unsigned int cig;
    unsigned int bij;
    unsigned int fany;
    unsigned int unused;
    unsigned int more;
    unsigned int IllusLibOffAddr;
};

/* The parts of an entry. */
enum {
    WORD_DATA_YONGF,            /* 用法 usage */
    WORD_DATA_PIANY,            /* 片语 phrases */
    WORD_DATA_FANY,             /* 反义 antonyms */
    WORD_DATA_BIJ,              /* 比较 comparisons */
    WORD_DATA_PAIS,             /* 派生 derived words */
    WORD_DATA_CIG,              /* 词根 word roots */
    WORD_DATA_SHIY,             /* 释义 explanations */
    WORD_DATA_LIJ,              /* 例句 examples */
    WORD_DATA_8,
    WORD_DATA_9,
    WORD_DATA_ILLUS,            /* the picture */
    WORD_DATA_COUNT
};

/* An entry (0x93a4 bytes). The attribute functions fill the tables at the end:
   entry numbers (24 bits: positions of examples), low byte first. */
struct LmddWord {
    char headword[0x80];                /* +0x0000 */
    char mp3[0x80];                     /* +0x0080 */
    char field2[0x100];                 /* +0x0100 */
    char field3[0x200];                 /* +0x0200 */
    char text[0x4650];                  /* +0x0400 */
    char field4[0x4650];                /* +0x4a50 */
    int libOffset[WORD_DATA_COUNT];     /* +0x90a0 -1: none */
    struct {
        int count;                       /* +0x90cc */
        int addr[102];
    } lij;
    struct {
        int count;                       /* +0x9268 */
        int index[7];
    } bij;
    struct {
        int count;                       /* +0x9288 */
        int index[2];
    } cig;
    struct {
        int count;                      /* +0x9294 */
        int index[6];
    } pais;
    struct {
        int count;                      /* +0x92b0 */
        unsigned char line[24];
    } shiy;
    struct {
        int count;                      /* +0x92cc */
        int index[8];
    } fany;
    struct {
        int count;                     /* +0x92f0 */
        int index[44];
    } piany;
};

/* A record, as much of it as a headword needs. */
struct LmddWordRecord {
    char length[2];             /* little-endian */
    char data[LMDD_WORD_SIZE - 2];
};

struct LmddRecord {
    unsigned char length[2];
    char data[18000 - 2];
};

static struct LmddHeader *s_fileheader;
static FILE *s_lmddFile;
static char *s_lmddTable1;
static char *s_lmddTable2;

/* The length of a record in bits. Vendor quirk: both bytes are signed, so a
   length with a low byte above 0x7f comes out 256 bytes short. */
#define LMDD_BITS(rec)  (((rec).length[0] + ((unsigned short)(rec).length[1] << 8)) * 8)

int LmddGetWordByIndex(unsigned int index, char *buf, unsigned int size);

/* The tables of entry numbers: a count byte, then 2 bytes each. Vendor quirk:
   the count isn't checked, and the higher bytes of a number stay as they are. */
#define LMDD_GET_ATTR(part, table)                                                  \
    if (word == 0)                                                                  \
        return 0;                                                                   \
    {                                                                               \
        char data[100] = {0};                                                       \
        int i;                                                                      \
        char *p = data;                                                             \
                                                                                    \
        if (word->libOffset[part] == -1) {                                          \
            word->table.count = 0;                                                  \
            return 0;                                                               \
        }                                                                           \
        if (word->table.count > 0)                                                  \
            return 1;                                                               \
        fseek(s_lmddFile, word->libOffset[part] + s_fileheader->table, SEEK_SET);   \
        fread(data, 1, sizeof(data), s_lmddFile);                                   \
        word->table.count = data[0];                                                \
        p++;                                                                        \
        for (i = 0; i < word->table.count; i++) {                                   \
            memcpy(&word->table.index[i], p, 2);                                    \
            p += 2;                                                                 \
        }                                                                           \
        return 1;                                                                   \
    }

void LmddVariableInit(struct LmddWord *word);
static int LmddReadOffset(const unsigned char *data, unsigned int *pos);
static int LmddDecode(const char *table, const char *data, unsigned int *pos);
static int LmddDecodeText(const char *data, short endch, char *out, unsigned short bits);

/* The file position of an entry's record. */
static unsigned int LmddGetEntryAddr(unsigned int index)
{
    unsigned int addr = 0;

    fseek(s_lmddFile, s_fileheader->index + index * 3, SEEK_SET);
    fread(&addr, 1, 3, s_lmddFile);
    return s_fileheader->data + addr;
}

int LmddGetLijAttr(struct LmddWord *word)
{
    if (word == 0)
        return 0;
    {
        char data[306] = {0};
        int i;

        if (word->libOffset[WORD_DATA_LIJ] == -1) {
            word->lij.count = 0;
            return 0;
        }
        if (word->lij.count > 0)
            return 1;
        fseek(s_lmddFile, word->libOffset[WORD_DATA_LIJ] + s_fileheader->lij, SEEK_SET);
        fread(data, 1, sizeof(data), s_lmddFile);
        word->lij.count = data[0];
        for (i = 0; i < word->lij.count; i++)
            memcpy(&word->lij.addr[i], &data[i * 3 + 1], 3);
        return 1;
    }
}

/* Example index into buf; LmddGetLijAttr must have been called. */
int LmddGetLijContentByIndex(struct LmddWord *word, int index, char *buf, int size)
{
    if (word == 0)
        return 0;
    {
        char data[600] = {0};
        int length = 0;

        if (word->libOffset[WORD_DATA_LIJ] == -1) {
            word->lij.count = 0;
            return 0;
        }
        if (word->lij.count < 0 || index < 0 || index >= word->lij.count)
            return 0;
        fseek(s_lmddFile, word->lij.addr[index] + s_fileheader->lij, SEEK_SET);
        fread(data, 1, sizeof(data), s_lmddFile);
        memcpy(&length, data, 2);
        if (length < 2)
            return 0;
        LmddDecodeText(data + 2, 10, buf, size);
        return 1;
    }
}

/* Reads one bit. */
static int LmddReadBit(const unsigned char *data, unsigned int *pos)
{
    int bit = (data[*pos >> 3] >> (~*pos & 7)) & 1;

    (*pos)++;
    return bit;
}

/* Decodes text up to endch. */
static int LmddDecodeText(const char *data, short endch, char *out, unsigned short bits)
{
    unsigned int pos = 0;
    char *table;
    int c;

    table = s_lmddTable1;
    while (bits--) {
        c = LmddDecode(table, data, &pos);
        if ((short)c == endch)
            break;
        if (c == 2) {
            if (table == s_lmddTable2)
                table = s_lmddTable1;
            else
                table = s_lmddTable2;
        } else {
            *out++ = c;
        }
    }
    return 1;
}

unsigned int LmddGetEntryCount(void)
{
    if (s_fileheader == 0)
        return 0;
    return s_fileheader->count;
}

/* Vendor quirks: without memory for the header, s_lmddFile is left pointing at
   the closed file; without a second position list (0xffffffff at 0x7f) the
   header is read from there all the same. */
int LmddInit(const char *file)
{
    unsigned int more;
    unsigned int a;
    unsigned int b;
    unsigned int size;

    if (s_lmddFile)
        return 1;
    more = 0;
    s_lmddFile = fopen(file, "rb");
    if (s_lmddFile == 0) {
        printf("not lmdd lib \n");
        return 0;
    }
    s_fileheader = malloc(sizeof(*s_fileheader));
    if (s_fileheader == 0) {
        fclose(s_lmddFile);
        return 0;
    }
    memset(s_fileheader, 0, sizeof(*s_fileheader));
    fseek(s_lmddFile, 0x5d, SEEK_SET);
    fread(&s_fileheader->count, 3, 1, s_lmddFile);
    fseek(s_lmddFile, 0x60, SEEK_SET);
    fread(&s_fileheader->table1, 3, 1, s_lmddFile);
    s_fileheader->table1 += LMDD_BASE;
    fread(&s_fileheader->table1Size, 2, 1, s_lmddFile);
    fread(&s_fileheader->table2, 3, 1, s_lmddFile);
    s_fileheader->table2 += LMDD_BASE;
    fread(&s_fileheader->table2Size, 2, 1, s_lmddFile);
    fseek(s_lmddFile, 0x83, SEEK_SET);
    fread(&s_fileheader->index, 3, 1, s_lmddFile);
    s_fileheader->index += LMDD_BASE;
    fseek(s_lmddFile, 0x98, SEEK_SET);
    fread(&s_fileheader->data, 4, 1, s_lmddFile);
    s_fileheader->data += LMDD_BASE;
    fread(&s_fileheader->yongf, 4, 1, s_lmddFile);
    s_fileheader->yongf += LMDD_BASE;
    fread(&s_fileheader->shiy, 4, 1, s_lmddFile);
    s_fileheader->shiy += LMDD_BASE;
    fread(&s_fileheader->lij, 4, 1, s_lmddFile);
    s_fileheader->lij += LMDD_BASE;
    fread(&s_fileheader->piany, 4, 1, s_lmddFile);
    s_fileheader->piany += LMDD_BASE;
    fread(&s_fileheader->pais, 4, 1, s_lmddFile);
    s_fileheader->pais += LMDD_BASE;
    fread(&s_fileheader->cig, 4, 1, s_lmddFile);
    s_fileheader->cig += LMDD_BASE;
    fread(&s_fileheader->bij, 4, 1, s_lmddFile);
    s_fileheader->bij += LMDD_BASE;
    fread(&s_fileheader->fany, 4, 1, s_lmddFile);
    s_fileheader->fany += LMDD_BASE;
    fread(&s_fileheader->unused, 4, 1, s_lmddFile);
    s_fileheader->unused += LMDD_BASE;
    fseek(s_lmddFile, 0x7f, SEEK_SET);
    fread(&more, 4, 1, s_lmddFile);
    if (more != 0xffffffff)
        more += LMDD_BASE;
    fseek(s_lmddFile, more, SEEK_SET);
    fread(&more, 4, 1, s_lmddFile);
    if (more == 0xffffffff) {
        a = 0;
        b = 0;
        fread(&a, 2, 1, s_lmddFile);
        fread(&b, 2, 1, s_lmddFile);
        if (a == 1 && b == 2) {
            fread(&s_fileheader->more, 4, 1, s_lmddFile);
            s_fileheader->more += LMDD_BASE;
            fread(&s_fileheader->IllusLibOffAddr, 4, 1, s_lmddFile);
            s_fileheader->IllusLibOffAddr += LMDD_BASE;
        }
    }
    size = s_fileheader->table1Size + 1;
    if (s_lmddTable1 == 0) {
        s_lmddTable1 = malloc(size);
        if (s_lmddTable1 == 0) {
            if (s_fileheader) {
                free(s_fileheader);
                s_fileheader = 0;
            }
            fclose(s_lmddFile);
            s_lmddFile = 0;
            return 0;
        }
        memset(s_lmddTable1, 0, size);
        fseek(s_lmddFile, s_fileheader->table1, SEEK_SET);
        fread(s_lmddTable1, 1, s_fileheader->table1Size, s_lmddFile);
    }
    size = s_fileheader->table2Size + 1;
    if (s_lmddTable2 == 0) {
        s_lmddTable2 = malloc(size);
        if (s_lmddTable2 == 0) {
            if (s_fileheader) {
                free(s_fileheader);
                s_fileheader = 0;
            }
            if (s_lmddTable1) {
                free(s_lmddTable1);
                s_lmddTable1 = 0;
            }
            fclose(s_lmddFile);
            s_lmddFile = 0;
            return 0;
        }
        memset(s_lmddTable2, 0, size);
        fseek(s_lmddFile, s_fileheader->table2, SEEK_SET);
        fread(s_lmddTable2, 1, s_fileheader->table2Size, s_lmddFile);
    }
    return 1;
}

/* The usage note into buf. */
int LmddGetYongfContent(struct LmddWord *word, char *buf, unsigned int size)
{
    if (word == 0)
        return 0;
    {
        char data[LMDD_TEXT_SIZE] = {0};
        unsigned int length = 0;

        if (word->libOffset[WORD_DATA_YONGF] == -1)
            return 0;
        fseek(s_lmddFile, word->libOffset[WORD_DATA_YONGF] + s_fileheader->yongf, SEEK_SET);
        fread(data, 1, sizeof(data), s_lmddFile);
        memcpy(&length, data, 2);
        if (length < 2 || length > size)
            return 0;
        LmddDecodeText(data + 2, 10, buf, size);
        return 1;
    }
}

/* The headwords of count entries from index on into buf, 120 bytes each.
   Returns their number, 0 if index is past the end. */
int LmddGetWordListByIndex(unsigned int index, unsigned short count, char *buf, unsigned int size)
{
    unsigned short n;
    char *p;

    if (size < count * LMDD_WORD_SIZE) {
        printf("size of buffer error!\n");
        return 0;
    }
    p = buf;
    n = 0;
    while (count--) {
        if (index >= s_fileheader->count) {
            printf("index error!\n");
            return 0;
        }
        {
            unsigned int addr = LmddGetEntryAddr(index);
            struct LmddWordRecord rec = {{0}};
            fseek(s_lmddFile, addr, SEEK_SET);
            fread(&rec, 1, sizeof(rec), s_lmddFile);
            LmddDecodeText(rec.data, 9, p, LMDD_BITS(rec));
        }
        n++;
        p += LMDD_WORD_SIZE;
        index++;
        if (index == s_fileheader->count)
            break;
    }
    return n;
}

int LmddGetPianyAttr(struct LmddWord *word)
{
    if (word == 0)
        return 0;
    {
        char data[100] = {0};
        int i;

        if (word->libOffset[WORD_DATA_PIANY] == -1) {
            word->piany.count = 0;
            return 0;
        }
        if (word->piany.count > 0)
            return 1;
        fseek(s_lmddFile, word->libOffset[WORD_DATA_PIANY] + s_fileheader->piany, SEEK_SET);
        fread(data, 1, sizeof(data), s_lmddFile);
        word->piany.count = data[0];
        for (i = 0; i < word->piany.count; i++)
            memcpy(&word->piany.index[i], &data[i * 2 + 1], 2);
        return 1;
    }
}

unsigned int LmddGetIlluLen(struct LmddWord *word)
{
    char head[4];
    unsigned int length;

    memset(head, 0, sizeof(head));
    length = 0;
    printf("run here:ptWord->libOffset[WORD_DATA_ILLUS]:%d  s_fileheader->IllusLibOffAddr:%d\n",
           word->libOffset[WORD_DATA_ILLUS], s_fileheader->IllusLibOffAddr);
    if (word->libOffset[WORD_DATA_ILLUS] == -1)
        return 0;
    fseek(s_lmddFile, word->libOffset[WORD_DATA_ILLUS] + s_fileheader->IllusLibOffAddr, SEEK_SET);
    if (fread(head, 1, 4, s_lmddFile) != 4)
        return 0;
    memcpy(&length, head, 4);
    return length;
}

/* Decodes one byte. */
static int LmddDecode(const char *table, const char *data, unsigned int *pos)
{
    const struct HfmNode *node = (const struct HfmNode *)table;
    struct {
        unsigned short offset;
        unsigned int first;
    } n;
    unsigned int code;
    int k = 0;

    code = (data[*pos >> 3] >> (~*pos & 7)) & 1;
    (*pos)++;
    memcpy(&n.first, &node[0].first, sizeof(n.first));
    memcpy(&n.offset, &node[0].offset, sizeof(n.offset));
    while (code < n.first) {
        k++;
        code = code * 2 + ((data[*pos >> 3] >> (~*pos & 7)) & 1);
        (*pos)++;
        memcpy(&n.first, &node[k].first, sizeof(n.first));
        memcpy(&n.offset, &node[k].offset, sizeof(n.offset));
    }
    return table[n.offset + code - n.first];
}

void LmddUnInit(void)
{
    if (s_lmddFile == 0)
        return;
    if (s_fileheader) {
        free(s_fileheader);
        s_fileheader = 0;
    }
    if (s_lmddTable1) {
        free(s_lmddTable1);
        s_lmddTable1 = 0;
    }
    if (s_lmddTable2) {
        free(s_lmddTable2);
        s_lmddTable2 = 0;
    }
    fclose(s_lmddFile);
    s_lmddFile = 0;
}

int LmddGetFanyAttr(struct LmddWord *word)
{
    LMDD_GET_ATTR(WORD_DATA_FANY, fany);
}

/* Fills word. Vendor quirk: a sixth and later 9 is kept as text. */
int LmddGetWordContentByIndex(unsigned int index, struct LmddWord *word, unsigned int size)
{
    struct LmddRecord rec;
    unsigned int pos;
    unsigned int addr;
    unsigned int bits;
    unsigned short field;
    char *table;
    char *p;
    int c;

    memset(&rec, 0, sizeof(rec));
    pos = 0;
    table = s_lmddTable1;
    if (size < sizeof(*word)) {
        printf("data buffer size error!\n");
        return 0;
    }
    memset(word, 0, sizeof(*word));
    if (index >= s_fileheader->count) {
        printf("data index error!\n");
        return 0;
    }
    addr = LmddGetEntryAddr(index);
    fseek(s_lmddFile, addr, SEEK_SET);
    fread(&rec, 1, sizeof(rec), s_lmddFile);
    bits = (rec.length[0] + (rec.length[1] << 8)) * 8;
    LmddVariableInit(word);
    p = word->headword;
    field = 0;
    while (pos < bits) {
        c = LmddDecode(table, rec.data, &pos);
        if (c == 2) {
            if (table == s_lmddTable2)
                table = s_lmddTable1;
            else
                table = s_lmddTable2;
            continue;
        }
        if (c == 9) {
            field++;
            if (field == 2) {
                const unsigned char *data = (const unsigned char *)rec.data;

                word->libOffset[0] = LmddReadOffset(data, &pos);
                word->libOffset[1] = LmddReadOffset(data, &pos);
                word->libOffset[2] = LmddReadOffset(data, &pos);
                word->libOffset[3] = LmddReadOffset(data, &pos);
                word->libOffset[4] = LmddReadOffset(data, &pos);
                word->libOffset[5] = LmddReadOffset(data, &pos);
                word->libOffset[6] = LmddReadOffset(data, &pos);
                word->libOffset[7] = LmddReadOffset(data, &pos);
                word->libOffset[8] = LmddReadOffset(data, &pos);
                word->libOffset[9] = LmddReadOffset(data, &pos);
                LmddReadBit(data, &pos);
                LmddReadBit(data, &pos);
                LmddReadBit(data, &pos);
                LmddReadBit(data, &pos);
                LmddReadBit(data, &pos);
                LmddReadBit(data, &pos);
                word->libOffset[WORD_DATA_ILLUS] = LmddReadOffset(data, &pos);
                p = word->field2;
                continue;
            } else if (field == 1) {
                p = word->mp3;
                continue;
            } else if (field == 3) {
                p = word->field3;
                continue;
            } else if (field == 4) {
                p = word->field4;
                continue;
            } else if (field == 5) {
                p = word->text;
                continue;
            }
        } else if (c == 10) {
            *p = 0;
            return 1;
        }
        *p++ = c;
    }
    return 1;
}

/* Vendor quirk: buf is not terminated. */
int LmddGetWordByIndex(unsigned int index, char *buf, unsigned int size)
{
    if (size < LMDD_WORD_SIZE)
        return 0;
    {
        struct LmddWordRecord rec = {{0}};
        unsigned int addr;

        if (index >= s_fileheader->count)
            return 0;
        addr = LmddGetEntryAddr(index);
        fseek(s_lmddFile, addr, SEEK_SET);
        fread(&rec, 1, sizeof(rec), s_lmddFile);
        LmddDecodeText(rec.data, 9, buf, LMDD_BITS(rec));
        return 1;
    }
}

/* Binary search. Returns the first entry with that headword; without one,
   0xffffffff, or with flag 1 where the search ended. Vendor quirks: if that
   entry is greater than word, the one after it is returned; the walk back
   compares headwords without PreprocHeadword. */
unsigned int LmddSearchWordIndexByEnter(const char *word, int flag)
{
    char head[LMDD_WORD_SIZE];
    unsigned int lo;
    unsigned int hi;
    unsigned int mid;
    unsigned int option;
    short r;

    lo = 0;
    hi = s_fileheader->count;
    mid = 0;
    r = 0;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        memset(head, 0, sizeof(head));
        if (LmddGetWordByIndex(mid, head, sizeof(head)) == 0)
            return LMDD_NONE;
        option = GetSortHeadWordOption();
        SetSortHeadWordOption(0x200);
        PreprocHeadword(head);
        r = WordCmp(head, word);
        SetSortHeadWordOption(option);
        if (r == 0) {
            while (1) {
                if (mid == 0)
                    return mid;
                memset(head, 0, sizeof(head));
                LmddGetWordByIndex(mid - 1, head, sizeof(head));
                option = GetSortHeadWordOption();
                SetSortHeadWordOption(0x200);
                r = WordCmp(head, word);
                SetSortHeadWordOption(option);
                if (r != 0)
                    return mid;
                mid--;
            }
        }
        if (r < 0) {
            if (lo >= mid) {
                if (mid != s_fileheader->count - 1)
                    mid++;
                break;
            }
            lo = mid;
        } else {
            if (mid >= hi)
                break;
            hi = mid;
        }
    }
    if (flag == 1) {
        if (r >= 0) {
            if (mid == hi - 1)
                return mid;
            mid++;
        }
        return mid;
    }
    return LMDD_NONE;
}

void LmddVariableInit(struct LmddWord *word)
{
    int i;

    if (word == 0)
        return;
    memset(word, 0, sizeof(*word));
    for (i = 0; i < WORD_DATA_COUNT; i++)
        word->libOffset[i] = -1;
}

/* The picture into buf, of size bytes. */
int LmddGetIllustration(struct LmddWord *word, char *buf, unsigned int size)
{
    if (word == 0 || buf == 0)
        return 0;
    {
        unsigned int head = 0;
        int n;
        unsigned int length = 0;

        if (word->libOffset[WORD_DATA_ILLUS] == -1)
            return 0;
        fseek(s_lmddFile, word->libOffset[WORD_DATA_ILLUS] + s_fileheader->IllusLibOffAddr, SEEK_SET);
        n = fread(&head, 1, 4, s_lmddFile);
        memcpy(&length, &head, 4);
        if (n != 4)
            return 0;
        if (length < 2)
            return 0;
        if (length > size)
            return 0;
        printf("LmddGetIllustration: data size:%d\n", length);
        memset(buf, 0, size);
        if (fread(buf, 1, length, s_lmddFile) != length) {
            memset(buf, 0, size);
            return 0;
        }
        return 1;
    }
}

int LmddGetPaisAttr(struct LmddWord *word)
{
    LMDD_GET_ATTR(WORD_DATA_PAIS, pais);
}

/* Reads the offset of a part: a bit and, if it is set, 24 bits. */
static int LmddReadOffset(const unsigned char *data, unsigned int *pos)
{
    unsigned int p = *pos;
    unsigned int value;
    int i;
    unsigned char *q;
    int r = -1;

    if ((data[p >> 3] >> (~p & 7)) & 1) {
        p++;
        value = 0;
        q = (unsigned char *)&value;
        for (i = 0; i < 3; i++) {
            *q++ = data[p >> 3] << (p & 7) | data[(p + 8) >> 3] >> (8 - (p & 7));
            p += 8;
        }
        r = value & 0xffffff;
    } else {
        p++;
    }
    *pos = p;
    return r;
}

int LmddGetBijAttr(struct LmddWord *word)
{
    char data[100];
    int i;

    memset(data, 0, sizeof(data));
    if (word == 0) {
        printf("Buffer memory is empty!\n");
        return 0;
    }
    if (word->libOffset[WORD_DATA_BIJ] == -1) {
        printf("Address error!\n");
        word->bij.count = 0;
        return 0;
    }
    if (word->bij.count > 0) {
        printf("phrased!\n");
        return 1;
    }
    fseek(s_lmddFile, word->libOffset[WORD_DATA_BIJ] + s_fileheader->bij, SEEK_SET);
    fread(data, 1, sizeof(data), s_lmddFile);
    word->bij.count = data[0];
    for (i = 0; i < word->bij.count; i++)
        memcpy(&word->bij.index[i], &data[i * 2 + 1], 2);
    return 1;
}

int LmddGetCigAttr(struct LmddWord *word)
{
    LMDD_GET_ATTR(WORD_DATA_CIG, cig);
}

int LmddGetShiyAttr(struct LmddWord *word)
{
    if (word == 0)
        return 0;
    {
        char data[LMDD_TEXT_SIZE] = {0};
        int length = 0;
        int i;

        if (word->libOffset[WORD_DATA_SHIY] == -1) {
            word->shiy.count = 0;
            return 0;
        }
        if (word->shiy.count > 0)
            return 1;
        fseek(s_lmddFile, word->libOffset[WORD_DATA_SHIY] + s_fileheader->shiy, SEEK_SET);
        fread(data, 1, sizeof(data), s_lmddFile);
        memcpy(&length, data, 2);
        word->shiy.count = data[2];
for (i = 0; i < word->shiy.count; i++)
memcpy(&word->shiy.line[i], &data[i + 3], 1);
        return 1;
    }
}

/* The explanations into buf; LmddGetShiyAttr must have been called. */
int LmddGetShiyContentAll(struct LmddWord *word, char *buf, int size)
{
    if (word == 0)
        return 0;
    {
        char data[LMDD_TEXT_SIZE] = {0};
        int length = 0;

        if (word->libOffset[WORD_DATA_SHIY] == -1) {
            word->shiy.count = 0;
            return 0;
        }
        if (word->shiy.count <= 0)
            return 0;
        fseek(s_lmddFile, word->libOffset[WORD_DATA_SHIY] + s_fileheader->shiy, SEEK_SET);
        fread(data, 1, sizeof(data), s_lmddFile);
        memcpy(&length, data, 2);
        if (length < 2)
            return 0;
        LmddDecodeText(data + word->shiy.count + 3, 10, buf, size);
        return 1;
    }
}

/* The next entry that matches ctx, or the one before; its headword into word.
   Vendor quirk: a headword of more than size bytes is left out. */
// Residual, 70 lines: the vendor sets up the addresses of conv and of the end of the copy inside the loop, this before it; the rest are registers and branch targets.
// The harness takes 31 of the 32 branch directions in the vendor's copy with the same output; the other one is LmddSearchWordIndexByEnter failing on an entry that exists.
unsigned int LmddFuzzySearchIndex(struct FuzzySearchContext *ctx, int back, unsigned int size, char *word)
{
    unsigned int i;
    unsigned int option;
    unsigned int length;
    unsigned int index;
    char conv[LMDD_WORD_SIZE];
    char head[LMDD_WORD_SIZE];

    if (ctx == 0 || word == 0)
        return LMDD_NONE;
    memset(word, 0, size);
    if (ctx->total == 0) {
        index = LmddSearchWordIndexByEnter(ctx->prefix, 1);
        if (index == LMDD_NONE)
            return LMDD_NONE;
    } else if (back) {
        index = ctx->current - 1;
    } else {
        index = ctx->current + 1;
    }
    i = index;
    while (1) {
        memset(head, 0, sizeof(head));
        if (LmddGetWordByIndex(i, head, sizeof(head)) == 0)
            return LMDD_NONE;
        memset(conv, 0, sizeof(conv));
        memcpy(conv, head, sizeof(conv));
        option = GetSortHeadWordOption();
        SetSortHeadWordOption(0x200);
        PreprocHeadword(conv);
        SetSortHeadWordOption(option);
        if (StartsWith(conv, ctx->prefix) == 0) {
            ctx->end = 1;
            return LMDD_NONE;
        }
        if (FuzzyMatch(ctx, conv) == 0) {
            if (back) {
                if (i == 0)
                    return LMDD_NONE;
                i--;
            } else {
                i++;
            }
            continue;
        }
        ctx->current = i;
        if (ctx->total == 0)
            ctx->first = i;
        if (back == 0 && i > ctx->highest)
            ctx->total++;
        if (i > ctx->highest)
            ctx->highest = i;
        length = strlen(head);
        if (length <= size)
            memcpy(word, head, length);
        return i;
    }
}
