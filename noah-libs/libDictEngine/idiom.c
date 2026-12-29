/*
 * idiom.c: the 成语 (idiom) engine, Idiom*, over idiom.bin (idiomdic). C,
 * reconstructed from the vendor library; the names of the exports are the
 * vendor's, all others ours.
 *
 * The file (little-endian). Positions marked * are from 0x40:
 *   0x5d  3 bytes   number of entries
 *   0x60  3 bytes   Huffman table 1 *, 0x63 2 bytes its size
 *   0x65  3 bytes   Huffman table 2 *, 0x68 2 bytes its size
 *   0x7f  4 bytes   not used
 *   0x83  3 bytes   the entries *: a 24-bit offset each, from the records
 *   0x86  3 bytes   the headwords in search order *: 24-bit entry indexes
 *   0x98  4 bytes   the entry records *
 *   0x9c  4 bytes   the 另见 (see also) lists *: a count byte, then 24-bit
 *                   positions in the search order
 *   0xa0  4 bytes   * not used
 * A record is a 16-bit length in bytes, then the text as a bit stream. The
 * code 2 in the text switches between the two tables. The text is three
 * fields, headword, pinyin and explanation, separated by 9 and ended by 10;
 * the bit after the first 9 says whether a 24-bit 另见 offset follows.
 */
#include "engine.h"

#define IDIOM_WORD_SIZE     32
#define IDIOM_TEXT_SIZE     0x620
#define IDIOM_READ_SIZE     1024
#define IDIOM_BASE          0x40

/* What the file's header says. The vendor reads it with unaligned loads. */
struct IdiomHeader {
    unsigned int count;
    unsigned int table1;
    unsigned int table1Size;
    unsigned int table2;
    unsigned int table2Size;
    unsigned int entryIndex;
    unsigned int sortIndex;
    unsigned int entryData;
    unsigned int seeData;
    unsigned int unused1;
    unsigned int unused2;
    unsigned int unread[2];     /* no code reads or writes these */
} __attribute__((packed));

/* A text record; IdiomGetWordContentByIndex reads the first 1024 bytes. */
struct IdiomRecord {
    char length[2];             /* bytes of data, little-endian */
    char data[IDIOM_TEXT_SIZE - 2];
};

struct IdiomAttrRecord {
    char length[2];
    char data[IDIOM_READ_SIZE - 2];
};

/* The same, as much of it as a headword needs. */
struct IdiomWordRecord {
    char length[2];
    char data[IDIOM_WORD_SIZE - 2];
};

/* What IdiomGetWordContentByIndex fills (0x620 bytes; idiomengine.h). */
struct IdiomEntry {
    char word[IDIOM_WORD_SIZE]; /* +0x000 */
    int hasSee;                 /* +0x020 1: seeIndex is set */
    char pinyin[0x80];          /* +0x024 */
    char expl[0x578];           /* +0x0a4 */
    unsigned int seeIndex;      /* +0x61c the 另见 entry's index */
} __attribute__((packed));

static FILE *s_idiomFile;
static char *s_idiomTable1;
static char *s_idiomTable2;
static unsigned char s_idiomInited;
static struct IdiomHeader s_idiomHeader;
static unsigned int s_idiomIndex;       /* the entry IdiomGetWordByIndex read last */

/* The bits of a record. Vendor quirk: the lengths are read as signed bytes,
   so one with a low byte of 0x80 or more comes out 256 bytes too small. */
#define IDIOM_LENGTH(rec)   ((rec).length[0] + (rec).length[1] * 256)
#define IDIOM_BITS(rec)     (IDIOM_LENGTH(rec) * 8)
#define IDIOM_BIT(data, pos)    (((data)[(pos) >> 3] >> (~(pos) & 7)) & 1)

unsigned int IdiomGetWordCount(void);
void TrimWordHead(char *word);
static unsigned int IdiomGetEntryAddr(unsigned int index);
unsigned int IdiomGetIndexAddrByIndex(unsigned int index);
static char IdiomDecode(char *table, char *data, unsigned int *pos);
static void IdiomReadInt24(char *data, unsigned int *pos, unsigned int *out);
static int IdiomDecodeEntry(char *data, struct IdiomEntry *entry, unsigned short bits);
int IdiomGetWordContentByIndex(unsigned int index, struct IdiomEntry *entry);
static int IdiomDecodeText(char *data, short endch, char *out, unsigned short bits);
unsigned short IdiomGetWordListByIndex(unsigned int index, unsigned short count, char *buf,
                                       unsigned int size);
int IdiomGetDirAttrContentByIndex(unsigned int addr, char *buf);
int IdiomGetWordByIndex_meta(unsigned int index, char *buf, unsigned int size);
int IdiomGetWordByIndex(unsigned int index, char *buf, unsigned int size);
static int IdiomCompareWord(const char *a, const char *b);
int IdiomSearchWordIndexByEnter(const char *word, unsigned int *index);
void IdiomUnInit(void);
int IdiomInit(const char *file);

int IdiomGetWordContentByIndex(unsigned int index, struct IdiomEntry *entry)
{
    struct IdiomRecord rec;
    unsigned int addr;

    memset(&rec, 0, sizeof(rec));
    memset(entry, 0, sizeof(*entry));
    if (index >= s_idiomHeader.count)
        return 0;
    addr = IdiomGetEntryAddr(index);
    fseek(s_idiomFile, addr, SEEK_SET);
    fread(&rec, 1, IDIOM_READ_SIZE, s_idiomFile);
    IdiomDecodeEntry(rec.data, entry, IDIOM_BITS(rec));
    return 1;
}

/* The headword at a position of the search order. */
int IdiomGetWordByIndex(unsigned int index, char *buf, unsigned int size)
{
    if (size < IDIOM_WORD_SIZE)
        return 0;
    if (index >= s_idiomHeader.count)
        return 0;
    {
        struct IdiomWordRecord rec = {{0}};
        unsigned int entry = IdiomGetIndexAddrByIndex(index);
        unsigned int addr = IdiomGetEntryAddr(entry);

        fseek(s_idiomFile, addr, SEEK_SET);
        fread(&rec, 1, sizeof(rec), s_idiomFile);
        IdiomDecodeText(rec.data, 9, buf, IDIOM_LENGTH(rec));
        s_idiomIndex = entry;
    }
    return 1;
}

/* The headword of an entry. Vendor quirk: here and in IdiomGetWordByIndex the
   length is taken for bits, not bytes; the headwords are short enough. */
int IdiomGetWordByIndex_meta(unsigned int index, char *buf, unsigned int size)
{
    if (size < IDIOM_WORD_SIZE)
        return 0;
    if (index >= s_idiomHeader.count)
        return 0;
    {
        struct IdiomWordRecord rec = {{0}};
        unsigned int addr = IdiomGetEntryAddr(index);

        fseek(s_idiomFile, addr, SEEK_SET);
        fread(&rec, 1, sizeof(rec), s_idiomFile);
        IdiomDecodeText(rec.data, 9, buf, IDIOM_LENGTH(rec));
    }
    return 1;
}

/* Vendor quirks: a dictionary that is open but not marked so counts as open;
   the numbers are read into zeroed statics, so a second dictionary with
   smaller ones would mix the two. */
int IdiomInit(const char *file)
{
    if (s_idiomInited)
        return 1;
    s_idiomInited = 0;
    if (s_idiomFile)
        return 1;
    s_idiomFile = fopen(file, "rb");
    if (s_idiomFile == 0)
        return 0;
    fseek(s_idiomFile, 0x5d, SEEK_SET);
    fread(&s_idiomHeader.count, 1, 3, s_idiomFile);
    fseek(s_idiomFile, 0x60, SEEK_SET);
    fread(&s_idiomHeader.table1, 1, 3, s_idiomFile);
    s_idiomHeader.table1 += IDIOM_BASE;
    fseek(s_idiomFile, 0x63, SEEK_SET);
    fread(&s_idiomHeader.table1Size, 1, 2, s_idiomFile);
    fseek(s_idiomFile, 0x65, SEEK_SET);
    fread(&s_idiomHeader.table2, 1, 3, s_idiomFile);
    s_idiomHeader.table2 += IDIOM_BASE;
    fseek(s_idiomFile, 0x68, SEEK_SET);
    fread(&s_idiomHeader.table2Size, 1, 2, s_idiomFile);
    fseek(s_idiomFile, 0x7f, SEEK_SET);
    fread(&s_idiomHeader.unused2, 1, 4, s_idiomFile);
    fseek(s_idiomFile, 0x83, SEEK_SET);
    fread(&s_idiomHeader.entryIndex, 1, 3, s_idiomFile);
    s_idiomHeader.entryIndex += IDIOM_BASE;
    fseek(s_idiomFile, 0x86, SEEK_SET);
    fread(&s_idiomHeader.sortIndex, 1, 3, s_idiomFile);
    s_idiomHeader.sortIndex += IDIOM_BASE;
    fseek(s_idiomFile, 0x98, SEEK_SET);
    fread(&s_idiomHeader.entryData, 1, 4, s_idiomFile);
    s_idiomHeader.entryData += IDIOM_BASE;
    fseek(s_idiomFile, 0x9c, SEEK_SET);
    fread(&s_idiomHeader.seeData, 1, 4, s_idiomFile);
    s_idiomHeader.seeData += IDIOM_BASE;
    fseek(s_idiomFile, 0xa0, SEEK_SET);
    fread(&s_idiomHeader.unused1, 1, 4, s_idiomFile);
    s_idiomHeader.unused1 += IDIOM_BASE;
    if (s_idiomTable1 == 0) {
        s_idiomTable1 = malloc(s_idiomHeader.table1Size + 1);
        if (s_idiomTable1 == 0) {
            fclose(s_idiomFile);
            s_idiomFile = 0;
            return 0;
        }
        memset(s_idiomTable1, 0, s_idiomHeader.table1Size + 1);
        fseek(s_idiomFile, s_idiomHeader.table1, SEEK_SET);
        fread(s_idiomTable1, 1, s_idiomHeader.table1Size, s_idiomFile);
    }
    if (s_idiomTable2 == 0) {
        s_idiomTable2 = malloc(s_idiomHeader.table2Size + 1);
        if (s_idiomTable2 == 0) {
            fclose(s_idiomFile);
            s_idiomFile = 0;
            if (s_idiomTable1) {
                free(s_idiomTable1);
                s_idiomTable1 = 0;
            }
            return 0;
        }
        memset(s_idiomTable2, 0, s_idiomHeader.table2Size + 1);
        fseek(s_idiomFile, s_idiomHeader.table2, SEEK_SET);
        fread(s_idiomTable2, 1, s_idiomHeader.table2Size, s_idiomFile);
    }
    s_idiomInited = 1;
    return 1;
}

unsigned int IdiomGetWordCount(void)
{
    return s_idiomHeader.count;
}

/* Decodes one byte. */
static char IdiomDecode(char *table, char *data, unsigned int *pos)
{
    const struct HfmNode *node = (const struct HfmNode *)table;
    unsigned int first;
    unsigned short offset;
    unsigned int code;
    int k;

    k = 0;
    code = IDIOM_BIT(data, *pos);
    (*pos)++;
    memcpy(&first, &node[0].first, sizeof(first));
    memcpy(&offset, &node[0].offset, sizeof(offset));
    while (code < first) {
        code = code * 2 + IDIOM_BIT(data, *pos);
        (*pos)++;
        k++;
        memcpy(&first, &node[k].first, sizeof(first));
        memcpy(&offset, &node[k].offset, sizeof(offset));
    }
    return table[offset + code - first];
}

/* The text of the record at addr. */
int IdiomGetDirAttrContentByIndex(unsigned int addr, char *buf)
{
    struct IdiomAttrRecord rec;

    memset(&rec, 0, 4);
    fseek(s_idiomFile, addr, SEEK_SET);
    fread(&rec, 1, sizeof(rec), s_idiomFile);
    IdiomDecodeText(rec.data, 10, buf, IDIOM_BITS(rec));
    return 1;
}

/* The entry at a position of the search order. */
unsigned int IdiomGetIndexAddrByIndex(unsigned int index)
{
    unsigned int entry = 0;

    fseek(s_idiomFile, s_idiomHeader.sortIndex + index * 3, SEEK_SET);
    fread(&entry, 1, 3, s_idiomFile);
    return entry;
}

void IdiomUnInit(void)
{
    if (s_idiomInited) {
        if (s_idiomTable1) {
            free(s_idiomTable1);
            s_idiomTable1 = 0;
        }
        if (s_idiomTable2) {
            free(s_idiomTable2);
            s_idiomTable2 = 0;
        }
        if (s_idiomFile) {
            fclose(s_idiomFile);
            s_idiomFile = 0;
        }
        s_idiomInited = 0;
    }
}

/* Decodes data up to the byte endch, at most bits bytes, into out. Vendor
   quirk: out is only terminated if endch was found. */
static int IdiomDecodeText(char *data, short endch, char *out, unsigned short bits)
{
    unsigned int pos = 0;
    char *table;
    int c;

    table = s_idiomTable1;
    while (bits--) {
        c = IdiomDecode(table, data, &pos);
        if ((short)c == endch) {
            *out = 0;
            break;
        }
        if (c == 2) {
            if (table == s_idiomTable2)
                table = s_idiomTable1;
            else
                table = s_idiomTable2;
        } else {
            *out++ = c;
        }
    }
    return 1;
}

/* The file position of an entry record. */
static unsigned int IdiomGetEntryAddr(unsigned int index)
{
    unsigned int addr = 0;

    fseek(s_idiomFile, s_idiomHeader.entryIndex + index * 3, SEEK_SET);
    fread(&addr, 1, 3, s_idiomFile);
    return addr + s_idiomHeader.entryData;
}

/* Binary search; returns whether the word was found. *index: the first entry
   with that headword, or the one where the search ended. */
// Residual, 8 lines: which instruction fills the delay slot of one branch.
/* Residual, 8 lines: the place of one zero (delay slot or end of the loop). */
int IdiomSearchWordIndexByEnter(const char *word, unsigned int *index)
{
    unsigned int lo;
    unsigned int mid;
    unsigned int hi;
    unsigned int prev;          /* not used; without it gcc 4.1 compiles another function differently */
    int found;
    short r;
    char head[IDIOM_WORD_SIZE];

    found = 0;
    lo = 0;
    mid = 0;
    hi = s_idiomHeader.count;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        memset(head, 0, sizeof(head));
        if (IdiomGetWordByIndex(mid, head, sizeof(head)) == 0)
            return 0;
        r = IdiomCompareWord(head, word);
        if (r == 0) {
            found = 1;
            while (mid != 0) {
                memset(head, 0, sizeof(head));
                IdiomGetWordByIndex(mid - 1, head, sizeof(head));
                r = IdiomCompareWord(head, word);
                if (r != 0)
                    break;
                mid--;
            }
            break;
        }
        if (r < 0) {
            if (lo >= mid) {
                if (mid != s_idiomHeader.count - 1)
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
    IdiomGetWordByIndex(mid, head, sizeof(head));
    *index = s_idiomIndex;
    return found;
}

/* Reads a 24-bit number, most significant bit of each byte first. */
static void IdiomReadInt24(char *data, unsigned int *pos, unsigned int *out)
{
    int i;

    for (i = 0; i < 24; i += 8) {
        unsigned char v = 0;
        int k;

        for (k = 7; k >= 0; k--) {
            if (IDIOM_BIT(data, *pos))
                v |= 1 << k;
            (*pos)++;
        }
        *out |= v << i;
    }
}

/* Vendor quirk: if a list starts past the last entry, the count is 0; one
   that reaches the last entry ends there. */
unsigned short IdiomGetWordListByIndex(unsigned int index, unsigned short count, char *buf,
                                       unsigned int size)
{
    unsigned short n;
    char *p;

    if (size < count * IDIOM_WORD_SIZE)
        return 0;
    p = buf;
    n = 0;
    while (count--) {
        if (index >= s_idiomHeader.count)
            return 0;
        {
            unsigned int addr = IdiomGetEntryAddr(index);
            struct IdiomWordRecord rec = {{0}};

            fseek(s_idiomFile, addr, SEEK_SET);
            fread(&rec, 1, sizeof(rec), s_idiomFile);
            IdiomDecodeText(rec.data, 9, p, IDIOM_BITS(rec));
        }
        n++;
        p += IDIOM_WORD_SIZE;
        index++;
        if (index == s_idiomHeader.count)
            break;
    }
    return n;
}

/* Decodes an entry record, at most bits bytes of text. */
static int IdiomDecodeEntry(char *data, struct IdiomEntry *entry, unsigned short bits)
{
    unsigned int pos = 0;
    unsigned int see = 0;
    unsigned int seeAddr = 0;
    char text[IDIOM_TEXT_SIZE];
    char *table;
    char *p;
    char *s;
    int c;
    int inText = 0;
    short n;
    unsigned int field;
    char ch;

    table = s_idiomTable1;
    memset(entry, 0, sizeof(*entry));
    memset(text, 0, sizeof(text));
    p = text;
    while (bits--) {
        c = IdiomDecode(table, data, &pos);
        if (c == 10) {
            *p = 0;
            break;
        }
        if (c == 9) {
            *p++ = c;
            if (inText == 1)
                continue;
            c = IDIOM_BIT(data, pos);
            if (c == 1) {
                pos++;
                entry->hasSee = c;
                IdiomReadInt24(data, &pos, &seeAddr);
                fseek(s_idiomFile, s_idiomHeader.seeData + 1 + seeAddr, SEEK_SET);
                fread(&see, 1, 3, s_idiomFile);
                entry->seeIndex = IdiomGetIndexAddrByIndex(see);
            } else {
                entry->hasSee = 0;
                pos++;
            }
            inText = 1;
        } else if (c == 2) {
            if (table == s_idiomTable2)
                table = s_idiomTable1;
            else
                table = s_idiomTable2;
        } else {
            *p++ = c;
        }
    }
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
                entry->word[n] = 0;
                n = 0;
                field = 1;
            }
            break;
        case 1:
            if (ch != 9) {
                entry->pinyin[n] = ch;
                n++;
            } else {
                entry->pinyin[n] = 0;
                n = 0;
                field = 2;
            }
            break;
        case 2:
            entry->expl[n] = ch;
            n++;
            break;
        }
        s++;
    }
    entry->expl[n] = 0;
    return 1;
}

/* strcmp of two words without 8 and commas, half- or full-width. Vendor
   quirks: a is not checked against the buffer's size; b is cut there, and
   then compared as it was typed first: if that is equal, a is less. */
static int IdiomCompareWord(const char *a, const char *b)
{
    char s1[IDIOM_WORD_SIZE] = {0};
    char s2[IDIOM_WORD_SIZE] = {0};
    const char *p;
    int i;

    p = a;
    i = 0;
    while (*p) {
        if (*p == 8 || *p == ',') {
            p++;
            continue;
        }
        if (*p == '\xa3' && p[1] == '\xac') {
            p++;
            p++;
            continue;
        }
#ifdef __mips__
        s1[i] = *p;
        i++;
        p++;
#else
        if (i < IDIOM_WORD_SIZE - 1)
            s1[i++] = *p;
        p++;
#endif
    }
    i = 0;
    p = b;
    while (*p) {
        if (*p == 8 || *p == ',') {
            p++;
            continue;
        }
        if (*p == '\xa3' && p[1] == '\xac') {
            p += 2;
            continue;
        }
        if (i >= IDIOM_WORD_SIZE - 1) {
            i++;
            break;
        }
        s2[i++] = *p++;
    }
    if (i == IDIOM_WORD_SIZE) {
        if (strcmp(s1, b) == 0)
            return -1;
    }
    return strcmp(s1, s2);
}

/* Brings a word typed by the user into the dictionary's form, in place:
   small letters, a full-width comma for ',', the character 4 left out; it
   ends at a tab or at any other single-byte character. */
// Residual, 2 lines: only the address of the string constant.
void TrimWordHead(char *word)
{
    char letter[2];
    char ch[3];
    char out[IDIOM_WORD_SIZE];
    int i;

    if (word == 0)
        return;
    letter[1] = 0;
    memset(out, 0, sizeof(out));
    ch[2] = 0;
    i = 0;
    while (word[i]) {
        ch[0] = word[i];
        ch[1] = word[i + 1];
        if (ch[0] == 4) {
            i++;
            continue;
        }
        if (ch[0] == 9)
            break;
        if (ch[0] == ',') {
            strcat(out, "\xa3\xac");
            i++;
            continue;
        }
        if ((ch[0] >= 'A' && ch[0] <= 'Z') || (ch[0] >= 'a' && ch[0] <= 'z')) {
            if (ch[0] <= 'Z')
                letter[0] = ch[0] + 32;
            else
                letter[0] = ch[0];
            strcat(out, letter);
            i++;
            continue;
        }
        if ((unsigned char)ch[0] < 0x80)
            break;
        strcat(out, ch);
        i += 2;
    }
    memset(word, 0, strlen(word) + 1);
    strcpy(word, out);
}
