/*
 * std.c: STD_*, the word lists of the appendix (常备, CB_*.bin; standingdic).
 * File: a 0x40-byte header, then 0x84 bytes of dictionary header (struct
 * StdDict); its offsets count from 0x40. An entry is a 16-bit length and
 * plain text: the headword, a tab, the definition, a line feed. Entries count
 * from 1. Names of variables, parameters and fields are ours.
 */
#include "engine.h"

/* The open dictionary (0x89 bytes, packed); head is read from the file. */
struct StdDict {
    unsigned char inited;       /* +0x00 */
    FILE *fp;                   /* +0x01 */
    unsigned char head1[0x1d];  /* +0x05 */
    unsigned char count[3];     /* +0x22 number of entries */
    unsigned char head2[0x23];
    unsigned char part[7][3];   /* +0x48 offsets of parts 0 to 6 (24 bits) */
    unsigned int part7[11];     /* +0x5d offset of part 7 */
} __attribute__((packed));

/* What STD_GetEntryByIndex fills (0x480 bytes). */
struct StdEntry {
    char word[0x80];
    char text[0x400];
};

/* A record of STD_GetWordlistByIndex. */
struct StdWord {
    unsigned int index;
    char word[0xff];
} __attribute__((packed));

static struct StdDict *s_std;

static int StdIsInited(void);
static unsigned int StdGetSubLibAddr(unsigned int part);
unsigned int STD_GetEntryCount(void);
int STD_GetEntryByIndex(unsigned int index, struct StdEntry *entry);
int STD_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
int STD_GetWordlistByIndex(unsigned int index, unsigned int before, unsigned int after, unsigned int max,
                           struct StdWord *list);
unsigned int STD_GetEntryIndexByHeadword(const char *word, int nearest);
unsigned int STD_FuzzySearchIndex(struct FuzzySearchContext *ctx, int back, unsigned int size, char *buf);
int STD_DictFinal(void);
int STD_DictInit(const char *file);

/* Returns 0, 1 (already open) or an error number. Vendor quirk: fp is not
   closed if there is no memory. */
int STD_DictInit(const char *file)
{
    FILE *fp;
    int n;

    if (s_std)
        return s_std->inited ? 1 : 3;
    fp = fopen(file, "rb");
    if (fp == 0) {
        printf("STD_DictInit:file open error:%s.\n", file);
        return 4;
    }
    s_std = malloc(sizeof(*s_std));
    if (s_std == 0) {
        puts("STD_DictInit:out of memory");
        return 2;
    }
    memset(s_std, 0, sizeof(*s_std));
    s_std->fp = fp;
    if (fseek(fp, 0x40, SEEK_SET)) {
        fclose(s_std->fp);
        free(s_std);
        s_std = 0;
        perror("STD_DictInit");
        return 5;
    }
    n = fread(s_std->head1, 0x84, 1, fp);
    if (n != 1) {
        fclose(s_std->fp);
        free(s_std);
        s_std = 0;
        printf("STD_DictInit:fread returns %d, should be %d\n", n, 1);
        return 6;
    }
    s_std->inited = 1;
    return 0;
}

/* Returns 0 (also if no dictionary is open), 3 (not usable) or 8 (fclose
   failed). */
int STD_DictFinal(void)
{
    if (s_std == 0)
        return 0;
    if (!s_std->inited)
        return 3;
    if (fclose(s_std->fp)) {
        free(s_std);
        s_std = 0;
        perror("STD_DictFinal:fclose");
        return 8;
    }
    free(s_std);
    s_std = 0;
    return 0;
}

static int StdIsInited(void)
{
    if (s_std == 0)
        return 0;
    return s_std->inited != 0;
}

/* Returns the length of the word, 0 on failure. */
int STD_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf)
{
    unsigned int off = 0;
    unsigned int len = 0;
    char data[0x80] = "";
    unsigned int base;
    int i;
    int r;

    if (!StdIsInited()) {
        puts("Std_GetHeadwordByIndex:EnsureDictInited returns FALSE.");
        return 0;
    }
    if (index == 0 || index > STD_GetEntryCount()) {
        puts("Std_GetHeadwordByIndex:index out of range.");
        return 0;
    }
    base = StdGetSubLibAddr(0);
    if (fseek(s_std->fp, base + (index - 1) * 3, SEEK_SET)) {
        perror("STD_GetHeadwordByIndex");
        return 0;
    }
    r = fread(&off, 1, 3, s_std->fp);
    if (r != 3) {
        printf("STD_GetHeadwordByIndex:fread returns %d, should be%d\n", r, 3);
        return 0;
    }
    off += StdGetSubLibAddr(7);
    if (fseek(s_std->fp, off, SEEK_SET)) {
        perror("STD_GetHeadwordByIndex");
        return 0;
    }
    if (fread(&len, 2, 1, s_std->fp) == 0) {
        puts("STD_GetHeadwordByIndex:fread returns 0");
        return 0;
    }
    memset(data, 0, sizeof(data));
    if (fread(data, 1, len > sizeof(data) ? sizeof(data) : len, s_std->fp) == 0) {
        puts("STD_GetHeadwordByIndex:fread returns 0");
        return 0;
    }
    for (i = 0; i < sizeof(data); i++) {
        if (data[i] == '\t') {
            data[i] = 0;
            break;
        }
    }
    if (strlen(data) > size) {
        printf("STD_GetHeadwordByIndex:buffer insufficient.");
        return 0;
    }
    strcpy(buf, data);
    return strlen(data);
}

unsigned int STD_GetEntryCount(void)
{
    unsigned int count = 0;

    if (!StdIsInited()) {
        puts("Std_GetEntryCount:EnsureDictInited returns FALSE.");
        return 0;
    }
    memcpy(&count, s_std->count, 3);
    return count;
}

/* Binary search. -1 if word is not there, with nearest == 1 the place after
   it. Vendor quirk: of equal words any one is returned. */
unsigned int STD_GetEntryIndexByHeadword(const char *word, int nearest)
{
    char head[0xff] = "";
    unsigned int lo;
    unsigned int hi;
    unsigned int count;
    unsigned int mid = 0;
    int r = 0;

    lo = 1;
    count = STD_GetEntryCount();
    hi = count;
    while (lo <= hi) {
        mid = (lo + hi) >> 1;
        memset(head, 0, sizeof(head));
        if (STD_GetHeadwordByIndex(mid, sizeof(head), head) == -1)
            return -1;
        r = StrCmpIgnoreCase(word, head);
        if (r == 0)
            return mid;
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
    if (mid == count)
        return mid;
    return mid + 1;
}

/* The next (back: previous) match of ctx; buf gets its headword (without its
   end) if it fits. Returns its index, -1 if there is none. */
/* Residual, 39 lines: the vendor has separate branches for i + 1 and i - 1,
   this adds 1 or -1; the branch targets follow from that. Checked: 26 of 28
   branch directions run in the harness, identical; not run: no
   place for the prefix, and the first match on the way back. */
unsigned int STD_FuzzySearchIndex(struct FuzzySearchContext *ctx, int back, unsigned int size, char *buf)
{
    unsigned int index;
    unsigned int i;
    unsigned int len;
    char word[0xff];
    char head[0xff];

    if (ctx == 0 || buf == 0)
        return -1;
    if (ctx->total == 0) {
        index = STD_GetEntryIndexByHeadword(ctx->prefix, 1);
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
        if (STD_GetHeadwordByIndex(i, sizeof(head), head) == 0)
            return -1;
        memset(word, 0, sizeof(word));
        memcpy(word, head, sizeof(word));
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

/* The words of the entries from index - before (at least 1) to index + after;
   list has place for max. Returns their number, 0 on failure. */
int STD_GetWordlistByIndex(unsigned int index, unsigned int before, unsigned int after, unsigned int max,
                           struct StdWord *list)
{
    unsigned int first;
    unsigned int i;
    int n;
    int r;

    if (!StdIsInited() || list == 0 || max == 0)
        return 0;
    if (before + 1 + after > max)
        return 0;
    first = index - before;
    if (first == 0)
        first = 1;
    memset(list, 0, max * sizeof(*list));
    n = 0;
    for (i = first; i < index + 1 + after; i++) {
        r = STD_GetHeadwordByIndex(i, 0x80, list[n].word);
        list[n].index = i;
        if (r == 0)
            break;
        n++;
    }
    return n;
}

/* The file position of a part (0: entry offsets, 7: entries), -1 if not open.
   Vendor quirk: parts after 7 are taken 16 bytes apart, not 4; none is used. */
static unsigned int StdGetSubLibAddr(unsigned int part)
{
    unsigned int addr = 0;

    if (!StdIsInited()) {
        printf("GetSubLibAddr:EnsureDictInited failed.");
        return -1;
    }
    if (part < 7)
        memcpy(&addr, (char *)s_std->part + part * 3, 3);
    else
        memcpy(&addr, s_std->part7 + (part - 7) * 4, 4);
    return addr + 0x40;
}

/* Returns 1, 0 on failure. Vendor quirk: the line feed is looked for in all of
   the buffer; an entry of 0x480 bytes or more without one is cut there. */
int STD_GetEntryByIndex(unsigned int index, struct StdEntry *entry)
{
    unsigned int off = 0;
    unsigned int len = 0;
    char data[0x480] = "";
    unsigned int base;
    unsigned int i;
    unsigned int n;
    int r;

    if (!StdIsInited()) {
        puts("STD_GetEntryByIndex:EnsureDictInited returns FALSE.");
        return 0;
    }
    if (index == 0 || index > STD_GetEntryCount()) {
        puts("STD_GetEntryByIndex:index out of range.");
        return 0;
    }
    if (entry == 0) {
        puts("STD_GetEntryByIndex: buffer is null.");
        return 0;
    }
    memset(entry, 0, sizeof(*entry));
    base = StdGetSubLibAddr(0);
    if (fseek(s_std->fp, base + (index - 1) * 3, SEEK_SET)) {
        perror("STD_GetEntryByIndex");
        return 0;
    }
    r = fread(&off, 1, 3, s_std->fp);
    if (r != 3) {
        printf("STD_GetEntryByIndex:fread returns %d, should be%d\n", r, 3);
        return 0;
    }
    off += StdGetSubLibAddr(7);
    if (fseek(s_std->fp, off, SEEK_SET)) {
        perror("STD_GetEntryByIndex");
        return 0;
    }
    if (fread(&len, 2, 1, s_std->fp) == 0) {
        puts("STD_GetEntryByIndex:fread returns 0");
        return 0;
    }
    memset(data, 0, sizeof(data));
    if (fread(data, 1, len > sizeof(data) ? sizeof(data) : len, s_std->fp) == 0) {
        puts("STD_GetEntryByIndex:fread returns 0");
        return 0;
    }
    for (i = 0; i < sizeof(data); i++) {
        if (data[i] == '\t') {
            data[i] = 0;
            break;
        }
    }
    if (strlen(data) > 0x80) {
        printf("STD_GetEntryByIndex:headword buffer insufficient.");
        return 0;
    }
    strcpy(entry->word, data);
    for (; i < sizeof(data); i++) {
        if (data[i] == '\n') {
            data[i] = 0;
            break;
        }
    }
    n = i - strlen(entry->word);
    if (n > 0x400) {
        printf("STD_GetEntryByIndex:definition buffer insufficient.");
        return 0;
    }
    memcpy(entry->text, data + strlen(entry->word) + 1, n);
    return 1;
}
