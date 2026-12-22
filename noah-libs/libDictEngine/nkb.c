/*
 * nkb.c: Nkb_*, the new standard dictionary (新课标, NewKeBiao.bin). File: a
 * 0x40-byte header, then the dictionary header; its offsets count from 0x40.
 * 24-bit tables for the entry offsets and the tests ("shemes"); entries,
 * tests and attributes are a 16-bit length and a bit stream of byte codes
 * (unzip_*) of two alternating tables (the byte 2 switches). Names of
 * variables, parameters and fields are ours.
 */
#include "engine.h"

/* The open dictionary (0x51 bytes, packed). */
struct NkbDict {
    unsigned char inited;       /* +0x00 */
    FILE *fp;                   /* +0x01 */
    unsigned char head1[0x1d];  /* +0x05 read from the file (0x20 bytes) */
    unsigned char count[3];     /* +0x22 number of entries */
    unsigned char *table1;      /* +0x25 */
    unsigned short size1;
    unsigned char *table2;      /* +0x2b */
    unsigned short size2;
    unsigned int index;         /* +0x31 file positions of: the entry offsets */
    unsigned int test;          /* +0x35 the number and offsets of the tests */
    unsigned int entry;         /* +0x39 the entries */
    unsigned int attr0;         /* +0x3d attributes 0 to 4 (4: the tests) */
    unsigned int attr1;
    unsigned int attr2;
    unsigned int attr3;
    unsigned int attr4;
} __attribute__((packed));

/* A decoded test or attribute (0x6a6 bytes). */
struct NkbText {
    unsigned short size;        /* bytes in the file */
    char text[0x6a4];
} __attribute__((packed));

/* What Nkb_GetEntryByIndex fills (0x705 bytes). */
struct NkbEntry {
    char word[0xff];
    char pinyin[0x100];         /* +0xff the second text */
    char has0;                  /* +0x1ff six flags with an offset for */
    unsigned int attr0;         /* Nkb_GetAttrByAddrOffset */
    char has1;                  /* +0x204 */
    unsigned int attr1;
    char has2;                  /* +0x209 */
    unsigned int attr2;
    char has3;                  /* +0x20e */
    unsigned int attr3;
    char has4;                  /* +0x213 */
    unsigned int attr4;
    char has5;                  /* +0x218 */
    unsigned int attr5;
    char text1[0x100];          /* +0x21d */
    char text2[1000];           /* +0x31d */
} __attribute__((packed));

/* A record of Nkb_GetWordlistByIndex. */
struct NkbWord {
    unsigned short index;
    char word[0xff];
} __attribute__((packed));

struct NkbDict *ptDict = 0;         /* "= 0": in this object's .bss as in the vendor, not a common symbol */

/* Bit pos of data, the highest of a byte first. */
#define NKB_BIT(data, pos)      (((data)[(pos) >> 3] >> (7 - ((pos) & 7))) & 1)

static void NkbReadLong(const unsigned char *data, unsigned int *pos, unsigned int *value);
static int NkbIsInited(void);
void WipeScript(char *s);
static int NkbSeekEntry(unsigned int off);
static unsigned int NkbGetEntryOffset(unsigned int index);
unsigned int Nkb_GetShemeCount(void);
int Nkb_GetTestByIndex(unsigned int index, struct NkbText *test);
int Nkb_GetAttrByAddrOffset(int type, unsigned int off, struct NkbText **list);
static unsigned int NkbGetDataSize(void);
static long NkbGetDataPos(void);
int Nkb_GetEntryByIndex(unsigned int index, struct NkbEntry *entry);
unsigned int Nkb_GetEntryCount(void);
static int NkbGetHeadword(unsigned int index, unsigned int size, char *buf);
static unsigned int NkbSearch(const char *word, int nearest);
unsigned int Nkb_GetEntryIndexByHeadword(const char *word, int nearest);
unsigned int Nkb_FuzzySearchIndex(struct FuzzySearchContext *ctx, int back, unsigned int size, char *buf);
int Nkb_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
int Nkb_GetWordlistByIndex(unsigned int index, unsigned int before, unsigned int after, unsigned int max,
                           struct NkbWord *list);
void Nkb_FuzzySearchFinal(struct FuzzySearchContext *ctx);
int Nkb_FuzzySearchInit(const char *word, struct FuzzySearchContext *ctx);
int Nkb_DictFinal(void);
int Nkb_DictInit(const char *file);

static unsigned char NkbReadByte(const unsigned char *data, unsigned int *pos)
{
    unsigned char b = 0;
    int i;

    for (i = 7; i >= 0; i--) {
        if (NKB_BIT(data, *pos))
            b |= 1 << i;
        (*pos)++;
    }
    return b;
}

/* Returns 0 or an error number. Vendor quirks: a dictionary that is open is
   forgotten, not closed; fp is not closed if there is no memory. */
int Nkb_DictInit(const char *file)
{
    FILE *fp;
    unsigned int off;

    ptDict = 0;
    if (file == 0)
        return 4;
    off = 0;
    fp = fopen(file, "rb");
    if (fp == 0)
        return 4;
    ptDict = malloc(sizeof(*ptDict));
    if (ptDict == 0)
        return 2;
    memset(ptDict, 0, sizeof(*ptDict));
    ptDict->fp = fp;
    if (fseek(fp, 0x40, SEEK_SET)) {
        fclose(fp);
        free(ptDict);
        ptDict = 0;
        perror("Nkb_DictInit");
        return 5;
    }
    if (fread(ptDict->head1, 1, 0x20, fp) != 0x20) {
        fclose(fp);
        free(ptDict);
        ptDict = 0;
        return 6;
    }
    off = 0x60;
    if (!LoadHfmCodeTable(fp, off, (struct HfmCode **)&ptDict->table1, &ptDict->size1)) {
        fclose(ptDict->fp);
        free(ptDict->table1);
        free(ptDict);
        ptDict = 0;
        return 7;
    }
    off += 5;
    if (!LoadHfmCodeTable(fp, off, (struct HfmCode **)&ptDict->table2, &ptDict->size2)) {
        fclose(ptDict->fp);
        free(ptDict->table1);
        free(ptDict->table2);
        free(ptDict);
        ptDict = 0;
        return 7;
    }
    off = 0x83;
    if (fseek(fp, off, SEEK_SET))
        goto fail;
    off = 0;
    if (fread(&off, 1, 3, fp) != 3)
        goto fail;
    off += 0x40;
    ptDict->index = off;
    off = 0x86;
    if (fseek(fp, off, SEEK_SET))
        goto fail;
    off = 0;
    if (fread(&off, 1, 3, fp) != 3)
        goto fail;
    off += 0x40;
    ptDict->test = off;
    off = 0x98;
    if (fseek(fp, off, SEEK_SET))
        goto fail;
    off = 0;
    if (fread(&off, 1, 4, fp) != 4)
        goto fail;
    off += 0x40;
    ptDict->entry = off;
    off = 0;
    if (fread(&off, 1, 4, fp) != 4)
        goto fail;
    off += 0x40;
    ptDict->attr0 = off;
    off = 0;
    if (fread(&off, 1, 4, fp) != 4)
        goto fail;
    off += 0x40;
    ptDict->attr1 = off;
    off = 0;
    if (fread(&off, 1, 4, fp) != 4)
        goto fail;
    off += 0x40;
    ptDict->attr2 = off;
    off = 0;
    if (fread(&off, 1, 4, fp) != 4)
        goto fail;
    off += 0x40;
    ptDict->attr3 = off;
    off = 0;
    if (fread(&off, 1, 4, fp) != 4)
        goto fail;
    off += 0x40;
    ptDict->attr4 = off;
    ptDict->inited = 1;
    return 0;
fail:
    fclose(ptDict->fp);
    free(ptDict->table1);
    free(ptDict->table2);
    free(ptDict);
    ptDict = 0;
    return 5;
}

/* The number of tests. */
unsigned int Nkb_GetShemeCount(void)
{
    unsigned int count;

    if (ptDict == 0)
        return 0;
    count = 0;
    if (fseek(ptDict->fp, ptDict->test, SEEK_SET)) {
        perror("Nkb_GetShemeCount");
        return 0;
    }
    if (fread(&count, 1, 3, ptDict->fp) != 3)
        return 0;
    return count;
}

static int NkbSeekEntry(unsigned int off)
{
    if (!NkbIsInited())
        return 0;
    if (fseek(ptDict->fp, ptDict->entry + off, SEEK_SET))
        return 0;
    return 1;
}

/* A 32-bit value, the lowest byte first; *value has to be 0. */
/* Residual, 2 lines: the operand order of one addu. */
static void NkbReadLong(const unsigned char *data, unsigned int *pos, unsigned int *value)
{
    int i;
    unsigned char b;

    for (i = 0; i < 4; i++) {
        b = NkbReadByte(data, pos);
        *value |= b << (i * 8);
    }
}

/* Returns 0, 3 (not usable) or 8 (fclose failed). */
int Nkb_DictFinal(void)
{
    if (ptDict == 0)
        return 0;
    if (!ptDict->inited)
        return 3;
    if (fclose(ptDict->fp)) {
        free(ptDict->table1);
        free(ptDict->table2);
        free(ptDict);
        ptDict = 0;
        perror("Nkb_DictFinal:fclose");
        return 8;
    }
    free(ptDict->table1);
    free(ptDict->table2);
    free(ptDict);
    ptDict = 0;
    return 0;
}

int Nkb_FuzzySearchInit(const char *word, struct FuzzySearchContext *ctx)
{
    return FuzzySearchInit(word, ctx);
}

static int NkbIsInited(void)
{
    if (ptDict == 0)
        return 0;
    return ptDict->inited != 0;
}

static long NkbGetDataPos(void)
{
    if (!NkbIsInited())
        return -1;
    return ftell(ptDict->fp);
}

/* The offset of an entry, 0 on failure. */
static unsigned int NkbGetEntryOffset(unsigned int index)
{
    unsigned int off = 0;

    if (fseek(ptDict->fp, index * 3 + ptDict->index, SEEK_SET)) {
        perror("GetHeadwordByIndex");
        return 0;
    }
    if (fread(&off, 1, 3, ptDict->fp) != 3)
        return 0;
    return off;
}

/* Returns the length of the word (without the mark '*' or '+' in front of
   it), 0 on failure. */
static int NkbGetHeadword(unsigned int index, unsigned int size, char *buf)
{
    FILE *fp;
    unsigned int bitpos;
    unsigned int off;
    unsigned int len;
    int ret;
    int n;
    unsigned char *data;
    long pos;

    if (size == 0 || buf == 0)
        return 0;
    if (ptDict == 0)
        return 0;
    bitpos = 0;
    if (!ptDict->inited)
        return 0;
    fp = ptDict->fp;
    if (fp == 0)
        return 0;
    memset(buf, 0, size);
    ret = 0;
    off = NkbGetEntryOffset((unsigned short)index);
    if (off == -1)
        return ret;
    if (NkbSeekEntry(off) == 0)
        return ret;
    pos = NkbGetDataPos();
    len = NkbGetDataSize();
    if (fseek(ptDict->fp, pos + 2, SEEK_SET)) {
        perror("GetHeadwordByIndex");
        return ret;
    }
    data = malloc(len);
    if (fread(data, 1, len, fp) != len) {
        free(data);
        return ret;
    }
    if (unzip_mixedstring(ptDict->table1, ptDict->table2, 2, data, &bitpos, '\t', size, buf) == 0) {
        free(data);
        return ret;
    }
    if (*buf == '*' || *buf == '+')
        memmove(buf, buf + 1, size - 1);
    ret = strlen(buf);
    if (data)
        free(data);
    return ret;
}

unsigned int Nkb_GetEntryCount(void)
{
    unsigned int count = 0;

    if (ptDict == 0)
        return 0;
    memcpy(&count, ptDict->count, 3);
    return count;
}

/* The words of the entries from index - before to before index + after; list
   has place for max. Returns their number, 0 on failure. Vendor quirk: only
   max bytes of list are cleared. */
/* Residual, 8 lines: the place of the two increments. */
int Nkb_GetWordlistByIndex(unsigned int index, unsigned int before, unsigned int after, unsigned int max,
                           struct NkbWord *list)
{
    unsigned int i;
    unsigned int end;
    unsigned int count;
    struct NkbWord *p;
    int n;
    int r;

    if (!NkbIsInited() || list == 0)
        return 0;
    if (before + 1 + after > max)
        return 0;
    i = index > before ? index - before : 0;
    end = index + after;
    count = Nkb_GetEntryCount();
    if (end > count)
        end = count;
    if (i > end)
        i = end;
    memset(list, 0, max);
    n = 0;
    p = list;
    for (; i < end; i++) {
        r = Nkb_GetHeadwordByIndex(i, 0xff, p->word);
        p->index = i;
        if (r == 0)
            break;
        n++;
        p++;
    }
    return n;
}

unsigned int Nkb_GetEntryIndexByHeadword(const char *word, int nearest)
{
    return NkbSearch(word, nearest);
}

void Nkb_FuzzySearchFinal(struct FuzzySearchContext *ctx)
{
    FuzzySearchFinal(ctx);
}

int Nkb_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf)
{
    if (index > Nkb_GetEntryCount())
        return 0;
    return NkbGetHeadword(index, size, buf);
}

/* The texts of attribute type at off; *list is allocated for the caller.
   Returns their number, 0 on failure. Vendor quirk: on failure it frees list
   itself (the caller's pointer variable), not *list. */
int Nkb_GetAttrByAddrOffset(int type, unsigned int off, struct NkbText **list)
{
    short count;
    unsigned int bitpos;
    unsigned int size;
    unsigned int *offs;
    unsigned int base;
    unsigned char *data;
    int i;
    int ret;

    if (ptDict == 0)
        return 0;
    bitpos = 0;
    size = 0;
    count = 0;
    if (!ptDict->inited || ptDict->fp == 0)
        return 0;
    if (type == 0)
        base = ptDict->attr0;
    else if (type == 1)
        base = ptDict->attr1;
    else if (type == 2)
        base = ptDict->attr2;
    else if (type == 3)
        base = ptDict->attr3;
    else if (type == 4)
        base = ptDict->attr4;
    else
        base = 0;
    if (fseek(ptDict->fp, base + off, SEEK_SET)) {
        perror("Nkb_GetAttrByAddrOffset");
        return 0;
    }
    if (fread(&count, 1, 1, ptDict->fp) != 1)
        return 0;
    if ((unsigned short)count >= 100)
        return 0;
    offs = malloc((short)count * 4);
    if (offs == 0)
        return 0;
    *list = malloc((short)count * sizeof(struct NkbText));
    if (*list == 0) {
        free(offs);
        return 0;
    }
    for (i = 0; i < (short)count; i++) {
        offs[i] = 0;
        memset(&(*list)[i], 0, sizeof(struct NkbText));
        if (fread(&offs[i], 1, 3, ptDict->fp) != 3) {
            free(list);
            free(offs);
            return 0;
        }
    }
    for (i = 0; i < (short)count; i++) {
        bitpos = 0;
        if (fseek(ptDict->fp, base + offs[i], SEEK_SET)) {
            perror("Nkb_GetAttrByAddrOffset");
            free(offs);
            free(list);
            return 0;
        }
        if (fread(&size, 1, 2, ptDict->fp) != 2) {
            free(offs);
            free(list);
            return 0;
        }
        (*list)[i].size = size;
        data = malloc((*list)[i].size);
        memset(data, 0, (*list)[i].size);
        if (fread(data, 1, (*list)[i].size, ptDict->fp) != (*list)[i].size) {
            free(data);
            free(offs);
            free(list);
            return 0;
        }
        memset((*list)[i].text, 0, 0x6a4);
        ret = unzip_mixedstring(ptDict->table1, ptDict->table2, 2, data, &bitpos, '\n', 0x6a4, (*list)[i].text);
        free(data);
        if (ret == 0) {
            free(offs);
            free(list);
            return 0;
        }
    }
    free(offs);
    return (short)count;
}

/* The next (back: previous) match of ctx; buf gets size bytes (at most 0xff)
   of its headword buffer. Returns its index, -1 if there is none. */
/* Residual, 43 lines: the vendor has separate branches for i + 1 and i - 1,
   ours one with a selected step. The harness takes 29 of the vendor's 32
   branch directions. */
unsigned int Nkb_FuzzySearchIndex(struct FuzzySearchContext *ctx, int back, unsigned int size, char *buf)
{
    unsigned int index;
    unsigned int i;
    char word[0xff];
    char head[0xff];

    if (ctx == 0 || buf == 0)
        return -1;
    if (ctx->total == 0) {
        index = NkbSearch(ctx->prefix, 1);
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
        if (NkbGetHeadword(i, sizeof(head), head) == 0)
            return -1;
        memset(word, 0, sizeof(word));
        memcpy(word, head, sizeof(word));
        GetSortHeadWordOption();
        PreprocHeadword(word);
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
            if (size >= sizeof(head))
                memcpy(buf, head, sizeof(head));
            else
                memcpy(buf, head, size);
            return i;
        }
        i += back ? -1 : 1;
    }
}

/* Returns 0, also if no dictionary is open, or -1 on failure. Vendor quirk:
   the memory for the data is not checked. */
int Nkb_GetTestByIndex(unsigned int index, struct NkbText *test)
{
    unsigned int off;
    unsigned int bitpos;
    unsigned char *data;
    int ret;

    if (ptDict == 0 || !ptDict->inited || ptDict->fp == 0)
        return 0;
    off = index * 3 + 3;
    bitpos = 0;
    off += ptDict->test;
    if (fseek(ptDict->fp, off, SEEK_SET)) {
        perror("Nkb_GetTestByIndex");
        return -1;
    }
    off = 0;
    if (fread(&off, 1, 3, ptDict->fp) != 3)
        return -1;
    off += ptDict->attr4;
    if (fseek(ptDict->fp, off, SEEK_SET)) {
        perror("Nkb_GetTestByIndex");
        return -1;
    }
    if (fread(&index, 1, 2, ptDict->fp) != 2)
        return -1;
    test->size = index;
    data = malloc(test->size);
    memset(data, 0, test->size);
    if (fread(data, 1, test->size, ptDict->fp) != test->size) {
        free(data);
        return -1;
    }
    memset(test->text, 0, sizeof(test->text));
    ret = unzip_mixedstring(ptDict->table1, ptDict->table2, 2, data, &bitpos, '\n', 0x6a4, test->text);
    free(data);
    return ret ? 0 : -1;
}

/* Binary search; of equal words the first. -1 if word is not there, with
   nearest == 1 the place after it. Vendor quirk: without entries (also if no
   dictionary is open) hi starts at -1, lo + hi overflows and the search never
   ends. */
/* Residual, 26 lines: the order of the blocks at the end of the loop. The
   harness takes 24 of the vendor's 28 branch directions here; the others are
   the headword that cannot be read and the loop running out at its bottom. */
static unsigned int NkbSearch(const char *word, int nearest)
{
    char head[0xff] = "";
    unsigned int found;
    unsigned int mid = 0;
    unsigned int hi;
    int r = 0;
    unsigned int lo;
    unsigned int count;
    unsigned int i;

    lo = 0;
    count = Nkb_GetEntryCount();
    hi = count - 1;
    while (lo <= hi) {
        mid = (hi + lo) >> 1;
        memset(head, 0, sizeof(head));
        if (NkbGetHeadword(mid, sizeof(head), head) == -1)
            return -1;
        PreprocHeadword(head);
        WipeScript(head);
        r = WordCmp(word, head);
        if (r == 0) {
            found = 0;
            for (i = mid; i != 0; i--) {
                if (NkbGetHeadword(i, sizeof(head), head) == 0)
                    break;
                PreprocHeadword(head);
                WipeScript(head);
                if (WordCmp(word, head) != 0)
                    break;
                found = i;
            }
            if (found == 0)
                found = mid;
            return found;
        }
        if (r < 0) {
            if (mid == 0)
                break;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    if (nearest != 1)
        return -1;
    if (r < 0)
        return mid;
    if (mid == count - 1)
        return mid;
    return mid + 1;
}

/* Returns 1, 0 on failure. */
/* Residual, 2 lines: the place of one sb. */
int Nkb_GetEntryByIndex(unsigned int index, struct NkbEntry *entry)
{
    unsigned int bitpos = 0;
    unsigned int value;
    unsigned int off;
    unsigned int size;
    unsigned char *data;
    long pos;
    int flag;
    int ret;

    off = NkbGetEntryOffset(index);
    if (off == -1)
        return 0;
    if (NkbSeekEntry(off) == 0)
        return 0;
    pos = NkbGetDataPos();
    size = NkbGetDataSize();
    if (fseek(ptDict->fp, pos + 2, SEEK_SET)) {
        perror("Nkb_GetEntryByIndex");
        return 0;
    }
    data = malloc(size);
    if (data == 0)
        return 0;
    if (fread(data, 1, size, ptDict->fp) != size) {
        free(data);
        return 0;
    }
    memset(entry, 0, sizeof(*entry));
    bitpos = 0;
    ret = 0;
    if (unzip_mixedstring(ptDict->table1, ptDict->table2, 2, data, &bitpos, '\t', 0xff, entry->word) ) {
    unzip_mixedstring(ptDict->table1, ptDict->table2, 2, data, &bitpos, '\t', 0x100, entry->pinyin);
    flag = NKB_BIT(data, bitpos);
    bitpos++;
    entry->has0 = flag;
    value = 0;
    if (flag == 1)
        NkbReadLong(data, &bitpos, &value);
    entry->attr0 = value;
    flag = NKB_BIT(data, bitpos);
    bitpos++;
    entry->has1 = flag;
    value = 0;
    if (flag == 1)
        NkbReadLong(data, &bitpos, &value);
    entry->attr1 = value;
    flag = NKB_BIT(data, bitpos);
    bitpos++;
    entry->has2 = flag;
    value = 0;
    if (flag == 1)
        NkbReadLong(data, &bitpos, &value);
    entry->attr2 = value;
    flag = NKB_BIT(data, bitpos);
    bitpos++;
    entry->has3 = flag;
    value = 0;
    if (flag == 1)
        NkbReadLong(data, &bitpos, &value);
    entry->attr3 = value;
    flag = NKB_BIT(data, bitpos);
    bitpos++;
    entry->has4 = flag;
    value = 0;
    if (flag == 1)
        NkbReadLong(data, &bitpos, &value);
    entry->attr4 = value;
    /* Vendor quirk: value is not cleared here. */
    flag = NKB_BIT(data, bitpos);
    bitpos++;
    entry->has5 = flag;
    if (flag == 1)
        NkbReadLong(data, &bitpos, &value);
    entry->attr5 = value;
    if (unzip_mixedstring(ptDict->table1, ptDict->table2, 2, data, &bitpos, '\t', 0x100, entry->text1) )
        ret = unzip_mixedstring(ptDict->table1, ptDict->table2, 2, data, &bitpos, '\n', 1000, entry->text2);
    }
    free(data);
    return ret;
}

/* The length of the entry at the file position, which does not change. */
static unsigned int NkbGetDataSize(void)
{
    unsigned int size = 0;
    long pos;

    if (!NkbIsInited())
        return -1;
    pos = ftell(ptDict->fp);
    if (fread(&size, 1, 2, ptDict->fp) != 2)
        return -1;
    if (fseek(ptDict->fp, pos, SEEK_SET))
        return -1;
    return size;
}

/* Clears the script marks a2 72 to a2 74 in s. Vendor quirk: it puts NULs in
   their place, so the string ends at the first. */
void WipeScript(char *s)
{
    unsigned char *p = (unsigned char *)s;
    int len;
    int i;

    if (s == 0)
        return;
    len = strlen(s);
    for (i = 0; i < len; i++) {
        if (p[i] == 0xa2) {
            if (p[i + 1] == 0x72)
                goto wipe;
            if (p[i + 1] == 0x73)
                goto wipe;
            if (p[i + 1] != 0x74)
                continue;
        wipe:
            p[i] = 0;
            if (i == len - 1)
                continue;
            p[i + 1] = 0;
        }
    }
}
