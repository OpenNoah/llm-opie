/*
 * lmec.c: Lmec_*, the older English-Chinese Longman dictionary (longman.bin;
 * used by meta.c and by the illustrated dictionary's index in ct.c; the device
 * has no such file). File: a 0x40-byte header, then the positions read by
 * Lmec_DictInit; all offsets count from 0x40. An entry is a 16-bit length and
 * a bit stream of two alternating byte tables (the byte 2 switches). Entries
 * count from 0; a table of 16-bit entry numbers gives the sort order. Names of
 * variables, parameters and fields are ours.
 */
#include "engine.h"

/* The positions in the file (0x50 bytes, packed). */
struct LmecHead {
    unsigned int count;         /* +0x00 number of entries */
    unsigned int table1Off;     /* +0x04 */
    unsigned int table1Size;    /* +0x08 */
    unsigned int table2Off;     /* +0x0c */
    unsigned int table2Size;    /* +0x10 */
    unsigned int moreOff;       /* +0x14 more positions, 0xffffffff: none */
    unsigned int moreType;      /* +0x18 */
    unsigned int moreCount;     /* +0x1c their number */
    unsigned int indexOff;      /* +0x20 24-bit entry offsets */
    unsigned int sortOff;       /* +0x24 16-bit entry numbers in sort order */
    unsigned int entryOff;      /* +0x28 entries */
    unsigned int partOff[9];    /* +0x2c usage is 1, examples are 0; the last
                                   one is the first of the more positions */
} __attribute__((packed));

/* A record of the file, as much of it as is needed. */
struct LmecWordRecord {
    unsigned char len[2];
    char data[0xfd];
};

struct LmecUsageRecord {
    unsigned char len[2];
    char data[0x7fe];
};

struct LmecExampleRecord {
    unsigned char len[2];
    char data[0x1b2];
};

struct LmecEntryRecord {
    unsigned char len[2];
    char data[0x141a];
};

/* What Lmec_GetEntryByIndex fills (0x141c bytes). */
struct LmecEntry {
    unsigned int off[8];        /* offsets in the parts, 0xffffffff: none */
    char head[0xff];            /* +0x020 */
    char text2[0xff];           /* +0x11f the other texts */
    char text3[0xff];           /* +0x21e */
    char text4[0xff];           /* +0x31d */
    char text5[0x1000];         /* +0x41c */
} __attribute__((packed));

static FILE *s_fp;
static char *s_table1;
static char *s_table2;
static unsigned char s_inited;
static struct LmecHead s_head;

/* The length of a record in bits, 16 bits wide. */
#define LMEC_BITS(rec)          (((rec).len[0] + ((rec).len[1] << 8)) * 8)
/* Bit pos of data, the highest of a byte first. */
#define LMEC_BIT(data, pos)     (((data)[(pos) >> 3] >> (7 - ((pos) & 7))) & 1)

/* Decodes the next text of an entry into field, up to the byte endch. */
#define LMEC_FIELD(field, endch) \
    i = 0; \
    while (bitpos != bits) { \
        c = LmecDecode(table, rec.data, &bitpos); \
        if (c == endch) { \
            field[i] = 0; \
            break; \
        } \
        if (c == 2) { \
            if (table == s_table2) \
                table = s_table1; \
            else \
                table = s_table2; \
        } else { \
            field[i] = c; \
            i++; \
        } \
    }

int Lmec_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
int Lmec_GetExampAttrContentByIndex(unsigned int offset, int n, char *buf);
static unsigned char LmecReadByte(const char *data, unsigned int *pos);
unsigned int Lmec_GetEntryIndexByHeadword(const char *word, int nearest);
static int LmecDecodeText(const char *data, short endch, char *out, unsigned short bits);
unsigned int Lmec_FuzzySearchIndex(struct FuzzySearchContext *ctx, int back, unsigned int size, char *buf);
void Lmec_DictFinal(void);
int Lmec_GetEntryByIndex(unsigned int index, struct LmecEntry *entry);
static void LmecReadOffset(const char *data, unsigned int *pos, unsigned int *value);
int Lmec_GetDERIVEWordAddrByIndex(unsigned int part, unsigned int offset, unsigned char *attr);
static unsigned int LmecGetEntryPos(unsigned int index);
unsigned int Lmec_GetEntryCount(void);
int Lmec_DictInit(const char *file);
static int LmecDecode(const char *table, const char *data, unsigned int *pos);
int Lmec_GetUsageAttrContentByIndex(unsigned int offset, char *buf);
static unsigned short LmecGetBits(const unsigned char *len);
int Lmec_GetSubAttrContentAddrByIndex(unsigned int part, unsigned int offset, unsigned int n, unsigned char *attr,
                                      unsigned char all);
unsigned int Lmec_GetVersionIndexBySortIndex(unsigned int sort);
static int LmecGetBit(const char *data, unsigned int pos);
unsigned int Lmec_GetSubAttrCntByAddr(unsigned int part, unsigned int offset);
void LongManConvertString(char *dst, const char *src);

/* The file position of an entry. */
static unsigned int LmecGetEntryPos(unsigned int index)
{
    unsigned int off = 0;

    fseek(s_fp, s_head.indexOff + index * 3, SEEK_SET);
    fread(&off, 1, 3, s_fp);
    return s_head.entryOff + off;
}

/* Decodes data (bits long) up to the byte endch. Returns 1. Vendor quirks:
   out is not limited, and not terminated if the data ends before endch. */
static int LmecDecodeText(const char *data, short endch, char *out, unsigned short bits)
{
    unsigned int pos = 0;
    char *table;
    int c;

    table = s_table1;
    while (pos != bits) {
        c = LmecDecode(table, data, &pos);
        if ((short)c == endch) {
            *out = 0;
            break;
        }
        if (c == 2) {
            if (table == s_table2)
                table = s_table1;
            else
                table = s_table2;
        } else {
            *out++ = c;
        }
    }
    return 1;
}

unsigned int Lmec_GetEntryCount(void)
{
    return s_head.count;
}

/* The entry at place sort (from 0 on) of the sort order, -1 on failure. */
unsigned int Lmec_GetVersionIndexBySortIndex(unsigned int sort)
{
    unsigned int index;

    if (sort >= s_head.count)
        return -1;
    index = 0;
    fseek(s_fp, s_head.sortOff + sort * 2, SEEK_SET);
    fread(&index, 1, 2, s_fp);
    return index;
}

/* Returns 1, 0 if the file cannot be opened or there is no memory. Vendor
   quirk: the more positions are not limited to the one there is place for.
   Residual, 2 lines: the operand order of one addu. */
int Lmec_DictInit(const char *file)
{
    int i;
    unsigned int k;

    if (s_inited)
        return 1;
    s_inited = 0;
    if (s_fp == 0) {
        s_fp = fopen(file, "rb");
        if (s_fp == 0)
            return 0;
    }
    fseek(s_fp, 0x5d, SEEK_SET);
    fread(&s_head.count, 1, 3, s_fp);
    fseek(s_fp, 0x60, SEEK_SET);
    fread(&s_head.table1Off, 1, 3, s_fp);
    s_head.table1Off += 0x40;
    fseek(s_fp, 0x63, SEEK_SET);
    fread(&s_head.table1Size, 1, 2, s_fp);
    fseek(s_fp, 0x65, SEEK_SET);
    fread(&s_head.table2Off, 1, 3, s_fp);
    s_head.table2Off += 0x40;
    fseek(s_fp, 0x68, SEEK_SET);
    fread(&s_head.table2Size, 1, 2, s_fp);
    fseek(s_fp, 0x7f, SEEK_SET);
    fread(&s_head.moreOff, 1, 4, s_fp);
    fseek(s_fp, 0x83, SEEK_SET);
    fread(&s_head.indexOff, 1, 3, s_fp);
    s_head.indexOff += 0x40;
    fseek(s_fp, 0x86, SEEK_SET);
    fread(&s_head.sortOff, 1, 3, s_fp);
    s_head.sortOff += 0x40;
    fseek(s_fp, 0x98, SEEK_SET);
    fread(&s_head.entryOff, 1, 4, s_fp);
    s_head.entryOff += 0x40;
    if (s_head.moreOff != -1) {
        s_head.moreOff += 0x40;
        for (i = 0; i < 8; i++) {
            fseek(s_fp, 0x9c + i * 4, SEEK_SET);
            fread(&s_head.partOff[i], 1, 4, s_fp);
            s_head.partOff[i] += 0x40;
        }
        fseek(s_fp, s_head.moreOff + 4, SEEK_SET);
        fread(&s_head.moreType, 1, 2, s_fp);
        fseek(s_fp, s_head.moreOff + 6, SEEK_SET);
        fread(&s_head.moreCount, 1, 2, s_fp);
        for (k = 0; k < s_head.moreCount; k++) {
            fseek(s_fp, s_head.moreOff + 8 + k * 4, SEEK_SET);
            fread(&s_head.partOff[8 + k], 1, 4, s_fp);
            s_head.partOff[8 + k] += 0x40;
        }
    } else {
        for (i = 0; i < 8; i++) {
            fseek(s_fp, 0x9c + i * 4, SEEK_SET);
            fread(&s_head.partOff[i], 1, 4, s_fp);
            s_head.partOff[i] += 0x40;
        }
    }
    if (s_table1 == 0) {
        s_table1 = malloc(s_head.table1Size + 1);
        if (s_table1 == 0) {
            fclose(s_fp);
            s_fp = 0;
            return 0;
        }
        memset(s_table1, 0, s_head.table1Size + 1);
        fseek(s_fp, s_head.table1Off, SEEK_SET);
        fread(s_table1, 1, s_head.table1Size, s_fp);
    }
    if (s_table2 == 0) {
        s_table2 = malloc(s_head.table2Size + 1);
        if (s_table2 == 0) {
            fclose(s_fp);
            s_fp = 0;
            if (s_table1) {
                free(s_table1);
                s_table1 = 0;
            }
            return 0;
        }
        memset(s_table2, 0, s_head.table2Size + 1);
        fseek(s_fp, s_head.table2Off, SEEK_SET);
        fread(s_table2, 1, s_head.table2Size, s_fp);
    }
    s_inited = 1;
    return 1;
}

/* LMEC_BITS as a function. */
static unsigned short LmecGetBits(const unsigned char *len)
{
    return (len[0] + (len[1] << 8)) * 8;
}

static int LmecGetBit(const char *data, unsigned int pos)
{
    return LMEC_BIT(data, pos);
}

/* The number at offset of a part (0 to 7 except 1), -1 on failure. */
unsigned int Lmec_GetSubAttrCntByAddr(unsigned int part, unsigned int offset)
{
    unsigned int num;

    if (part >= 8 || part == 1)
        return -1;
    num = 0;
    fseek(s_fp, s_head.partOff[(unsigned char)part] + offset, SEEK_SET);
    fread(&num, 1, 1, s_fp);
    return num;
}

void Lmec_DictFinal(void)
{
    if (s_inited) {
        if (s_table1) {
            free(s_table1);
            s_table1 = 0;
        }
        if (s_table2) {
            free(s_table2);
            s_table2 = 0;
        }
        if (s_fp) {
            fclose(s_fp);
            s_fp = 0;
        }
        s_inited = 0;
    }
}

/* Returns 1, 0 on failure. Vendor quirk: size is not used, buf has to have
   0xff bytes. */
int Lmec_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf)
{
    struct LmecWordRecord rec = {0};
    unsigned int pos;
    unsigned short bits;

    memset(&rec, 0, sizeof(rec));
    if (index >= s_head.count)
        return 0;
    pos = LmecGetEntryPos(index);
    fseek(s_fp, pos, SEEK_SET);
    fread(&rec, 1, sizeof(rec), s_fp);
    bits = LMEC_BITS(rec);
    return LmecDecodeText(rec.data, '\t', buf, bits);
}

/* Returns 1, 0 on failure. Vendor quirk: the offsets are or-ed into what entry
   holds, which has to be 0 before. Residual, 2 lines: a mask of the length
   with 0xfff8 where the vendor has 0xffff; it is a multiple of 8. */
int Lmec_GetEntryByIndex(unsigned int index, struct LmecEntry *entry)
{
    struct LmecEntryRecord rec = {0};
    unsigned int pos;
    unsigned int bitpos;
    unsigned short bits;
    unsigned int n;
    char *table;
    int c;
    int i;

    memset(&rec, 0, sizeof(rec));
    if (index >= s_head.count)
        return 0;
    pos = LmecGetEntryPos(index);
    fseek(s_fp, pos, SEEK_SET);
    fread(&rec, 1, sizeof(rec), s_fp);
    n = LmecGetBits(rec.len);
    if (n > 0xa0e0)
        return 0;
    bits = n;
    bitpos = 0;
    table = s_table1;
    LMEC_FIELD(entry->head, '\t')
    LMEC_FIELD(entry->text2, '\t')
    for (i = 0; i < 8; i++) {
        if (LmecGetBit(rec.data, bitpos) == 1) {
            bitpos++;
            LmecReadOffset(rec.data, &bitpos, &entry->off[i]);
        } else {
            entry->off[i] = -1;
            bitpos++;
        }
    }
    LMEC_FIELD(entry->text3, '\t')
    LMEC_FIELD(entry->text4, '\t')
    LMEC_FIELD(entry->text5, '\n')
    return 1;
}

/* To lower case. Vendor quirk: dst is not terminated. */
void LongManConvertString(char *dst, const char *src)
{
    while (*src) {
        if (*src >= 'A' && *src <= 'Z')
            *dst = *src + 0x20;
        else
            *dst = *src;
        src++;
        dst++;
    }
}

/* Decodes one byte of data at bit *pos. Residual, 2 lines: the operand order
   of one addu. */
static int LmecDecode(const char *table, const char *data, unsigned int *pos)
{
    unsigned int code;
    unsigned int first;
    unsigned short offset;
    unsigned int i;

    i = 0;
    code = LMEC_BIT(data, *pos);
    (*pos)++;
    memcpy(&first, table + i * 6, 4);
    memcpy(&offset, table + i * 6 + 4, 2);
    while (code < first) {
        code = code * 2 + LMEC_BIT(data, *pos);
        (*pos)++;
        i++;
        memcpy(&first, table + i * 6, 4);
        memcpy(&offset, table + i * 6 + 4, 2);
    }
    return table[offset + code - first];
}

/* Example n (from 0 on) of the group at offset. Returns 1, 0 on failure. */
int Lmec_GetExampAttrContentByIndex(unsigned int offset, int n, char *buf)
{
    unsigned int addr = 0;
    unsigned int num;
    struct LmecExampleRecord rec;
    unsigned int pos;
    unsigned short bits;

    pos = s_head.partOff[0] + offset;
    memset(&rec, 0, sizeof(rec));
    num = 0;
    fseek(s_fp, pos, SEEK_SET);
    fread(&num, 1, 1, s_fp);
    if ((unsigned int)n >= num)
        return 0;
    fseek(s_fp, pos + 1 + n * 3, SEEK_SET);
    fread(&addr, 1, 3, s_fp);
    addr += s_head.partOff[0];
    memset(&rec, 0, sizeof(rec));
    fseek(s_fp, addr, SEEK_SET);
    fread(&rec, 1, sizeof(rec), s_fp);
    bits = LMEC_BITS(rec);
    return LmecDecodeText(rec.data, '\n', buf, bits);
}

static unsigned char LmecReadByte(const char *data, unsigned int *pos)
{
    unsigned char b = 0;
    int i;

    for (i = 7; i >= 0; i--) {
        if (LMEC_BIT(data, *pos))
            b |= 1 << i;
        (*pos)++;
    }
    return b;
}

/* Binary search in the sort order; of equal words the first. -1 if word is
   not there, with nearest == 1 the place after it. Vendor quirk: a word equal
   to those down to place 1 gives 0 without looking at place 0. Residual, 2
   lines: the operand order of one beq. */
unsigned int Lmec_GetEntryIndexByHeadword(const char *word, int nearest)
{
    char head[0xff] = "";
    unsigned int lo;
    unsigned int hi;
    unsigned int last;
    unsigned int mid;
    unsigned int option;
    short r;

    lo = 0;
    last = s_head.count - 1;
    hi = last;
    do {
        mid = (lo + hi) >> 1;
        memset(head, 0, sizeof(head));
        if (Lmec_GetHeadwordByIndex(Lmec_GetVersionIndexBySortIndex(mid), sizeof(head), head) == 0)
            return -1;
        option = GetSortHeadWordOption();
        SetSortHeadWordOption(0x40);
        r = WordCmp(word, head);
        SetSortHeadWordOption(option);
        if (r == 0) {
            while (--mid) {
                memset(head, 0, sizeof(head));
                if (Lmec_GetHeadwordByIndex(Lmec_GetVersionIndexBySortIndex(mid), sizeof(head), head) == 0)
                    return -1;
                option = GetSortHeadWordOption();
                SetSortHeadWordOption(0x40);
                r = WordCmp(word, head);
                SetSortHeadWordOption(option);
                if (r != 0)
                    return mid + 1;
            }
            return mid;
        }
        if (r < 0) {
            if (mid == 0)
                break;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    } while (lo <= hi);
    if (nearest != 1)
        return -1;
    if (r < 0)
        return mid;
    if (mid == last)
        return mid;
    return mid + 1;
}

/* Returns 1, 0 if the text is too long. */
int Lmec_GetUsageAttrContentByIndex(unsigned int offset, char *buf)
{
    struct LmecUsageRecord rec;
    unsigned int pos;
    unsigned short bits;

    pos = s_head.partOff[1] + offset;
    memset(&rec, 0, sizeof(rec));
    fseek(s_fp, pos, SEEK_SET);
    fread(&rec, 1, sizeof(rec), s_fp);
    bits = LMEC_BITS(rec);
    if (bits >= 0x4000)
        return 0;
    return LmecDecodeText(rec.data, '\n', buf, bits);
}

/* The entry numbers at offset of a part (5 to 7): of group n, or with all != 0
   of all groups. attr as in Lmec_GetDERIVEWordAddrByIndex. Returns 1, 0 on
   failure. */
int Lmec_GetSubAttrContentAddrByIndex(unsigned int part, unsigned int offset, unsigned int n, unsigned char *attr,
                                      unsigned char all)
{
    unsigned char groups;
    unsigned char num;
    unsigned char k;
    unsigned int addr;
    unsigned int addrs[32];
    unsigned int base;
    unsigned int pos;
    unsigned char i;
    unsigned char j;
    unsigned char lib;

    if (part < 5 || part > 7)
        return 0;
    groups = 0;
    num = 0;
    k = 0;
    addr = 0;
    lib = part;
    pos = s_head.partOff[lib];
    pos += offset;
    Lmec_GetSubAttrCntByAddr(lib, offset);
    fseek(s_fp, pos, SEEK_SET);
    fread(&groups, 1, 1, s_fp);
    if (all == 0) {
        if (n >= groups)
            return 0;
        base = s_head.partOff[lib];
        fseek(s_fp, pos + 1 + n * 3, SEEK_SET);
        fread(&addr, 1, 3, s_fp);
        base += addr;
        fseek(s_fp, base, SEEK_SET);
        fread(&num, 1, 1, s_fp);
        attr[0] = num;
        for (i = 0; i < num; i++) {
            fseek(s_fp, base + 1 + i * 2, SEEK_SET);
            fread(attr + 1 + i * 4, 1, 2, s_fp);
        }
        return 1;
    }
    memset(addrs, 0, sizeof(addrs));
    pos++;
    for (i = 0; i < groups; i++) {
        fseek(s_fp, pos + i * 3, SEEK_SET);
        fread(&addrs[i], 1, 3, s_fp);
    }
    base = s_head.partOff[lib];
    for (i = 0; i < groups; i++) {
        k = 0;
        fseek(s_fp, base + addrs[i], SEEK_SET);
        fread(&k, 1, 1, s_fp);
        addr = addrs[i] + base + 1;
        for (j = 0; j < k; j++) {
            fseek(s_fp, addr + j * 2, SEEK_SET);
            fread(attr + 1 + (j + num) * 4, 1, 2, s_fp);
        }
        num += k;
    }
    attr[0] = num;
    return 1;
}

/* A 24-bit value, the lowest byte first; *value has to be 0. */
static void LmecReadOffset(const char *data, unsigned int *pos, unsigned int *value)
{
    int i;
    unsigned char b;

    for (i = 0; i < 3; i++) {
        b = LmecReadByte(data, pos);
        *value |= b << (i * 8);
    }
}

/* The entry numbers at offset of a part (1 to 5): attr gets their number (one
   byte) and as many 32-bit values, of which it sets only the low two bytes.
   Returns 1, 0 on failure. */
int Lmec_GetDERIVEWordAddrByIndex(unsigned int part, unsigned int offset, unsigned char *attr)
{
    unsigned int base;
    unsigned char i;

    if (part < 1 || part > 5)
        return 0;
    base = s_head.partOff[(unsigned char)part];
    base += offset;
    fseek(s_fp, base, SEEK_SET);
    fread(attr, 1, 1, s_fp);
    base++;
    for (i = 0; i < attr[0]; i++) {
        fseek(s_fp, base + i * 2, SEEK_SET);
        fread(attr + 1 + i * 4, 1, 2, s_fp);
    }
    return 1;
}

/* The next (back: previous) match of ctx; buf gets its headword if it fits.
   Returns its place in the sort order, -1 if there is none. Residual, 39
   lines: the vendor has separate branches for i + 1 and i - 1, ours adds 1 or
   -1; the rest are the branch targets behind it. Checked: the harness runs 26
   of the 28 branch directions, both loops included, identical. */
unsigned int Lmec_FuzzySearchIndex(struct FuzzySearchContext *ctx, int back, unsigned int size, char *buf)
{
    unsigned int index;
    unsigned int i;
    unsigned int len;
    unsigned int option;
    char word[0xff];
    char head[0xff];

    if (ctx == 0 || buf == 0)
        return -1;
    memset(buf, 0, size);
    if (ctx->total == 0) {
        index = Lmec_GetEntryIndexByHeadword(ctx->prefix, 1);
        if (index == -1)
            return -1;
    } else if (back == 0) {
        index = ctx->current + 1;
    } else {
        index = ctx->current - 1;
    }
    i = index;
    while (1) {
        memset(head, 0, sizeof(head));
        if (Lmec_GetHeadwordByIndex(Lmec_GetVersionIndexBySortIndex(i), sizeof(head), head) == 0)
            return -1;
        memset(word, 0, sizeof(word));
        memcpy(word, head, sizeof(word));
        option = GetSortHeadWordOption();
        SetSortHeadWordOption(0x40);
        PreprocHeadword(word);
        SetSortHeadWordOption(option);
        if (StartsWith(word, ctx->prefix) == 0) {
            ctx->end = 1;
            return -1;
        }
        if (FuzzyMatch(ctx, word) != 0) {
            ctx->current = i;
            if (ctx->total == 0)
                ctx->first = i;
            if (back == 0)
                ctx->total++;
            else
                ctx->total--;
            len = strlen(head);
            if (len <= size)
                memcpy(buf, head, len);
            return i;
        }
        i += back ? -1 : 1;
    }
}
