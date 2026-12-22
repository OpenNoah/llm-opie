/*
 * ct.c: CT_*, the cartoon pictures of the Longman words (no app of the NP1501
 * uses it and the firmware has no data file for it, so the format is only
 * known from this code). File: the version at 0x0a, four offsets at 0x10
 * (struct CTHeader). At index: the number of pictures (16 bits), the word
 * index of the first entry of each 256-entry block (16 bits each), and the
 * 6-byte entries, sorted by word index. A picture is its size (32 bits) and
 * the image. Names of variables, parameters and fields are ours.
 */
#include "engine.h"

#include <math.h>

/* An entry. Vendor quirk: the offset is read through an int pointer although
   it is only 2-byte aligned (left to the MIPS kernel's emulation). */
struct CTEntry {
    unsigned short word;
    char off[4];                /* +2 offset of the picture */
};

struct CTBlock {
    struct CTEntry entry[256];
};

/* The file's first 0x20 bytes; only these fields are read. */
struct CTHeader {
    unsigned char unused[10];
    unsigned short version;     /* +0x0a */
    unsigned int unused2;
    unsigned int end;           /* +0x10 not used */
    unsigned int index;         /* +0x14 */
    unsigned int entries;       /* +0x18 not used */
    unsigned int pics;          /* +0x1c */
};

struct CTState {
    FILE *fp;
    unsigned short *blocks;
    struct CTEntry *entries;
    int unused[2];
    int count;                  /* +0x14 */
};

static int s_ctInited;
static struct CTHeader *s_ctHeader;
static struct CTState *s_ct;

static int CTSearch(unsigned short index, unsigned short *block, unsigned short *pos);
static int CTGetOffset(unsigned short index);
static unsigned short CTGetWords(unsigned short index, short n, unsigned short *buf,
                                 unsigned short *bytes);
int CT_GetPicCount(void);

unsigned short CT_GetDataVersion(void);
unsigned short CT_GetPreNWordIndex(unsigned short index, unsigned short n, unsigned short *buf,
                                   unsigned short *bytes);
unsigned short CT_GetNextNWordIndex(unsigned short index, unsigned short n, unsigned short *buf,
                                    unsigned short *bytes);
int CT_LemmaHasPicture(unsigned short index);
int CT_GetIndexByLmecIndex(unsigned short index, unsigned short *pos);
unsigned short CT_GetLmecIndexByIndex(unsigned short index);
int CT_GetPicData(unsigned short index, char *buf, int *len);
int CT_EngineUninit(void);
int CT_EngineInit(const char *file);

/* Finds index's block and its place there. Returns the latter, -1 only for a
   0 pointer. Vendor quirks: a word that is not there gets the next entry (or
   0); for one before the first of the file hi wraps to 0xffff and the search
   reads past the blocks (seen: a segmentation fault). */
static int CTSearch(unsigned short index, unsigned short *block, unsigned short *pos)
{
    unsigned short lo;
    unsigned short hi;
    unsigned short mid;
    unsigned short next;
    unsigned short near;
    unsigned short num;
    unsigned short word;
    unsigned short x = index;
    unsigned short a, b;
    int ret = -1;
    unsigned short *blocks;
    struct CTEntry *entry;
    int count;

    if (block == 0 || pos == 0)
        return ret;
    count = s_ct->count;
    if (count % 256 == 0)
        num = count / 256;
    else
        num = count / 256 + 1;
    blocks = s_ct->blocks;
    lo = 0;
    hi = num - 1;
    while (lo <= hi) {
        mid = (lo + hi) / 2;
        next = mid + 1 < hi ? mid + 1 : hi;
        a = blocks[mid];
        b = blocks[next];
        if (x < a)
            hi = mid - 1;
        else if (x < b)
            goto found;
        else
            lo = mid + 1;
    }
    mid = hi;
found:
    entry = ((struct CTBlock *)s_ct->entries)[mid].entry;
    *block = mid;
    num = count / 256;
    if (mid < num)
        hi = 255;
    else
        hi = count % 256 - 1;
    lo = 0;
    near = 0;
    while (lo <= hi) {
        mid = (lo + hi) / 2;
        ret = mid;
        word = entry[mid].word;
        if (word > x) {
            hi = mid - 1;
            near = mid;
        } else if (word < x) {
            lo = mid + 1;
        } else {
            goto out;
        }
    }
    mid = near;
    ret = near;
out:
    *pos = mid;
    return ret;
}

static int CTGetOffset(unsigned short index)
{
    unsigned short block = 0;
    unsigned short pos = 0;

    if (CTSearch(index, &block, &pos) == -1)
        return -1;
    return *(int *)((struct CTBlock *)s_ct->entries)[block].entry[pos].off;
}

/* Residual, 2 lines: an andi with 0xffff where the vendor has a move.
   Checked: the harness output is the same (synthetic data). */
static unsigned short CTGetWords(unsigned short index, short n, unsigned short *buf,
                                 unsigned short *bytes)
{
    unsigned short block;
    unsigned short pos;
    unsigned short num;
    int num2 = 0;
    unsigned short i;
    unsigned short first;
    unsigned int cur;
    unsigned short *q;
    struct CTEntry *p;

    if (index == 0 || bytes == 0 || buf == 0)
        return num2;
    pos = 0;
    block = 0;
    if (CTSearch(index, &block, &pos) == -1)
        return num2;
    cur = block * 256 + pos;
    if (n > 0) {
        if ((short)cur + n - 1 < s_ct->count) {
            num = n;
            first = cur;
        } else {
            first = cur;
            num = s_ct->count - first;
        }
    } else {
        /* Vendor quirk: -1 is not caught here. */
        if ((short)cur + n < -1) {
            num = cur + 1;
            first = 0;
        } else {
            num = -n;
            first = cur + n + 1;
        }
    }
    if (num == 0)
        return num2;
    q = buf;
    p = s_ct->entries + first;
    for (i = 0; i < num; i++) {
        *q = p->word;
        p++;
        q++;
    }
    *bytes = num * 2;
    num2 = num;
    return num2;
}

unsigned short CT_GetDataVersion(void)
{
    if (!s_ctInited)
        return 0;
    return s_ctHeader->version;
}

/* Vendor quirk: index == count passes the check. */
unsigned short CT_GetLmecIndexByIndex(unsigned short index)
{
    unsigned int i = index;
    unsigned int count;

    count = (unsigned short)CT_GetPicCount();
    if (i > count)
        return 0xffff;
    return s_ct->entries[i].word;
}

/* The same for the n entries up to index's. */
unsigned short CT_GetPreNWordIndex(unsigned short index, unsigned short n, unsigned short *buf,
                                   unsigned short *bytes)
{
    if (!s_ctInited || index == 0 || buf == 0 || bytes == 0)
        return 0;
    return CTGetWords(index, -n, buf, bytes);
}

/* The word indexes of up to n entries from index's on; *bytes: 2 for each.
   Returns their number. */
unsigned short CT_GetNextNWordIndex(unsigned short index, unsigned short n, unsigned short *buf,
                                    unsigned short *bytes)
{
    if (!s_ctInited || index == 0 || buf == 0 || bytes == 0)
        return 0;
    return CTGetWords(index, n, buf, bytes);
}

/* Returns 3 (found) or, for the nearest entry, 0, 1 (before the first; pos is
   not set) or 4. */
/* Residual, 2 lines: the operand order of one bne. Checked: the harness
   output is the same (synthetic data). */
int CT_GetIndexByLmecIndex(unsigned short index, unsigned short *pos)
{
    int i = index;
    int lo;
    int hi;
    int mid;
    int word;
    int r;
    unsigned short count;

    count = CT_GetPicCount();
    lo = 0;
    hi = count - 1;
    mid = 0;
    word = 0;
    while (lo <= hi) {
        mid = (lo + hi) / 2;
        word = s_ct->entries[mid].word;
        if (word < i)
            lo = mid + 1;
        else if (word > i) {
            if (mid == 0)
                return 1;
            hi = mid - 1;
        } else if (word == i) {
            r = 3;
            goto out;
        }
    }
    if (word < i) {
        mid++;
        r = 4;
    } else {
        r = 0;
    }
out:
    *pos = mid;
    return r;
}

/* The offset of the word's picture, 0 if it has none. */
int CT_LemmaHasPicture(unsigned short index)
{
    unsigned int off;

    if (!s_ctInited)
        return 0;
    off = CTGetOffset(index);
    if (off == -1)
        return 0;
    return off;
}

/* Returns 0, 9 or 5 (no memory), 3 (cannot open the file) or 8 (short
   file). */
int CT_EngineInit(const char *file)
{
    int blocks;
    int size;

    if (s_ctInited)
        return 0;
    s_ctHeader = malloc(sizeof(*s_ctHeader));
    if (s_ctHeader == 0)
        return 9;
    memset(s_ctHeader, 0, sizeof(*s_ctHeader));
    s_ct = malloc(sizeof(*s_ct));
    if (s_ct == 0) {
        if (s_ctHeader)
            free(s_ctHeader);
        s_ctHeader = 0;
        return 5;
    }
    memset(s_ct, 0, sizeof(*s_ct));
    if ((s_ct->fp = fopen(file, "rb")) == 0) {
        if (s_ctHeader)
            free(s_ctHeader);
        s_ctHeader = 0;
        if (s_ct)
            free(s_ct);
        s_ct = 0;
        return 3;
    }
    fseek(s_ct->fp, 10, SEEK_SET);
    fread(&s_ctHeader->version, 1, 2, s_ct->fp);
    fseek(s_ct->fp, 0x10, SEEK_SET);
    fread(&s_ctHeader->end, 1, 4, s_ct->fp);
    fseek(s_ct->fp, 0x14, SEEK_SET);
    fread(&s_ctHeader->index, 1, 4, s_ct->fp);
    fseek(s_ct->fp, 0x18, SEEK_SET);
    fread(&s_ctHeader->entries, 1, 4, s_ct->fp);
    fseek(s_ct->fp, 0x1c, SEEK_SET);
    fread(&s_ctHeader->pics, 1, 4, s_ct->fp);
    fseek(s_ct->fp, s_ctHeader->index, SEEK_SET);
    fread(&s_ct->count, 1, 2, s_ct->fp);
    blocks = (int)ceil(s_ct->count / 256.0) * 2;
    size = s_ct->count * sizeof(struct CTEntry);
    s_ct->blocks = malloc(blocks + 2);
    if (s_ct->blocks == 0) {
        fclose(s_ct->fp);
        if (s_ctHeader)
            free(s_ctHeader);
        s_ctHeader = 0;
        if (s_ct)
            free(s_ct);
        s_ct = 0;
        return 5;
    }
    memset(s_ct->blocks, 0, blocks + 2);
    s_ct->entries = malloc(size + 2);
    if (s_ct->entries == 0) {
        fclose(s_ct->fp);
        if (s_ct->blocks)
            free(s_ct->blocks);
        s_ct->blocks = 0;
        if (s_ctHeader)
            free(s_ctHeader);
        s_ctHeader = 0;
        if (s_ct)
            free(s_ct);
        s_ct = 0;
        return 5;
    }
    if (blocks != fread(s_ct->blocks, 1, blocks, s_ct->fp)) {
        fclose(s_ct->fp);
        if (s_ct->blocks)
            free(s_ct->blocks);
        s_ct->blocks = 0;
        /* Vendor quirk: the entries are not freed. */
        if (s_ctHeader)
            free(s_ctHeader);
        s_ctHeader = 0;
        if (s_ct)
            free(s_ct);
        s_ct = 0;
        return 8;
    }
    if (size != fread(s_ct->entries, 1, size, s_ct->fp)) {
        fclose(s_ct->fp);
        if (s_ct->blocks)
            free(s_ct->blocks);
        s_ct->blocks = 0;
        if (s_ct->entries)
            free(s_ct->entries);
        s_ct->entries = 0;
        if (s_ctHeader)
            free(s_ctHeader);
        s_ctHeader = 0;
        if (s_ct)
            free(s_ct);
        s_ct = 0;
        return 8;
    }
    s_ctInited = 1;
    return 0;
}

int CT_EngineUninit(void)
{
    if (!s_ctInited)
        return 0;
    fclose(s_ct->fp);
    if (s_ct->blocks)
        free(s_ct->blocks);
    s_ct->blocks = 0;
    if (s_ct->entries)
        free(s_ct->entries);
    s_ct->entries = 0;
    free(s_ct);
    s_ct = 0;
    if (s_ctHeader)
        free(s_ctHeader);
    s_ctHeader = 0;
    s_ctInited = 0;
    return 0;
}

/* index: the word's index in the Longman dictionary. Returns the size of the
   image (also in *len), 0 on failure. */
int CT_GetPicData(unsigned short index, char *buf, int *len)
{
    int size;
    int off;

    if (!s_ctInited || index == 0 || buf == 0 || len == 0)
        return 0;
    size = 0;
    off = CTGetOffset(index);
    if (off <= 0)
        return 0;
    fseek(s_ct->fp, s_ctHeader->pics + off, SEEK_SET);
    fread(&size, 1, 4, s_ct->fp);
    if (size != fread(buf, 1, size, s_ct->fp))
        return 0;
    *len = size;
    return size;
}

int CT_GetPicCount(void)
{
    if (!s_ctInited)
        return 0;
    return s_ct->count;
}
