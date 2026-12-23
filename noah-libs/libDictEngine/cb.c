/*
 * cb.c: the 诺亚词霸 engine over 诺亚词霸（汉）.bin and 诺亚词霸（英）.bin
 * (idiomdic, lmdd_dict): CB*, and CBCE*, the same for the other direction. C,
 * reconstructed from the vendor library; the names of the exports are the
 * vendor's, all others ours.
 *
 * The file (little-endian). Positions marked * are from 0x40:
 *   0x5d  3 bytes   the number of entries
 *   0x60  3 bytes   Huffman table 1 *, 0x63 2 bytes its size
 *   0x65  3 bytes   Huffman table 2 *, 0x68 2 bytes its size
 *   0x7f  4 bytes   more attribute positions *, 0xffffffff: none; there: 2
 *                   bytes at 4 (not used), 2 bytes at 6 their number, then
 *                   the positions * from 8 on, 4 bytes each
 *   0x83  3 bytes   the entries *: a 24-bit offset each, from the records
 *   0x98  4 bytes   the records *
 *   0x9c  4 bytes   the attribute names *: a count byte, then strings
 *   0xa0  4 bytes   not used *
 *   0xa4  4 bytes   for each attribute the position of its data *
 * A record is a 16-bit length in bytes, the headword as plain text, 9, and
 * for each attribute a bit and, if it is set, a 24-bit offset into the data
 * of that attribute: a count byte, then for each text a 24-bit offset from
 * the same position. A text is a 16-bit length and a bit stream; the code 2
 * switches between the two tables, 10 ends it.
 */
#include "engine.h"

#define CB_WORD_SIZE    200
#define CB_BASE         0x40
#define CB_MAX_ATTRS    64
#define CB_MAX_TEXTS    128
#define CB_NAMES_SIZE   0x800
#define CB_FILE_ATTRS   7       /* attribute positions at 0xa4, if there are more */

/* What the file's header says. */
struct CBHeader {
    unsigned int count;
    unsigned int table1;
    unsigned int table1Size;
    unsigned int table2;
    unsigned int table2Size;
    unsigned int index;
    unsigned int data;
    unsigned int names;
    unsigned int attrs;
    unsigned int more;
    unsigned int moreFirst;
    unsigned int moreCount;
    unsigned int attrCount;
} __attribute__((packed));

/* A record; a headword must end within it. */
struct CBRecord {
    unsigned char length[2];    /* little-endian */
    char data[CB_WORD_SIZE - 2];
};

struct CBTextRecord {
    unsigned char length[2];
    char data[0x5000 - 2];
};

/* What CBGetAttrNameByIndex fills, one for each attribute. */
struct CBAttrName {
    unsigned char first;        /* +0x00 the first byte of the attribute's data */
    char unused;
    char name[32];              /* +0x02 */
};

/* What CBGetWordContentByIndex fills (0x83c8 bytes). */
struct CBAttr {
    int count;
    unsigned int addr[CB_MAX_TEXTS];    /* for CBGetDirAttrContentByIndex */
} __attribute__((packed));

struct CBEntry {
    int hasAttr[CB_MAX_ATTRS];          /* +0x000 */
    char unused[CB_WORD_SIZE];          /* +0x100 */
    unsigned int offset[CB_MAX_ATTRS];  /* +0x1c8 */
    struct CBAttr attr[CB_MAX_ATTRS];   /* +0x2c8 */
} __attribute__((packed));

static int s_cbInited;
static char s_cbPath[0x400];
static FILE *s_cbFile;
static char *s_cbTable1;
static char *s_cbTable2;
static struct CBHeader s_cbHeader;
static unsigned int s_cbAttrAddr[CB_MAX_ATTRS];

#define CB_LENGTH(rec)      ((rec).length[0] + (rec).length[1] * 256)
#define CB_BIT(data, pos)   (((data)[(pos) >> 3] >> (~(pos) & 7)) & 1)

unsigned char CBInit(const char *file);
int CBGetWordByIndex(unsigned int index, char *buf, unsigned int size);

void CBConvertString(char *dst, const char *src);
static unsigned int CBGetEntryAddr(unsigned int index);
void CBUnInit(void);
static int CBCheckInit(void);
int CBGetAttrNameByIndex(struct CBAttrName *names);
int CBGetDirAttrContentByIndex(unsigned int addr, char *out);
unsigned char CBGetWordContentByIndex(unsigned int index, struct CBEntry *entry);
int CBCEGetWordContentByIndex(unsigned int index, struct CBEntry *entry);
int CBCESearchWordIndexByEnter(const char *word, unsigned int *index);
int CBSearchWordIndexByEnter(const char *word, unsigned int *index);

/* Decodes one byte. */
static char CBDecode(char *table, char *data, unsigned int *pos)
{
    const struct HfmNode *node = (const struct HfmNode *)table;
    struct {
        unsigned short offset;
        unsigned int first;
    } n;
    unsigned int code;
    int k = 0;

    code = CB_BIT(data, *pos);
    (*pos)++;
    memcpy(&n.first, &node[0].first, 4);
    memcpy(&n.offset, &node[0].offset, 2);
    while (code < n.first) {
        k++;
        code = code * 2 + CB_BIT(data, *pos);
        (*pos)++;
        memcpy(&n.first, &node[k].first, 4);
        memcpy(&n.offset, &node[k].offset, 2);
    }
    return table[n.offset + code - n.first];
}

/* Reads a 24-bit number, low byte first, each byte from its highest bit. */
static void CBReadInt24(char *data, unsigned int *pos, unsigned int *out)
{
    int i;

    for (i = 0; i < 24; i += 8) {
        unsigned char v = 0;
        int k;

        for (k = 7; k >= 0; k--) {
            if (CB_BIT(data, *pos))
                v |= 1 << k;
            (*pos)++;
        }
        *out |= v << i;
    }
}

/* The attributes of a record. */
static void CBDecodeAttrs(char *data, struct CBEntry *entry, unsigned short bits)
{
    unsigned int pos = 0;
    char *p;
    int c;
    int n;

    p = data;
    while ((int)(bits - pos) > 0) {
        c = *p++;
        pos += 8;
        if (c == 9)
            break;
    }
    n = 0;
    while ((int)(bits - pos) > 0) {
        c = CB_BIT(data, pos);
        if (c == 1) {
            entry->hasAttr[n] = c;
            pos++;
            CBReadInt24(data, &pos, &entry->offset[n]);
            n++;
        } else {
            entry->hasAttr[n] = 0;
            pos++;
            n++;
        }
    }
}

/* The headword src in the form the input is compared with: small letters.
   Vendor quirk: dst is not terminated. */
// Residual, 22 lines: registers only.
/* Residual, 22 lines: registers only. */
void CBConvertString(char *dst, const char *src)
{
    char c;
    unsigned char u;
    char t;

    while (*src) {
        u = *src;
        c = *src;
        t = u;
        if (t < 0) {
            *dst = u;
            dst[1] = src[1];
            src += 2;
            dst += 2;
        } else if (u >= 'A' && u <= 'Z') {
            *dst = u + 32;
            src++;
            dst++;
        } else {
            *dst = u;
            src++;
            dst++;
        }
    }
}

/* Vendor quirk: buf is not terminated. */
int CBGetWordByIndex(unsigned int index, char *buf, unsigned int size)
{
    struct CBRecord rec;
    unsigned int addr;
    unsigned short n;
    char *p;
    char *out;
    char c;

    if (CBCheckInit() == 0)
        return 0;
    if (size < CB_WORD_SIZE)
        return 0;
    if (index >= s_cbHeader.count)
        return 0;
    memset(&rec, 0, sizeof(rec));
    addr = CBGetEntryAddr(index);
    fseek(s_cbFile, addr, SEEK_SET);
    fread(&rec, 1, sizeof(rec), s_cbFile);
    n = CB_LENGTH(rec);
    out = buf;
    p = rec.data;
    while (n--) {
        c = *p++;
        if (c == 9)
            break;
        *out++ = c;
    }
    return 1;
}

/* The same with both sides as CBConvertString makes them. */
int CBSearchWordIndexByEnter(const char *word, unsigned int *index)
{
    unsigned int lo;
    unsigned int hi;
    unsigned int mid;
    unsigned int prev;
    int found;
    short r;
    char head[CB_WORD_SIZE];
    char conv[CB_WORD_SIZE];
    char input[CB_WORD_SIZE];

    if (CBCheckInit() == 0)
        return 0;
    hi = s_cbHeader.count;
    memset(input, 0, sizeof(input));
    CBConvertString(input, word);
    found = 0;
    lo = 0;
    mid = 0;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        memset(head, 0, sizeof(head));
        memset(conv, 0, sizeof(conv));
        if (CBGetWordByIndex(mid, head, sizeof(head)) == 0)
            return 0;
        CBConvertString(conv, head);
        r = strcmp(conv, input);
        if (r == 0) {
            found = 1;
            while (mid != 0) {
                memset(head, 0, sizeof(head));
                memset(conv, 0, sizeof(conv));
                prev = mid;
                mid--;
                CBGetWordByIndex(mid, head, sizeof(head));
                CBConvertString(conv, head);
                r = strcmp(conv, input);
                if (r != 0) {
                    mid = prev;
                    break;
                }
            }
            break;
        }
        if (r < 0) {
            if (lo >= mid) {
                if (mid != s_cbHeader.count - 1)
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
    *index = mid;
    return found;
}

/* Vendor quirks: the numbers are read into zeroed statics, so a second
   dictionary with smaller ones would mix the two; with 64 attributes or more
   the file stays open. */
unsigned char CBInit(const char *file)
{
    unsigned int i;

    if (s_cbInited)
        return 1;
    s_cbInited = 0;
    memset(s_cbPath, 0, sizeof(s_cbPath));
    strcpy(s_cbPath, file);
    if (s_cbFile == 0) {
        s_cbFile = fopen(file, "rb");
        if (s_cbFile == 0)
            return 0;
    }
    fseek(s_cbFile, 0x5d, SEEK_SET);
    fread(&s_cbHeader.count, 1, 3, s_cbFile);
    fseek(s_cbFile, 0x60, SEEK_SET);
    fread(&s_cbHeader.table1, 1, 3, s_cbFile);
    s_cbHeader.table1 += CB_BASE;
    fseek(s_cbFile, 0x63, SEEK_SET);
    fread(&s_cbHeader.table1Size, 1, 2, s_cbFile);
    fseek(s_cbFile, 0x65, SEEK_SET);
    fread(&s_cbHeader.table2, 1, 3, s_cbFile);
    s_cbHeader.table2 += CB_BASE;
    fseek(s_cbFile, 0x68, SEEK_SET);
    fread(&s_cbHeader.table2Size, 1, 2, s_cbFile);
    fseek(s_cbFile, 0x7f, SEEK_SET);
    fread(&s_cbHeader.more, 1, 4, s_cbFile);
    fseek(s_cbFile, 0x83, SEEK_SET);
    fread(&s_cbHeader.index, 1, 3, s_cbFile);
    s_cbHeader.index += CB_BASE;
    fseek(s_cbFile, 0x98, SEEK_SET);
    fread(&s_cbHeader.data, 1, 4, s_cbFile);
    s_cbHeader.data += CB_BASE;
    fseek(s_cbFile, 0x9c, SEEK_SET);
    fread(&s_cbHeader.names, 1, 4, s_cbFile);
    s_cbHeader.names += CB_BASE;
    fseek(s_cbFile, 0xa0, SEEK_SET);
    fread(&s_cbHeader.attrs, 1, 4, s_cbFile);
    s_cbHeader.attrs += CB_BASE;
    if (s_cbTable1 == 0) {
        s_cbTable1 = malloc(s_cbHeader.table1Size + 1);
        if (s_cbTable1 == 0) {
            fclose(s_cbFile);
            s_cbFile = 0;
            return 0;
        }
        memset(s_cbTable1, 0, s_cbHeader.table1Size + 1);
        fseek(s_cbFile, s_cbHeader.table1, SEEK_SET);
        fread(s_cbTable1, 1, s_cbHeader.table1Size, s_cbFile);
    }
    if (s_cbTable2 == 0) {
        s_cbTable2 = malloc(s_cbHeader.table2Size + 1);
        if (s_cbTable2 == 0) {
            fclose(s_cbFile);
            s_cbFile = 0;
            if (s_cbTable1) {
                free(s_cbTable1);
                s_cbTable1 = 0;
            }
            return 0;
        }
        memset(s_cbTable2, 0, s_cbHeader.table2Size + 1);
        fseek(s_cbFile, s_cbHeader.table2, SEEK_SET);
        fread(s_cbTable2, 1, s_cbHeader.table2Size, s_cbFile);
    }
    fseek(s_cbFile, s_cbHeader.names, SEEK_SET);
    fread(&s_cbHeader.attrCount, 1, 1, s_cbFile);
    if (s_cbHeader.attrCount >= CB_MAX_ATTRS)
        return 0;
    if (s_cbHeader.more == 0xffffffff) {
        for (i = 0; i < s_cbHeader.attrCount; i++) {
            fseek(s_cbFile, 0xa4 + i * 4, SEEK_SET);
            fread(&s_cbAttrAddr[i], 4, 1, s_cbFile);
            s_cbAttrAddr[i] += CB_BASE;
        }
    } else {
        s_cbHeader.more += CB_BASE;
        for (i = 0; i < CB_FILE_ATTRS; i++) {
            fseek(s_cbFile, 0xa4 + i * 4, SEEK_SET);
            fread(&s_cbAttrAddr[i], 4, 1, s_cbFile);
            s_cbAttrAddr[i] += CB_BASE;
        }
        fseek(s_cbFile, s_cbHeader.more + 4, SEEK_SET);
        fread(&s_cbHeader.moreFirst, 2, 1, s_cbFile);
        fseek(s_cbFile, s_cbHeader.more + 6, SEEK_SET);
        fread(&s_cbHeader.moreCount, 2, 1, s_cbFile);
        for (i = 0; i < s_cbHeader.moreCount; i++) {
            fseek(s_cbFile, s_cbHeader.more + 8 + i * 4, SEEK_SET);
            fread(&s_cbAttrAddr[i + CB_FILE_ATTRS], 4, 1, s_cbFile);
            s_cbAttrAddr[i + CB_FILE_ATTRS] += CB_BASE;
        }
    }
    s_cbInited = 1;
    return 1;
}

/* The file position of an entry's record. */
static unsigned int CBGetEntryAddr(unsigned int index)
{
    unsigned int addr = 0;

    fseek(s_cbFile, s_cbHeader.index + index * 3, SEEK_SET);
    fread(&addr, 3, 1, s_cbFile);
    return s_cbHeader.data + addr;
}

/* Opens the last dictionary again. Vendor quirk: CBInit clears its copy of
   the path before it copies it, here from itself, so this never works. */
// Residual, 4 lines: the order of two instructions around the call.
/* Residual, 4 lines: the place of one branch between two argument loads. */
static int CBCheckInit(void)
{
    if (s_cbInited == 0) {
        if (s_cbPath[0] == 0)
            return 0;
        return CBInit(s_cbPath);
    }
    return 1;
}

/* Fills entry, the headword excepted. Vendor quirks: bits left over in the
   record count as attributes; only the first 200 bytes are read. */
unsigned char CBGetWordContentByIndex(unsigned int index, struct CBEntry *entry)
{
    struct CBRecord rec;
    unsigned int addr;
    unsigned int i;
    int j;
    unsigned int offset;

    if (CBCheckInit() == 0)
        return 0;
    if (index >= s_cbHeader.count)
        return 0;
    memset(&rec, 0, sizeof(rec));
    addr = CBGetEntryAddr(index);
    fseek(s_cbFile, addr, SEEK_SET);
    fread(&rec, 1, sizeof(rec), s_cbFile);
    CBDecodeAttrs(rec.data, entry, CB_LENGTH(rec) * 8);
    for (i = 0; i < s_cbHeader.attrCount; i++) {
        if (entry->hasAttr[i]) {
            offset = 0;
            addr = entry->offset[i] + s_cbAttrAddr[i];
            fseek(s_cbFile, addr, SEEK_SET);
            fread(&entry->attr[i].count, 1, 1, s_cbFile);
            if (entry->attr[i].count <= CB_MAX_TEXTS) {
                for (j = 0; j < entry->attr[i].count; j++) {
                    fseek(s_cbFile, addr + 1 + j * 3, SEEK_SET);
                    fread(&offset, 3, 1, s_cbFile);
                    entry->attr[i].addr[j] = s_cbAttrAddr[i] + offset;
                }
            }
        }
    }
    return 1;
}

int CBCEGetWordContentByIndex(unsigned int index, struct CBEntry *entry)
{
    return CBGetWordContentByIndex(index, entry);
}

void CBUnInit(void)
{
    if (s_cbInited == 0)
        return;
    if (s_cbTable1) {
        free(s_cbTable1);
        s_cbTable1 = 0;
    }
    if (s_cbTable2) {
        free(s_cbTable2);
        s_cbTable2 = 0;
    }
    if (s_cbFile) {
        fclose(s_cbFile);
        s_cbFile = 0;
    }
    s_cbInited = 0;
}

/* Decodes the text at addr into out. */
int CBGetDirAttrContentByIndex(unsigned int addr, char *out)
{
    unsigned int pos;
    unsigned short bits;
    char *table;
    char c;

    if (CBCheckInit() == 0)
        return 0;
    {
        struct CBTextRecord rec;

        /* Vendor quirk: only 4 bytes are cleared. */
        memset(&rec, 0, 4);
        fseek(s_cbFile, addr, SEEK_SET);
        fread(&rec, 1, sizeof(rec), s_cbFile);
        bits = rec.length[0];
        bits += rec.length[1] * 256;
        bits *= 8;
        pos = 0;
        table = s_cbTable1;
        while (bits--) {
            c = CBDecode(table, rec.data, &pos);
            if (c == 10) {
                *out = 0;
                break;
            }
            if (c == 2) {
                if (table == s_cbTable2)
                    table = s_cbTable1;
                else
                    table = s_cbTable2;
            } else {
                *out++ = c;
            }
        }
    }
    return 1;
}

/* Fills names, one for each attribute (up to 64). */
/* Residual, 4 lines: the order of two additions at the end of the last loop. */
int CBGetAttrNameByIndex(struct CBAttrName *names)
{
    int size = CB_NAMES_SIZE;
    unsigned int i;
    int pos;
    unsigned int n;
    int k;

    if (CBCheckInit() == 0)
        return 0;
    char buf[size];

    /* Vendor quirk: only 4 bytes are cleared. */
    pos = s_cbHeader.names;
    memset(buf, 0, 4);
    fseek(s_cbFile, pos + 1, SEEK_SET);
    fread(buf, 1, size, s_cbFile);
    pos = 0;
    n = 0;
    k = 0;
    while (size--) {
        if (n >= s_cbHeader.attrCount)
            break;
        if (buf[pos] == 0) {
            pos++;
            n++;
            k = 0;
        } else {
            names[n].name[k] = buf[pos];
            k++;
            pos++;
        }
    }
    if (n >= CB_MAX_ATTRS)
        return 0;
    for (i = 0; i < n; i++) {
        fseek(s_cbFile, s_cbAttrAddr[i], SEEK_SET);
        fread(&names[i], 1, 1, s_cbFile);
    }
    return 1;
}

/* Binary search. *index: the first entry with that headword, or where the
   search ended. Returns whether the word was found. */
int CBCESearchWordIndexByEnter(const char *word, unsigned int *index)
{
    unsigned int lo;
    unsigned int hi;
    unsigned int mid;
    unsigned int prev;
    int found;
    short r;
    char head[CB_WORD_SIZE];

    if (CBCheckInit() == 0)
        return 0;
    found = 0;
    lo = 0;
    hi = s_cbHeader.count;
    mid = 0;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        memset(head, 0, sizeof(head));
        if (CBGetWordByIndex(mid, head, sizeof(head)) == 0)
            return 0;
        r = strcmp(head, word);
        if (r == 0) {
            found = 1;
            while (mid != 0) {
                memset(head, 0, sizeof(head));
                prev = mid;
                mid--;
                CBGetWordByIndex(mid, head, sizeof(head));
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
                if (mid != s_cbHeader.count - 1)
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
    *index = mid;
    return found;
}
