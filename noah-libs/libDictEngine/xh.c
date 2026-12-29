/*
 * xh.c: the 现代汉语 engine over NewXHSJ.bin (modernchi): XH_*
 * the dictionary in the order of the book, CY_* its words and ZD_* its single
 * characters. C, reconstructed from the vendor library; the names of the
 * exports are the vendor's, all others ours.
 *
 * The file (little-endian). Positions marked * are from 0x40:
 *   0x00  the header: the version at 8 (4 characters), the file size at 0xc
 *   0x40  the info block: the number of entries at 0x1d (3 bytes)
 *   0x60  the positions (struct XHIndex)
 * An entry's number is its place among the records; there is a 24-bit offset
 * for every 16th. The sort table has the offsets of all of them by headword;
 * CY has 4 bytes for each word, a flag (0: a record, 0xff: elsewhere) and an
 * offset, ZD 3 bytes for each character, its place in the sort table.
 * A record is a 16-bit length in bytes and a bit stream of codes; the code 2
 * switches between the two tables, 9 ends a field, 10 the record. After the
 * headword come the offsets of its synonyms, antonyms and see-also list: a bit
 * and, if it is set, 24 bits. Such a list is a count byte and 24 bits each.
 */
#include "engine.h"

#define XH_BASE         0x40
#define XH_WORD_SIZE    110

/* A 24-bit number in the file. */
#define XH_INT24(p)     (*(const unsigned int *)(p) & 0xffffff)
#define XH_INT16(p)     (*(const short *)(p))

struct XHHeader {
    char reserved1[8];
    char version[4];            /* "V1.1" */
    unsigned int size;
    char reserved2[0x30];
} _PACKED;                         /* Vendor quirk: a packing macro that was not defined here, so this declares
                                       an exported variable, which nothing uses. */

struct XHInfo {
    char reserved[0x1d];
    unsigned char count[3];
};

/* The block at 0x60. Positions are *. */
struct XHIndex {
    unsigned char table2[3];    /* +0x00 */
    unsigned char table2Size[2];
    unsigned char table1[3];    /* +0x05 */
    unsigned char table1Size[2];
    unsigned char table3[3];    /* +0x0a */
    unsigned char table3Size[2];
    char reserved1[0x14];
    unsigned char vers[3];      /* +0x23 every 16th record */
    unsigned char sort[3];      /* +0x26 */
    unsigned char cy[3];        /* +0x29 */
    unsigned char zd[3];        /* +0x2c */
    unsigned char zdEnd[3];     /* +0x2f */
    char reserved2[6];
    unsigned int data;          /* +0x38 the records */
    unsigned int see;           /* +0x3c */
    unsigned int syno;          /* +0x40 */
    unsigned int reve;          /* +0x44 */
    unsigned int other;         /* +0x48 more records, for CY */
    char reserved3[0x14];
} __attribute__((packed));

/* The open dictionary. */
struct XHDict {
    FILE *file;
    char *vers;
    char *sort;
    char *cy;
    char *zd;
    char *table1;
    char *table2;
    char *table3;               /* not used */
    int table1Size;
    int table2Size;
    int table3Size;
    unsigned int end;           /* the header's size + 0x40 */
    int count;
    char kind;                  /* 2 */
};

/* The record that is being read. */
struct XHText {
    char *data;
    unsigned int bits;
    int pos;                    /* 0 */
    int headOnly;
    unsigned char table;        /* 1: table 2 */
    char end;                   /* 10 */
};

/* What XH_GetExplFromIndex fills (0x3270 bytes); lists: -1: none. */
struct XHEntry {
    char word[0x70];
    int synoAddr;
    int reveAddr;
    int seeAddr;
    char pinyin[90];            /* +0x7c */
    char expl[0x319a];          /* +0xd6 */
};

/* An item of the lists of headwords (0x101 bytes). */
struct XHItem {
    unsigned short index;
    char word[0xff];
} __attribute__((packed));

static int s_xhMode = 1;        /* 1: XH or ZD, 2: CY */

static unsigned char s_xhFlags;         /* bit 0: open */
static struct XHIndex *s_xhIndex;
static struct XHDict *s_xhDict;
static struct XHText *s_xhText;
static unsigned char s_xhKind;          /* the flag of the CY entry being read: not 0: no lists */
static struct XHInfo *s_xhInfo;
static struct XHHeader *s_xhHeader;
static int s_xhUser1;                   /* who has it open: the modes of XH_EngineInit */
static int s_xhUser2;
static int s_xhUser3;
static unsigned char s_xhInited;

unsigned int ZD_GetWordCount(void);
unsigned int CY_GetWordCount(void);
int XH_GetIndexFromWord(const char *word, int flag);
int XH_GetSortIndexFromWord(const char *word, int flag);
int XH_GetVersIndexFromSortIndex(unsigned int index);
int XH_CompareWord(const char *a, const char *b);

/* Not implemented. */
int XH_GetPicDataFromIndex(void)
{
    s_xhMode = 1;
    return 0;
}

int XH_GetVocDataFromIndex(void)
{
    s_xhMode = 1;
    return 0;
}

/* The version as BCD: 0x101 for V1.1. */
unsigned short XH_GetDictVersion(void)
{
    unsigned char major;
    unsigned char minor;
    int i;
    unsigned char *p;

    s_xhMode = 1;
    if (s_xhFlags == 0)
        return 0;
    major = 0;
    minor = 0;
    for (i = 0, p = &major; i < 4; i++) {
        if (s_xhHeader->version[i] == 'v' || s_xhHeader->version[i] == 'V')
            continue;
        if (s_xhHeader->version[i] == '.') {
            p = &minor;
        } else {
            *p <<= 4;
            *p |= s_xhHeader->version[i] - '0';
        }
    }
    return major << 8 | minor;
}

unsigned int XH_GetWordCount(void)
{
    s_xhMode = 1;
    if ((s_xhFlags & 1) == 0 || s_xhInfo == 0)
        return 0;
    return XH_INT24(s_xhInfo->count);
}

unsigned int CY_GetWordCount(void)
{
    return (XH_INT24(s_xhIndex->zd) - XH_INT24(s_xhIndex->cy)) / 4;
}

unsigned int ZD_GetWordCount(void)
{
    if ((s_xhFlags & 1) == 0)
        return 0;
    return (XH_INT24(s_xhIndex->zdEnd) - XH_INT24(s_xhIndex->zd)) / 3;
}

/* The numbers of entries in the lists. Vendor quirk: the offset is compared
   with the position of the lists, not with their size. */
int XH_GetSeeNumFromAddr(int addr)
{
    int n;

    s_xhMode = 1;
    if (s_xhFlags == 0 || addr < 0)
        return 0;
    n = 0;
    if ((unsigned int)addr >= s_xhIndex->see)
        return 0;
    fseek(s_xhDict->file, addr + (s_xhIndex->see + XH_BASE), SEEK_SET);
    fread(&n, 1, 1, s_xhDict->file);
    return n;
}

int ZD_GetSeeNumFromAddr(int addr)
{
    return XH_GetSeeNumFromAddr(addr);
}

int XH_GetReveNumFromAddr(int addr)
{
    int n;

    s_xhMode = 1;
    if (s_xhFlags == 0 || addr < 0)
        return 0;
    n = 0;
    if ((unsigned int)addr >= s_xhIndex->reve)
        return 0;
    fseek(s_xhDict->file, addr + (s_xhIndex->reve + XH_BASE), SEEK_SET);
    fread(&n, 1, 1, s_xhDict->file);
    return n;
}

int XH_GetSynoNumFromAddr(int addr)
{
    int n;

    s_xhMode = 1;
    if (s_xhFlags == 0 || addr < 0)
        return 0;
    n = 0;
    if ((unsigned int)addr >= s_xhIndex->syno)
        return 0;
    fseek(s_xhDict->file, addr + (s_xhIndex->syno + XH_BASE), SEEK_SET);
    fread(&n, 1, 1, s_xhDict->file);
    return n;
}

/* Item i of a list: a place in the sort table. Vendor quirk: 0, the first
   entry, when there is none. */
static int XHGetSeeItem(int addr, unsigned short i)
{
    int n = 0;
    int item = 0;

    if (s_xhFlags == 0 || addr < 0)
        return 0;
    if ((unsigned int)addr >= s_xhIndex->syno - s_xhIndex->see - XH_BASE)
        return 0;
    fseek(s_xhDict->file, addr + (s_xhIndex->see + XH_BASE), SEEK_SET);
    fread(&n, 1, 1, s_xhDict->file);
    if (i >= n)
        return 0;
    fseek(s_xhDict->file, i * 3, SEEK_CUR);
    fread(&item, 1, 3, s_xhDict->file);
    return item;
}

/* Reads the offset of a list from the record: a bit and, if it is set, 24. */
static int XHReadOffset(unsigned int *pos)
{
    unsigned int p = *pos;
    unsigned int value;
    int i;
    unsigned char *q;
    int r;

    r = -1;
    if (((unsigned char)s_xhText->data[p >> 3] >> (~p & 7)) & 1) {
        p++;
        memset(&value, 0, sizeof(value));
        q = (unsigned char *)&value;
        for (i = 0; i < 3; i++) {
            *q++ = (unsigned char)s_xhText->data[p >> 3] << (p & 7)
                   | (unsigned char)s_xhText->data[(p + 8) >> 3] >> (8 - (p & 7));
            p += 8;
        }
        r = value & 0xffffff;
    } else {
        p++;
    }
    *pos = p;
    return r;
}

/* The file position of the record at a place in the sort table. */
static unsigned int XHGetSortAddr(unsigned int index, const char *sort)
{
    unsigned int addr = 0;
    const char *p = sort;

    p += index * 3;
    memcpy(&addr, p, 3);
    return (addr & 0xffffff) + (s_xhIndex->data + XH_BASE);
}

/* The number of the character whose record is at addr, or with flag 0 of the
   next one; the first if there are more. Vendor quirk: with flag 0 and an addr
   after the last character it reads after the table. */
static int XHGetCharFromAddr(int addr, int count, int flag)
{
    int index = 0;
    int lo;
    int hi;
    int mid;
    int p;
    const char *q;

    lo = 0;
    hi = count - 1;
    mid = 0;
    p = 0;
    while (lo <= hi) {
        mid = (lo + hi) / 2;
        q = s_xhDict->zd;
        q += mid * 3;
        memcpy(&index, q, 3);
        p = XHGetSortAddr(*(unsigned int *)&index & 0xffffff, s_xhDict->sort);
        if (p < addr) {
            lo = mid + 1;
        } else if (p > addr) {
            hi = mid - 1;
        } else {
            break;
        }
    }
    if (flag) {
        if (p != addr)
            return -1;
    } else if (p < addr) {
        mid++;
    }
    while (mid >= 0) {
        q = s_xhDict->zd;
        q += (unsigned short)mid * 3;
        memcpy(&index, q, 3);
        p = XHGetSortAddr(*(unsigned int *)&index, s_xhDict->sort);
        if (p == addr) {
            mid--;
            continue;
        }
        mid++;
        break;
    }
    return mid < 0 ? 0 : mid;
}

int ZD_GetSeeDataFromAddr(int addr, unsigned short i)
{
    int count = ZD_GetWordCount();
    int index = XHGetSeeItem(addr, i);

    return XHGetCharFromAddr(XHGetSortAddr(index, s_xhDict->sort), count, 0);
}

/* The file position of an entry's record. */
// Residual, 12 lines: the order of the load of s_xhDict and the shift (registers with it) and the operands of one addu.
/* Residual, 12 lines: registers and the order of six instructions at the start. */
static unsigned int XHGetEntryAddr(unsigned int index)
{
    int length = 0;
    unsigned int first = 0;
    unsigned int addr;
    const char *p;
    int n;
    int i;

    p = s_xhDict->vers;
    p += (index >> 4) * 3;
    memcpy(&first, p, 3);
    addr = first & 0xffffff;
    n = index & 0xf;
    for (i = 0; i < n; i++) {
        fseek(s_xhDict->file, addr + (s_xhIndex->data + XH_BASE), SEEK_SET);
        length = 0;
        fread(&length, 1, 2, s_xhDict->file);
        addr += length + 2;
    }
    return s_xhIndex->data + XH_BASE + addr;
}

/* The number of the entry whose record is at addr; -1: none. */
static int XHGetIndexFromAddr(unsigned int addr)
{
    unsigned int start = 0;
    unsigned short length = 0;
    unsigned int p = 0;
    unsigned int pos;
    int count;
    int hi;
    int lo;
    int mid;
    int i;
    unsigned int n;

    if ((s_xhDict->count & 0xf) == 0)
        count = s_xhDict->count / 16;
    else
        count = s_xhDict->count / 16 + 1;
    start = -1;
    lo = 0;
    hi = count - 1;
    mid = 0;
    while (lo <= hi) {
        mid = (lo + hi) / 2;
        p = 0;
        memcpy(&p, s_xhDict->vers + mid * 3, 3);
        p = s_xhIndex->data + XH_BASE + p;
        if (p < addr) {
            lo = mid + 1;
        } else if (p > addr) {
            if (mid == 0)
                return -1;
            hi = mid - 1;
        } else if (p == addr) {
            start = addr;
            break;
        }
    }
    if (p > addr)
        mid--;
    memset(&start, 0, sizeof(start));
    memcpy(&start, s_xhDict->vers + mid * 3, 3);
    start = s_xhIndex->data + XH_BASE + start;
    pos = start;
    for (i = 0; i < 16; i++) {
        if (addr == pos)
            break;
        fseek(s_xhDict->file, pos, SEEK_SET);
        length = 0;
        fread(&length, 1, 2, s_xhDict->file);
        n = length;
        n += 2;
        pos += n;
        if (i == 15)
            return -1;
    }
    return mid * 16 + i;
}

/* The number of item i of a list. */
int XH_GetSeeDataFromAddr(int addr, unsigned short i)
{
    s_xhMode = 1;
    return XHGetIndexFromAddr(XHGetSortAddr(XHGetSeeItem(addr, i), s_xhDict->sort));
}

static int XHGetReveItem(int addr, unsigned short i)
{
    int n = 0;
    int item = 0;

    if (s_xhFlags == 0 || addr < 0)
        return 0;
    if ((unsigned int)addr >= s_xhDict->end - s_xhIndex->reve - XH_BASE)
        return 0;
    fseek(s_xhDict->file, addr + (s_xhIndex->reve + XH_BASE), SEEK_SET);
    fread(&n, 1, 1, s_xhDict->file);
    if (i >= n)
        return 0;
    fseek(s_xhDict->file, i * 3, SEEK_CUR);
    fread(&item, 1, 3, s_xhDict->file);
    return item;
}

int XH_GetReveDataFromAddr(int addr, unsigned short i)
{
    s_xhMode = 1;
    return XHGetIndexFromAddr(XHGetSortAddr(XHGetReveItem(addr, i), s_xhDict->sort));
}

static int XHGetSynoItem(int addr, unsigned short i)
{
    int n = 0;
    int item = 0;

    if (s_xhFlags == 0 || addr < 0)
        return 0;
    if ((unsigned int)addr >= s_xhIndex->reve - s_xhIndex->syno - XH_BASE)
        return 0;
    fseek(s_xhDict->file, addr + (s_xhIndex->syno + XH_BASE), SEEK_SET);
    fread(&n, 1, 1, s_xhDict->file);
    if (i >= n)
        return 0;
    fseek(s_xhDict->file, i * 3, SEEK_CUR);
    fread(&item, 1, 3, s_xhDict->file);
    return item;
}

int XH_GetSynoDataFromAddr(int addr, unsigned short i)
{
    s_xhMode = 1;
    return XHGetIndexFromAddr(XHGetSortAddr(XHGetSynoItem(addr, i), s_xhDict->sort));
}

int XH_GetVersIndexFromSortIndex(unsigned int index)
{
    int addr = XHGetSortAddr(index, s_xhDict->sort);

    if (addr == -1)
        return -1;
    return XHGetIndexFromAddr(addr);
}

/* Decodes one byte. */
static char XHDecode(const char *table, const char *data, unsigned int *pos)
{
    unsigned short offset;
    unsigned int first;
    unsigned int code;
    int k = 0;

    code = (data[*pos >> 3] >> (~*pos & 7)) & 1;
    (*pos)++;
    memcpy(&first, table, sizeof(first));
    memcpy(&offset, table + 4, sizeof(offset));
    while (code < first) {
        k++;
        code = code * 2 + ((data[*pos >> 3] >> (~*pos & 7)) & 1);
        (*pos)++;
        memcpy(&first, table + k * 6, sizeof(first));
        memcpy(&offset, table + k * 6 + 4, sizeof(offset));
    }
    return table[offset + code - first];
}

/* Fills entry from the record at addr. headOnly: the headword only. Only the
   last field read gets a terminator: the caller clears entry. */
// Residual, 4 lines: the vendor has a return 1 of its own for a record without data after the loop, this shares one.
/* Residual, 4 lines: one return of 1 has instructions of its own in the vendor's and
   shares those of another here. */
static int XHGetEntry(unsigned int addr, int headOnly, struct XHEntry *entry)
{
    struct XHText *text;
    unsigned int pos;
    unsigned short n;
    int field;
    char *table;
    char *out;
    char c;

    if (entry == 0)
        return 0;
    {
        unsigned short length = 0;

        fseek(s_xhDict->file, addr, SEEK_SET);
        fread(&length, 1, 2, s_xhDict->file);
        if (s_xhText->data) {
            free(s_xhText->data);
            s_xhText->data = 0;
        }
        s_xhText->data = malloc(length + 1);
        if (s_xhText->data == 0)
            return 0;
        memset(s_xhText->data, 0, length + 1);
        fread(s_xhText->data, 1, length, s_xhDict->file);
        text = s_xhText;
        text->bits = length * 8;
        text->table = 1;
        text->end = 10;
        text->headOnly = headOnly;
        text->pos = 0;
        if (length == 0)
            return 0;
    }
    table = s_xhDict->table2;
    out = entry->word;
    field = 0;
    n = 0;
    pos = 0;
    while (pos < s_xhText->bits) {
        c = XHDecode(table, s_xhText->data, &pos);
        if (c == 10) {
            *out = 0;
done:
            if (s_xhText->data == 0)
                return 1;
            free(s_xhText->data);
            s_xhText->data = 0;
            return 1;
        }
        if (c == 2) {
            if (text->table == 0) {
                text->table = 1;
                table = s_xhDict->table2;
            } else {
                text->table = 0;
                table = s_xhDict->table1;
            }
            continue;
        }
        if (c == 9) {
            if (s_xhText->headOnly && field == 0) {
                *out = 0;
                goto done;
            }
            field++;
            if (field == 1) {
                if (s_xhKind == 0) {
                    entry->synoAddr = XHReadOffset(&pos);
                    entry->reveAddr = XHReadOffset(&pos);
                    entry->seeAddr = XHReadOffset(&pos);
                }
                out = entry->pinyin;
                n = 0;
                s_xhKind = 0;
                continue;
            } else if (field == 2) {
                out = entry->expl;
                n = 0;
                continue;
            }
        }
        n++;
        if (field == 0) {
            if (n > XH_WORD_SIZE) {
                printf("======\264\312\315\267\263\254\263\366\273\272\263\345\307\370\267\266\316\247 ====\n");
                return 1;
            }
        } else if (field == 1) {
            if (n > sizeof(entry->pinyin)) {
                printf("======\306\264\322\364\263\254\263\366\273\272\263\345\307\370\267\266\316\247 ====\n");
                return 1;
            }
        } else if (field == 2) {
            if (n > sizeof(entry->expl) - 1) {
                printf("======\275\342\312\315\263\254\263\366\273\272\263\345\307\370\267\266\316\247 ====\n");
                return 1;
            }
        }
        *out++ = c;
    }
    goto done;
}

int ZD_GetExplFromIndex(unsigned short index, int headOnly, struct XHEntry *entry)
{
    unsigned int sort;
    const char *p;

    s_xhMode = 1;
    if (entry == 0)
        return 0;
    sort = 0;
    if (index >= ZD_GetWordCount())
        return 0;
    p = s_xhDict->zd;
    p += index * 3;
    memcpy(&sort, p, 3);
    return XHGetEntry(XHGetSortAddr(sort & 0xffffff, s_xhDict->sort), headOnly, entry) != 0;
}

int ZD_GetPreLemmaByIndex(unsigned short index, struct XHEntry *entry)
{
    unsigned int count;

    if ((s_xhFlags & 1) == 0 || entry == 0)
        return 0;
    count = ZD_GetWordCount();
    if (index == 0 || index >= count)
        return 0;
    ZD_GetExplFromIndex(index - 1, 0, entry);
    return 1;
}

int ZD_GetNextLemmaByIndex(unsigned short index, struct XHEntry *entry)
{
    unsigned int count;

    if ((s_xhFlags & 1) == 0 || entry == 0)
        return 0;
    count = ZD_GetWordCount();
    if (index >= count || index == count - 1)
        return 0;
    ZD_GetExplFromIndex(index + 1, 0, entry);
    return 1;
}

/* The numbers and headwords of n entries from index on; returns how many. */
unsigned int ZD_GetNextNFrmIndex(unsigned short index, unsigned short n, struct XHItem *list)
{
    struct XHEntry entry;
    struct XHItem *item;
    unsigned int count;
    unsigned int num;
    unsigned int i;

    if ((s_xhFlags & 1) == 0)
        return 0;
    count = ZD_GetWordCount();
    if (index >= count)
        return 0;
    if (index + n > count)
        num = count - index;
    else
        num = n;
    item = list;
    for (i = 0; i < num; i++) {
        memset(&entry, 0, sizeof(entry));
        ZD_GetExplFromIndex(index + i, 1, &entry);
        memset(item->word, 0, XH_WORD_SIZE + 1);
        strcpy(item->word, entry.word);
        item->index = index + i;
        item++;
    }
    return (unsigned short)num;
}

/* Vendor quirk: the numbers are those of the entries from index on, the
   headwords those of the entries before it. */
unsigned int ZD_GetPreNFrmIndex(unsigned short index, unsigned short n, struct XHItem *list)
{
    struct XHEntry entry;
    struct XHItem *item;
    unsigned int first;
    unsigned int num = index;
    unsigned int i;

    if ((s_xhFlags & 1) == 0)
        return 0;
    if (index >= ZD_GetWordCount())
        return 0;
    if (index - n > 0)
        num = n;
    first = index - n < 0 ? 0 : index - n;
    item = list;
    for (i = 0; i < num; i++) {
        memset(&entry, 0, sizeof(entry));
        ZD_GetExplFromIndex((unsigned short)i + first, 1, &entry);
        memset(item->word, 0, XH_WORD_SIZE + 1);
        strcpy(item->word, entry.word);
        item->index = index + i;
        item++;
    }
    return (unsigned short)num;
}

/* The headword into buf; returns its length. */
unsigned int ZD_GetWordHeadFromIndex(unsigned int index, unsigned int size, char *buf)
{
    struct XHEntry entry;
    unsigned int length;

    if (buf == 0 || size == 0)
        return 0;
    memset(buf, 0, size);
    memset(&entry, 0, sizeof(entry));
    if (ZD_GetExplFromIndex(index, 1, &entry) != 1)
        return 0;
    length = strlen(entry.word);
    if (length > size)
        return 0;
    strcpy(buf, entry.word);
    return length;
}

int CY_GetExplFromIndex(unsigned short index, int headOnly, struct XHEntry *entry)
{
    unsigned int n;
    unsigned int addr;
    char *p;

    s_xhMode = 2;
    if ((s_xhFlags & 1) == 0 || entry == 0)
        return 0;
    n = 0;
    if (index >= CY_GetWordCount())
        return 0;
    p = s_xhDict->cy;
    p += index * 4;
    s_xhKind = *p;
    p++;
    n = 0;
    memcpy(&n, p, 3);
    addr = n;
    if (s_xhKind == 0) {
        unsigned int base = s_xhIndex->data + XH_BASE;

        addr += base;
    } else if (s_xhKind == 0xff) {
        unsigned int base = s_xhIndex->other + XH_BASE;

        addr += base;
    }
    return XHGetEntry(addr, headOnly, entry) != 0;
}

/* Vendor quirk: this is the next entry, too, without a check of index. */
int CY_GetPreLemmaByIndex(unsigned short index, struct XHEntry *entry)
{
    if ((s_xhFlags & 1) == 0 || entry == 0)
        return 0;
    if (index == CY_GetWordCount() - 1)
        return 0;
    CY_GetExplFromIndex(index + 1, 0, entry);
    return 1;
}

int CY_GetNextLemmaByIndex(unsigned short index, struct XHEntry *entry)
{
    unsigned int count;

    if ((s_xhFlags & 1) == 0 || entry == 0)
        return 0;
    count = CY_GetWordCount();
    if (index >= count || index == count - 1)
        return 0;
    CY_GetExplFromIndex(index + 1, 0, entry);
    return 1;
}

unsigned int CY_GetNextNFrmIndex(unsigned short index, unsigned short n, struct XHItem *list)
{
    struct XHEntry entry;
    struct XHItem *item;
    unsigned int count;
    unsigned int num;
    unsigned int i;

    if ((s_xhFlags & 1) == 0)
        return 0;
    count = CY_GetWordCount();
    if (index >= count)
        return 0;
    if (index + n > count)
        num = count - index;
    else
        num = n;
    item = list;
    for (i = 0; i < num; i++) {
        memset(&entry, 0, sizeof(entry));
        CY_GetExplFromIndex(index + i, 1, &entry);
        memset(item->word, 0, XH_WORD_SIZE + 1);
        strcpy(item->word, entry.word);
        item->index = index + i;
        item++;
    }
    return (unsigned short)num;
}

/* Vendor quirk: the numbers are those of the entries from index on, the
   headwords those of the entries before it. */
unsigned int CY_GetPreNFrmIndex(unsigned short index, unsigned short n, struct XHItem *list)
{
    struct XHEntry entry;
    struct XHItem *item;
    unsigned int first;
    unsigned int num = index;
    unsigned int i;

    if ((s_xhFlags & 1) == 0)
        return 0;
    if (index >= CY_GetWordCount())
        return 0;
    if (index - n > 0)
        num = n;
    first = index - n < 0 ? 0 : index - n;
    item = list;
    for (i = 0; i < num; i++) {
        memset(&entry, 0, sizeof(entry));
        CY_GetExplFromIndex((unsigned short)i + first, 1, &entry);
        memset(item->word, 0, XH_WORD_SIZE + 1);
        strcpy(item->word, entry.word);
        item->index = index + i;
        item++;
    }
    return (unsigned short)num;
}

/* The headword into buf; returns its length. */
unsigned int CY_GetWordHeadFromIndex(unsigned int index, unsigned int size, char *buf)
{
    struct XHEntry entry;
    unsigned int length;

    if (buf == 0 || size == 0)
        return 0;
    memset(buf, 0, size);
    memset(&entry, 0, sizeof(entry));
    if (CY_GetExplFromIndex(index, 1, &entry) != 1)
        return 0;
    length = strlen(entry.word);
    if (length > size)
        return 0;
    strcpy(buf, entry.word);
    return length;
}

/* Vendor quirk: reads the record at position 0 of the file, not the entry
   before index. */
int XH_GetPreLemmaByIndex(unsigned short index, struct XHEntry *entry)
{
    s_xhMode = 1;
    if (s_xhFlags == 0 || index >= s_xhDict->count)
        return 0;
    XHGetEntryAddr(0);
    return XHGetEntry(0, 0, entry);
}

/* Vendor quirk: after the last entry it reads what follows the records. */
int XH_GetNextLemmaByIndex(unsigned short index, struct XHEntry *entry)
{
    s_xhMode = 1;
    if (s_xhFlags == 0 || index >= s_xhDict->count)
        return 0;
    return XHGetEntry(XHGetEntryAddr(index + 1), 0, entry);
}

static int XHGetEntryByIndex(unsigned int index, int headOnly, const char *sort, int count,
                             struct XHEntry *entry)
{
    return XHGetEntry(XHGetEntryAddr(index), headOnly, entry) != 0;
}

/* Vendor quirk: headOnly is not used. */
int XH_GetExplFromIndex(unsigned int index, int headOnly, struct XHEntry *entry)
{
    s_xhMode = 1;
    if (entry == 0)
        return 0;
    if (index >= s_xhDict->count)
        return 0;
    return XHGetEntryByIndex(index, 0, s_xhDict->sort, s_xhDict->count, entry);
}

/* The headword into buf; returns its length. */
unsigned int XH_GetWordHeadFromIndex(unsigned int index, unsigned int size, char *buf)
{
    struct XHEntry entry;
    unsigned int length;

    if (buf == 0 || size == 0)
        return 0;
    memset(buf, 0, size);
    memset(&entry, 0, sizeof(entry));
    if (XH_GetExplFromIndex(index, 1, &entry) != 1)
        return 0;
    length = strlen(entry.word);
    if (length > size)
        return 0;
    strcpy(buf, entry.word);
    return length;
}

/* The headwords of n entries from index on, or with n below 0 of those before
   it; *num: how many. Vendor quirk: the numbers in the list are not set. */
static int XHGetWordList(unsigned short index, int n, const char *sort, int count, struct XHItem *list, int *num)
{
    struct XHEntry entry;
    unsigned short first;
    unsigned short total;
    unsigned short i;
    unsigned short r;
    char *word;

    if (list == 0 || num == 0)
        return 0;
    if (index >= count || n == 0)
        return 0;
    if (n > 0) {
        first = index;
        total = n;
        if (index + n >= count)
            total = count - index;
    } else {
        if (index + n >= 0) {
            first = index + n;
            total = -n;
        } else {
            total = index + 1;
            first = 0;
        }
    }
    if (total == 0)
        return 0;
    *num = 0;
    for (i = 0; i < total; i++) {
        memset(&entry, 0, sizeof(entry));
        r = XHGetEntryByIndex(first + i, 1, sort, count, &entry);
        word = list[i].word;
        if (r == 0)
            return 0;
        memset(word, 0, XH_WORD_SIZE + 1);
        if (strlen(entry.word) < XH_WORD_SIZE)
            strcpy(word, entry.word);
    }
    *num = i;
    return i;
}

int XH_GetNextNFrmIndex(unsigned short index, unsigned short n, struct XHItem *list, int *num)
{
    s_xhMode = 1;
    if (s_xhFlags == 0 || index >= s_xhDict->count)
        return 0;
    return XHGetWordList(index, n, s_xhDict->sort, s_xhDict->count, list, num);
}

int XH_GetPreNFrmIndex(unsigned short index, unsigned short n, struct XHItem *list, int *num)
{
    s_xhMode = 1;
    if (s_xhFlags == 0 || index >= s_xhDict->count)
        return 0;
    return XHGetWordList(index, -n, s_xhDict->sort, s_xhDict->count, list, num);
}

#define XH_FREE(p)  \
    if (p) {        \
        free(p);    \
        p = 0;      \
    }

/* mode: which of the three users closes it; the last one frees it. Returns 1.
   Vendor quirk: no value while another user has it open. */
int XH_EngineUninit(unsigned char flags, int mode)
{
    if (mode == 1)
        s_xhUser1 = 0;
    if (mode == 2)
        s_xhUser2 = 0;
    if (mode == 3)
        s_xhUser3 = 0;
    if (!(s_xhUser1 || s_xhUser2 || s_xhUser3)) {
        if (s_xhInited) {
            if (s_xhFlags & ~flags) {
                s_xhFlags &= ~flags;
            } else {
                fclose(s_xhDict->file);
                XH_FREE(s_xhDict->vers);
                XH_FREE(s_xhDict->sort);
                XH_FREE(s_xhDict->cy);
                XH_FREE(s_xhDict->zd);
                XH_FREE(s_xhDict->table1);
                XH_FREE(s_xhDict->table2);
                XH_FREE(s_xhDict->table3);
                XH_FREE(s_xhDict);
                XH_FREE(s_xhText->data);
                XH_FREE(s_xhText);
                XH_FREE(s_xhIndex);
                XH_FREE(s_xhHeader);
                XH_FREE(s_xhInfo);
                s_xhInited = 0;
                s_xhFlags &= ~flags;
            }
        }
        return 1;
    }
}

/* word in the form words are compared in: small letters and double bytes,
   without commas and 4s. Vendor quirks: any other single byte ends it; after half
   a character at the end it goes on behind the terminator. */
static void XHNormalizeWord(char *word)
{
    char letter[2];
    char pair[3];
    char out[XH_WORD_SIZE + 1];
    int i;

    if (word == 0)
        return;
    letter[1] = 0;
    memset(out, 0, XH_WORD_SIZE);
    i = 0;
    pair[2] = 0;
    while (word[i]) {
        pair[0] = word[i];
        pair[1] = word[i + 1];
        if (pair[0] == 4) {
            i++;
        } else if (pair[0] == 9) {
            break;
        } else if (pair[0] == ',') {
            i++;
        } else if ((pair[0] >= 'A' && pair[0] <= 'Z') || (pair[0] >= 'a' && pair[0] <= 'z')) {
            if (pair[0] <= 'Z')
                letter[0] = pair[0] + 32;
            else
                letter[0] = pair[0];
            strcat(out, letter);
            i++;
        } else if ((unsigned char)pair[0] >= 0x80) {
            if (pair[0] != '\xa3' || pair[1] != '\xac')
                strcat(out, pair);
#ifndef __mips__
            if (pair[1] == 0)
                break;
#endif
            i += 2;
        } else {
            break;
        }
    }
    memset(word, 0, strlen(word) + 1);
    strcpy(word, out);
}

/* As strcmp; -2 without two words of up to 109 bytes. */
int XH_CompareWord(const char *a, const char *b)
{
    unsigned int la;
    unsigned int lb;
    char *pa;
    char *pb;
    int r;
    int ret;

    if (a == 0 || b == 0)
        return -2;
    la = strlen(a);
    lb = strlen(b);
    if (la == 0 || lb == 0)
        return -2;
    if (la >= XH_WORD_SIZE || lb >= XH_WORD_SIZE)
        return -2;
    pa = malloc(la + 1);
    if (pa == 0)
        return -2;
    memset(pa, 0, la + 1);
    strcpy(pa, a);
    XHNormalizeWord(pa);
    pb = malloc(lb + 1);
    if (pb == 0) {
        free(pa);
        return -2;
    }
    memset(pb, 0, lb + 1);
    strcpy(pb, b);
    XHNormalizeWord(pb);
    r = strcmp(pa, pb);
    ret = r;
    free(pa);
    free(pb);
    return ret;
}

/* Binary search in table. Returns the first entry with that headword; without
   one, -1, or with flag 0 the next one. Vendor quirk: 0 as well if a record
   can't be read. */
// Residual, 24 lines: the place of the return -1 and which of two registers with the same value (mid, the result) is used.
/* Residual, 22 lines: the vendor keeps the first place 0 in lo's register, this one in
   that of the result; the place of the two blocks that return it. */
static int XHSearch(const char *word, int flag, int count, const char *table)
{
    struct XHEntry entry;
    char head[XH_WORD_SIZE];
    char key[XH_WORD_SIZE];
    int hi = count - 1;
    unsigned int n = 0;
    int lo = 0;
    int mid;
    int ret;
    int r;
    unsigned int addr;
    unsigned short index;
    const char *p;

    memset(key, 0, sizeof(key));
    strcpy(key, word);
    memset(&entry, 0, sizeof(entry));
    mid = 0;
    r = 0;
    while (1) {
        if (lo > hi)
            break;
        mid = (lo + hi) / 2;
        /* The file position of the record. */
        if (s_xhMode == 2) {
            index = mid;
            p = table;
            p += index * 4;
            s_xhKind = *p;
            p++;
            n = 0;
            memcpy(&n, p, 3);
            addr = n & 0xffffff;
            if (s_xhKind == 0) {
                unsigned int base = s_xhIndex->data + XH_BASE;

                addr += base;
            } else if (s_xhKind == 0xff) {
                unsigned int base = s_xhIndex->other + XH_BASE;

                addr += base;
            }
        } else {
            p = table;
            index = mid;
            p += index * 3;
            n = 0;
            memcpy(&n, p, 3);
            addr = (n & 0xffffff) + (s_xhIndex->data + XH_BASE);
        }
        if (XHGetEntry(addr, 1, &entry) == 0)
            return 0;
        memset(head, 0, sizeof(head));
        strcpy(head, entry.word);
        r = XH_CompareWord(key, head);
        if (r < 0)
            hi = mid - 1;
        else if (r == 0)
            break;
        else
            lo = mid + 1;
    }
    if (lo <= hi) {
        while (mid >= 0) {
            /* The file position of the record. */
            if (s_xhMode == 2) {
                index = mid;
                p = table;
                p += index * 4;
                s_xhKind = *p;
                p++;
                n = 0;
                memcpy(&n, p, 3);
                addr = n & 0xffffff;
                if (s_xhKind == 0) {
                    unsigned int base = s_xhIndex->data + XH_BASE;

                    addr += base;
                } else if (s_xhKind == 0xff) {
                    unsigned int base = s_xhIndex->other + XH_BASE;

                    addr += base;
                }
            } else {
                p = table;
                index = mid;
                p += index * 3;
                n = 0;
                memcpy(&n, p, 3);
                addr = (n & 0xffffff) + (s_xhIndex->data + XH_BASE);
            }
            if (XHGetEntry(addr, 1, &entry) == 0)
                return 0;
            memset(head, 0, sizeof(head));
            strcpy(head, entry.word);
            if (XH_CompareWord(key, head) != 0) {
                mid++;
                break;
            }
            mid--;
        }
        ret = mid < 0 ? 0 : mid;
        return ret;
    }
    if (flag)
        return -1;
    if (r > 0)
        return mid + 1;
    return mid;
}

int CY_GetIndexFromWord(const char *word, int flag)
{
    s_xhMode = 2;
    if (word == 0)
        return -1;
    if (*word == 0) {
        if (flag == 0)
            return 0;
        return -1;
    }
    if (strlen(word) > XH_WORD_SIZE)
        return -1;
    return XHSearch(word, flag, CY_GetWordCount(), s_xhDict->cy);
}

int XH_GetSortIndexFromWord(const char *word, int flag)
{
    s_xhMode = 1;
    if (word == 0)
        return -1;
    if (*word == 0) {
        if (flag == 0)
            return 0;
        return -1;
    }
    if (strlen(word) > XH_WORD_SIZE)
        return -1;
    return XHSearch(word, flag, s_xhDict->count, s_xhDict->sort);
}

int XH_GetIndexFromWord(const char *word, int flag)
{
    int index = XH_GetSortIndexFromWord(word, flag);

    if (index == -1)
        return -1;
    return XH_GetVersIndexFromSortIndex(index);
}

int ZD_GetIndexFromWord(const char *word, int flag)
{
    int count;
    int index;

    s_xhMode = 1;
    if (word == 0)
        return -1;
    if (*word == 0) {
        if (flag == 0)
            return 0;
        return -1;
    }
    if (strlen(word) > XH_WORD_SIZE)
        return -1;
    count = ZD_GetWordCount();
    index = XH_GetIndexFromWord(word, flag);
    if (index == -1)
        return -1;
    return XHGetCharFromAddr(XHGetEntryAddr(index), count, flag);
}

/* 0: open. mode (1 to 3): who opens it, see XH_EngineUninit. Vendor quirks:
   without memory for the last block everything is freed, and then used. */
int XH_EngineInit(const char *file, int mode)
{
    int n;

    if (mode == 1)
        s_xhUser1 = 1;
    else if (mode == 2)
        s_xhUser2 = 1;
    else if (mode == 3)
        s_xhUser3 = 1;
    if (s_xhInited)
        return 0;
    if (s_xhFlags) {
        if (s_xhFlags & 1)
            return 0;
        s_xhFlags |= 1;
        return 0;
    }
    if (file == 0 || *file == 0)
        return 1;
    s_xhDict = malloc(sizeof(*s_xhDict));
    if (s_xhDict == 0)
        return 5;
    memset(s_xhDict, 0, sizeof(*s_xhDict));
    s_xhDict->file = fopen(file, "rb");
    if (s_xhDict->file == 0) {
        XH_FREE(s_xhDict);
        return 5;
    }
    s_xhHeader = malloc(sizeof(*s_xhHeader));
    if (s_xhHeader == 0) {
        fclose(s_xhDict->file);
        XH_FREE(s_xhDict);
        return 5;
    }
    memset(s_xhHeader, 0, sizeof(*s_xhHeader));
    fseek(s_xhDict->file, 0, SEEK_SET);
    fread(s_xhHeader, 1, sizeof(*s_xhHeader), s_xhDict->file);
    s_xhInfo = malloc(sizeof(*s_xhInfo));
    if (s_xhInfo == 0) {
        fclose(s_xhDict->file);
        XH_FREE(s_xhDict);
        XH_FREE(s_xhHeader);
        return 5;
    }
    memset(s_xhInfo, 0, sizeof(*s_xhInfo));
    fseek(s_xhDict->file, 0x40, SEEK_SET);
    fread(s_xhInfo, 1, sizeof(*s_xhInfo), s_xhDict->file);
    s_xhIndex = malloc(sizeof(*s_xhIndex));
    if (s_xhIndex == 0) {
        fclose(s_xhDict->file);
        XH_FREE(s_xhDict);
        XH_FREE(s_xhHeader);
        XH_FREE(s_xhInfo);
        return 5;
    }
    memset(s_xhIndex, 0, sizeof(*s_xhIndex));
    fseek(s_xhDict->file, 0x60, SEEK_SET);
    fread(s_xhIndex, 1, sizeof(*s_xhIndex), s_xhDict->file);

    n = XH_INT24(s_xhIndex->sort) - XH_INT24(s_xhIndex->vers);
    if (n < 0)
        n = 0;
    s_xhDict->vers = malloc(n + 2);
    if (s_xhDict->vers == 0) {
        fclose(s_xhDict->file);
        XH_FREE(s_xhDict);
        XH_FREE(s_xhIndex);
        XH_FREE(s_xhHeader);
        XH_FREE(s_xhInfo);
        return 5;
    }
    memset(s_xhDict->vers, 0, n + 2);
    fseek(s_xhDict->file, XH_INT24(s_xhIndex->vers) + XH_BASE, SEEK_SET);
    fread(s_xhDict->vers, 1, n, s_xhDict->file);

    n = XH_INT24(s_xhIndex->cy) - XH_INT24(s_xhIndex->sort);
    if (n < 0)
        n = 0;
    s_xhDict->sort = malloc(n + 2);
    if (s_xhDict->sort == 0) {
        fclose(s_xhDict->file);
        XH_FREE(s_xhDict->vers);
        XH_FREE(s_xhDict);
        XH_FREE(s_xhIndex);
        XH_FREE(s_xhHeader);
        XH_FREE(s_xhInfo);
        return 5;
    }
    memset(s_xhDict->sort, 0, n + 2);
    fseek(s_xhDict->file, XH_INT24(s_xhIndex->sort) + XH_BASE, SEEK_SET);
    fread(s_xhDict->sort, 1, n, s_xhDict->file);

    n = XH_INT24(s_xhIndex->zd) - XH_INT24(s_xhIndex->cy);
    if (n < 0)
        n = 0;
    s_xhDict->cy = malloc(n + 2);
    if (s_xhDict->cy == 0) {
        fclose(s_xhDict->file);
        XH_FREE(s_xhDict->vers);
        XH_FREE(s_xhDict->sort);
        XH_FREE(s_xhDict);
        XH_FREE(s_xhIndex);
        XH_FREE(s_xhHeader);
        XH_FREE(s_xhInfo);
        return 5;
    }
    memset(s_xhDict->cy, 0, n + 2);
    fseek(s_xhDict->file, XH_INT24(s_xhIndex->cy) + XH_BASE, SEEK_SET);
    fread(s_xhDict->cy, 1, n, s_xhDict->file);

    n = XH_INT24(s_xhIndex->zdEnd) - XH_INT24(s_xhIndex->zd);
    if (n < 0)
        n = 0;
    s_xhDict->zd = malloc(n + 2);
    if (s_xhDict->zd == 0) {
        fclose(s_xhDict->file);
        XH_FREE(s_xhDict->vers);
        XH_FREE(s_xhDict->sort);
        XH_FREE(s_xhDict->cy);
        XH_FREE(s_xhDict);
        XH_FREE(s_xhIndex);
        XH_FREE(s_xhHeader);
        XH_FREE(s_xhInfo);
        return 5;
    }
    memset(s_xhDict->zd, 0, n + 2);
    fseek(s_xhDict->file, XH_INT24(s_xhIndex->zd) + XH_BASE, SEEK_SET);
    fread(s_xhDict->zd, 1, n, s_xhDict->file);

    n = XH_INT16(s_xhIndex->table1Size);
    s_xhDict->table1 = malloc(n + 2);
    if (s_xhDict->table1 == 0) {
        fclose(s_xhDict->file);
        XH_FREE(s_xhDict->vers);
        XH_FREE(s_xhDict->sort);
        XH_FREE(s_xhDict->cy);
        XH_FREE(s_xhDict->zd);
        XH_FREE(s_xhDict);
        XH_FREE(s_xhIndex);
        XH_FREE(s_xhHeader);
        XH_FREE(s_xhInfo);
        return 5;
    }
    memset(s_xhDict->table1, 0, n + 2);
    fseek(s_xhDict->file, XH_INT24(s_xhIndex->table1) + XH_BASE, SEEK_SET);
    fread(s_xhDict->table1, 1, n, s_xhDict->file);

    n = XH_INT16(s_xhIndex->table2Size);
    s_xhDict->table2 = malloc(n + 2);
    if (s_xhDict->table2 == 0) {
        fclose(s_xhDict->file);
        XH_FREE(s_xhDict->vers);
        XH_FREE(s_xhDict->sort);
        XH_FREE(s_xhDict->cy);
        XH_FREE(s_xhDict->zd);
        XH_FREE(s_xhDict->table1);
        XH_FREE(s_xhDict);
        XH_FREE(s_xhIndex);
        XH_FREE(s_xhHeader);
        XH_FREE(s_xhInfo);
        return 5;
    }
    memset(s_xhDict->table2, 0, n + 2);
    fseek(s_xhDict->file, XH_INT24(s_xhIndex->table2) + XH_BASE, SEEK_SET);
    fread(s_xhDict->table2, 1, n, s_xhDict->file);

    n = XH_INT16(s_xhIndex->table3Size);
    s_xhDict->table3 = malloc(n + 2);
    if (s_xhDict->table3 == 0) {
        fclose(s_xhDict->file);
        XH_FREE(s_xhDict->vers);
        XH_FREE(s_xhDict->sort);
        XH_FREE(s_xhDict->cy);
        XH_FREE(s_xhDict->zd);
        XH_FREE(s_xhDict->table1);
        XH_FREE(s_xhDict->table2);
        XH_FREE(s_xhDict);
        XH_FREE(s_xhIndex);
        XH_FREE(s_xhHeader);
        XH_FREE(s_xhInfo);
        return 5;
    }
    memset(s_xhDict->table3, 0, n + 2);
    fseek(s_xhDict->file, XH_INT24(s_xhIndex->table3) + XH_BASE, SEEK_SET);
    fread(s_xhDict->table3, 1, n, s_xhDict->file);

    s_xhDict->table1Size = XH_INT16(s_xhIndex->table1Size);
    s_xhDict->table2Size = XH_INT16(s_xhIndex->table2Size);
    s_xhDict->table3Size = XH_INT16(s_xhIndex->table3Size);
    s_xhDict->kind = 2;
    s_xhDict->count = XH_INT24(s_xhInfo->count);
    s_xhDict->end = s_xhHeader->size + XH_BASE;
    s_xhText = malloc(sizeof(*s_xhText));
    if (s_xhText == 0) {
        fclose(s_xhDict->file);
        XH_FREE(s_xhDict->vers);
        XH_FREE(s_xhDict->sort);
        XH_FREE(s_xhDict->cy);
        XH_FREE(s_xhDict->zd);
        XH_FREE(s_xhDict->table1);
        XH_FREE(s_xhDict->table2);
        XH_FREE(s_xhDict);
        XH_FREE(s_xhIndex);
        XH_FREE(s_xhHeader);
        XH_FREE(s_xhInfo);
#ifndef __mips__
        return 5;
#endif
    }
    memset(s_xhText, 0, sizeof(*s_xhText));
    s_xhText->data = 0;
    s_xhFlags |= 1;
    s_xhMode = mode;
    s_xhInited = 1;
    return 0;
}
