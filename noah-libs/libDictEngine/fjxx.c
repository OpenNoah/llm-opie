/*
 * fjxx.c: FJXX_*, the graded word lists (分级学习, GradeLearn.bin; used by
 * znbdc). File: a 0x40-byte header, then 0x80 bytes of dictionary header
 * (struct FjxxDict); its offsets count from 0x40. Grade 0 is the whole
 * dictionary, grades 1 to 24 are lists of 16-bit entry numbers (from 1 on).
 * An entry is a 16-bit length and a bit stream of byte codes (unzip_*).
 * Nearly the same as grade.c. Names of variables, parameters and fields are
 * ours.
 */
#include "engine.h"

/* The open dictionary (0x91 bytes, packed); head is read from the file. */
struct FjxxDict {
    unsigned char inited;       /* +0x00 */
    FILE *fp;                   /* +0x01 */
    unsigned char head1[0x1d];  /* +0x05 */
    unsigned char count[3];     /* +0x22 number of entries */
    unsigned char table1Off[3]; /* +0x25 */
    unsigned short table1Size;  /* +0x28 */
    unsigned char table2Off[3]; /* +0x2a */
    unsigned short table2Size;  /* +0x2d */
    unsigned char head2[0x19];
    unsigned char part[7][3];   /* +0x48 offsets of parts 0 to 6 (24 bits) */
    unsigned int part7[2];      /* +0x5d offsets of parts 7 and 8 */
    unsigned char head3[0x20];
    unsigned char *table1;      /* +0x85 */
    unsigned short size1;
    unsigned char *table2;      /* +0x8b */
    unsigned short size2;
} __attribute__((packed));

/* What FJXX_GetEntryByIndex fills (0x3fe bytes). */
struct FjxxEntry {
    char word[0xff];
    char pinyin[0xff];          /* the second and third text (their use: */
    char text[0x200];           /* names are guesses) */
};

/* A record of FJXX_GetWordlistByIndex. */
struct FjxxWord {
    unsigned short index;
    char word[0xff];
} __attribute__((packed));

static struct FjxxDict *s_fjxx;

static int FjxxIsInited(void);
static int FjxxSeekEntry(unsigned int off);
unsigned int FJXX_FuzzySearchIndex(unsigned int grade, struct FuzzySearchContext *ctx, int back, unsigned int size,
                                   char *buf);
int GrdIndexToMainIndex(int grade, unsigned short index, unsigned short *entry);
unsigned int FJXX_GetEntryIndexByHeadword(unsigned int grade, const char *word, int nearest);
static unsigned int FjxxGetEntryOffset(unsigned int index);
unsigned int FJXX_GetLMECIndexByIndex(unsigned int grade, unsigned int index);
static long FjxxGetDataPos(void);
unsigned int FJXX_GetEntryCount(unsigned int grade);
int FJXX_GetWordlistByIndex(unsigned int grade, int index, int before, int after, unsigned int max,
                            struct FjxxWord *list);
int FJXX_DictInit(const char *file);
static int FjxxGetMainIndex(unsigned int grade, unsigned short index, unsigned short *entry);
int FJXX_GetHeadwordByIndex(unsigned int grade, unsigned int index, unsigned int size, char *buf);
static size_t FjxxGetDataSize(void);
int FJXX_DictFinal(void);
static unsigned int FjxxGetSubLibAddr(unsigned int part);
int FJXX_GetEntryByIndex(unsigned int grade, unsigned short index, struct FjxxEntry *entry);

/* Returns 1, 0 on failure. Vendor quirks: fp is not closed if there is no
   memory; if the second table cannot be read, the first is not freed. */
int FJXX_DictInit(const char *file)
{
    FILE *fp;
    unsigned int off = 0;
    unsigned int size = 0;
    short n;

    if (s_fjxx)
        return s_fjxx->inited != 0;
    fp = fopen(file, "rb");
    if (fp == 0) {
        printf("FJXX_DictInit:file open error:%s.\n", file);
        return 0;
    }
    s_fjxx = malloc(sizeof(*s_fjxx));
    if (s_fjxx == 0) {
        puts("FJXX_DictInit:out of memory");
        return 0;
    }
    memset(s_fjxx, 0, sizeof(*s_fjxx));
    s_fjxx->fp = fp;
    if (fseek(fp, 0x40, SEEK_SET)) {
        fclose(s_fjxx->fp);
        free(s_fjxx);
        s_fjxx = 0;
        printf("FJXX_DictInit");
        return 0;
    }
    n = fread(s_fjxx->head1, 0x80, 1, fp);
    if (n != 1) {
        fclose(s_fjxx->fp);
        free(s_fjxx);
        s_fjxx = 0;
        printf("FJXX_DictInit:fread returns %d, should be %d\n", n, 1);
        return 0;
    }
    memcpy(&off, s_fjxx->table1Off, 3);
    memcpy(&size, &s_fjxx->table1Size, 2);
    off += 0x40;
    s_fjxx->table1 = malloc(size + 1);
    if (s_fjxx->table1 == 0) {
        puts("FJXX_DictInit:out of memory");
        return 0;
    }
    memset(s_fjxx->table1, 0, size + 1);
    if (SeedAndRead(s_fjxx->fp, off, size, 1, s_fjxx->table1)) {
        fclose(s_fjxx->fp);
        free(s_fjxx->table1);
        free(s_fjxx);
        s_fjxx = 0;
        printf("FJXX_DictInit:加载哈夫曼码表失败");
        return 0;
    }
    memcpy(&off, s_fjxx->table2Off, 3);
    memcpy(&size, &s_fjxx->table2Size, 2);
    off += 0x40;
    s_fjxx->table2 = malloc(size + 1);
    if (s_fjxx->table2 == 0) {
        puts("FJXX_DictInit:out of memory");
        return 0;
    }
    memset(s_fjxx->table2, 0, size + 1);
    if (SeedAndRead(s_fjxx->fp, off, size, 1, s_fjxx->table2)) {
        fclose(s_fjxx->fp);
        free(s_fjxx->table2);
        free(s_fjxx);
        s_fjxx = 0;
        printf("FJXX_DictInit:加载哈夫曼码表失败");
        return 0;
    }
    s_fjxx->inited = n;
    return 1;
}

static int FjxxIsInited(void)
{
    if (s_fjxx == 0)
        return 0;
    return s_fjxx->inited != 0;
}

unsigned int FJXX_GetEntryCount(unsigned int grade)
{
    int count = 0;
    int base = 0;
    int off = 0;
    int next = 0;

    if (!FjxxIsInited()) {
        puts("FJXX_GetEntryCount:EnsureDictInited returns FALSE.");
        return 0;
    }
    memcpy(&base, &s_fjxx->part7[1], 4);
    base += 0x40;
    if (grade == 0) {
        memcpy(&count, s_fjxx->count, 3);
    } else if (grade >= 1 && grade <= 23) {
        fseek(s_fjxx->fp, base + (grade - 1) * 3, SEEK_SET);
        fread(&off, 3, 1, s_fjxx->fp);
        fread(&next, 3, 1, s_fjxx->fp);
        count = (next - off) / 2 - 1;
    } else if (grade == 24) {
        fseek(s_fjxx->fp, base + 23 * 3, SEEK_SET);
        fread(&off, 3, 1, s_fjxx->fp);
        fseek(s_fjxx->fp, 0, SEEK_END);
        count = ((int)ftell(s_fjxx->fp) - base - off) / 2 - 1;
    }
    return count;
}

static long FjxxGetDataPos(void)
{
    if (!FjxxIsInited())
        return 1;
    return ftell(s_fjxx->fp) + 2;
}

/* Returns 1, 0 if the dictionary is not usable or fclose fails. */
int FJXX_DictFinal(void)
{
    if (s_fjxx == 0)
        return 1;
    if (!s_fjxx->inited)
        return 0;
    if (fclose(s_fjxx->fp)) {
        printf("FJXX_DictFinal:fclose");
        return 0;
    }
    free(s_fjxx->table1);
    free(s_fjxx->table2);
    free(s_fjxx);
    s_fjxx = 0;
    return 1;
}

/* Entry number index (from 1 on) of a grade (0 to 23 here). Returns 1, 0 on
   failure. */
/* Residual, 2 lines: the operand order of one addu. */
int GrdIndexToMainIndex(int grade, unsigned short index, unsigned short *entry)
{
    FILE *fp;
    unsigned int off;
    unsigned int base;
    size_t n;

    if (s_fjxx == 0)
        return 0;
    off = 0;
    fp = s_fjxx->fp;
    if (index == 0)
        return 0;
    base = FjxxGetSubLibAddr(8);
    if (fseek(fp, base + grade * 3, SEEK_SET)) {
        printf("GrdIndexToMainIndex");
        return 0;
    }
    n = fread(&off, 1, 3, fp);
    if (n != 3) {
        printf("GrdIndexToMainIndex: fread returns %lu, should be %d.\n", n, 3);
        return 0;
    }
    if (fseek(fp, base + (off + (index - 1) * 2), SEEK_SET)) {
        printf("GrdIndexToMainIndex");
        return 0;
    }
    *entry = 0;
    n = fread(entry, 1, 2, fp);
    if (n != 2) {
        printf("GrdIndexToMainIndex: fread returns %lu, should be %d.", n, 2);
        return 0;
    }
    return 1;
}

/* The length of the entry at the file position, which does not change. */
static size_t FjxxGetDataSize(void)
{
    FILE *fp;
    short size = 0;
    long pos;

    if (!FjxxIsInited())
        return -1;
    fp = s_fjxx->fp;
    pos = ftell(fp);
    fread(&size, 1, 2, fp);
    if (fseek(fp, pos, SEEK_SET)) {
        puts("fseek failed.");
        return -1;
    }
    return size;
}

/* The offset of an entry in part 7, -1 on failure. */
static unsigned int FjxxGetEntryOffset(unsigned int index)
{
    FILE *fp;
    unsigned int off = 0;
    unsigned int base;

    base = FjxxGetSubLibAddr(0);
    fp = s_fjxx->fp;
    index--;
    if (fseek(fp, base + index * 3, SEEK_SET)) {
        puts("fseek failed");
        return -1;
    }
    if (fread(&off, 1, 3, fp) != 3) {
        puts("fread failed");
        return -1;
    }
    return off;
}

/* The next (back: previous) match of ctx; buf (size + 1 bytes) gets its
   headword if it fits. Returns its index, -1 if there is none. Unlike in
   Lmce_FuzzySearchIndex, total goes down again on the way back. */
/* Residual, 39 lines: the vendor has separate branches for i + 1 and i - 1,
   this adds 1 or -1; the branch targets follow from that. Checked with a
   working FJXX_GetHeadwordByIndex: 24 of 28 branch directions run in the
   harness, identical. */
unsigned int FJXX_FuzzySearchIndex(unsigned int grade, struct FuzzySearchContext *ctx, int back, unsigned int size,
                                   char *buf)
{
    unsigned int index;
    unsigned int i;
    unsigned int len;
    unsigned int option;
    char word[0xff];
    char head[0xff];

    if (ctx == 0 || buf == 0)
        return -1;
    memset(buf, 0, size + 1);
    if (ctx->total == 0) {
        index = FJXX_GetEntryIndexByHeadword(grade, ctx->prefix, 1);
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
        if (FJXX_GetHeadwordByIndex(grade, i, sizeof(head), head) == 0)
            return -1;
        memset(word, 0, sizeof(word));
        memcpy(word, head, sizeof(word));
        option = GetSortHeadWordOption();
        SetSortHeadWordOption(2);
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

/* Returns the length of the word, 0 on failure. Vendor quirk: the decoded
   word is freed, its pointer cleared and only then copied to buf: strcpy from
   0, which crashes for every entry that is found. grade.c has it right. */
int FJXX_GetHeadwordByIndex(unsigned int grade, unsigned int index, unsigned int size, char *buf)
{
    unsigned short main;
    unsigned int off;
    unsigned int len;
    unsigned int bitpos;
    unsigned int i;
    FILE *fp;
    size_t n;
    unsigned char *data;
    char *word;
    char c;

    if (size == 0 || buf == 0)
        return 0;
    bitpos = 0;
    len = 0;
    off = 0;
    main = 0;
    if (index > FJXX_GetEntryCount(grade))
        return 0;
    if (s_fjxx == 0 || !s_fjxx->inited)
        return 0;
    fp = s_fjxx->fp;
    if (fp == 0)
        return 0;
    if (FjxxGetMainIndex(grade, index, &main) == 0)
        return 0;
    if (fseek(fp, FjxxGetSubLibAddr(0) + (main - 1) * 3, SEEK_SET)) {
        printf("FuzzyGetHeadwordByIndex");
        return 0;
    }
    n = fread(&off, 1, 3, fp);
    if (n != 3) {
        printf("FuzzyGetHeadwordByIndex: fread returns %lu, should be %d\n", n, 3);
        return 0;
    }
    off += FjxxGetSubLibAddr(7);
    if (fseek(s_fjxx->fp, off, SEEK_SET)) {
        printf("FJXX_GetHeadwordByIndex");
        return 0;
    }
    if (fread(&len, 2, 1, s_fjxx->fp) == 0) {
        puts("FJXX_GetHeadwordByIndex:fread returns 0");
        return 0;
    }
    data = malloc(size + 1);
    word = malloc(size + 1);
    memset(data, 0, size + 1);
    memset(word, 0, size + 1);
    fread(data, 1, len < size ? len : size, s_fjxx->fp);
    for (i = 0; i < size; i++) {
        word[i] = unzip_byte(s_fjxx->table1, data, &bitpos);
        if (word[i] == '\t') {
            word[i] = 0;
            break;
        }
    }
    if (i >= size && word[i] != 0) {
        printf("FJXX_GetHeadwordByIndex:buffer insufficient.");
        return 0;
    }
    if (word) {
        free(word);
        word = 0;
    }
    if (data) {
        free(data);
        data = 0;
    }
    strcpy(buf, word);
    return strlen(buf);
}

/* The entry number in the Longman dictionary (Lmec_*), -1 if there is none. */
unsigned int FJXX_GetLMECIndexByIndex(unsigned int grade, unsigned int index)
{
    unsigned short main = 0;
    unsigned int lmec = 0;
    FILE *fp;
    size_t n;

    if (index > FJXX_GetEntryCount(grade) || index == 0)
        return -1;
    if (s_fjxx == 0 || !s_fjxx->inited)
        return -1;
    fp = s_fjxx->fp;
    if (fp == 0)
        return -1;
    if (FjxxGetMainIndex(grade, index, &main) == 0)
        return -1;
    if (fseek(fp, FjxxGetSubLibAddr(1) + (main - 1) * 2, SEEK_SET)) {
        printf("FuzzyGetHeadwordByIndex");
        return -1;
    }
    n = fread(&lmec, 1, 2, fp);
    if (n != 2) {
        printf("FuzzyGetHeadwordByIndex: fread returns %lu, should be %d\n", n, 3);
        return -1;
    }
    if (lmec == 0xffff)
        return -1;
    return lmec;
}

/* Returns 1, 0 on failure. */
int FJXX_GetEntryByIndex(unsigned int grade, unsigned short index, struct FjxxEntry *entry)
{
    unsigned int bitpos = 0;
    unsigned short main = 0;
    unsigned int off;
    long pos;
    size_t size;
    size_t n;
    unsigned char *data;
    int ret;

    if (FjxxGetMainIndex(grade, index, &main) == 0)
        return 0;
    off = FjxxGetEntryOffset(main);
    if (off == -1)
        return 0;
    if (FjxxSeekEntry(off) == 0)
        return 0;
    pos = FjxxGetDataPos();
    size = FjxxGetDataSize();
    if (fseek(s_fjxx->fp, pos, SEEK_SET)) {
        printf("FJXX_GetEntryByIndex");
        return 0;
    }
    data = malloc(size);
    if (data == 0) {
        puts("FJXX_GetEntryByIndex:out of memory");
        return 0;
    }
    n = fread(data, 1, size, s_fjxx->fp);
    if (n != size) {
        free(data);
        printf("FJXX_GetEntryByIndex:fread returns %lu, should be %lu.\n", n, size);
        return 0;
    }
    memset(entry, 0, 0x3fe);
    if (unzip_string(s_fjxx->table1, data, &bitpos, '\t', 0xff, entry->word) == 0) {
        ret = 0;
    } else if (unzip_mixedstring(s_fjxx->table1, s_fjxx->table2, 2, data, &bitpos, '\t', 0x200, entry->pinyin) == 0) {
        ret = 0;
    } else {
        ret = unzip_mixedstring(s_fjxx->table1, s_fjxx->table2, 2, data, &bitpos, '\n', 0x200, entry->text);
    }
    free(data);
    return ret;
}

/* Goes to an entry; returns 1, 0 on failure. */
static int FjxxSeekEntry(unsigned int off)
{
    FILE *fp;

    if (!FjxxIsInited())
        return 0;
    fp = s_fjxx->fp;
    if (fseek(fp, FjxxGetSubLibAddr(7) + off, SEEK_SET)) {
        puts("fseek failed");
        return 0;
    }
    return 1;
}

/* The file position of a part (0: entry offsets, 1: entry numbers of the
   Longman dictionary, 7: entries, 8: grades); -1 if not open. */
/* Residual, 2 lines: the operand order of one addu. */
static unsigned int FjxxGetSubLibAddr(unsigned int part)
{
    unsigned int addr = 0;

    if (!FjxxIsInited()) {
        printf("GetSubLibAddr:EnsureDictInited failed.");
        return -1;
    }
    if (part < 7)
        memcpy(&addr, (char *)((long)s_fjxx + 0x48 + part * 3), 3);
    else
        memcpy(&addr, (unsigned int *)((long)s_fjxx + 0x5d + (part - 7) * 4), 4);
    return addr + 0x40;
}

/* Binary search; of equal words the first. -1 if word is not there, with
   nearest == 1 the place after it. */
/* Residual, 2 lines: the place of one li (a delay slot). */
unsigned int FJXX_GetEntryIndexByHeadword(unsigned int grade, const char *word, int nearest)
{
    char head[0xff] = "";
    unsigned int hi;
    unsigned int lo;
    unsigned int mid = 0;
    int r = 0;

    lo = 1;
    hi = FJXX_GetEntryCount(grade);
    while (lo <= hi) {
        mid = (lo + hi) >> 1;
        memset(head, 0, sizeof(head));
        if (FJXX_GetHeadwordByIndex(grade, mid, sizeof(head), head) == -1)
            return -1;
        r = StrCmpIgnoreCase(word, head);
        if (r == 0) {
            while (mid > 1) {
                mid--;
                memset(head, 0, sizeof(head));
                if (FJXX_GetHeadwordByIndex(grade, mid, sizeof(head), head) == -1)
                    return -1;
                if (StrCmpIgnoreCase(word, head) != 0)
                    return mid + 1;
            }
            return mid;
        }
        if (r < 0) {
            if (mid == 1)
                break;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    if (nearest != 1)
        return -1;
    if (r <= 0)
        return mid;
    if (mid >= FJXX_GetEntryCount(grade))
        return mid;
    return mid + 1;
}

static int FjxxGetMainIndex(unsigned int grade, unsigned short index, unsigned short *entry)
{
    unsigned short n;

    if (grade == 0) {
        n = index;
    } else {
        if (grade - 1 >= 24)
            return 0;
        if (GrdIndexToMainIndex(grade - 1, index, &n) == 0)
            return 0;
    }
    *entry = n;
    return 1;
}

/* The words of the entries from index - before (at least 1) to index + after;
   list has place for max. Returns their number, 0 on failure. */
/* Residual, 17 lines: the place of first = 1 and the order of the increments.
   Checked: all 14 branch directions run in the harness, identical. */
int FJXX_GetWordlistByIndex(unsigned int grade, int index, int before, int after, unsigned int max,
                            struct FjxxWord *list)
{
    int first;
    unsigned int i;
    int n;
    int r;
    unsigned int end;
    struct FjxxWord *p;

    if (!FjxxIsInited() || list == 0)
        return 0;
    if (before + 1 + after > max)
        return 0;
    first = index - before;
    memset(list, 0, max * sizeof(*list));
    if ((int)first <= 0)
        first = 1;
    p = list;
    i = first;
    n = 0;
    for (; i < index + 1 + after; i++) {
        r = FJXX_GetHeadwordByIndex(grade, i, 0xff, p->word);
        p->index = i;
        if (r == 0)
            break;
        n++;
        p++;
    }
    return n;
}
