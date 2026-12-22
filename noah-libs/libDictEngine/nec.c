/*
 * nec.c: NEC_*, the English-Chinese dictionary (新英汉, NewNec.bin with
 * NecSpd.bin; newecdic). NewNec.bin: a 0x40-byte header, then 0x84 bytes of
 * dictionary header (struct NecDict); its offsets count from 0x40. Entries,
 * examples and attributes are a 16-bit length and a bit stream of two
 * alternating byte tables (unzip_mixedstring; the byte 2 switches). Entries
 * count from 1; after the NEC_GetEntryCount() sorted ones come the duplicated
 * ones. NecSpd.bin has the same headwords as plain text, for speed. Names of
 * variables, parameters and fields are ours.
 */
#include "engine.h"

/* The open dictionary (0x99 bytes, packed); head is read from the file. */
struct NecDict {
    unsigned char inited;       /* +0x00 */
    FILE *fp;                   /* +0x01 NewNec.bin */
    FILE *fp2;                  /* +0x05 NecSpd.bin */
    unsigned char head1[0x1d];  /* +0x09 */
    unsigned char count[3];     /* +0x26 number of entries */
    unsigned char head2[0x23];
    unsigned char part[7][3];   /* +0x4c offsets of parts 0 to 6 (24 bits) */
    unsigned int part7[11];     /* +0x61 offsets of parts 7 to 17 */
    unsigned char *table1;      /* +0x8d */
    unsigned short size1;
    unsigned char *table2;      /* +0x93 */
    unsigned short size2;
} __attribute__((packed));

/* The parts whose offsets the dictionary header has. */
enum {
    PART_INDEX = 0,             /* entry offsets */
    PART_DUPLICATED = 1,        /* those of the duplicated entries, up to 2 */
    PART_ENTRY = 7,
    PART_PHRASE = 8,
    PART_DERIVATIVE = 9,
    PART_WORDROOT = 10,
    PART_COMPOUND = 11,
    PART_SYNONYM = 12,          /* and antonyms */
    PART_WORDBUILDING = 13,
    PART_DISCRIMINATION = 14,
    PART_CLASSIFICATION = 15,
    PART_EXAMPLE = 16
};

/* The 0x84 bytes at 0x40 of NecSpd.bin. */
struct NecSpdHead {
    unsigned char head1[0x20];
    unsigned char index[3];     /* +0x20 the offsets of the words */
    unsigned char head2[2];
    unsigned char data[3];      /* +0x25 what they count from */
    unsigned char head3[0x5c];
};

/* An offset that not every entry has. */
struct NecAttr {
    unsigned char has;
    unsigned int off;
} __attribute__((packed));

/* What NEC_GetEntryByIndex fills (0xf0d bytes). */
struct NecEntry {
    char head[0x50];
    unsigned char hasLevel;             /* +0x50 */
    unsigned short level;       /* +0x51 7 bits, in the high byte from bit 1 on */
    struct NecAttr attr[10];    /* +0x53 */
    char phonetic[0x3c];        /* +0x85 */
    char text[0xe10];           /* +0xc1 */
    char head2[0x3c];           /* +0xed1 the second text (name is a guess) */
} __attribute__((packed));

/* A record of NEC_GetWordlistByIndex. */
struct NecWord {
    unsigned int index;
    char word[0xff];
} __attribute__((packed));

static struct NecDict *s_nec;

static int NecIsInited(void);
static unsigned int NecGetDuplicatedCount(void);
unsigned int NEC_GetDuplicatedEntryCount(void);
static unsigned int NecGetSubLibAddr(unsigned int part);
int NEC_GetExample(unsigned int offset, unsigned int n, unsigned int size, char *buf);
static int NecGetAttribute(unsigned int part, unsigned int offset, unsigned int size, char *buf);
int NEC_GetClassification(unsigned int offset, unsigned int size, char *buf);
int NEC_GetDiscrimination(unsigned int offset, unsigned int size, char *buf);
static int NecGetWordIndexAttribute(unsigned int part, unsigned int size, char *buf, unsigned int offset,
                                    unsigned char *attr);
int NEC_GetWordBuildingAttr(unsigned int offset, unsigned int size, char *buf, unsigned char *attr);
int NEC_GetAntonymAttr(unsigned int offset, unsigned char *attr);
int NEC_GetSynonymAttr(unsigned int offset, unsigned char *attr);
int NEC_GetCompoundAttr(unsigned int offset, unsigned char *attr);
int NEC_GetWordrootAttr(unsigned int offset, unsigned char *attr);
int NEC_GetDerivativeAttr(unsigned int offset, unsigned char *attr);
int NEC_GetPhraseAttr(unsigned int offset, unsigned char *attr);
static int NecGotoEntry(unsigned int off);
static unsigned int NecGetEntryOffset(unsigned int index, unsigned int count);
unsigned char NEC_GetExampleCount(unsigned int offset);
unsigned int NEC_GetEntryCount(void);
static size_t NecGetDataSize(void);
static long NecGetDataPos(void);
unsigned int NEC_GetDuplicatedHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
int NEC_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
int NEC_GetWordlistByIndex(unsigned int index, unsigned int before, unsigned int after, unsigned int max,
                           struct NecWord *list);
static unsigned int NecReadAttr(unsigned char *data, unsigned int *bitpos, unsigned int flagsize, unsigned char *flag,
                       unsigned int size, void *value);
static unsigned int NecGetEntry(unsigned int index, unsigned int count, struct NecEntry *entry);
unsigned char NEC_GetDuplicatedEntryByIndex(unsigned int index, struct NecEntry *entry);
int NEC_GetEntryByIndex(unsigned int index, struct NecEntry *entry);
unsigned int NEC_GetEntryIndexByHeadword(const char *word, int nearest);
unsigned int NEC_FuzzySearchIndex(struct FuzzySearchContext *ctx, int back, unsigned int size, char *buf);
int NEC_DictFinal(void);
int NEC_DictInit(const char *file, const char *spdFile);

int NEC_GetPhraseAttr(unsigned int offset, unsigned char *attr)
{
    return NecGetWordIndexAttribute(PART_PHRASE, 0, 0, offset, attr);
}

unsigned int NEC_GetEntryCount(void)
{
    unsigned int n = 0;

    if (s_nec)
        memcpy(&n, s_nec->count, 3);
    return n;
}

unsigned char NEC_GetExampleCount(unsigned int offset)
{
    unsigned char num = 0;
    unsigned int base;
    FILE *fp;
    int r;

    if (!NecIsInited())
        return 0;
    fp = s_nec->fp;
    base = NecGetSubLibAddr(PART_EXAMPLE);
    if (base == -1) {
        puts("NEC_GetExampleCount:GetSubLibAddr returns UINT_MAX");
        return 0;
    }
    if (fseek(fp, base + offset, SEEK_SET)) {
        perror("NEC_GetExampleCount:fseek");
        return 0;
    }
    r = fread(&num, 1, 1, fp);
    if (r != 1) {
        printf("NEC_GetExampleCount:fread returns %d, should be %d\n", r, 1);
        return 0;
    }
    return num;
}

/* Returns 0 or an error number. Vendor quirks: the files are not closed on
   some failures (fp if NecSpd.bin is missing, both without memory, fp2 if the
   header cannot be read), and without
   memory for a table LoadHfmCodeTable (decode.c) reads to address 0. */
int NEC_DictInit(const char *file, const char *spdFile)
{
    FILE *fp;
    FILE *fp2;
    int n;

    if (s_nec)
        return s_nec->inited ? 0 : 2;
    fp = fopen(file, "rb");
    if (fp == 0) {
        puts("=========New En-Ch DictEngine========");
        printf("NEC_DictInit:file open error:%s.\n", file);
        return 3;
    }
    fp2 = fopen(spdFile, "rb");
    if (fp2 == 0) {
        puts("=========New En-Ch DictEngine========");
        printf("NEC_DictInit:file open error:%s.\n", spdFile);
        return 3;
    }
    s_nec = malloc(sizeof(*s_nec));
    if (s_nec == 0) {
        puts("NEC_DictInit:out of memory");
        return 1;
    }
    memset(s_nec, 0, sizeof(*s_nec));
    s_nec->fp = fp;
    s_nec->fp2 = fp2;
    if (fseek(fp, 0x40, SEEK_SET)) {
        fclose(s_nec->fp);
        free(s_nec);
        s_nec = 0;
        perror("NEC_DictInit");
        return 4;
    }
    n = fread(s_nec->head1, 0x84, 1, fp);
    if (n != 1) {
        fclose(s_nec->fp);
        free(s_nec);
        s_nec = 0;
        printf("NEC_DictInit:fread returns %d, should be %d\n", n, 1);
        return 5;
    }
    if (!LoadHfmCodeTable(fp, 0x60, (struct HfmCode **)&s_nec->table1, &s_nec->size1)) {
        fclose(s_nec->fp);
        fclose(s_nec->fp2);
        free(s_nec->table1);
        free(s_nec);
        s_nec = 0;
        return 6;
    }
    if (!LoadHfmCodeTable(fp, 0x65, (struct HfmCode **)&s_nec->table2, &s_nec->size2)) {
        fclose(s_nec->fp);
        fclose(s_nec->fp2);
        free(s_nec->table1);
        free(s_nec->table2);
        free(s_nec);
        s_nec = 0;
        return 6;
    }
    s_nec->inited = 1;
    return 0;
}

/* From NecSpd.bin. Returns the length of the word, 0 on failure. Vendor
   quirk: a word of size bytes or more is not terminated in buf, and the length
   is then taken past its end. */
/* Residual, 2 lines: the operand order of one beq. */
int NEC_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf)
{
    unsigned int base;
    unsigned int data;
    unsigned int off;
    struct NecSpdHead head;
    FILE *fp;
    unsigned int end;
    unsigned int n;
    int r;

    if (size == 0 || buf == 0 || index == 0)
        return 0;
    off = 0;
    data = 0;
    base = 0;
    if (index > NEC_GetEntryCount())
        return 0;
    if (s_nec == 0 || !s_nec->inited)
        return 0;
    fp = s_nec->fp2;
    if (fp == 0)
        return 0;
    memset(&head, 0, sizeof(head));
    if (fseek(fp, 0x40, SEEK_SET)) {
        perror("NEC_GetHeadwordByIndex");
        return 0;
    }
    r = fread(&head, sizeof(head), 1, fp);
    if (r != 1) {
        printf("NEC_GetHeadwordByIndex: fread returns %d, should be %d\n", r, 1);
        return 0;
    }
    memcpy(&base, head.index, 3);
    memcpy(&data, head.data, 3);
    base += 0x40;
    data += 0x40;
    if (fseek(fp, base + (index - 1) * 3, SEEK_SET)) {
        perror("NEC_GetHeadwordByIndex");
        return 0;
    }
    r = fread(&off, 1, 3, fp);
    if (r != 3) {
        printf("NEC_GetHeadwordByIndex: fread returns %d, should be %d\n", r, 3);
        return 0;
    }
    if (fseek(fp, 0, SEEK_END)) {
        perror("NEC_GetHeadwordByIndex");
        return 0;
    }
    end = ftell(fp);
    if (fseek(fp, data + off, SEEK_SET)) {
        perror("NEC_GetHeadwordByIndex");
        return 0;
    }
    if (size > end - (data + off))
        size = end - (data + off);
    n = fread(buf, 1, size, fp);
    if (n != size) {
        printf("NEC_GetHeadwordByIndex: fread returns %d, should be %d\n", n, size);
        return 0;
    }
    return strlen(buf);
}

/* Returns not 0, 0 on failure. */
int NEC_GetEntryByIndex(unsigned int index, struct NecEntry *entry)
{
    int ret;

    ret = NecGetEntry(index, NEC_GetEntryCount(), entry);
    if (ret == 0)
        return 0;
    return ret;
}

static int NecIsInited(void)
{
    if (s_nec == 0)
        return 0;
    return s_nec->inited != 0;
}

static unsigned int NecGetEntry(unsigned int index, unsigned int count, struct NecEntry *entry)
{
    unsigned int bitpos = 0;
    unsigned int off;
    long pos;
    int size;
    int n;
    unsigned char *data;
    int ret;

    if (!NecIsInited())
        return 0;
    off = NecGetEntryOffset(index, count);
    if (off == -1)
        return 0;
    if (NecGotoEntry(off) == 0)
        return 0;
    pos = NecGetDataPos();
    size = NecGetDataSize();
    if (fseek(s_nec->fp, pos + 2, SEEK_SET)) {
        perror("NEC_GetEntryByIndex");
        return 0;
    }
    data = malloc(size);
    if (data == 0) {
        puts("NEC_GetEntryByIndex:out of memory");
        return 0;
    }
    n = fread(data, 1, size, s_nec->fp);
    if (n != size) {
        free(data);
        printf("NEC_GetEntryByIndex:fread returns %d, should be %d.\n", n, size);
        return 0;
    }
    memset(entry, 0, sizeof(*entry));
    ret = 0;
    if (unzip_mixedstring(s_nec->table1, s_nec->table2, 2, data, &bitpos, '\t', 0x50, entry->head) == 0)
        goto out;
    unzip_mixedstring(s_nec->table1, s_nec->table2, 2, data, &bitpos, '\t', 0x3c, entry->head2);
    if (unzip_bits(data, &bitpos, 1, 1, &entry->hasLevel) == 0)
        goto out;
    if (entry->hasLevel) {
        if (unzip_bits(data, &bitpos, 7, 2, &entry->level) == 0)
            goto out;
        entry->level = entry->level << 9;
    }
    if (NecReadAttr(data, &bitpos, 1, &entry->attr[0].has, 4, &entry->attr[0].off) == 0)
        goto out;
    if (NecReadAttr(data, &bitpos, 1, &entry->attr[1].has, 4, &entry->attr[1].off) == 0)
        goto out;
    if (NecReadAttr(data, &bitpos, 1, &entry->attr[2].has, 4, &entry->attr[2].off) == 0)
        goto out;
    if (NecReadAttr(data, &bitpos, 1, &entry->attr[3].has, 4, &entry->attr[3].off) == 0)
        goto out;
    if (NecReadAttr(data, &bitpos, 1, &entry->attr[4].has, 4, &entry->attr[4].off) == 0)
        goto out;
    if (NecReadAttr(data, &bitpos, 1, &entry->attr[5].has, 4, &entry->attr[5].off) == 0)
        goto out;
    if (NecReadAttr(data, &bitpos, 1, &entry->attr[6].has, 4, &entry->attr[6].off) == 0)
        goto out;
    if (NecReadAttr(data, &bitpos, 1, &entry->attr[7].has, 4, &entry->attr[7].off) == 0)
        goto out;
    if (NecReadAttr(data, &bitpos, 1, &entry->attr[8].has, 4, &entry->attr[8].off) == 0)
        goto out;
    if (NecReadAttr(data, &bitpos, 1, &entry->attr[9].has, 4, &entry->attr[9].off) == 0)
        goto out;
    if (unzip_mixedstring(s_nec->table1, s_nec->table2, 2, data, &bitpos, '\t', 0x3c, entry->phonetic) == 0)
        goto out;
    ret = unzip_mixedstring(s_nec->table1, s_nec->table2, 2, data, &bitpos, '\n', 0xe10, entry->text);
out:
    free(data);
    return ret;
}

/* Returns 0 (also if no dictionary is open), 2 (not usable) or 7 (fclose
   failed). */
int NEC_DictFinal(void)
{
    if (s_nec == 0)
        return 0;
    if (!s_nec->inited)
        return 2;
    if (fclose(s_nec->fp)) {
        if (s_nec->table1) {
            free(s_nec->table1);
            s_nec->table1 = 0;
        }
        if (s_nec->table2) {
            free(s_nec->table2);
            s_nec->table2 = 0;
        }
        free(s_nec);
        s_nec = 0;
        perror("NEC_DictFinal:fclose(fp)");
        return 7;
    }
    if (fclose(s_nec->fp2)) {
        if (s_nec->table1) {
            free(s_nec->table1);
            s_nec->table1 = 0;
        }
        if (s_nec->table2) {
            free(s_nec->table2);
            s_nec->table2 = 0;
        }
        free(s_nec);
        s_nec = 0;
        perror("NEC_DictFinal:fclose(fp2)");
        return 7;
    }
    if (s_nec->table1) {
        free(s_nec->table1);
        s_nec->table1 = 0;
    }
    if (s_nec->table2) {
        free(s_nec->table2);
        s_nec->table2 = 0;
    }
    free(s_nec);
    s_nec = 0;
    return 0;
}

/* Binary search; of equal words the first. -1 if word is not there, with
   nearest == 1 the place after it. */
unsigned int NEC_GetEntryIndexByHeadword(const char *word, int nearest)
{
    unsigned int lo;
    unsigned int hi;
    unsigned int count;
    unsigned int mid;
    unsigned int found;
    unsigned int option;
    int r;

    if (word == 0)
        return -1;
    {
    char head[0xff] = "";

    if (*word == 0)
        return -1;
    count = NEC_GetEntryCount();
    lo = 1;
    hi = count;
    mid = 0;
    r = 0;
    while (lo <= hi) {
        mid = (lo + hi) >> 1;
        memset(head, 0, sizeof(head));
        if (NEC_GetHeadwordByIndex(mid, sizeof(head), head) == -1)
            return -1;
        option = GetSortHeadWordOption();
        SetSortHeadWordOption(4);
        r = WordCmp(word, head);
        SetSortHeadWordOption(option);
        if (r == 0) {
            found = 0;
            for (hi = mid; hi != 0; hi--) {
                if (NEC_GetHeadwordByIndex(hi, sizeof(head), head) == 0)
                    break;
                option = GetSortHeadWordOption();
                SetSortHeadWordOption(4);
                r = WordCmp(word, head);
                SetSortHeadWordOption(option);
                if (r != 0)
                    break;
                found = hi;
            }
            if (found)
                mid = found;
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
    if (r < 0)
        return mid;
    if (mid != count)
        mid++;
    return mid;
    }
}

/* The words of the entries from index - before (at least 1) to index + after;
   list has place for max. Returns their number, 0 on failure. */
int NEC_GetWordlistByIndex(unsigned int index, unsigned int before, unsigned int after, unsigned int max,
                           struct NecWord *list)
{
    unsigned int first;
    unsigned int i;
    int n;
    int r;

    if (!NecIsInited() || list == 0 || max == 0)
        return 0;
    if (before + 1 + after > max)
        return 0;
    first = index - before;
    if (first == 0)
        first = 1;
    memset(list, 0, max * sizeof(*list));
    n = 0;
    for (i = first; i < index + 1 + after; i++) {
        r = NEC_GetHeadwordByIndex(i, 0x50, list[n].word);
        list[n].index = i;
        if (r == 0)
            break;
        n++;
    }
    return n;
}

unsigned char NEC_GetDuplicatedEntryByIndex(unsigned int index, struct NecEntry *entry)
{
    return NecGetEntry(index, NEC_GetEntryCount() + NecGetDuplicatedCount(), entry);
}

/* The next (back: previous) match of ctx; buf gets its headword (without its
   end) if it fits. Returns its index, -1 if there is none. */
/* Residual, 45 lines: the vendor has separate branches for i + 1 and i - 1,
   this adds 1 or -1; the branch targets follow from that. Checked: 31 of 34
   branch directions run in the harness, identical; not run: the
   end of the dictionary, a word longer than size when the highest index does
   not change, and the first match on the way back. */
unsigned int NEC_FuzzySearchIndex(struct FuzzySearchContext *ctx, int back, unsigned int size, char *buf)
{
    unsigned int index;
    unsigned int i;
    unsigned int len;
    unsigned int option;
    char word[0xff];
    char head[0xff];

    if (ctx == 0 || buf == 0)
        return -1;
    if (ctx->total == 0) {
        index = NEC_GetEntryIndexByHeadword(ctx->prefix, 1);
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
        if (NEC_GetHeadwordByIndex(i, sizeof(head), head) == 0)
            return -1;
        memset(word, 0, sizeof(word));
        memcpy(word, head, sizeof(word));
        option = GetSortHeadWordOption();
        SetSortHeadWordOption(4);
        PreprocHeadword(word);
        SetSortHeadWordOption(option);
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

int NEC_GetDerivativeAttr(unsigned int offset, unsigned char *attr)
{
    return NecGetWordIndexAttribute(PART_DERIVATIVE, 0, 0, offset, attr);
}

static long NecGetDataPos(void)
{
    if (!NecIsInited())
        return -1;
    return ftell(s_nec->fp);
}

/* The offset of entry index (from 1 to count) in PART_ENTRY, -1 on failure. */
static unsigned int NecGetEntryOffset(unsigned int index, unsigned int count)
{
    unsigned int off = 0;
    unsigned int base;
    FILE *fp;

    if (!NecIsInited() || index == 0 || index > count)
        return -1;
    base = NecGetSubLibAddr(PART_INDEX);
    fp = s_nec->fp;
    index--;
    if (fseek(fp, base + index * 3, SEEK_SET)) {
        puts("GetEntryOffsetByIndex:fseek failed");
        return -1;
    }
    if (fread(&off, 1, 3, fp) != 3) {
        puts("GetEntryOffsetByIndex:fread failed");
        return -1;
    }
    return off;
}

/* index: from 1 on, the duplicated entries are after the others. Returns not
   0, 0 on failure. */
unsigned int NEC_GetDuplicatedHeadwordByIndex(unsigned int index, unsigned int size, char *buf)
{
    unsigned int bitpos = 0;
    unsigned int off;
    long pos;
    int size2;
    int n;
    unsigned char *data;
    int ret;

    if (!NecIsInited())
        return 0;
    off = NecGetEntryOffset(index, NEC_GetEntryCount() + NecGetDuplicatedCount());
    if (off == -1)
        return 0;
    if (NecGotoEntry(off) == 0)
        return 0;
    pos = NecGetDataPos();
    size2 = NecGetDataSize();
    if (fseek(s_nec->fp, pos + 2, SEEK_SET)) {
        perror("NEC_GetEntryByIndex");
        return 0;
    }
    data = malloc(size2);
    if (data == 0) {
        puts("NEC_GetEntryByIndex:out of memory");
        return 0;
    }
    n = fread(data, 1, size2, s_nec->fp);
    if (n != size2) {
        free(data);
        printf("NEC_GetEntryByIndex:fread returns %d, should be %d.\n", n, size2);
        return 0;
    }
    memset(buf, 0, size);
    ret = unzip_mixedstring(s_nec->table1, s_nec->table2, 2, data, &bitpos, '\t', size, buf);
    free(data);
    if (ret == 0)
        return 0;
    return ret;
}

/* Goes to an entry; returns 1, 0 on failure. */
static int NecGotoEntry(unsigned int off)
{
    FILE *fp;

    if (!NecIsInited())
        return 0;
    fp = s_nec->fp;
    if (fseek(fp, NecGetSubLibAddr(PART_ENTRY) + off, SEEK_SET)) {
        puts("GotoEntry:fseek failed");
        return 0;
    }
    return 1;
}

/* A bit and, if it is set, a 24-bit value, the highest byte first. */
static unsigned int NecReadAttr(unsigned char *data, unsigned int *bitpos, unsigned int flagsize, unsigned char *flag,
                       unsigned int size, void *value)
{
    int ret;

    ret = unzip_bits(data, bitpos, 1, flagsize, flag);
    if (ret == 0)
        return 0;
    if (*flag) {
        ret = unzip_bits(data, bitpos, 24, size, value);
        ReverseBytes(size, value, 3);
        if (ret == 0)
            return 0;
    }
    return ret;
}

/* The length of the entry at the file position, which does not change; -1 on
   failure. */
static size_t NecGetDataSize(void)
{
    FILE *fp;
    unsigned char size[2];
    long pos;

    if (!NecIsInited())
        return -1;
    fp = s_nec->fp;
    pos = ftell(fp);
    fread(size, 1, 2, fp);
    if (fseek(fp, pos, SEEK_SET)) {
        puts("GetCurrentEntryLen:fseek failed.");
        return -1;
    }
    return size[0] + (size[1] << 8);
}

int NEC_GetWordrootAttr(unsigned int offset, unsigned char *attr)
{
    return NecGetWordIndexAttribute(PART_WORDROOT, 0, 0, offset, attr);
}

int NEC_GetDiscrimination(unsigned int offset, unsigned int size, char *buf)
{
    return NecGetAttribute(PART_DISCRIMINATION, offset, size, buf);
}

int NEC_GetClassification(unsigned int offset, unsigned int size, char *buf)
{
    return NecGetAttribute(PART_CLASSIFICATION, offset, size, buf);
}

/* The file position of a part, -1 if not open. */
static unsigned int NecGetSubLibAddr(unsigned int part)
{
    unsigned int addr = 0;

    if (!NecIsInited()) {
        printf("GetSubLibAddr:EnsureDictInited failed.");
        return -1;
    }
    if (part < 7)
        memcpy(&addr, (char *)s_nec->part + part * 3, 3);
    else
        memcpy(&addr, (char *)s_nec->part7 + (part - 7) * 4, 4);
    return addr + 0x40;
}

int NEC_GetCompoundAttr(unsigned int offset, unsigned char *attr)
{
    return NecGetWordIndexAttribute(PART_COMPOUND, 0, 0, offset, attr);
}

unsigned int NEC_GetDuplicatedEntryCount(void)
{
    return NecGetDuplicatedCount();
}

int NEC_GetSynonymAttr(unsigned int offset, unsigned char *attr)
{
    return NecGetWordIndexAttribute(PART_SYNONYM, 0, 0, offset, attr);
}

int NEC_GetAntonymAttr(unsigned int offset, unsigned char *attr)
{
    return NecGetWordIndexAttribute(PART_SYNONYM, 0, 0, offset, attr);
}

/* The entry indexes at offset of a part: attr gets their number (one byte)
   and as many 32-bit values, of which it sets only the low three bytes. For
   PART_WORDBUILDING buf gets the size bytes after them. Returns 1, 0 on
   failure. */
static int NecGetWordIndexAttribute(unsigned int part, unsigned int size, char *buf, unsigned int offset,
                                    unsigned char *attr)
{
    unsigned char num;
    unsigned char i;
    int base;
    FILE *fp;
    int r;

    if (s_nec == 0)
        return 0;
    fp = s_nec->fp;
    base = NecGetSubLibAddr(part);
    if (base == -1)
        return 0;
    if (fseek(fp, base + offset, SEEK_SET)) {
        perror("GetWordIndexAttribute");
        return 0;
    }
    r = fread(&num, 1, 1, fp);
    if (r != 1) {
        printf("GetWordIndexAttribute:fread returns %d, should be %d\n", r, 1);
        return 0;
    }
    for (i = 0; i < num; i++) {
        r = fread(attr + 1 + i * 4, 3, 1, fp);
        if (r != 1) {
            printf("GetWordIndexAttribute:fread returns %d, should be %d\n", r, 1);
            return 0;
        }
    }
    attr[0] = num;
    if (part == PART_WORDBUILDING) {
        if (size == 0 || buf == 0)
            return 0;
        return fread(buf, 1, size, fp) != 0;
    }
    return 1;
}

int NEC_GetWordBuildingAttr(unsigned int offset, unsigned int size, char *buf, unsigned char *attr)
{
    return NecGetWordIndexAttribute(PART_WORDBUILDING, size, buf, offset, attr);
}

/* Vendor quirk: the high bytes of first and end are not set, so the count
   depends on what the stack has there. (In NewNec.bin part 2 is absent, its
   offset is 0xffffff: there are no duplicated entries, the count is wrong in
   any case.) */
static unsigned int NecGetDuplicatedCount(void)
{
    int first;
    int end;

    if (!NecIsInited())
        return 0;
    memcpy(&first, s_nec->part[1], 3);
    memcpy(&end, s_nec->part[2], 3);
    return (unsigned int)(end - first) / 3;
}

/* The text at offset of a part. Returns its length, 0 on failure. */
static int NecGetAttribute(unsigned int part, unsigned int offset, unsigned int size, char *buf)
{
    unsigned short len;
    unsigned int bitpos;
    int base;
    unsigned char *data;
    FILE *fp;
    int r;

    if (s_nec == 0)
        return 0;
    len = 0;
    bitpos = 0;
    fp = s_nec->fp;
    base = NecGetSubLibAddr(part);
    if (base == -1) {
        puts("GetAttribute:GetSubLibAddr returns UINT_MAX");
        return 0;
    }
    if (fseek(fp, base + offset, SEEK_SET)) {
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
    r = unzip_mixedstring(s_nec->table1, s_nec->table2, 2, data, &bitpos, '\n', size, buf);
    free(data);
    if (r == 0)
        return 0;
    return strlen(buf);
}

/* Example n (from 1 on) of the group at offset. Returns its length, 0 on
   failure. */
/* Residual, 2 lines: the operand order of one addu. */
int NEC_GetExample(unsigned int offset, unsigned int n, unsigned int size, char *buf)
{
    unsigned char num = 0;
    unsigned int addr = 0;
    unsigned short len = 0;
    unsigned int bitpos = 0;
    int base;
    unsigned char *data;
    FILE *fp;
    int r;

    if (!NecIsInited())
        return 0;
    if (n == 0) {
        printf("GetGrpIndexedContent:invalid argument dwGroupIndex(%d)\n", n);
        return 0;
    }
    memset(buf, 0, size);
    fp = s_nec->fp;
    base = NecGetSubLibAddr(PART_EXAMPLE);
    if (base == -1) {
        puts("GetGrpIndexedContent:GetSubLibAddr returns UINT_MAX");
        return 0;
    }
    if (fseek(fp, base + offset, SEEK_SET)) {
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
    if (fseek(fp, (n - 1) * 3, SEEK_CUR)) {
        perror("GetGrpIndexedContent");
        return 0;
    }
    r = fread(&addr, 1, 3, fp);
    if (r != 3) {
        printf("GetGrpIndexedContent:fread returns %d, should be %d\n", r, 3);
        return 0;
    }
    addr += base;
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
    r = unzip_mixedstring(s_nec->table1, s_nec->table2, 2, data, &bitpos, '\n', size, buf);
    free(data);
    if (r == 0)
        return 0;
    return strlen(buf);
}
