/*
 * nt.c: the 新科技 (science and technology) engine over NTechCE.bin
 * (newtech): NT*, English to Chinese, and NTCE*, Chinese to English. C,
 * reconstructed from the vendor library; the names of the exports are the
 * vendor's, all others ours.
 *
 * The file (little-endian). Positions marked * are from 0x40:
 *   0x5d  3 bytes   a number, not used: the entry counts are constants
 *   0x60  3 bytes   Huffman table 1 *, 0x63 2 bytes its size
 *   0x65  3 bytes   Huffman table 2 *, 0x68 2 bytes its size
 *   0x83  3 bytes   the NTCE entries *: a 24-bit offset each, from the records
 *   0x86  3 bytes   the NT entries *: the same
 *   0x98  4 bytes   the NTCE records *
 *   0x9c  4 bytes   the NT records *
 *   0xa0  4 bytes   the NTCE entries' translations *: a count byte, then
 *                   24-bit indexes of NT entries
 * A record is a 16-bit length in bytes, then the text as a bit stream. The
 * code 2 in the text switches between the two tables; 10 ends it. An NT text
 * is three fields, headword, phonetics (guess) and translation, separated by
 * 9; an NTCE one is the headword and 9, and the bit after that says whether a
 * 24-bit offset into the translations follows.
 */
#include "engine.h"

#define NT_ENTRIES      283698
#define NTCE_ENTRIES    226780
#define NT_WORD_SIZE    128
#define NT_TEXT_SIZE    0x2d0
#define NTCE_TEXT_SIZE  0x200
#define NT_BASE         0x40
#define NT_SORTOPTION   0x100       /* for WordCmp: how the file is sorted */

/* What the file's header says. */
struct NTHeader {
    unsigned int count;
    unsigned int table1;
    unsigned int table1Size;
    unsigned int table2;
    unsigned int table2Size;
    unsigned int ceIndex;
    unsigned int ntIndex;
    unsigned int ceData;
    unsigned int ntData;
    unsigned int ceAttrs;
};

/* A text record. */
struct NTRecord {
    char length[2];             /* bytes of data, little-endian */
    char data[NT_TEXT_SIZE - 2];
};

struct NTCERecord {
    char length[2];
    char data[NTCE_TEXT_SIZE - 2];
};

/* The same, as much of it as a headword needs. */
struct NTWordRecord {
    char length[2];
    char data[NT_WORD_SIZE - 2];
};

/* What NTGetWordContentByIndex fills (0x2d0 bytes). */
struct NTEntry {
    char word[NT_WORD_SIZE];    /* +0x00 */
    char second[0x50];          /* +0x80 */
    char text[0x200];           /* +0xd0 with <br> for the 9s in it */
};

/* What NTCEGetWordContentByIndex fills (0x86 bytes). */
struct NTCEEntry {
    char word[NT_WORD_SIZE];    /* +0x00 */
    char hasAttr;               /* +0x80 1: attr is set */
    char num;                   /* +0x81 the number of translations */
    unsigned int attr;          /* +0x82 for NTCEGetAttrIndex */
} __attribute__((packed));

static FILE *s_ntFile;
static char *s_ntTable1;
static char *s_ntTable2;
static unsigned char s_ntInited;
static struct NTHeader s_ntHeader;

/* The bits of a record. Vendor quirk: the lengths are read as signed bytes,
   so one with a low byte of 0x80 or more comes out 256 bytes too small. */
#define NT_BITS(rec)    (((rec).length[0] + (rec).length[1] * 256) * 8)
#define NT_BIT(data, pos)   (((data)[(pos) >> 3] >> (~(pos) & 7)) & 1)

/* Small letters for capitals and full-width ones (a2 xx), Latin letters that
   look alike for some Greek ones (a6 xx). Vendor quirks: dst is not
   terminated; other a6 characters leave a byte of dst as it was. */
// Residual, 2 lines: only the address of the jump table.
void NTConvertString(char *dst, const char *src)
{
    unsigned char c;
    char *p = dst;

    while (*src) {
        c = *src;
        if (c >= 'A' && c <= 'Z') {
            *p = c + 32;
        } else if (c == 0xa6) {
            src++;
            switch ((unsigned char)*src) {
            case 0xc3:
                *p = 'r';
                break;
            case 0xcc:
                *p = 'r';
                break;
            case 0xca:
                *p = 'k';
                break;
            case 0xc1:
                *p = 'a';
                break;
            case 0xc2:
                *p = 'b';
                break;
            case 0xcd:
                *p = 'v';
                break;
            }
        } else if (c == 0xa2) {
            src++;
            *p = *src - 0x67;
        } else {
            *p = *src;
        }
        p++;
        src++;
    }
}

void NTFuzzySearchFinal(struct FuzzySearchContext *ctx)
{
}

/* Decodes one byte. */
static char NTDecode(char *table, char *data, unsigned int *pos)
{
    const struct HfmNode *node = (const struct HfmNode *)table;
    unsigned int first;
    unsigned short offset;
    unsigned int code;
    int k;

    k = 0;
    code = NT_BIT(data, *pos);
    (*pos)++;
    memcpy(&first, &node[0].first, sizeof(first));
    memcpy(&offset, &node[0].offset, sizeof(offset));
    while (code < first) {
        code = code * 2 + NT_BIT(data, *pos);
        (*pos)++;
        k++;
        memcpy(&first, &node[k].first, sizeof(first));
        memcpy(&offset, &node[k].offset, sizeof(offset));
    }
    return table[offset + code - first];
}

/* Decodes data up to the byte endch, at most bits bytes, into out. */
static int NTDecodeText(char *data, short endch, char *out, unsigned short bits)
{
    unsigned int pos = 0;
    char *table;
    int c;

    table = s_ntTable1;
    while (bits--) {
        c = NTDecode(table, data, &pos);
        if ((short)c == endch)
            break;
        if (c == 2) {
            if (table == s_ntTable2)
                table = s_ntTable1;
            else
                table = s_ntTable2;
        } else {
            *out++ = c;
        }
    }
    return 1;
}

int NTFuzzySearchInit(const char *word, struct FuzzySearchContext *ctx)
{
    return FuzzySearchInit(word, ctx);
}

/* The file position of an NT entry record. */
static unsigned int NTGetEntryAddr(unsigned int index)
{
    unsigned int addr = 0;

    fseek(s_ntFile, s_ntHeader.ntIndex + index * 3, SEEK_SET);
    fread(&addr, 1, 3, s_ntFile);
    return addr + s_ntHeader.ntData;
}

/* The file position of an NTCE entry record. */
static unsigned int NTCEGetEntryAddr(unsigned int index)
{
    unsigned int addr = 0;

    fseek(s_ntFile, s_ntHeader.ceIndex + index * 3, SEEK_SET);
    fread(&addr, 1, 3, s_ntFile);
    return addr + s_ntHeader.ceData;
}

/* The NT entry of translation n (from 1) of the NTCE entry with attr addr. */
int NTCEGetAttrIndex(int addr, unsigned short n, unsigned int *index)
{
    unsigned short num;
    unsigned int pos;

    num = 0;
    if (n == 0) {
        printf("Rain************");
        printf("No attribute!");
        printf("\n");
        return 0;
    }
    pos = addr + s_ntHeader.ceAttrs;
    fseek(s_ntFile, pos, SEEK_SET);
    fread(&num, 1, 1, s_ntFile);
    if (n > num) {
        printf("Rain************");
        printf("The position of this attriute is big!");
        printf("\n");
        return 0;
    }
    fseek(s_ntFile, pos + 1 + (n - 1) * 3, SEEK_SET);
    fread(index, 1, 3, s_ntFile);
    return 1;
}

/* Reads a 24-bit number, most significant bit of each byte first. */
static void NTReadInt24(char *data, unsigned int *pos, unsigned int *out)
{
    int i;

    for (i = 0; i < 24; i += 8) {
        unsigned char v = 0;
        int k;

        for (k = 7; k >= 0; k--) {
            if (NT_BIT(data, *pos))
                v |= 1 << k;
            (*pos)++;
        }
        *out |= v << i;
    }
}

/* Decodes an NTCE entry record, at most bits bytes of text. */
static int NTCEDecodeEntry(char *data, struct NTCEEntry *entry, unsigned short bits)
{
    unsigned int pos = 0;
    char *table;
    char *p;
    int c;
    int inText = 0;

    table = s_ntTable1;
    p = entry->word;
    memset(entry, 0, sizeof(*entry));
    while (bits--) {
        c = NTDecode(table, data, &pos);
        if (c == 10)
            break;
        if (c == 9) {
            if (inText == 1)
                continue;
            c = NT_BIT(data, pos);
            if (c == 1) {
                pos++;
                entry->hasAttr = c;
                NTReadInt24(data, &pos, &entry->attr);
            } else {
                pos++;
                entry->hasAttr = 0;
            }
            inText = 1;
        } else if (c == 2) {
            if (table == s_ntTable2)
                table = s_ntTable1;
            else
                table = s_ntTable2;
        } else {
            *p++ = c;
        }
    }
    return 1;
}

int NTCEGetWordContentByIndex(unsigned int index, struct NTCEEntry *entry)
{
    struct NTCERecord rec;
    unsigned int addr;

    memset(&rec, 0, sizeof(rec));
    memset(entry, 0, sizeof(*entry));
    if (index >= NTCE_ENTRIES)
        return 0;
    addr = NTCEGetEntryAddr(index);
    fseek(s_ntFile, addr, SEEK_SET);
    fread(&rec, 1, sizeof(rec), s_ntFile);
    NTCEDecodeEntry(rec.data, entry, NT_BITS(rec));
    fseek(s_ntFile, entry->attr + s_ntHeader.ceAttrs, SEEK_SET);
    fread(&entry->num, 1, 1, s_ntFile);
    return 1;
}

int NTCEGetWordByIndex(unsigned int index, char *buf, unsigned int size)
{
    if (size < NT_WORD_SIZE)
        return 0;
    if (index >= NTCE_ENTRIES)
        return 0;
    {
        struct NTWordRecord rec = {{0}};
        unsigned int addr = NTCEGetEntryAddr(index);

        fseek(s_ntFile, addr, SEEK_SET);
        fread(&rec, 1, sizeof(rec), s_ntFile);
        NTDecodeText(rec.data, 9, buf, NT_BITS(rec));
    }
    return 1;
}

/* Vendor quirk: if a list starts past the last entry, the count is 0; one
   that reaches the last entry ends there. */
unsigned short NTCEGetWordListByIndex(unsigned int index, unsigned short count, char *buf,
                                    unsigned int size)
{
    unsigned short n;
    char *p;

    if (size < count * NT_WORD_SIZE)
        return 0;
    p = buf;
    n = 0;
    while (count--) {
        if (index >= NTCE_ENTRIES)
            return 0;
        {
            unsigned int addr = NTCEGetEntryAddr(index);
            struct NTWordRecord rec = {{0}};

            fseek(s_ntFile, addr, SEEK_SET);
            fread(&rec, 1, sizeof(rec), s_ntFile);
            NTDecodeText(rec.data, 9, p, NT_BITS(rec));
        }
        n++;
        p += NT_WORD_SIZE;
        index++;
        if (index == NTCE_ENTRIES)
            break;
    }
    return n;
}

unsigned short NTGetWordListByIndex(unsigned int index, unsigned short count, char *buf,
                                    unsigned int size)
{
    unsigned short n;
    char *p;

    if (size < count * NT_WORD_SIZE)
        return 0;
    p = buf;
    n = 0;
    while (count--) {
        if (index >= NT_ENTRIES)
            return 0;
        {
            unsigned int addr = NTGetEntryAddr(index);
            struct NTWordRecord rec = {{0}};

            fseek(s_ntFile, addr, SEEK_SET);
            fread(&rec, 1, sizeof(rec), s_ntFile);
            NTDecodeText(rec.data, 9, p, NT_BITS(rec));
        }
        n++;
        p += NT_WORD_SIZE;
        index++;
        if (index == NT_ENTRIES)
            break;
    }
    return n;
}

int NTGetWordByIndex(unsigned int index, char *buf, unsigned int size)
{
    if (size < NT_WORD_SIZE)
        return 0;
    if (index >= NT_ENTRIES)
        return 0;
    {
        struct NTWordRecord rec = {{0}};
        unsigned int addr = NTGetEntryAddr(index);

        fseek(s_ntFile, addr, SEEK_SET);
        fread(&rec, 1, sizeof(rec), s_ntFile);
        NTDecodeText(rec.data, 9, buf, NT_BITS(rec));
    }
    return 1;
}

/* Binary search. *index: the first entry with that headword, or where the
   search ended. flag 1: returns whether the word was found, else 1. */
// Residual, 9 lines: *index is stored after the test of flag, the vendor has it in the delay slot of that branch.
int NTCESearchWordIndexByEnter(const char *word, int flag, unsigned int *index)
{
    unsigned int lo;
    unsigned int hi;
    unsigned int mid;
    unsigned int prev;
    char found;
    short r;
    char head[NT_WORD_SIZE];

    found = 0;
    lo = 0;
    hi = NTCE_ENTRIES;
    mid = 0;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        memset(head, 0, sizeof(head));
        if (NTCEGetWordByIndex(mid, head, sizeof(head)) == 0)
            return 0;
        r = strcmp(head, word);
        if (r == 0) {
            found = 1;
            while (mid != 0) {
                memset(head, 0, sizeof(head));
                prev = mid;
                mid--;
                NTCEGetWordByIndex(mid, head, sizeof(head));
                r = strcmp(head, word);
                if (r != 0) {
                    mid = prev;
                    break;
                }
            }
            goto out;
        }
        if (r < 0) {
            if (lo >= mid) {
                if (mid != NTCE_ENTRIES - 1)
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
out:
    if (flag != 1)
        found = 1;
    *index = mid;
    return found;
}

/* WordCmp with the option the file is sorted by. */
static inline int NTCompareWord(const char *a, const char *b)
{
    short r;
    unsigned int option;

    option = GetSortHeadWordOption();
    SetSortHeadWordOption(NT_SORTOPTION);
    r = WordCmp(a, b);
    SetSortHeadWordOption(option);
    return r;
}

// Residual, 8 lines: *index is stored after the test of flag, not before it.
int NTSearchWordIndexByEnter(const char *word, int flag, unsigned int *index)
{
    unsigned int lo;
    unsigned int hi;
    unsigned int mid;
    unsigned int prev;
    char found;
    int r;
    char head[NT_WORD_SIZE];

    found = 0;
    lo = 0;
    hi = NT_ENTRIES;
    mid = 0;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        memset(head, 0, sizeof(head));
        if (NTGetWordByIndex(mid, head, sizeof(head)) == 0)
            return 0;
        r = NTCompareWord(head, word);
        if (r == 0) {
            found = 1;
            while (mid != 0) {
                memset(head, 0, sizeof(head));
                prev = mid;
                mid--;
                NTGetWordByIndex(mid, head, sizeof(head));
                r = NTCompareWord(head, word);
                if (r != 0) {
                    mid = prev;
                    break;
                }
            }
            goto out;
        }
        if (r < 0) {
            if (lo >= mid) {
                if (mid != NT_ENTRIES - 1)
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
out:
    if (flag != 1)
        found = 1;
    *index = mid;
    return found;
}

/* The next entry (backward: the previous one) that matches a wildcard search,
   -1 if there is none; word, if it has room, gets its headword. Vendor quirk:
   the headword is copied without its NUL. */
// Residual, 41 lines: the vendor has separate branches for i + 1 and i - 1, this adds 1 or -1; the branch targets follow from that.
// The harness takes 31 of the 32 branch directions in the vendor's copy with the same output; the other one is the first search returning 0.
unsigned int NTFuzzySearchIndex(struct FuzzySearchContext *ctx, int backward, unsigned int size,
                                char *word)
{
    unsigned int index;
    unsigned int i;
    unsigned int option;
    unsigned int len;
    char copy[255];
    char head[255];

    if (ctx == 0 || word == 0)
        return -1;
    if (ctx->current == 0) {
        if (NTSearchWordIndexByEnter(ctx->prefix, 0, &index) != 1)
            return -1;
    } else if (backward == 0) {
        index = ctx->current + 1;
    } else {
        index = ctx->current - 1;
    }
    i = index;
    while (1) {
        memset(head, 0, sizeof(head));
        if (NTGetWordByIndex(i, head, sizeof(head)) != 1)
            return -1;
        memset(copy, 0, sizeof(copy));
        memcpy(copy, head, sizeof(copy));
        option = GetSortHeadWordOption();
        SetSortHeadWordOption(NT_SORTOPTION);
        PreprocHeadword(copy);
        SetSortHeadWordOption(option);
        if (StartsWith(copy, ctx->prefix) == 0) {
            ctx->end = 1;
            return -1;
        }
        if (FuzzyMatch(ctx, copy) != 0) {
            ctx->current = i;
            if (ctx->first == 0)
                ctx->first = i;
            if (backward == 0 && i > ctx->highest)
                ctx->total++;
            if (i > ctx->highest)
                ctx->highest = i;
            len = strlen(head);
            if (len <= size)
                memcpy(word, head, len);
            return i;
        }
        i += backward ? -1 : 1;
    }
}

int NTGetWordContentByIndex(unsigned int index, struct NTEntry *entry)
{
    struct NTRecord rec;
    char text[NT_TEXT_SIZE];
    unsigned int addr;
    char *s;
    short n;
    unsigned int field;
    char ch;

    memset(&rec, 0, sizeof(rec));
    memset(text, 0, sizeof(text));
    memset(entry, 0, sizeof(*entry));
    if (index >= NT_ENTRIES)
        return 0;
    addr = NTGetEntryAddr(index);
    fseek(s_ntFile, addr, SEEK_SET);
    fread(&rec, 1, sizeof(rec), s_ntFile);
    NTDecodeText(rec.data, 10, text, NT_BITS(rec));
    memset(entry, 0, sizeof(*entry));
    s = text;
    n = 0;
    field = 0;
    while ((ch = *s) != 10 && ch != 0) {
        switch (field) {
        case 0:
            if (ch != 9) {
                entry->word[n] = ch;
                n++;
            } else {
                n = 0;
                field = 1;
            }
            break;
        case 1:
            if (ch != 9) {
                entry->second[n] = ch;
                n++;
            } else {
                n = 0;
                field = 2;
            }
            break;
        case 2:
            if (ch == 9) {
                strcat(&entry->text[n], "<br>");
                n += 4;
            } else {
                entry->text[n] = ch;
                n++;
            }
            break;
        }
        s++;
    }
    return 1;
}

void NTUnInit(void)
{
    if (s_ntInited) {
        if (s_ntTable1) {
            free(s_ntTable1);
            s_ntTable1 = 0;
        }
        if (s_ntTable2) {
            free(s_ntTable2);
            s_ntTable2 = 0;
        }
        if (s_ntFile) {
            fclose(s_ntFile);
            s_ntFile = 0;
        }
        s_ntInited = 0;
    }
}

/* Vendor quirk: the numbers are read into zeroed statics, so a second
   dictionary with smaller ones would mix the two. */
int NTInit(const char *file)
{
    if (s_ntInited)
        return 1;
    s_ntInited = 0;
    if (s_ntFile == 0) {
        s_ntFile = fopen(file, "rb");
        if (s_ntFile == 0)
            return 0;
    }
    fseek(s_ntFile, 0x5d, SEEK_SET);
    fread(&s_ntHeader.count, 1, 3, s_ntFile);
    fseek(s_ntFile, 0x60, SEEK_SET);
    fread(&s_ntHeader.table1, 1, 3, s_ntFile);
    s_ntHeader.table1 += NT_BASE;
    fseek(s_ntFile, 0x63, SEEK_SET);
    fread(&s_ntHeader.table1Size, 1, 2, s_ntFile);
    fseek(s_ntFile, 0x65, SEEK_SET);
    fread(&s_ntHeader.table2, 1, 3, s_ntFile);
    s_ntHeader.table2 += NT_BASE;
    fseek(s_ntFile, 0x68, SEEK_SET);
    fread(&s_ntHeader.table2Size, 1, 2, s_ntFile);
    fseek(s_ntFile, 0x83, SEEK_SET);
    fread(&s_ntHeader.ceIndex, 1, 3, s_ntFile);
    s_ntHeader.ceIndex += NT_BASE;
    fseek(s_ntFile, 0x86, SEEK_SET);
    fread(&s_ntHeader.ntIndex, 1, 3, s_ntFile);
    s_ntHeader.ntIndex += NT_BASE;
    fseek(s_ntFile, 0x98, SEEK_SET);
    fread(&s_ntHeader.ceData, 1, 4, s_ntFile);
    s_ntHeader.ceData += NT_BASE;
    fseek(s_ntFile, 0x9c, SEEK_SET);
    fread(&s_ntHeader.ntData, 1, 4, s_ntFile);
    s_ntHeader.ntData += NT_BASE;
    fseek(s_ntFile, 0xa0, SEEK_SET);
    fread(&s_ntHeader.ceAttrs, 1, 4, s_ntFile);
    s_ntHeader.ceAttrs += NT_BASE;
    if (s_ntTable1 == 0) {
        s_ntTable1 = malloc(s_ntHeader.table1Size + 1);
        if (s_ntTable1 == 0) {
            fclose(s_ntFile);
            s_ntFile = 0;
            return 0;
        }
        memset(s_ntTable1, 0, s_ntHeader.table1Size + 1);
        fseek(s_ntFile, s_ntHeader.table1, SEEK_SET);
        fread(s_ntTable1, 1, s_ntHeader.table1Size, s_ntFile);
    }
    if (s_ntTable2 == 0) {
        s_ntTable2 = malloc(s_ntHeader.table2Size + 1);
        if (s_ntTable2 == 0) {
            fclose(s_ntFile);
            s_ntFile = 0;
            if (s_ntTable1) {
                free(s_ntTable1);
                s_ntTable1 = 0;
            }
            return 0;
        }
        memset(s_ntTable2, 0, s_ntHeader.table2Size + 1);
        fseek(s_ntFile, s_ntHeader.table2, SEEK_SET);
        fread(s_ntTable2, 1, s_ntHeader.table2Size, s_ntFile);
    }
    return 1;
}
