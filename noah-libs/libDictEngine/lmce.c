/*
 * lmce.c: Lmce_*, the Chinese-English dictionary (汉英大辞典, hydcd.bin;
 * cedict). File: a 0x40-byte header, then 0x84 bytes of dictionary header
 * (struct LmceDict); its offsets count from 0x40. Tables of 32-bit values:
 * the entry offsets, and the entry indexes in sort order. Entries, compounds
 * and examples are a 16-bit length and a bit stream of two alternating byte
 * tables (LoadHfmCodeTable; the byte 2 switches). Names of variables,
 * parameters and fields are ours.
 */
#include "engine.h"

/* The open dictionary (0x95 bytes, packed); head is read from the file. */
struct LmceDict {
    unsigned char inited;       /* +0x00 */
    FILE *fp;                   /* +0x01 */
    unsigned char head1[0x1d];  /* +0x05 */
    unsigned char count[3];     /* +0x22 number of entries */
    unsigned char head2[0x23];
    unsigned char index[3];     /* +0x48 the offsets of the entries */
    unsigned char sort[3];      /* +0x4b the sort order */
    unsigned char head3[0x0f];
    unsigned int data;          /* +0x5d what the entry offsets count from */
    unsigned int example;       /* +0x61 */
    unsigned int compound;      /* +0x65 */
    unsigned int seealso;       /* +0x69 */
    unsigned char head4[0x1c];
    unsigned char *table1;      /* +0x89 */
    unsigned short size1;
    unsigned char *table2;      /* +0x8f */
    unsigned short size2;
} __attribute__((packed));

/* What Lmce_GetEntryByIndex fills (0x1457 bytes). */
struct LmceEntry {
    char head[0x80];
    char hasSeealso;                /* +0x80 the names of the three are after */
    unsigned int seealso;           /* +0x81 cedict's use of them */
    char hasExample;                /* +0x85 */
    unsigned int example;           /* +0x86 */
    char hasCompound;               /* +0x8a */
    unsigned int compound;          /* +0x8b */
    char pinyin[0x1e4];             /* +0x8f the three tab-separated texts */
    char attr[0x1e4];               /* +0x273 */
    char text[0x1000];              /* +0x457 */
} __attribute__((packed));

/* A record of Lmce_GetWordlistByIndex. */
struct LmceWord {
    unsigned int index;
    char word[0xff];
} __attribute__((packed));

/* The position in a bit stream. */
struct ExtractStruct {
    unsigned int byte;          /* +0x00 */
    unsigned int bit;           /* +0x04 0 to 7 */
    unsigned int pos;           /* +0x08 both together */
    char c;                     /* +0x0c the byte decoded last */
    unsigned int next;          /* +0x10 bit before it was reduced to 0..7 */
};

struct ExtractStruct extractstruct;
static struct LmceDict *s_lmce;

/* Bit pos of data, the highest of a byte first. */
#define LMCE_BIT(data, pos)     (((data)[(pos) >> 3] >> (7 - ((pos) & 7))) & 1)

/* A node of a byte table (6 bytes): the first code that is longer, and where
   the bytes of this length are. */
#define NODE_FIRST(p)   ((p)[0] + ((p)[1] << 8) + ((p)[2] << 16) + ((p)[3] << 24))
#define NODE_OFFSET(p)  ((unsigned short)((p)[4] + ((p)[5] << 8)))

int Lmce_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);

static int LmceIsInited(void);
static int LmceResetExtract(void);
void Lmce_ConvertString(char *dst, const char *src);
static void LmceReadLong(const char *data, unsigned int *pos, unsigned int *value);
long Lmce_CompareWord(const char *a, const char *b);
static unsigned int LmceGetSubLibAddr(unsigned int part);
unsigned int Lmce_GetEntryCount(void);
static unsigned int LmceGetEntryIndex(unsigned int sort);
unsigned int Lmce_GetVersIndexFromSortIndex(unsigned int sort);
static unsigned int LmceDecodeText(char *out, const unsigned char *data, unsigned int size, char endch);
static unsigned int LmceSearch(const char *word, int nearest);
unsigned int Lmce_GetSortIndexByHeadword(const char *word, int nearest);
unsigned int Lmce_GetEntryIndexByHeadword(const char *word, int nearest);
int Lmce_GetWordlistByIndex(unsigned int index, unsigned int before, unsigned int after, unsigned int max,
                            struct LmceWord *list);
int Lmce_GetEntryByIndex(unsigned int index, struct LmceEntry *entry);
int Lmce_GetExample(unsigned int offset, unsigned int n, unsigned int size, char *buf);
int Lmce_GetCompoundAttr(unsigned int offset, unsigned int size, char *buf);
int Lmce_GetSeealsoAttr(unsigned int offset, unsigned int n, unsigned char *buf);
unsigned char Lmce_GetExampleCount(unsigned int offset);
unsigned int Lmce_FuzzySearchIndex(struct FuzzySearchContext *ctx, int back, unsigned int size, char *buf);
int Lmce_DictFinal(void);
int Lmce_DictInit(const char *file);

static unsigned char LmceReadByte(const char *data, unsigned int *pos)
{
    unsigned char b = 0;
    int i;

    for (i = 7; i >= 0; i--) {
        if (LMCE_BIT(data, *pos))
            b |= 1 << i;
        (*pos)++;
    }
    return b;
}

/* Decodes one byte of data at extractstruct's position. */
static unsigned char LmceDecode(const unsigned char *table, const unsigned char *data)
{
    unsigned int pos;
    unsigned int bit;
    unsigned int code;
    unsigned int first;
    int k = 0;
    unsigned int byte;
    unsigned char c;
    byte = extractstruct.byte;
    data += byte;
    pos = extractstruct.bit;
    code = (data[pos >> 3] >> (7 - (pos & 7))) & 1;
    pos++;
    first = table[k * 6 + 0] + (table[k * 6 + 1] << 8) + (table[k * 6 + 2] << 16) + (table[k * 6 + 3] << 24);
    while (code < first) {
        bit = pos & 7;
        code = code * 2 + ((data[pos >> 3] >> (7 - bit)) & 1);
        pos++;
        k++;
        first = table[k * 6 + 0] + (table[k * 6 + 1] << 8) + (table[k * 6 + 2] << 16) + (table[k * 6 + 3] << 24);
    }
    c = table[code + (unsigned short)(table[k * 6 + 4] + (table[k * 6 + 5] << 8)) - first];
    extractstruct.next = pos;
    extractstruct.c = c;
    extractstruct.byte = byte + (pos >> 3);
    extractstruct.bit = pos & 7;
    extractstruct.pos = extractstruct.bit + extractstruct.byte * 8;
    return c;
}

/* Returns 0, 2 (not usable) or 7 (fclose failed). */
int Lmce_DictFinal(void)
{
    if (s_lmce == 0) {
        puts("=========hydcd engine uninit success========");
        return 0;
    }
    if (!s_lmce->inited) {
        if (s_lmce->table1) {
            free(s_lmce->table1);
            s_lmce->table1 = 0;
        }
        if (s_lmce->table2) {
            free(s_lmce->table2);
            s_lmce->table2 = 0;
        }
        free(s_lmce);
        s_lmce = 0;
        return 2;
    }
    if (fclose(s_lmce->fp)) {
        if (s_lmce->table1) {
            free(s_lmce->table1);
            s_lmce->table1 = 0;
        }
        if (s_lmce->table2) {
            free(s_lmce->table2);
            s_lmce->table2 = 0;
        }
        free(s_lmce);
        s_lmce = 0;
        perror("HYDCD_DictFinal:fclose(fp)");
        return 7;
    }
    if (s_lmce->table1) {
        free(s_lmce->table1);
        s_lmce->table1 = 0;
    }
    if (s_lmce->table2) {
        free(s_lmce->table2);
        s_lmce->table2 = 0;
    }
    free(s_lmce);
    s_lmce = 0;
    return 0;
}

/* Returns 0 or an error number. Vendor quirks: fp is not closed if there is
   no memory, and the tables are freed before they are known to be set. */
int Lmce_DictInit(const char *file)
{
    FILE *fp;
    int n;

    if (s_lmce)
        return s_lmce->inited ? 0 : 2;
    puts("=========hydcd engine init begin========");
    printf("Open File:%s...\n", file);
    fp = fopen(file, "rb");
    if (fp == 0) {
        puts("=========HYDCD DictEngine========");
        printf("HYDCD_DictInit:file open error:%s.\n", file);
        return 3;
    }
    s_lmce = malloc(sizeof(*s_lmce));
    if (s_lmce == 0) {
        puts("HYDCD_DictInit:out of memory");
        return 1;
    }
    memset(s_lmce, 0, sizeof(*s_lmce));
    s_lmce->fp = fp;
    if (fseek(fp, 0x40, SEEK_SET)) {
        fclose(s_lmce->fp);
        free(s_lmce);
        s_lmce = 0;
        perror("HYDCD_DictInit");
        return 4;
    }
    n = fread(s_lmce->head1, 0x84, 1, fp);
    if (n != 1) {
        fclose(s_lmce->fp);
        free(s_lmce);
        s_lmce = 0;
        printf("HYDCD_DictInit:fread returns %d, should be %d\n", n, 1);
        return 5;
    }
    if (!LoadHfmCodeTable(fp, 0x60, (struct HfmCode **)&s_lmce->table1, &s_lmce->size1)) {
        fclose(s_lmce->fp);
        free(s_lmce->table1);
        free(s_lmce);
        s_lmce = 0;
        return 6;
    }
    if (!LoadHfmCodeTable(fp, 0x65, (struct HfmCode **)&s_lmce->table2, &s_lmce->size2)) {
        fclose(s_lmce->fp);
        free(s_lmce->table1);
        free(s_lmce->table2);
        free(s_lmce);
        s_lmce = 0;
        return 6;
    }
    s_lmce->inited = 1;
    puts("=========hydcd engine init success========");
    return 0;
}

static int LmceIsInited(void)
{
    if (s_lmce == 0)
        return 0;
    return s_lmce->inited != 0;
}

unsigned char Lmce_GetExampleCount(unsigned int offset)
{
    unsigned char num = 0;
    unsigned int base;
    FILE *fp;

    if (!LmceIsInited())
        return 0;
    fp = s_lmce->fp;
    base = LmceGetSubLibAddr(0);
    if (base == -1) {
        puts("HYDCD_GetExampleCount:GetSubLibAddr returns UINT_MAX");
        return 0;
    }
    if (fseek(fp, base + offset, SEEK_SET)) {
        perror("HYDCD_GetExampleCount:fseek");
        return 0;
    }
    fread(&num, 1, 1, fp);
    return num;
}

/* The see-also entries at offset: of group n, or of all groups (n == 0, added
   to those in buf). buf: their number (one byte) and as many 32-bit entry
   indexes. Returns 1, 0 on failure. */
int Lmce_GetSeealsoAttr(unsigned int offset, unsigned int n, unsigned char *buf)
{
    unsigned char num;
    unsigned char groups;
    int base;
    unsigned int pos;
    unsigned int *offs;
    unsigned char i;
    unsigned char k;
    FILE *fp;
    int r;

    if (s_lmce == 0)
        return 0;
    fp = s_lmce->fp;
    base = LmceGetSubLibAddr(2);
    if (base == -1)
        return 0;
    pos = offset;
    pos += base;
    printf("this word's seealso index address====0x%08x\n", pos);
    if (fseek(fp, pos, SEEK_SET)) {
        perror("GetWordIndexAttribute");
        return 0;
    }
    fread(&groups, 1, 1, fp);
    offs = malloc(groups * 4);
    for (i = 0; i < groups; i++)
        fread(&offs[i], 4, 1, fp);
    if (n == 0) {
        for (k = 0; k < groups; k++) {
            fseek(fp, pos + offs[k], SEEK_SET);
            r = fread(&num, 1, 1, fp);
            if (r != 1) {
                printf("GetWordIndexAttribute:fread returns %d, should be %d\n", r, 1);
                free(offs);
                return 0;
            }
            fseek(fp, 2, SEEK_CUR);
            for (i = 0; i < num; i++) {
                r = fread(buf + 1 + (i + buf[0]) * 4, 4, 1, fp);
                if (r != 1) {
                    printf("GetWordIndexAttribute:fread returns %d, should be %d\n", r, 1);
                    free(offs);
                    return 0;
                }
            }
            buf[0] += num;
        }
    } else {
        fseek(fp, pos + offs[n - 1], SEEK_SET);
        r = fread(&num, 1, 1, fp);
        if (r != 1) {
            printf("GetWordIndexAttribute:fread returns %d, should be %d\n", r, 1);
            free(offs);
            return 0;
        }
        fseek(fp, 2, SEEK_CUR);
        for (i = 0; i < num; i++) {
            r = fread(buf + 1 + i * 4, 4, 1, fp);
            if (r != 1) {
                printf("GetWordIndexAttribute:fread returns %d, should be %d\n", r, 1);
                free(offs);
                return 0;
            }
        }
        buf[0] = num;
    }
    free(offs);
    return 1;
}

/* Decodes data (size bytes) from extractstruct's position up to the byte
   endch, which is stored too. Returns the bit position after it. */
/* Residual, 6 lines: the register of the zero-extended byte. */
static unsigned int LmceDecodeText(char *out, const unsigned char *data, unsigned int size, char endch)
{
    unsigned char *table = s_lmce->table1;
    unsigned char *buf;
    unsigned int i;
    int n;
    char c;

    buf = malloc(size);
    if (buf == 0) {
        puts("Out of space !!!");
        return;
    }
    for (i = 0; i < size; i++)
        buf[i] = data[i];
    n = 0;
    while (extractstruct.byte <= size) {
        c = LmceDecode(table, buf);
        if (c == 2) {
            if (table == s_lmce->table2)
                table = s_lmce->table1;
            else
                table = s_lmce->table2;
        } else {
            out[n] = c;
            n++;
        }
        if (c == endch)
            break;
    }
    out[n] = 0;
    free(buf);
    return extractstruct.pos;
}

unsigned int Lmce_GetEntryCount(void)
{
    unsigned int n = 0;

    if (s_lmce)
        memcpy(&n, s_lmce->count, 3);
    return n;
}

unsigned int Lmce_GetEntryIndexByHeadword(const char *word, int nearest)
{
    unsigned int sort;

    sort = LmceSearch(word, nearest);
    if (sort == -1)
        return -1;
    return LmceGetEntryIndex(sort);
}

unsigned int Lmce_GetSortIndexByHeadword(const char *word, int nearest)
{
    return LmceSearch(word, nearest);
}

/* The entry at place sort (from 1 on) of the sort order. */
static unsigned int LmceGetEntryIndex(unsigned int sort)
{
    unsigned int off = 0;
    unsigned int index = 0;

    if (!LmceIsInited()) {
        printf("GetSubLibAddr:EnsureDictInited failed.");
        return -1;
    }
    memcpy(&off, s_lmce->sort, 3);
    off += 0x40;
    fseek(s_lmce->fp, off + (sort - 1) * 4, SEEK_SET);
    fread(&index, 1, 4, s_lmce->fp);
    return index;
}

/* The next (back: previous) match of ctx; buf gets its headword if it fits.
   Returns its index, -1 if there is none. */
/* Residual, 45 lines: the vendor has separate branches for i + 1 and i - 1,
   this adds 1 or -1; the branch targets follow from that. Checked: 32 of 34
   branch directions run in the harness, identical; not run: a word longer
   than size when the highest index does not change, and the first match on
   the way back. */
unsigned int Lmce_FuzzySearchIndex(struct FuzzySearchContext *ctx, int back, unsigned int size, char *buf)
{
    unsigned int index;
    unsigned int i;
    unsigned int len;
    char word[0x80];
    char head[0x80];

    if (ctx == 0 || buf == 0)
        return -1;
    if (ctx->total == 0) {
        index = Lmce_GetEntryIndexByHeadword(ctx->prefix, 1);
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
        if (Lmce_GetHeadwordByIndex(i, sizeof(head), head) == 0)
            return -1;
        memset(word, 0, sizeof(word));
        memcpy(word, head, sizeof(word));
        if (StartsWith(word, ctx->prefix) == 0) {
            ctx->end = 1;
            return -1;
        }
        if (FuzzyMatch(ctx, word) != 0) {
            ctx->current = i;
            if (ctx->first == 0)
                ctx->first = i;
            if (back == 0 && i > ctx->highest)
                ctx->total++;
            if (i > ctx->highest)
                ctx->highest = i;
            len = strlen(head);
            if (len <= size)
                memcpy(buf, head, len);
            return i;
        }
        i += back ? -1 : 1;
    }
}

/* Returns 1, 0 on failure. Vendor quirks: a failed malloc is noticed only
   after the memory was cleared, and the texts are not checked for length. */
/* Residual, 8 lines: k = 0 is one instruction off in two places. */
int Lmce_GetEntryByIndex(unsigned int index, struct LmceEntry *entry)
{
    unsigned int count = Lmce_GetEntryCount();
    unsigned int addr = 0;
    unsigned int off = 0;
    unsigned char len[2] = {0};
    unsigned int pos = 0;
    unsigned int size;
    unsigned int n;
    unsigned char *data;
    unsigned char *text;
    unsigned char *head;
    unsigned int state;
    int i;
    int k;

    if (!LmceIsInited() || index > count)
        return 0;
    memcpy(&off, s_lmce->index, 3);
    fseek(s_lmce->fp, off + 0x40 + index * 4, SEEK_SET);
    fread(&addr, 1, 4, s_lmce->fp);
    fseek(s_lmce->fp, s_lmce->data + 0x40 + addr, SEEK_SET);
    fread(len, 1, 2, s_lmce->fp);
    size = len[0] + (len[1] << 8);
    data = malloc(size + 1);
    text = malloc(0x1458);
    head = malloc(0x81);
    memset(entry, 0, sizeof(*entry));
    memset(data, 0, size + 1);
    memset(text, 0, 0x1458);
    memset(head, 0, 5);
    if (data == 0 || text == 0 || head == 0) {
        puts("HYDCD_GetEntryByIndex:out of memory");
        return 0;
    }
    fseek(s_lmce->fp, s_lmce->data + 0x42 + addr, SEEK_SET);
    n = fread(data, 1, size, s_lmce->fp);
    if (n != size) {
        free(data);
        free(text);
        free(head);
        printf("HYDCD_GetEntryByIndex:fread returns %d, should be %d.\n", n, size);
        return 0;
    }
    memset(entry, 0, sizeof(*entry));
    LmceResetExtract();
    pos = LmceDecodeText(head, data, 0x80, '\t');
    i = 0;
    while (head[i] != '\t' && head[i] != 0) {
        entry->head[i] = head[i];
        i++;
    }
    if (LMCE_BIT(data, pos)) {
        pos++;
        entry->hasExample = 1;
        LmceReadLong((char *)data, &pos, &entry->example);
    } else {
        pos++;
        entry->hasExample = 0;
        entry->example = 0;
    }
    if (LMCE_BIT(data, pos)) {
        pos++;
        entry->hasCompound = 1;
        LmceReadLong((char *)data, &pos, &entry->compound);
    } else {
        pos++;
        entry->hasCompound = 0;
        entry->compound = 0;
    }
    if (LMCE_BIT(data, pos)) {
        pos++;
        entry->hasSeealso = 1;
        LmceReadLong((char *)data, &pos, &entry->seealso);
    } else {
        pos++;
        entry->hasSeealso = 0;
        entry->seealso = 0;
    }
    extractstruct.byte = pos >> 3;
    extractstruct.bit = pos & 7;
    LmceDecodeText(text, data, 0x1457, '\n');
    state = 0;
    k = 0;
    i = 0;
    while (text[i] != '\n') {
        switch (state) {
        case 0:
            if (text[i] == '\t') {
                k = 0;
                state = 1;
            } else {
                entry->pinyin[k++] = text[i];
            }
            break;
        case 1:
            if (text[i] == '\t') {
                k = 0;
                state = 2;
            } else {
                entry->attr[k++] = text[i];
            }
            break;
        case 2:
            entry->text[k++] = text[i];
            break;
        }
        i++;
    }
    free(data);
    free(text);
    free(head);
    return 1;
}

/* The text of the compounds at offset; size at least 48000. Always returns
   0. */
int Lmce_GetCompoundAttr(unsigned int offset, unsigned int size, char *buf)
{
    unsigned short len;
    int base;
    unsigned int pos;
    unsigned char *data;
    FILE *fp;
    int r;

    if (s_lmce == 0)
        return 0;
    len = 0;
    if (size < 48000) {
        puts("No enough buffsize!");
        return 0;
    }
    fp = s_lmce->fp;
    base = LmceGetSubLibAddr(1);
    if (base == -1) {
        puts("GetAttribute:GetSubLibAddr returns UINT_MAX");
        return 0;
    }
    pos = offset;
    pos += base;
    if (fseek(fp, pos, SEEK_SET)) {
        perror("GetAttribute");
        return 0;
    }
    r = fread(&len, 1, 2, fp);
    if (r != 2) {
        printf("GetAttribute:fread returns %d, should be %d\n", r, 2);
        return 0;
    }
    data = malloc(len);
    if (data == 0)
        return 0;
    r = fread(data, 1, len, fp);
    if (r != len) {
        printf("GetAttribute:fread returns %d, should be %d\n", r, len);
        free(data);
        return 0;
    }
    LmceResetExtract();
    LmceDecodeText(buf, data, len, '\n');
    free(data);
    return 0;
}

/* The words of the entries from index - before (at least 1) to index + after;
   list has place for max. Returns their number, 0 on failure. */
int Lmce_GetWordlistByIndex(unsigned int index, unsigned int before, unsigned int after, unsigned int max,
                            struct LmceWord *list)
{
    unsigned int first;
    unsigned int i;
    int n;
    int r;

    if (!LmceIsInited() || list == 0 || max == 0)
        return 0;
    if (before + 1 + after > max)
        return 0;
    first = index - before;
    if (first == 0)
        first = 1;
    memset(list, 0, max * sizeof(*list));
    n = 0;
    for (i = first; i < index + 1 + after; i++) {
        r = Lmce_GetHeadwordByIndex(i, 0x80, list[n].word);
        list[n].index = i;
        if (r == 0)
            break;
        n++;
    }
    return n;
}

/* Returns the length of the word, 0 on failure. Vendor quirk: an entry less
   than size (at most 0x80) bytes before the end of the file fails. */
int Lmce_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf)
{
    unsigned int off;
    unsigned int data;
    unsigned int addr;
    unsigned char tmp[0x80];
    char word[0x400];
    int i;

    memset(buf, 0, size);
    if (size == 0 || buf == 0)
        return 0;
    memset(tmp, 0, sizeof(tmp));
    memset(word, 0, sizeof(word));
    addr = 0;
    data = 0;
    off = 0;
    if (index >= Lmce_GetEntryCount())
        return 0;
    if (s_lmce == 0 || !s_lmce->inited)
        return 0;
    memcpy(&off, s_lmce->index, 3);
    memcpy(&data, &s_lmce->data, 4);
    off += 0x40;
    data += 0x40;
    fseek(s_lmce->fp, off + index * 4, SEEK_SET);
    fread(&addr, 1, 4, s_lmce->fp);
    fseek(s_lmce->fp, 0, SEEK_END);
    fseek(s_lmce->fp, data + addr, SEEK_SET);
    if (size > 0x80)
        size = 0x80;
    if (fread(tmp, 1, size, s_lmce->fp) != size)
        return 0;
    LmceResetExtract();
    LmceDecodeText(word, tmp + 2, 0x80, '\t');
    for (i = 0; i < 0x80; i++) {
        if (word[i] == '\t') {
            buf[i] = 0;
            break;
        }
        buf[i] = word[i];
    }
    return strlen(buf);
}

static int LmceResetExtract(void)
{
    extractstruct.c = extractstruct.byte = extractstruct.next = extractstruct.bit = extractstruct.pos = 0;
    return 0;
}

/* The file position of part 0 (examples), 1 (compounds) or 2 (see also), -1
   if there is none. */
static unsigned int LmceGetSubLibAddr(unsigned int part)
{
    unsigned int addr;

    if (!LmceIsInited()) {
        printf("GetSubLibAddr:EnsureDictInited failed.");
        return -1;
    }
    switch (part) {
    case 0:
        addr = s_lmce->example;
        break;
    case 1:
        addr = s_lmce->compound;
        break;
    case 2:
        addr = s_lmce->seealso;
        break;
    default:
        return -1;
    }
    return addr + 0x40;
}

/* Example n (from 1 on) of the group at offset. Always returns 0. */
int Lmce_GetExample(unsigned int offset, unsigned int n, unsigned int size, char *buf)
{
    unsigned char num = 0;
    unsigned int addr = 0;
    unsigned short len = 0;
    int base;
    unsigned int pos;
    unsigned char *data;
    FILE *fp;
    int r;

    if (!LmceIsInited())
        return 0;
    if (n == 0) {
        printf("GetGrpIndexedContent:invalid argument dwGroupIndex(%d)\n", n);
        return 0;
    }
    memset(buf, 0, size);
    fp = s_lmce->fp;
    base = LmceGetSubLibAddr(0);
    if (base == -1) {
        puts("GetGrpIndexedContent:GetSubLibAddr returns UINT_MAX");
        return 0;
    }
    pos = offset;
    pos += base;
    if (fseek(fp, pos, SEEK_SET)) {
        perror("GetGrpIndexedContent");
        return 0;
    }
    r = fread(&num, 1, 1, fp);
    if (r != 1) {
        printf("GetGrpIndexedContent:fread returns %d, should be %d\n", r, 1);
        return 0;
    }
    if (n > num) {
        puts("GetGrpIndexedContent:parameter dwGroupIndex outof range.");
        return 0;
    }
    if (fseek(fp, (n - 1) * 4, SEEK_CUR)) {
        perror("GetGrpIndexedContent");
        return 0;
    }
    r = fread(&addr, 1, 4, fp);
    if (r != 4) {
        printf("GetGrpIndexedContent:fread returns %d, should be %d\n", r, 4);
        return 0;
    }
    addr += pos;
    if (fseek(fp, addr, SEEK_SET)) {
        perror("Lmec_GetContent");
        return 0;
    }
    r = fread(&len, 1, 2, fp);
    if (r != 2) {
        printf("GetGrpIndexedContent:fread returns %d, should be %d\n", r, 2);
        return 0;
    }
    data = malloc(len);
    if (data == 0) {
        puts("GetGrpIndexedContent:out of memory");
        return 0;
    }
    r = fread(data, 1, len, fp);
    if (r != len) {
        printf("GetGrpIndexedContent:fread returns %d, should be %d\n", r, len);
        free(data);
        return 0;
    }
    LmceResetExtract();
    LmceDecodeText(buf, data, len, '\n');
    free(data);
    return 0;
}

/* Binary search in the sort order; of equal words the first. -1 if word is
   not there, with nearest == 1 the place after it. */
static unsigned int LmceSearch(const char *word, int nearest)
{
    char head[0x80];
    char key[0x80];
    char conv[0x80];
    unsigned int hi;
    unsigned int found;
    int r;
    unsigned int count;
    unsigned int lo;
    unsigned int mid;

    if (word == 0)
        return -1;
    memset(head, 0, sizeof(head));
    memset(key, 0, sizeof(key));
    memset(conv, 0, sizeof(conv));
    if (*word == 0)
        return -1;
    count = Lmce_GetEntryCount();
    Lmce_ConvertString(key, word);
    lo = 1;
    hi = count;
    mid = 0;
    r = 0;
    while (lo <= hi) {
        mid = (lo + hi) >> 1;
        memset(head, 0, sizeof(head));
        if (Lmce_GetHeadwordByIndex(LmceGetEntryIndex(mid), sizeof(head), head) == -1)
            return -1;
        memset(conv, 0, sizeof(conv));
        Lmce_ConvertString(conv, head);
        r = strcmp(key, conv);
        if (r == 0) {
            found = 0;
            hi = mid;
            for (;;) {
                memset(head, 0, sizeof(head));
                if (Lmce_GetHeadwordByIndex(LmceGetEntryIndex(hi), sizeof(head), head) == 0)
                    break;
                memset(conv, 0, sizeof(conv));
                Lmce_ConvertString(conv, head);
                if (strcmp(key, conv) != 0)
                    break;
                found = hi;
                hi--;
            }
            if (found)
                return found;
            return mid;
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
    if (r < 0 || mid == count)
        return mid;
    return mid + 1;
}

/* Reduces a headword to what is compared: drops punctuation, bracketed parts,
   and in GBK text the punctuation of a1, a2, a3, a6 and a7 (and of 82 and 86
   between two 08 bytes). A byte is taken for the first of a pair if the
   number of bytes before it that are not ASCII is even. Vendor quirks: dst is
   not terminated, and a bracket that is not closed runs past the end of src. */
/* Residual, 14 lines: a zero extension that the vendor does before the first
   test and this after it, and n++ one instruction later in three places.
   Checked: all 94 branch directions run in the harness, identical. */
void Lmce_ConvertString(char *dst, const char *src)
{
    unsigned short n = 0;
    unsigned short ascii = 0;

    while (*src) {
        if ((unsigned char)*src >= ' ' && (unsigned char)*src <= '~')
            ascii++;
        if (*src == '!' || *src == ',' || *src == ';' || *src == '-' || *src == '.' || *src == '/' || *src == '?'
            || *src == ' ') {
            src++;
            n++;
            continue;
        }
        if (*src == '[') {
            while (1) {
                if (*src == ']')
                    break;
                if (*src == 0)
                    break;
                src++;
                n++;
            }
            dst--;
        } else if (*src == '(') {
            while (1) {
                if (*src == ')')
                    break;
                if (*src == 0)
                    break;
                src++;
                n++;
            }
            dst--;
        } else if ((*src & 0xff) == 0xa3 && src[1] == (char)0xa8 && (n - ascii) % 2 == 0) {
            while (*src) {
                if ((*src & 0xff) == 0xa3 && src[1] == (char)0xa9 && (n - ascii) % 2 == 0) {
                    dst--;
                    src++;
                    n++;
                    break;
                }
                src++;
                n++;
            }
        } else if ((*src & 0xff) == 0xa3 && (n - ascii) % 2 == 0) {
            switch ((unsigned char)src[1]) {
            case 0xac:
                dst--;
                src++;
                n++;
                break;
            default:
                *dst = *src;
            }
        } else if ((*src & 0xff) == 0xa1 && (n - ascii) % 2 == 0) {
            switch ((unsigned char)src[1]) {
            case 0xa2: case 0xa4: case 0xaa: case 0xad: case 0xb0:
            case 0xb1: case 0xb6: case 0xb7: case 0xf0:
                dst--;
                src++;
                n++;
                break;
            default:
                *dst = *src;
            }
        } else if ((*src & 0xff) == 0xa2 && (n - ascii) % 2 == 0) {
            switch ((unsigned char)src[1]) {
            case 0xd9: case 0xda: case 0xdb: case 0xdc: case 0xdd:
            case 0xde: case 0xdf: case 0xe0: case 0xf1: case 0xf2:
            case 0xf3: case 0xf4: case 0xf5:
                dst--;
                src++;
                n++;
                break;
            default:
                *dst = *src;
            }
        } else if ((*src & 0xff) == 0xa6 && (n - ascii) % 2 == 0) {
            switch ((unsigned char)src[1]) {
            case 0xb6: case 0xc1: case 0xc2: case 0xc3: case 0xc4:
            case 0xc5: case 0xcc: case 0xd0: case 0xd1: case 0xd2:
                dst--;
                src++;
                n++;
                break;
            default:
                *dst = *src;
            }
        } else if ((*src & 0xff) == 0xa7 && (n - ascii) % 2 == 0) {
            switch ((unsigned char)src[1]) {
            case 0xdd:
                dst--;
                src++;
                n++;
                break;
            default:
                *dst = *src;
            }
        } else if (*src == 8 && src[3] == 8) {
            src++;
            n++;
            switch ((unsigned char)*src) {
            case 0x82:
                switch ((unsigned char)src[1]) {
                case 0xa0:
                case 0xa1:
                case 0xbb:
                    dst--;
                src += 2;
                n += 2;
                    break;
                default:
                *dst = *src;
                dst++;
                *dst = src[1];
                src += 2;
                n += 2;
                }
                break;
            case 0x86:
                switch ((unsigned char)src[1]) {
                case 0x8c:
                case 0xa5:
                case 0xa7:
                case 0xa8:
                case 0xaa:
                case 0xad:
                case 0xb1:
                case 0xb2:
                    dst--;
                src += 2;
                n += 2;
                    break;
                default:
                *dst = *src;
                dst++;
                *dst = src[1];
                src += 2;
                n += 2;
                }
                break;
            default:
                *dst = *src;
                dst++;
                *dst = src[1];
                src += 2;
                n += 2;
            }
        } else {
            *dst = *src;
        }
        dst++;
        src++;
        n++;
    }
}

/* A 32-bit value, the lowest byte first; *value has to be 0. */
/* Residual, 2 lines: the operand order of one addu. */
static void LmceReadLong(const char *data, unsigned int *pos, unsigned int *value)
{
    int i;
    unsigned char b;

    for (i = 0; i < 4; i++) {
        b = LmceReadByte(data, pos);
        *value |= b << (i * 8);
    }
}

unsigned int Lmce_GetVersIndexFromSortIndex(unsigned int sort)
{
    if (sort == -1)
        return -1;
    return LmceGetEntryIndex(sort);
}

/* strcmp of the two converted words; -2 on failure. */
long Lmce_CompareWord(const char *a, const char *b)
{
    int len1;
    int len2;
    char *s1;
    char *s2;
    int ret;

    if (a == 0 || b == 0)
        return -2;
    len2 = strlen(b);
    len1 = strlen(a);
    s1 = malloc(len1 + 1);
    if (s1 == 0)
        return -2;
    memset(s1, 0, len1 + 1);
    Lmce_ConvertString(s1, a);
    s2 = malloc(len2 + 1);
    if (s2 == 0) {
        free(s1);
        return -2;
    }
    memset(s2, 0, len2 + 1);
    Lmce_ConvertString(s2, b);
    ret = strcmp(s1, s2);
    free(s1);
    free(s2);
    return ret;
}
