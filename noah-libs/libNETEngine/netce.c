/*
 * netce.c: the engine of libNETEngine_CE.so, which reads Chinese-English
 * 专业词典 (prodic) *.dic files. Reconstructed from the vendor library
 * (code and data compile to the same bytes with the vendor's gcc 4.1.2 at
 * -O0 -g); vendor bugs are kept and marked "vendor bug".
 *
 * File layout (little-endian), as far as this engine reads it:
 *   0x00  64 bytes starting "dict"
 *   0x40  type (8: Chinese-English), 28 bytes not used, the entry count
 *         (24 bits), three {24-bit offset, 16-bit length, 2 bytes} table
 *         descriptors, 20 bytes skipped, seven 24-bit and ten 32-bit
 *         values (offsets from 0x40; only the first of each is used)
 *   The first 24-bit value locates a table of 24-bit entry offsets, the
 *   first 32-bit value the base they are relative to. An entry is a 16-bit
 *   length and a bit stream: the headword up to a tab, then the text up to
 *   a newline, decoded by unzip_mixedstring with the first two tables
 *   (byte 2 switches between them).
 *
 * Not netengine.h: see netec.c.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "nethelp.h"

/* A 32-bit field of the header (packed; fields of this type compile to
   the vendor's constant offsets, plain uint32_t arrays do not). */
struct CEValue {
    uint32_t v;
} __attribute__((packed));

/* A table descriptor (packed). */
struct CETable {
    uint32_t off;               /* from 0x40, read as 24 bits */
    uint16_t len;
    uint16_t unused;            /* not read */
} __attribute__((packed));

/* The open dictionary (0x89 bytes, packed). */
struct CEDict {
    unsigned char inited;       /* +0x00 */
    FILE *fp;                   /* +0x01 */
    unsigned char type;         /* +0x05 */
    unsigned char info[28];     /* +0x06 */
    unsigned char count[3];     /* +0x22 24-bit entry count */
    struct CETable tab[3];      /* +0x25 */
    struct CEValue off24[7];    /* +0x3d read as 24 bits; [0]: entry offset table */
    struct CEValue off32[10];   /* +0x59 [0]: base of the entry offsets */
    unsigned char *t1;          /* +0x81 tab[0] */
    unsigned char *t2;          /* +0x85 tab[1] */
} __attribute__((packed));

/* A record of CENET_GetWordlistByIndex (257 bytes, packed). */
struct CEWordlistItem {
    unsigned int index : 16;
    char headword[0xff];
} __attribute__((packed));

/* The buffer of CENET_GetEntryByIndex (struct NETEntry in netengine.h). */
struct CEEntry {
    char headword[0x1ff];
    char text[0x800];
};

struct CEDict *ptDict = NULL;

static const unsigned char dic_type = 8;
static const char dic_magic[4] = "dict";

static uint32_t EntryOffset(unsigned int index);
static int SeekEntry(uint32_t off);
static long TellEntry(void);
static uint32_t ReadEntryLength(void);
static unsigned int SearchHeadword(const char *word, int nearest);
static int ReadHeadword(unsigned int index, unsigned int size, char *buf);
static int EnsureDictInited(void);

/* Opens file: 0 on success, 4 (NULL path or fopen failed), 2 (no memory),
   6 (short header) or 10 (not a Chinese-English file). The reads after the
   header are not checked. 1 and 3 cannot happen (see ECNET_DictInit). */
unsigned int CENET_DictInit(const char *file)
{
    FILE *fp;
    int r;
    size_t n;
    uint32_t off;
    unsigned char hdr[0x40];

    ptDict = NULL;      /* vendor bug */
    fp = NULL;
    r = 0;
    n = 0;
    off = 0;
    if (ptDict != NULL) {
        if (ptDict->inited)
            return 1;
        else
            return 3;
    }
    if (file == NULL)
        return 4;
    fp = fopen(file, "rb");
    if (fp == NULL) {
        printf("CENET_DictInit:file open error:%s.\n", file);
        return 4;
    }
    ptDict = malloc(sizeof(*ptDict));
    if (ptDict == NULL) {
        puts("CENET_DictInit:out of memory");
        return 2;
    }
    memset(ptDict, 0, sizeof(*ptDict));
    ptDict->fp = fp;
    n = fread(hdr, 1, sizeof(hdr), fp);
    if (n != sizeof(hdr)) {
        fclose(fp);
        free(ptDict);
        ptDict = NULL;
        return 6;
    }
    fread(&ptDict->type, 1, 1, fp);
    if (memcmp(hdr, dic_magic, 4) || ptDict->type != dic_type) {
        fclose(fp);
        free(ptDict);
        ptDict = NULL;
        puts("CENET_DictInit:file type error  2.");
        return 10;
    }
    fread(ptDict->info, 1, sizeof(ptDict->info), fp);
    fread(ptDict->count, 1, 3, fp);
    fread(&ptDict->tab[0].off, 1, 3, fp);
    fread(&ptDict->tab[0].len, 1, 2, fp);
    fread(&ptDict->tab[1].off, 1, 3, fp);
    fread(&ptDict->tab[1].len, 1, 2, fp);
    fread(&ptDict->tab[2].off, 1, 3, fp);
    fread(&ptDict->tab[2].len, 1, 2, fp);
    fseek(fp, 10, SEEK_CUR);
    fseek(fp, 10, SEEK_CUR);
    fread(&ptDict->off24[0].v, 1, 3, fp);
    fread(&ptDict->off24[1].v, 1, 3, fp);
    fread(&ptDict->off24[2].v, 1, 3, fp);
    fread(&ptDict->off24[3].v, 1, 3, fp);
    fread(&ptDict->off24[4].v, 1, 3, fp);
    fread(&ptDict->off24[5].v, 1, 3, fp);
    fread(&ptDict->off24[6].v, 1, 3, fp);
    fread(&ptDict->off32[0].v, 1, 4, fp);
    fread(&ptDict->off32[1].v, 1, 4, fp);
    fread(&ptDict->off32[2].v, 1, 4, fp);
    fread(&ptDict->off32[3].v, 1, 4, fp);
    fread(&ptDict->off32[4].v, 1, 4, fp);
    fread(&ptDict->off32[5].v, 1, 4, fp);
    fread(&ptDict->off32[6].v, 1, 4, fp);
    fread(&ptDict->off32[7].v, 1, 4, fp);
    fread(&ptDict->off32[8].v, 1, 4, fp);
    fread(&ptDict->off32[9].v, 1, 4, fp);
    off = ptDict->tab[0].off + 0x40;
    ptDict->t1 = malloc(ptDict->tab[0].len);
    r = fseek(fp, off, SEEK_SET);
    fread(ptDict->t1, 1, ptDict->tab[0].len, fp);
    off = ptDict->tab[1].off + 0x40;
    ptDict->t2 = malloc(ptDict->tab[1].len);
    r = fseek(fp, off, SEEK_SET);
    fread(ptDict->t2, 1, ptDict->tab[1].len, fp);
    ptDict->inited = 1;
    return 0;
}

/* Closes the dictionary: 0 (also when none is open), 3 or 8. */
int CENET_DictFinal(void)
{
    int r;

    if (ptDict != NULL) {
        if (ptDict->inited) {
            r = fclose(ptDict->fp);
            if (r != 0) {
                free(ptDict->t1);
                free(ptDict->t2);
                free(ptDict);
                ptDict = NULL;
                perror("CENET_DictFinal:fclose");
                return 8;
            }
            free(ptDict->t1);
            free(ptDict->t2);
            free(ptDict);
            ptDict = NULL;
            return 0;
        } else
            return 3;
    } else
        return 0;
}

/* Number of entries, 0 when nothing is open. */
unsigned int CENET_GetEntryCount(void)
{
    uint32_t count = 0;

    if (ptDict == NULL)
        return 0;
    memcpy(&count, ptDict->count, 3);
    return count;
}

/* Headword of an entry: its length, 0 if index > count or on failure. */
int CENET_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf)
{
    unsigned int count;

    count = CENET_GetEntryCount();
    if (index > count)
        return 0;
    return ReadHeadword(index, size, buf);
}

/* vendor bug: no return statement (see ECNET_GetEntryIndexByHeadword). */
unsigned int CENET_GetEntryIndexByHeadword(const char *word, int nearest)
{
#if __GNUC__ > 4 || defined(__clang__)
    return SearchHeadword(word, nearest);
#else
    SearchHeadword(word, nearest);
#endif
}

int CENET_GetWordlistByIndex(unsigned int index, unsigned int before, unsigned int count,
                             unsigned int size, char *buf)
{
    unsigned int start;
    unsigned int end;
    unsigned int i;
    int r;
    int n;

    if (!EnsureDictInited())
        return 0;
    if (buf == NULL)
        return 0;
    if (size < before + count + 1)      /* vendor bug: bytes against records */
        return 0;
    if (index <= before)
        start = 0;
    else
        start = index - before;
    end = index + count;
    i = CENET_GetEntryCount();
    if (end > i)
        end = i;
    if (start > end)
        start = end;
    memset(buf, 0, size);
    n = 0;
    for (i = start; i < end; i++) {
        r = CENET_GetHeadwordByIndex(i, 0xff, ((struct CEWordlistItem *)buf)[i - start].headword);
        ((struct CEWordlistItem *)buf)[i - start].index = i;
        if (r == 0)
            break;
        n++;
    }
    return n;
}

/* Headword and text of an entry into buf (a struct NETEntry): 1 on
   success, else 0. */
int CENET_GetEntryByIndex(unsigned int index, struct CEEntry *buf)
{
    uint32_t off;
    unsigned int pos = 0;
    unsigned int len = 0;
    unsigned char *data = NULL;
    size_t n = 0;
    int r = 0;
    unsigned int bitpos = 0;
    unsigned char ok = 0;
    unsigned short idx = 0;

    idx = index;        /* not used */
    off = EntryOffset(index);
    if (off == -1)      /* never: EntryOffset returns 0 on failure */
        return 0;
    if (!SeekEntry(off))
        return 0;
    pos = TellEntry();
    len = ReadEntryLength();
    pos += 2;
    r = fseek(ptDict->fp, pos, SEEK_SET);
    if (r != 0) {
        perror("CENET_GetEntryByIndex");
        return 0;
    }
    data = malloc(len);
    if (data == NULL) {
        puts("CENET_GetEntryByIndex:out of memory");
        return 0;
    }
    n = fread(data, 1, len, ptDict->fp);
    if (n != len) {
        free(data);
        printf("CENET_GetEntryByIndex:fread returns %d, should be %d.\n", n, len);
        return 0;
    }
    memset(buf, 0, sizeof(*buf));
    bitpos = 0;
    ok = unzip_mixedstring(ptDict->t1, ptDict->t2, 2, data, &bitpos, '\t', 0xff, buf->headword);
    if (ok)
        ok = unzip_mixedstring(ptDict->t1, ptDict->t2, 2, data, &bitpos, '\n', 0x800, buf->text);
    free(data);
    return ok;
}

/* Offset of entry index (from the entry base), 0 on failure. */
static uint32_t EntryOffset(unsigned int index)
{
    unsigned int pos = 0;
    uint32_t off = 0;
    int r = 0;
    size_t n = 0;

    pos = index * 3 + ptDict->off24[0].v + 0x40;
    r = fseek(ptDict->fp, pos, SEEK_SET);
    if (r != 0) {
        perror("GetHeadwordByIndex");
        return 0;
    }
    n = fread(&off, 1, 3, ptDict->fp);
    if (n != 3) {
        printf("GetHeadwordByIndex: fread returns %d, should be %d\n", n, 3);
        return 0;
    }
    return off;
}

/* Seeks to an entry: 1 on success. */
static int SeekEntry(uint32_t off)
{
    int r;

    if (!EnsureDictInited())
        return 0;
    r = fseek(ptDict->fp, ptDict->off32[0].v + off + 0x40, SEEK_SET);
    if (r != 0) {
        puts("fseek failed");
        return 0;
    }
    return 1;
}

/* The file position, -1 when nothing is open. */
static long TellEntry(void)
{
    FILE *fp;

    if (!EnsureDictInited())
        return -1;
    fp = ptDict->fp;
    return ftell(fp);
}

/* The 16-bit length at the file position (which is kept), or -1. */
static uint32_t ReadEntryLength(void)
{
    unsigned int pos = 0;
    size_t n = 0;
    uint32_t len = 0;
    int r = 0;

    if (!EnsureDictInited())
        return -1;
    pos = ftell(ptDict->fp);
    n = fread(&len, 1, 2, ptDict->fp);
    if (n != 2)
        return -1;
    r = fseek(ptDict->fp, pos, SEEK_SET);
    if (r != 0) {
        puts("fseek failed.");
        return -1;
    }
    return len;
}

/* Cuts s at the first 0xa2 'r', 0xa2 's' or 0xa2 't' script mark (and
   clears every later mark's pair). */
void CENET_WipeScript(char *s)
{
    static const char marks[] = "rst";

    if (s != NULL) {
        int len = strlen(s);
        unsigned char c = 0;
        int i = 0;

        for (i = 0; i < len; i++) {
            c = s[i];
            if (c == 0xa2) {
                c = s[i + 1];
                if (c == marks[0] || c == marks[1] || c == marks[2]) {
                    s[i] = 0;
                    if (len - 1 != i)
                        s[i + 1] = 0;
                }
            }
        }
    }
}

/* Binary search (see CENET_GetEntryIndexByHeadword in netengine.h). */
static unsigned int SearchHeadword(const char *word, int nearest)
{
    unsigned int lo = 0;
    unsigned int hi = -1;
    unsigned int mid = 0;
    int cmp = 0;
    char buf[0xff] = "";
    int r = 0;
    unsigned int last = 0;
    unsigned int found = 0;
    unsigned int j = 0;

    last = CENET_GetEntryCount() - 1;
    hi = last;
    while (lo <= hi) {
        mid = (lo + hi) >> 1;
        memset(buf, 0, sizeof(buf));
        r = ReadHeadword(mid, 0xff, buf);
        if (r == -1)            /* never: ReadHeadword returns 0 on failure */
            return -1;
        CENET_WipeScript(buf);
        cmp = StrCmpIgnoreCase(word, buf);
        if (cmp == 0) {
            /* Walk back to the first equal headword. */
            j = mid;
            while (j != 0) {
                r = ReadHeadword(j, 0xff, buf);
                if (r == 0)
                    break;
                CENET_WipeScript(buf);
                cmp = StrCmpIgnoreCase(word, buf);
                if (cmp != 0)
                    break;
                found = j;
                j--;
            }
            if (found != 0)
                return found;
            return mid;
        }
        if (cmp < 0) {
            if (mid == 0)
                break;
            hi = mid - 1;
        } else if (cmp > 0) {
            lo = mid + 1;
        }
    }
    if (nearest == 1) {
        if (cmp < 0 || mid == last)
            return mid;
        return mid + 1;
    }
    return -1;
}

/* Decodes the headword of entry index (16 bits of it) into buf (cleared
   first, at most size bytes), dropping a leading '+' or '*': its length,
   or 0. */
static int ReadHeadword(unsigned int index, unsigned int size, char *buf)
{
    FILE *fp = NULL;
    unsigned short idx = 0;
    size_t n = 0;
    int r = 0;
    unsigned int len = 0;
    uint32_t off = 0;
    char *data = NULL;
    unsigned int bitpos = 0;
    unsigned int pos = 0;
    unsigned char ok = 0;
    int hwlen = 0;

    if (size == 0 || buf == NULL)
        return 0;
    if (ptDict == NULL || !ptDict->inited)
        return 0;
    fp = ptDict->fp;
    if (fp == NULL)
        return 0;
    idx = index;
    memset(buf, 0, size);
    off = EntryOffset(idx);
    if (off == -1)      /* never */
        return 0;
    if (!SeekEntry(off))
        return 0;
    pos = TellEntry();
    len = ReadEntryLength();
    r = fseek(ptDict->fp, pos + 2, SEEK_SET);
    if (r != 0) {
        perror("GetHeadwordByIndex");
        return 0;
    }
    data = malloc(len);
    n = fread(data, 1, len, fp);
    if (n != len) {
        printf("GetHeadwordByIndex: fread returns %d, should be %d\n", n, len);
        free(data);
        data = NULL;
        return 0;
    }
    ok = unzip_mixedstring(ptDict->t1, ptDict->t2, 2, data, &bitpos, '\t', size, buf);
    if (!ok) {
        free(data);
        return 0;
    }
    if (*buf == '+' || *buf == '*')
        memmove(buf, buf + 1, size - 1);
    hwlen = strlen(buf);
    if (data != NULL) {
        free(data);
        data = NULL;
    }
    return hwlen;
}

/* 1 if a dictionary is open and initialised. */
static int EnsureDictInited(void)
{
    if (ptDict == NULL || !ptDict->inited)
        return 0;
    return 1;
}
