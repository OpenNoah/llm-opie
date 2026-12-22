/*
 * chs.c: the CHS* engine, 30448 entries of three texts each. C,
 * reconstructed from the vendor library. The export names are the vendor's,
 * all others ours. Which dictionary it is for is not known: nothing in the
 * firmware calls it and no data file with this layout was found.
 *
 * The file (little-endian; the positions are constants in the code):
 *   0x0c0      Huffman table 1, 0xed bytes
 *   0x1ad      Huffman table 2, 0xec bytes
 *   0x299      the entries: 30448 24-bit offsets from 0x16769, sorted
 *   0x16769    the entry records
 * A record is a 16-bit length in bytes, then the text as a bit stream; the
 * code 2 in it switches between the two tables. The text is three fields,
 * the headword first, separated by 9 and ended by 10.
 */
#include "engine.h"

#define CHS_ENTRIES     30448
#define CHS_WORD_SIZE   100
#define CHS_TEXT_SIZE   1000

#define CHS_TABLE1      0xc0
#define CHS_TABLE1_SIZE 0xed
#define CHS_TABLE2      0x1ad
#define CHS_TABLE2_SIZE 0xec
#define CHS_ENTRYINDEX  0x299
#define CHS_ENTRYDATA   0x16769

/* A text record. */
struct CHSRecord {
    char length[2];             /* bytes of data, little-endian */
    char data[CHS_TEXT_SIZE - 2];
};

/* The same, as much of it as a headword needs. */
struct CHSWordRecord {
    char length[2];
    char data[CHS_WORD_SIZE - 2];
};

/* What CHSGetWordContentByIndex fills (0x4b0 bytes). */
struct CHSEntry {
    char word[CHS_WORD_SIZE];
    char second[CHS_WORD_SIZE];
    char third[CHS_TEXT_SIZE];
};

static FILE *s_chsFile;
static char *s_chsTable1;
static char *s_chsTable2;

/* The bits of a record. Vendor quirk: the lengths are read as signed bytes,
   so one with a low byte of 0x80 or more comes out 256 bytes too small. */
#define CHS_BITS(rec)   (((rec).length[0] + (rec).length[1] * 256) * 8)
#define CHS_BIT(data, pos)  (((data)[(pos) >> 3] >> (~(pos) & 7)) & 1)

static int CHSGetEntryAddr(unsigned int index);
static int CHSDecodeText(char *data, short endch, char *out, unsigned short bits);
int CHSGetWordContentByIndex(unsigned int index, struct CHSEntry *entry, unsigned int size);
int CHSGetWordByIndex(unsigned int index, char *buf, unsigned int size);
unsigned short CHSGetWordListByIndex(unsigned int index, unsigned short count, char *buf,
                                     unsigned int size);
int CHSSearchWordIndexByEnter(const char *word, int flag, unsigned int *index);
void CHSUnInit(void);
int CHSInit(const char *file);

/* Decodes one byte. */
static char CHSDecode(char *table, char *data, unsigned int *pos)
{
    const struct HfmNode *node = (const struct HfmNode *)table;
    struct { unsigned short offset; unsigned int first; } n;
    unsigned int code;
    int k;

    k = 0;
    code = CHS_BIT(data, *pos);
    (*pos)++;
    memcpy(&n.first, &node[0].first, sizeof(n.first));
    memcpy(&n.offset, &node[0].offset, sizeof(n.offset));
    while (code < n.first) {
        code = code * 2 + CHS_BIT(data, *pos);
        (*pos)++;
        k++;
        memcpy(&n.first, &node[k].first, sizeof(n.first));
        memcpy(&n.offset, &node[k].offset, sizeof(n.offset));
    }
    return table[n.offset + code - n.first];
}

int CHSInit(const char *file)
{
    if (s_chsFile == 0) {
        s_chsFile = fopen(file, "rb");
        if (s_chsFile == 0)
            return 0;
    }
    if (s_chsTable1 == 0) {
        s_chsTable1 = malloc(CHS_TABLE1_SIZE + 1);
        if (s_chsTable1 == 0) {
            fclose(s_chsFile);
            s_chsFile = 0;
            return 0;
        }
        memset(s_chsTable1, 0, CHS_TABLE1_SIZE + 1);
        fseek(s_chsFile, CHS_TABLE1, SEEK_SET);
        fread(s_chsTable1, 1, CHS_TABLE1_SIZE, s_chsFile);
    }
    if (s_chsTable2 == 0) {
        s_chsTable2 = malloc(CHS_TABLE2_SIZE + 1);
        if (s_chsTable2 == 0) {
            fclose(s_chsFile);
            s_chsFile = 0;
            if (s_chsTable1) {
                free(s_chsTable1);
                s_chsTable1 = 0;
            }
            return 0;
        }
        memset(s_chsTable2, 0, CHS_TABLE2_SIZE + 1);
        fseek(s_chsFile, CHS_TABLE2, SEEK_SET);
        fread(s_chsTable2, 1, CHS_TABLE2_SIZE, s_chsFile);
    }
    return 1;
}

/* Vendor quirk: if a list starts past the last entry, the count is 0; one
   that reaches the last entry ends there. */
unsigned short CHSGetWordListByIndex(unsigned int index, unsigned short count, char *buf,
                                     unsigned int size)
{
    unsigned short n;
    char *p;

    if (size < count * CHS_WORD_SIZE)
        return 0;
    p = buf;
    n = 0;
    while (count--) {
        if (index >= CHS_ENTRIES)
            return 0;
        {
            int addr = CHSGetEntryAddr(index);
            struct CHSWordRecord rec = {{0}};

            fseek(s_chsFile, addr, SEEK_SET);
            fread(&rec, 1, sizeof(rec), s_chsFile);
            CHSDecodeText(rec.data, 9, p, CHS_BITS(rec));
        }
        n++;
        p += CHS_WORD_SIZE;
        index++;
        if (index == CHS_ENTRIES)
            break;
    }
    return n;
}

/* Decodes data up to the byte endch, at most bits bytes, into out. */
static int CHSDecodeText(char *data, short endch, char *out, unsigned short bits)
{
    unsigned int pos = 0;
    char *table;
    int c;

    table = s_chsTable1;
    while (bits--) {
        c = CHSDecode(table, data, &pos);
        if ((short)c == endch)
            break;
        if (c == 2) {
            if (table == s_chsTable2)
                table = s_chsTable1;
            else
                table = s_chsTable2;
        } else {
            *out++ = c;
        }
    }
    return 1;
}

int CHSGetWordByIndex(unsigned int index, char *buf, unsigned int size)
{
    if (size < CHS_WORD_SIZE)
        return 0;
    if (index >= CHS_ENTRIES)
        return 0;
    {
        struct CHSWordRecord rec = {{0}};
        int addr = CHSGetEntryAddr(index);

        fseek(s_chsFile, addr, SEEK_SET);
        fread(&rec, 1, sizeof(rec), s_chsFile);
        CHSDecodeText(rec.data, 9, buf, CHS_BITS(rec));
    }
    return 1;
}

void CHSUnInit(void)
{
    if (s_chsTable1) {
        free(s_chsTable1);
        s_chsTable1 = 0;
    }
    if (s_chsTable2) {
        free(s_chsTable2);
        s_chsTable2 = 0;
    }
    if (s_chsFile) {
        fclose(s_chsFile);
        s_chsFile = 0;
    }
}

/* Binary search. *index: the first entry with that headword, or where the
   search ended. flag 1: returns whether the word was found, else 1. */
int CHSSearchWordIndexByEnter(const char *word, int flag, unsigned int *index)
{
    unsigned int hi;
    unsigned int lo;
    unsigned int mid;
    unsigned int prev;
    char found;
    short r;
    char head[CHS_WORD_SIZE];

    found = 0;
    lo = 0;
    hi = CHS_ENTRIES;
    do {
        mid = (lo + hi) / 2;
        memset(head, 0, sizeof(head));
        if (CHSGetWordByIndex(mid, head, sizeof(head)) == 0)
            return 0;
        r = strcmp(head, word);
        if (r == 0) {
found = 1;
while (mid != 0) {
memset(head, 0, sizeof(head));
prev = mid;
mid--;
CHSGetWordByIndex(mid, head, sizeof(head));
r = strcmp(head, word);
if (r != 0) {
mid = prev;
break;
}
}
            break;
        }
        if (r < 0) {
            if (lo >= mid) {
                if (mid != CHS_ENTRIES - 1)
                    mid++;
                break;
            }
            lo = mid;
        } else {
            if (mid >= hi)
                break;
            hi = mid;
        }
    } while (lo < hi);
    *index = mid;
    if (flag == 1)
        return found;
    return 1;
}

/* The file position of an entry record. */
static int CHSGetEntryAddr(unsigned int index)
{
    int addr = 0;

    fseek(s_chsFile, CHS_ENTRYINDEX + index * 3, SEEK_SET);
    fread(&addr, 1, 3, s_chsFile);
    return addr + CHS_ENTRYDATA;
}

int CHSGetWordContentByIndex(unsigned int index, struct CHSEntry *entry, unsigned int size)
{
    struct CHSRecord rec;
    char text[CHS_TEXT_SIZE];
    int addr;
    char *s;
    char *p;
    unsigned int field;

    if (size < sizeof(*entry))
        return 0;
    if (index >= CHS_ENTRIES)
        return 0;
    memset(text, 0, sizeof(text));
    memset(&rec, 0, sizeof(rec));
    addr = CHSGetEntryAddr(index);
    fseek(s_chsFile, addr, SEEK_SET);
    fread(&rec, 1, sizeof(rec), s_chsFile);
    CHSDecodeText(rec.data, 10, text, CHS_BITS(rec));
    memset(entry, 0, sizeof(*entry));
    s = text;
    p = entry->word;
    field = 0;
    while (*s != 10 && *s != 0) {
        switch (field) {
        case 0:
            if (*s == 9) {
                p = entry->second;
                field = 1;
            } else {
                *p++ = *s;
            }
            break;
        case 1:
            if (*s == 9) {
                p = entry->third;
                field = 2;
            } else {
                *p++ = *s;
            }
            break;
        case 2:
            *p++ = *s;
            break;
        }
        s++;
    }
    return 1;
}
