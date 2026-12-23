/*
 * gc.c: the 古汉语 (classical Chinese) engine, GC*, over GuChnDic.bin
 * (ancientchi). C, reconstructed from the vendor library; the names of the
 * exports and of pcDelByte / pcDelWord are the vendor's, all others ours.
 *
 * The file (little-endian; the positions are constants in the code):
 *   0x0c0      Huffman table 1, 0xb8 bytes (one-byte characters)
 *   0x178      Huffman table 2, 0x120 bytes (GBK text)
 *   0x298      the entries: 12074 24-bit offsets from 0x11d94
 *   0x11d94    the entry records
 *   0xf9953    the attributes (例证): a count byte, then that many 24-bit
 *              offsets, from 0xf9953 too
 *   0x31483a   the search index, sorted: 17354 pairs of 24-bit numbers, the
 *              offset of a headword from 0x32def6 and its entry's index
 *   0x32def6   the headwords of the search index
 * An entry or attribute record is a 16-bit length in bytes, then the text as
 * a bit stream. The code 2 in the text switches between the two tables. In
 * an entry the headword ends with 9; the bit after it says whether a 24-bit
 * attribute offset follows; then comes the explanation up to 10.
 */
#include "engine.h"

#define GC_ENTRIES      12074
#define GC_SEARCHWORDS  17354
#define GC_WORD_SIZE    51
#define GC_TEXT_SIZE    1200

#define GC_TABLE1       0xc0
#define GC_TABLE1_SIZE  0xb8
#define GC_TABLE2       0x178
#define GC_TABLE2_SIZE  0x120
#define GC_ENTRYINDEX   0x298
#define GC_ENTRYDATA    0x11d94
#define GC_ATTRDATA     0xf9953
#define GC_SEARCHINDEX  0x31483a
#define GC_SEARCHDATA   0x32def6

/* A text record. */
struct GCRecord {
    char length[2];             /* bytes of data, little-endian */
    char data[GC_TEXT_SIZE - 2];
};

/* The same, as much of it as a headword needs. */
struct GCWordRecord {
    char length[2];
    char data[GC_WORD_SIZE - 2];
};

/* What GCGetWordContentByIndex fills (0x4e8 bytes). */
struct GCEntry {
    char word[GC_WORD_SIZE];    /* +0x00 */
    char hasAttr;               /* +0x33 1: attr is set */
    unsigned int attr;          /* +0x34 for GCGetAttrNum / GCGetAttrContent */
    char text[GC_TEXT_SIZE];    /* +0x38 the explanation */
};

/* The characters a search ignores: single bytes, and GBK ones (、·…【】△（）
   ［］ and the pinyin letters). */
char *pcDelByte = "()bcdfhijklmnopqrstuwxyz{}";
char *pcDelWord = 
    "\xa1\xa2\xa1\xa4\xa1\xad\xa1\xbe\xa1\xbf\xa1\xf7\xa3\xa8\xa3\xa9\xa3\xdb\xa3\xdd"
    "\xa8\xa1\xa8\xa2\xa8\xa3\xa8\xa4\xa8\xa5\xa8\xa6\xa8\xa7\xa8\xa8\xa8\xa9\xa8\xaa"
    "\xa8\xab\xa8\xac\xa8\xad\xa8\xae\xa8\xaf\xa8\xb0\xa8\xb1\xa8\xb2\xa8\xb3\xa8\xb4"
    "\xa8\xb6\xa8\xb7\xa8\xb8\xa8\xc0";

static FILE *s_gcFile;
static char *s_gcTable1;
static char *s_gcTable2;
static unsigned char s_gcInited;

/* The bits of a record. Vendor quirk: the lengths are read as signed bytes,
   so one with a low byte of 0x80 or more comes out 256 bytes too small. */
#define GC_BITS(rec)    (((rec).length[0] + (rec).length[1] * 256) * 8)
#define GC_BIT(data, pos)   (((data)[(pos) >> 3] >> (~(pos) & 7)) & 1)

static int GCGetEntryAddr(unsigned int index);
static char GCDecode(char *table, char *data, unsigned int *pos);
static int GCDecodeEntry(char *data, struct GCEntry *entry, unsigned short bits);
static void GCStripWord(char *word);

int GCInit(const char *file)
{
    if (s_gcInited)
        return 1;
    s_gcInited = 0;
    if (s_gcFile == 0) {
        s_gcFile = fopen(file, "rb");
        if (s_gcFile == 0)
            return 0;
    }
    if (s_gcTable1 == 0) {
        s_gcTable1 = malloc(GC_TABLE1_SIZE + 1);
        if (s_gcTable1 == 0) {
            fclose(s_gcFile);
            s_gcFile = 0;
            return 0;
        }
        memset(s_gcTable1, 0, GC_TABLE1_SIZE + 1);
        fseek(s_gcFile, GC_TABLE1, SEEK_SET);
        fread(s_gcTable1, 1, GC_TABLE1_SIZE, s_gcFile);
    }
    if (s_gcTable2 == 0) {
        s_gcTable2 = malloc(GC_TABLE2_SIZE + 1);
        if (s_gcTable2 == 0) {
            fclose(s_gcFile);
            s_gcFile = 0;
            if (s_gcTable1) {
                free(s_gcTable1);
                s_gcTable1 = 0;
            }
            return 0;
        }
        memset(s_gcTable2, 0, GC_TABLE2_SIZE + 1);
        fseek(s_gcFile, GC_TABLE2, SEEK_SET);
        fread(s_gcTable2, 1, GC_TABLE2_SIZE, s_gcFile);
    }
    s_gcInited = 1;
    return 1;
}

/* Reads a 24-bit number, most significant bit of each byte first. */
static void GCReadInt24(char *data, unsigned int *pos, unsigned int *out)
{
    int i;

    for (i = 0; i < 24; i += 8) {
        unsigned char v = 0;
        int k;

        for (k = 7; k >= 0; k--) {
            if (GC_BIT(data, *pos))
                v |= 1 << k;
            (*pos)++;
        }
        *out |= v << i;
    }
}

int GCGetWordContentByIndex(unsigned int index, struct GCEntry *entry)
{
    struct GCRecord rec;
    int addr;

    memset(&rec, 0, sizeof(rec));
    memset(entry, 0, sizeof(*entry));
    if (index >= GC_ENTRIES)
        return 0;
    addr = GCGetEntryAddr(index);
    fseek(s_gcFile, addr, SEEK_SET);
    fread(&rec, 1, sizeof(rec), s_gcFile);
    GCDecodeEntry(rec.data, entry, GC_BITS(rec));
    return 1;
}

/* Decodes data up to the byte endch, at most bits bytes, into out. */
static int GCDecodeText(char *data, short endch, char *out, unsigned short bits)
{
    unsigned int pos = 0;
    char *table;
    int c;

    table = s_gcTable1;
    while (bits--) {
        c = GCDecode(table, data, &pos);
        if ((short)c == endch)
            break;
        if (c == 2) {
            if (table == s_gcTable2)
                table = s_gcTable1;
            else
                table = s_gcTable2;
        } else {
            *out++ = c;
        }
    }
    return 1;
}

void GCUnInit(void)
{
    if (s_gcInited) {
        if (s_gcTable1) {
            free(s_gcTable1);
            s_gcTable1 = 0;
        }
        if (s_gcTable2) {
            free(s_gcTable2);
            s_gcTable2 = 0;
        }
        if (s_gcFile) {
            fclose(s_gcFile);
            s_gcFile = 0;
        }
        s_gcInited = 0;
    }
}

/* Decodes one byte. */
static char GCDecode(char *table, char *data, unsigned int *pos)
{
    const struct HfmNode *node = (const struct HfmNode *)table;
    unsigned int first;
    unsigned short offset;
    unsigned int code;
    int k;

    k = 0;
    code = GC_BIT(data, *pos);
    (*pos)++;
    memcpy(&first, &node[0].first, sizeof(first));
    memcpy(&offset, &node[0].offset, sizeof(offset));
    while (code < first) {
        code = code * 2 + GC_BIT(data, *pos);
        (*pos)++;
        k++;
        memcpy(&first, &node[k].first, sizeof(first));
        memcpy(&offset, &node[k].offset, sizeof(offset));
    }
    return table[offset + code - first];
}

/* strcmp of two words without the ignored characters. */
static short GCCompareWord(const char *a, const char *b)
{
    char *s1;
    char *s2;
    short r;

    if (a == 0 || b == 0)
        return 1;
    s1 = malloc(strlen(a) + 1);
    s2 = malloc(strlen(b) + 1);
    if (s1) {
        memset(s1, 0, strlen(a) + 1);
        memcpy(s1, a, strlen(a));
        GCStripWord(s1);
    }
    if (s2) {
        memset(s2, 0, strlen(b) + 1);
        memcpy(s2, b, strlen(b));
        GCStripWord(s2);
    }
    r = strcmp(s1, s2);
    if (s1)
        free(s1);
    if (s2)
        free(s2);
    return r;
}

/* Decodes an entry record, at most bits bytes of text. */
static int GCDecodeEntry(char *data, struct GCEntry *entry, unsigned short bits)
{
    unsigned int pos = 0;
    char *table;
    char *p;
    int c;
    int inText = 0;

    table = s_gcTable1;
    p = entry->word;
    memset(entry, 0, sizeof(*entry));
    while (bits--) {
        c = GCDecode(table, data, &pos);
        if (c == 10 || c == 0)
            break;
        if (c == 9) {
            if (inText == 1)
                continue;
            c = GC_BIT(data, pos);
            if (c == 1) {
                pos++;
                entry->hasAttr = c;
                GCReadInt24(data, &pos, &entry->attr);
            } else {
                pos++;
            }
            p = entry->text;
            inText = 1;
        } else if (c == 2) {
            if (table == s_gcTable2)
                table = s_gcTable1;
            else
                table = s_gcTable2;
        } else {
            *p++ = c;
        }
    }
    return 1;
}

/* Binary search. *index: the entry of the word, or of the last one looked
   at. flag 1: returns whether the word was found, else 1. */
int GCSearchWordIndexByEnter(const char *word, int flag, unsigned int *index)
{
    int lo;
    unsigned int mid;
    unsigned int hi;
    char found;
    short r;
    char head[GC_WORD_SIZE];
    int addr;

    found = 0;
    lo = 0;
    hi = GC_SEARCHWORDS;
    mid = (lo + hi) / 2;
    do {
        memset(head, 0, sizeof(head));
        addr = 0;
        if (mid >= GC_SEARCHWORDS)
            return 0;
        *index = 0;
        fseek(s_gcFile, GC_SEARCHINDEX + mid * 6, SEEK_SET);
        fread(&addr, 1, 3, s_gcFile);
        fread(index, 1, 3, s_gcFile);
        addr += GC_SEARCHDATA;
        fseek(s_gcFile, addr, SEEK_SET);
        fread(head, 1, sizeof(head), s_gcFile);
        r = GCCompareWord(head, word);
        if (r == 0) {
            found = 1;
            break;
        }
        if (r < 0) {
            if (lo >= mid)
                break;
            lo = mid;
        } else {
            if (mid >= hi)
                break;
            hi = mid;
        }
        mid = (lo + hi) / 2;
    } while (lo < hi);
    if ((int)hi == lo)
        *index = 0;
    if (flag == 1)
        return found;
    return 1;
}

/* Takes the characters a search ignores out of word, and cuts it at 7 or
   at 】. */
// Residual, 6 lines: the vendor loads pcDelByte and pcDelWord after the test for an empty string, not before it.
/* Residual, 6 lines: the test for an empty word is three instructions earlier. */
static void GCStripWord(char *word)
{
    char src[GC_TEXT_SIZE];
    char dst[GC_TEXT_SIZE];
    short len;
    int i;
    int n;
    char *p;
    char c;
    char ch[3];
    char *delWord;
    char *delByte;

    memset(src, 0, sizeof(src));
    memset(dst, 0, sizeof(dst));
    len = strlen(word);
    if (word == 0 || len == 0)
        return;
    memcpy(src, word, strlen(word));
    memset(word, 0, len);
    delByte = pcDelByte;
    delWord = pcDelWord;
    i = 0;
    n = 0;
    while ((c = src[i]) != 0) {
        memset(ch, 0, sizeof(ch));
        memcpy(ch, src + i, 2);
        for (p = delByte; *p; p++) {
            if (*p == ch[0] || ch[0] == 8)
                goto next;
            if (ch[0] == 7)
                goto end;
        }
        for (p = delWord; *p; p += 2) {
            if (strncmp(ch, p, 2) == 0) {
                if (strncmp(ch, "\xa1\xbf", 2) == 0)
                    goto end;
                i++;
                goto next;
            }
        }
        if ((unsigned char)c > 0x80) {
            dst[n++] = c;
            i++;
            dst[n++] = src[i];
        } else {
            dst[n++] = c;
        }
next:
        i++;
    }
end:
    strcpy(word, dst);
}

/* Vendor quirk: if a list starts past the last entry, the count is 0; one
   that reaches the last entry ends there. */
unsigned short GCGetWordListByIndex(unsigned int index, unsigned short count, char *buf,
                                    unsigned int size)
{
    unsigned short n;
    char *p;

    if (size < count * GC_WORD_SIZE)
        return 0;
    p = buf;
    n = 0;
    while (count--) {
        if (index >= GC_ENTRIES)
            return 0;
        {
            int addr = GCGetEntryAddr(index);
            struct GCWordRecord rec = {{0}};

            fseek(s_gcFile, addr, SEEK_SET);
            fread(&rec, 1, sizeof(rec), s_gcFile);
            GCDecodeText(rec.data, 9, p, GC_BITS(rec));
        }
        n++;
        p += GC_WORD_SIZE;
        index++;
        if (index == GC_ENTRIES)
            break;
    }
    return n;
}

int GCGetAttrNum(int addr, unsigned short *num)
{
    fseek(s_gcFile, GC_ATTRDATA + addr, SEEK_SET);
    fread(num, 1, 1, s_gcFile);
    return 1;
}

int GCGetWordByIndex(unsigned int index, char *buf, unsigned int size)
{
    if (size < GC_WORD_SIZE)
        return 0;
    if (index >= GC_ENTRIES)
        return 0;
    {
        struct GCWordRecord rec = {{0}};
        int addr = GCGetEntryAddr(index);

        fseek(s_gcFile, addr, SEEK_SET);
        fread(&rec, 1, sizeof(rec), s_gcFile);
        GCDecodeText(rec.data, 9, buf, GC_BITS(rec));
    }
    return 1;
}

/* The file position of an entry record. */
static int GCGetEntryAddr(unsigned int index)
{
    int addr = 0;

    fseek(s_gcFile, GC_ENTRYINDEX + index * 3, SEEK_SET);
    fread(&addr, 1, 3, s_gcFile);
    return addr + GC_ENTRYDATA;
}

/* The text of attribute index (from 1) of the attributes at addr. */
int GCGetAttrContent(int addr, unsigned short index, char *buf, unsigned short size)
{
    struct GCRecord rec;
    int pos;
    unsigned short num;

    if (size < sizeof(rec))
        return 0;
    memset(&rec, 0, sizeof(rec));
    /* Vendor quirk: a start value nothing uses. */
    pos = 0x1185eb;
    num = 0;
    memset(buf, 0, size);
    if (index == 0)
        return 0;
    GCGetAttrNum(addr, &num);
    if (index > num)
        return 0;
    fseek(s_gcFile, GC_ATTRDATA + 1 + addr + (index - 1) * 3, SEEK_SET);
    fread(&pos, 1, 3, s_gcFile);
    pos += GC_ATTRDATA;
    fseek(s_gcFile, pos, SEEK_SET);
    fread(&rec, 1, sizeof(rec), s_gcFile);
    GCDecodeText(rec.data, 10, buf, GC_BITS(rec));
    return 1;
}
