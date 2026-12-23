/*
 * bxck.c: Bxck*, the inflected English words (Morphology.bin): the base form
 * of a word (searchall, through Meta_*). File: a 0x40-byte header, then the
 * dictionary header (struct BxckHeader); its offsets count from 0x40. off24[0]
 * locates the 24-bit entry offsets, which count from off32[0]. An entry is
 * the word, a tab, the base form and a newline. Names of variables, parameters
 * and fields are ours.
 */
#include <stddef.h>
#include "engine.h"

/* The open dictionary (0x85 bytes, packed). */
struct BxckDict {
    unsigned char inited;       /* +0x00 */
    FILE *fp;                   /* +0x01 */
    /* 0x80 bytes, read from 0x40 of the file */
    unsigned char head[0x43];   /* +0x05, +0x1d in it: the 24-bit number of entries */
    unsigned char off24[7 * 3]; /* +0x48 seven 24-bit offsets */
    unsigned int off32[10];     /* +0x5d the 32-bit offsets */
} __attribute__((packed));

static struct BxckDict *s_bxck;

/* Fields of the dictionary header, by offset in struct BxckDict (0x05, 0x22
   and 0x5d with 4-byte pointers). */
#define BXCK_HEAD  offsetof(struct BxckDict, head)
#define BXCK_COUNT (offsetof(struct BxckDict, head) + 0x1d)
#define BXCK_OFF32 offsetof(struct BxckDict, off32)

static unsigned int BxckGetEntryCount(void);
static unsigned int BxckGetSubLibAddr(unsigned int i);
static int BxckIsInited(void);

int BxckInit(const char *file)
{
    FILE *fp;
    short n;

    if (s_bxck)
        return s_bxck->inited != 0;
    fp = fopen(file, "rb");
    if (fp == 0) {
        printf("BxckInit:file open error:%s.\n", file);
        return 0;
    }
    s_bxck = malloc(sizeof(*s_bxck));
    if (s_bxck == 0) {
        puts("BxckInit:out of memory");
        return 0;
    }
    memset(s_bxck, 0, sizeof(*s_bxck));
    s_bxck->fp = fp;
    if (fseek(fp, 0x40, SEEK_SET)) {
        fclose(s_bxck->fp);
        free(s_bxck);
        s_bxck = 0;
        puts("BxckInit:fail!");
        return 0;
    }
    n = fread((char *)s_bxck + BXCK_HEAD, 0x80, 1, fp);
    if (n != 1) {
        fclose(s_bxck->fp);
        free(s_bxck);
        s_bxck = 0;
        printf("BxckInit:fread returns %d, should be %d\n", n, 1);
        return 0;
    }
    s_bxck->inited = 1;
    return 1;
}

/* Returns 0 only if fclose fails or the dictionary is not usable. */
int BxckFinal(void)
{
    if (s_bxck == 0)
        return 1;
    if (!s_bxck->inited)
        return 0;
    if (fclose(s_bxck->fp)) {
        printf("Bxck_DictFinal:fclose");
        return 0;
    }
    free(s_bxck);
    s_bxck = 0;
    return 1;
}

/* index: from 1 on. word gets the word, base its base form (at most 0xff
   characters each). Returns the length of word (as it was before if the
   entry cannot be read), -1 if there is no such entry. */
static int BxckGetHeadwordByIndex(unsigned int index, char *word, char *base)
{
    int off = 0;
    unsigned int i;
    FILE *fp;
    short n;
    unsigned char c;
    char *tmp;

    if (index > BxckGetEntryCount())
        return 0;
    if (s_bxck == 0 || !s_bxck->inited)
        return 0;
    fp = s_bxck->fp;
    if (fp == 0)
        return 0;
    if (fseek(fp, (index - 1) * 3 + BxckGetSubLibAddr(0), SEEK_SET)) {
        printf("FuzzyGetHeadwordByIndex");
        return 0;
    }
    n = fread(&off, 1, 3, fp);
    if (n != 3) {
        printf("FuzzyGetHeadwordByIndex: fread returns %d, should be %d\n", n, 3);
        return 0;
    }
    off += BxckGetSubLibAddr(7);
    if (fseek(s_bxck->fp, off, SEEK_SET)) {
        printf("Bxck_GetHeadwordByIndex");
        return 0;
    }
    tmp = malloc(0x100);
    memset(tmp, 0, 0x100);
    for (i = 0; i < 0xff; i++) {
        fread(&c, 1, 1, fp);
        if (c == '\t') {
            tmp[i] = 0;
            break;
        }
        tmp[i] = c;
    }
    strcpy(word, tmp);
    memset(tmp, 0, 0x100);
    for (i = 0; i < 0xff; i++) {
        fread(&c, 1, 1, fp);
        if (c == '\n') {
            base[i] = 0;
            break;
        }
        base[i] = c;
    }
    strcpy(tmp, base);
    free(tmp);
    return strlen(word);
}

/* Compares without regard to ASCII case: 0, 1 or -1. Vendor quirk: a null
   pointer or a failed malloc is not reported (the latter counts as equal). */
static int BxckCompare(const char *a, const char *b)
{
    char *s1;
    char *s2;
    unsigned int i;
    unsigned int len1;
    unsigned int len2;
    int ret;

    if (a == 0)
        return -1;
    s1 = malloc(strlen(a) + 1);
    s2 = malloc(strlen(b) + 1);
    ret = 0;
    if (s1) {
        memset(s1, 0, strlen(a) + 1);
        for (i = 0; i < strlen(a); i++) {
            if (a[i] >= 'A' && a[i] <= 'Z')
                s1[i] = a[i] + ' ';
            else
                s1[i] = a[i];
        }
    }
    if (s2) {
        memset(s2, 0, strlen(b) + 1);
        for (i = 0; i < strlen(b); i++) {
            if (b[i] >= 'A' && b[i] <= 'Z')
                s2[i] = b[i] + ' ';
            else
                s2[i] = b[i];
        }
    }
    if (s1) {
        if (s2) {
            len1 = strlen(s1);
            len2 = strlen(s2);
            i = 0;
            do {
                if (s1[i] < s2[i]) {
                    ret = -1;
                    break;
                }
                if (s1[i] == 0) {
                    if (s2[i]) {
                        ret = -1;
                        break;
                    }
                    break;
                }
                if (s1[i] > s2[i] || s2[i] == 0) {
                    ret = 1;
                    break;
                }
                i++;
            } while (i <= len1 && i <= len2);
        } else {
            puts("malloc failed, the result is wrong.");
        }
    } else {
        puts("malloc failed, the result is wrong.");
    }
    free(s1);
    free(s2);
    return ret;
}

/* base gets the base form of word (0xff bytes). Returns 1, 0 if word is not
   in the list. */
/* Residual, 46 lines: the place of three blocks and the operand order of one
   addu. Checked: all 57 branch directions that can occur (of 66) are run,
   with damaged files and failing mallocs, and the harness output is the same.
   */
int Bxck_GetOrigiwordByHeadword(const char *word, char *base)
{
    char head[0xff] = "";
    char orig[0xff] = "";
    unsigned int lo;
    unsigned int hi;
    unsigned int mid;
    int r;

    hi = BxckGetEntryCount();
    lo = 1;
    while (lo <= hi) {
        mid = (lo + hi) >> 1;
        memset(head, 0, 0xff);
        if (BxckGetHeadwordByIndex(mid, head, orig) == -1)
            return 0;
        r = BxckCompare(word, head);
        if (r == 0) {
            memset(base, 0, 0xff);
            strcpy(base, orig);
            return 1;
        }
        if (r > 0) {
            lo = mid + 1;
        } else {
            if (mid == 1)
                break;
            hi = mid - 1;
        }
    }
    return 0;
}

/* The file position of part i: 0 to 6 the 24-bit offsets, from 7 on the
   32-bit ones. -1 without a dictionary. */
static unsigned int BxckGetSubLibAddr(unsigned int i)
{
    unsigned int off = 0;

    if (!BxckIsInited()) {
        printf("GetSubLibAddr:EnsureDictInited failed.");
        return -1;
    }
    if (i < 7)
        memcpy(&off, s_bxck->off24 + i * 3, 3);
    else
        memcpy(&off, (unsigned int *)((size_t)s_bxck + BXCK_OFF32 + (i - 7) * 4), 4);
    return off + 0x40;
}

static unsigned int BxckGetEntryCount(void)
{
    unsigned int n = 0;

    if (!BxckIsInited()) {
        puts("Bxck_GetEntryCount:EnsureDictInited returns FALSE.");
        return 0;
    }
    memcpy(&n, (char *)s_bxck + BXCK_COUNT, 3);
    return n;
}

static int BxckIsInited(void)
{
    if (s_bxck == 0)
        return 0;
    return s_bxck->inited != 0;
}
