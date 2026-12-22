/*
 * abbrev.c: ABBREV_*, the dictionary of abbreviations (breviary.bin), and the
 * Abb* wildcard helpers: a copy of ee.c with other headword rules. File: a
 * 0x40-byte header, then (offsets count from 0x40) the type, 0x1c bytes, the
 * 24-bit number of entries, two 24-bit offsets with 16-bit lengths (at 0x60 of
 * the file: the tables of unzip_string and unzip_mixedstring), at 0x83 the
 * offset of the 24-bit entry offsets, at 0x98 the 32-bit base of the entries.
 * An entry is a 16-bit length and a bit stream of three strings. Names of
 * variables, parameters and fields are ours.
 */
#include "engine.h"

#include <ctype.h>

/* ASCII lower case. */
#define LC(c) (((c) >= 'A' && (c) <= 'Z') ? (char)((c) + ' ') : (c))

/* The open dictionary (0x94 bytes). The 24-bit values are read into the low
   bytes of cleared words. */
struct AbbDict {
    FILE *fp;
    char head[0x40];            /* +0x04 */
    unsigned char type;         /* +0x44 not used */
    unsigned int info[7];       /* +0x48 not used */
    unsigned int count;         /* +0x64 number of entries */
    unsigned int offCount;      /* +0x68 the same */
    unsigned int *offs;         /* +0x6c offsets of the entries */
    unsigned int t1Off;         /* +0x70 */
    unsigned int t1Len;
    unsigned char *t1;
    unsigned int t2Off;         /* +0x7c 0xffffff: none */
    unsigned int t2Len;
    unsigned char *t2;
    unsigned int offsOff;       /* +0x88 */
    unsigned int base;          /* +0x8c */
    unsigned int end;           /* +0x90 the offset after the last entry's */
};

/* What the entry functions fill (0x900 bytes). */
struct AbbEntry {
    char head[0x80];
    char phon[0x80];            /* +0x80 the second string */
    char text[0x800];           /* +0x100 */
};

/* A record of the word list functions. */
struct AbbWord {
    unsigned short index;
    char word[0x80];
} __attribute__((packed));

static struct AbbDict *s_abb;

/* What AbbPreprocHeadword drops: characters, and the second bytes after 0xa2. */
static const unsigned char s_drop[] = { '&', '\'', '(', ')', '-', '.', '/', 0 };
static const char s_drop2[] = { '\xa2', 'h', 'i', 'j', 'k', 0 };

int AbbFuzzyMatch(const char *pattern, const char *word);
void AbbPreprocHeadword(char *s);
char *AbbstrFuzzystr(const char *s, const char *pattern);
char *strFuzzystr(const char *s, const char *pattern);  /* ee.c */
int ABBREV_GetIndexByHeadword(const char *word, int nearest, unsigned int *index);
int ABBREV_EXGetEntryByIndex(unsigned int index, struct AbbEntry *entry, int headOnly);
int ABBREV_EXGetEntryByHeadword(const char *word, struct AbbEntry *entry, int headOnly);
int ABBREV_GetWordListByIndex(unsigned int index, int delta, unsigned int n, unsigned int max,
                              struct AbbWord *list);
int ABBREV_GetIndexByFuzzyHeadword(const char *pattern, unsigned int start, int back,
                                   unsigned int *index);
int ABBREV_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);

/* Removes runs: "**" becomes "*"; of a run of '*' and '?' the '?' come
   first. */
void AbbPreprocFuzzyword(char *s)
{
    char *buf;
    char *p;
    char *q;
    int stars;
    int marks;
    int i;

    buf = malloc(strlen(s) + 1);
    if (buf == 0)
        return;
    memset(buf, 0, strlen(s) + 1);
    p = s;
    q = buf;
    while (*p) {
        if (*p != '*' && *p != '?') {
            *q = *p;
            p++;
            q++;
        } else {
            stars = 0;
            marks = 0;
            do {
                if (*p == '*')
                    stars++;
                else if (*p == '?')
                    marks++;
                p++;
            } while (*p == '*' || *p == '?');
            for (i = 0; i < marks; i++)
                *q++ = '?';
            if (stars > 0)
                *q++ = '*';
        }
    }
    strcpy(s, buf);
    free(buf);
}

/* Matches word against pattern ('*': any characters, '?': one) without
   regard to ASCII case. Returns 0 (match), -1 or -2 (no memory). Vendor quirk:
   it calls ee.c's strFuzzystr, not the copy below. */
/* Residual, 111 lines: the order of the blocks of the last loop, and
   registers. Checked: 42 of 46 branch directions are run (the others cannot
   occur) and the harness output is the same. */
int AbbFuzzyMatch(const char *pattern, const char *word)
{
    char *buf;
    char *p;
    char **part;
    const char *s;
    char *t;
    int stars;
    unsigned int n;
    unsigned int m;
    int i;
    int ret;

    buf = malloc(strlen(pattern) + 1);
    if (buf == 0)
        return -2;
    memset(buf, 0, strlen(pattern) + 1);
    strcpy(buf, pattern);
    stars = 0;
    for (p = buf; *p; p++) {
        if (*p == '*')
            stars++;
    }
    if (strlen(word) < strlen(buf) - stars) {
        free(buf);
        return -1;
    }
    part = malloc((stars + 1) * sizeof(char *));
    if (part == 0) {
        free(buf);
        return -2;
    }
    memset(part, 0, (stars + 1) * sizeof(char *));
    i = 0;
    part[0] = buf;
    p = buf;
    while (*p) {
        if (*p == '*') {
            *p++ = 0;
            i++;
            part[i] = p;
        } else {
            p++;
        }
    }
    s = word;
    ret = -1;
    for (i = 0; i <= stars; i++) {
        if (memcmp(part[i], "", 1) == 0) {
            if (i == stars) {
                ret = 0;
                break;
            }
        } else {
            if (i == 0) {
                t = strFuzzystr(s, part[i]);
                if (t != s)
                    break;
            } else {
                if (i == stars) {
                    n = strlen(s);
                    m = strlen(part[i]);
                    if (n > m)
                        s = s + n - m;
                    t = strFuzzystr(s, part[i]);
                    if (stars == 0 && t != s)
                        break;
                } else {
                    t = strFuzzystr(s, part[i]);
                }
            }
            if (*t == 0)
                break;
            s = t + strlen(part[i]);
            if (i == stars && *s == 0) {
                ret = 0;
                break;
            }
        }
    }
    free(part);
    free(buf);
    return ret;
}

/* As strstr, but '?' in pattern stands for any character and ASCII case does
   not count. Returns the end of s if it is not found. */
char *AbbstrFuzzystr(const char *s, const char *pattern)
{
    int len;
    int plen;
    int i;
    int j;

    len = strlen(s);
    plen = strlen(pattern);
    if (len < plen)
        return (char *)s + len;
    for (i = 0; i < len; i++) {
        for (j = 0; j < plen && i + j < len; j++) {
            if (pattern[j] == '?')
                continue;
            if (LC(pattern[j]) != LC(s[i + j]))
                break;
        }
        if (j == plen)
            break;
    }
    return (char *)s + i;
}

/* Returns 0 or an error number. Vendor quirks: the short reads of the entry
   offsets are not noticed, and most failures leak what was allocated before. */
int ABBREV_EngineInit(const char *file)
{
    unsigned int i;

    if (s_abb)
        return 0;
    s_abb = malloc(sizeof(*s_abb));
    if (s_abb == 0) {
        puts("return ERC_ALLOCMEM_FAIL;");
        return 2;
    }
    memset(s_abb, 0, sizeof(*s_abb));
    s_abb->fp = fopen(file, "rb");
    if (s_abb->fp == 0) {
        free(s_abb);
        s_abb = 0;
        puts("return ERC_FILE_OPEN_FAIL;");
        return 3;
    }
    fseek(s_abb->fp, 0, SEEK_SET);
    if (fread(s_abb->head, 0x40, 1, s_abb->fp) != 1) {
        fclose(s_abb->fp);
        if (s_abb) {
            free(s_abb);
            s_abb = 0;
        }
        puts("return ERC_FILE_HEAD_READ_FAIL;");
        return 4;
    }
    fseek(s_abb->fp, 0x40, SEEK_SET);
    fread(&s_abb->type, 1, 1, s_abb->fp);
    fread(s_abb->info, 0x1c, 1, s_abb->fp);
    if (fread(&s_abb->count, 3, 1, s_abb->fp) != 1) {
        fclose(s_abb->fp);
        if (s_abb) {
            free(s_abb);
            s_abb = 0;
        }
        puts("return ERC_HEADWORD_COUNT_READ_FAIL;");
        return 6;
    }
    fseek(s_abb->fp, 0x60, SEEK_SET);
    if (fread(&s_abb->t1Off, 3, 1, s_abb->fp) != 1) {
        fclose(s_abb->fp);
        if (s_abb) {
            free(s_abb);
            s_abb = 0;
        }
        puts("return ERC_ZIP_TABLE_OFFSET_READ_FAIL;");
        return 7;
    }
    if (fread(&s_abb->t1Len, 2, 1, s_abb->fp) != 1) {
        fclose(s_abb->fp);
        if (s_abb) {
            free(s_abb);
            s_abb = 0;
        }
        puts("return ERC_ZIP_TABLE_SIZE_READ_FAIL;");
        return 8;
    }
    if (fread(&s_abb->t2Off, 3, 1, s_abb->fp) != 1) {
        fclose(s_abb->fp);
        if (s_abb) {
            free(s_abb);
            s_abb = 0;
        }
        puts("return ERC_ZIP_TABLE_OFFSET_READ_FAIL;");
        return 7;
    }
    if (fread(&s_abb->t2Len, 2, 1, s_abb->fp) != 1) {
        fclose(s_abb->fp);
        if (s_abb) {
            free(s_abb);
            s_abb = 0;
        }
        puts("return ERC_ZIP_TABLE_SIZE_READ_FAIL;");
        return 8;
    }
    fseek(s_abb->fp, 0x83, SEEK_SET);
    if (fread(&s_abb->offsOff, 3, 1, s_abb->fp) != 1) {
        fclose(s_abb->fp);
        if (s_abb) {
            free(s_abb);
            s_abb = 0;
        }
        puts("return ERC_INDEX_TABLE_OFFSET_READ_FAIL;");
        return 9;
    }
    s_abb->offCount = s_abb->count;
    s_abb->offs = malloc(s_abb->offCount * 4);
    if (s_abb->offs == 0) {
        fclose(s_abb->fp);
        if (s_abb) {
            free(s_abb);
            s_abb = 0;
        }
        puts("return ERC_ALLOCMEM_FAIL;");
        return 2;
    }
    memset(s_abb->offs, 0, s_abb->offCount * 4);
    fseek(s_abb->fp, s_abb->offsOff + 0x40, SEEK_SET);
    for (i = 0; i < s_abb->offCount; i++)
        fread(&s_abb->offs[i], 3, 1, s_abb->fp);
    if (fread(&s_abb->end, 3, 1, s_abb->fp) != 1) {
        fclose(s_abb->fp);
        if (s_abb) {
            free(s_abb);
            s_abb = 0;
        }
        puts("return ERC_LAST_INDEX_READ_FAIL;");
        return 12;
    }
    fseek(s_abb->fp, 0x98, SEEK_SET);
    if (fread(&s_abb->base, 4, 1, s_abb->fp) != 1) {
        fclose(s_abb->fp);
        if (s_abb) {
            free(s_abb);
            s_abb = 0;
        }
        puts("return ERC_MAIN_ADDR_SIZE_READ_FAIL;");
        return 11;
    }
    s_abb->t1 = malloc(s_abb->t1Len);
    if (s_abb->t1 == 0) {
        fclose(s_abb->fp);
        if (s_abb) {
            free(s_abb);
            s_abb = 0;
        }
        puts("return ERC_ALLOCMEM_FAIL;");
        return 2;
    }
    memset(s_abb->t1, 0, s_abb->t1Len);
    fseek(s_abb->fp, s_abb->t1Off + 0x40, SEEK_SET);
    if (fread(s_abb->t1, s_abb->t1Len, 1, s_abb->fp) != 1) {
        fclose(s_abb->fp);
        if (s_abb->t1) {
            free(s_abb->t1);
            s_abb->t1 = 0;
        }
        free(s_abb);
        s_abb = 0;
        puts("return ERC_ZIP_TABLE_DATA_FAIL;");
        return 10;
    }
    s_abb->t2 = malloc(s_abb->t2Len);
    if (s_abb->t2 == 0) {
        fclose(s_abb->fp);
        if (s_abb) {
            free(s_abb);
            s_abb = 0;
        }
        puts("return ERC_ALLOCMEM_FAIL;");
        return 2;
    }
    memset(s_abb->t2, 0, s_abb->t2Len);
    if (s_abb->t2Off != 0xffffff) {
        fseek(s_abb->fp, s_abb->t2Off + 0x40, SEEK_SET);
        if (fread(s_abb->t2, s_abb->t2Len, 1, s_abb->fp) != 1) {
            fclose(s_abb->fp);
            if (s_abb->t2) {
                free(s_abb->t2);
                s_abb->t2 = 0;
            }
            free(s_abb);
            s_abb = 0;
            puts("return ERC_ZIP_TABLE_DATA_FAIL;");
            return 10;
        }
    }
    return 0;
}

int ABBREV_GetWordListByHeadword(const char *word, int delta, unsigned int n, unsigned int max,
                                 struct AbbWord *list)
{
    unsigned int index;

    if (s_abb == 0)
        return 1;
    index = 0;
    ABBREV_GetIndexByHeadword(word, 1, &index);
    return ABBREV_GetWordListByIndex(index, delta, n, max, list);
}

/* The words from index + delta on: n, at most max. Vendor quirk: the end is
   limited to count + 1, not count; the entries after the last are empty. */
int ABBREV_GetWordListByIndex(unsigned int index, int delta, unsigned int n, unsigned int max,
                              struct AbbWord *list)
{
    struct AbbEntry entry;
    unsigned int i;
    unsigned int end;
    unsigned int k;
    struct AbbWord *p;

    if (s_abb == 0)
        return 1;
    i = index + delta;
    if (i > s_abb->count)
        i = s_abb->count - 1;
    end = i + n;
    if (end > s_abb->count + 1)
        end = s_abb->count + 1;
    p = list;
    for (k = 0; i < end && k < max; i++, k++) {
        memset(&entry, 0, sizeof(entry));
        p->index = i;
        ABBREV_EXGetEntryByIndex(i, &entry, 1);
        strcpy(p->word, entry.head);
        p++;
    }
    return 0;
}

/* The first n words that match a pattern. */
/* Residual, 4 lines: the order of three instructions at the start. Checked:
   all branch directions that can occur are run and the harness output is the
   same. */
int ABBREV_GetFirstWordListByFuzzyHeadword(const char *pattern, unsigned int n,
                                           struct AbbWord *list)
{
    struct AbbEntry entry;
    unsigned int index;
    unsigned int k;

    k = 0;
    for (index = 0; index <= s_abb->count - 1; index++) {
        if (k >= n)
            break;
        if (ABBREV_GetIndexByFuzzyHeadword(pattern, index, 0, &index) == 0) {
            k++;
            memset(&entry, 0, sizeof(entry));
            ABBREV_EXGetEntryByIndex(index, &entry, 1);
            list->index = index;
            strcpy(list->word, entry.head);
            list++;
        }
    }
    return 0;
}

int ABBREV_GetEntryByIndex(unsigned int index, struct AbbEntry *entry)
{
    return ABBREV_EXGetEntryByIndex(index, entry, 0);
}

/* The next (back: previous) match of ctx; buf gets its headword if it fits.
   Returns its index, -1 if there is none. */
/* Residual, 47 lines: the vendor has separate branches for i + 1 and i - 1,
   this adds 1 or -1; the branch targets follow from that. Checked: 35 of 36
   branch directions are run (the other cannot occur) and the harness output
   is the same. */
unsigned int ABBREV_FuzzySearchIndex(struct FuzzySearchContext *ctx, int back, unsigned int size,
                                     char *buf)
{
    unsigned int index;
    char word[0xff];
    char head[0xff];
    unsigned int len;
    unsigned int i;

    if (ctx == 0 || buf == 0)
        return -1;
    if (ctx->current == -1) {
        if (ABBREV_GetIndexByHeadword(ctx->prefix, 1, &index) || index == -1)
            return -1;
    } else if (back == 0) {
        index = ctx->current + 1;
    } else {
        index = ctx->current - 1;
    }
    i = index;
    for (;;) {
        memset(head, 0, sizeof(head));
        if (ABBREV_GetHeadwordByIndex(i, sizeof(head), head))
            return -1;
        memset(word, 0, sizeof(word));
        memcpy(word, head, sizeof(word));
        AbbPreprocHeadword(word);
        if (!StartsWith(word, ctx->prefix)) {
            ctx->end = 1;
            return -1;
        }
        if (FuzzyMatch(ctx, word)) {
            ctx->current = i;
            if (ctx->first == 0)
                ctx->first = i;
            if (!back && i > ctx->highest)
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

/* Returns 0; 1 without a dictionary, else ABBREV_EXGetEntryByIndex's error. */
int ABBREV_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf)
{
    struct AbbEntry entry;
    int ret;

    if (s_abb == 0)
        return 1;
    if (size < 0x80 || buf == 0)
        return 0;
    memset(&entry, 0, sizeof(entry));
    ret = ABBREV_EXGetEntryByIndex(index, &entry, 1);
    if (ret == 0) {
        memset(buf, 0, size);
        strcpy(buf, entry.head);
    }
    return ret;
}

int ABBREV_GetEntryByHeadword(const char *word, struct AbbEntry *entry)
{
    return ABBREV_EXGetEntryByHeadword(word, entry, 0);
}

int ABBREV_EXGetEntryByHeadword(const char *word, struct AbbEntry *entry, int headOnly)
{
    unsigned int index;

    if (s_abb == 0)
        return 1;
    ABBREV_GetIndexByHeadword(word, 1, &index);
    ABBREV_EXGetEntryByIndex(index, entry, headOnly);
    return 0;
}

/* The first match of pattern from index on (back == 1: down from it). start 0
   begins at the pattern's first letter. Returns 0 or 13 (none). */
int ABBREV_GetIndexByFuzzyHeadword(const char *pattern, unsigned int start, int back,
                                   unsigned int *index)
{
    unsigned int first = 0;
    unsigned int last = s_abb->count - 1;
    char word[2] = "";
    struct AbbEntry entry;

    word[1] = 0;
    if (*pattern != '*' && *pattern != '?') {
        if (start == 0) {
            if (back == 1)
                word[0] = *(unsigned char *)pattern + 1;
            else
                word[0] = *(unsigned char *)pattern;
            ABBREV_GetIndexByHeadword(word, 1, &start);
        }
        if (back == 1) {
            word[0] = *(unsigned char *)pattern;
            ABBREV_GetIndexByHeadword(word, 1, &first);
        } else {
            word[0] = *(unsigned char *)pattern + 1;
            ABBREV_GetIndexByHeadword(word, 1, &last);
        }
    }
    if (start > s_abb->count - 1)
        start = s_abb->count - 1;
    if (back == 1) {
        *index = 0;
        /* Vendor quirk: with first == 0 this only ends by a match (start
           wraps). */
        while (start >= first) {
            memset(&entry, 0, sizeof(entry));
            ABBREV_EXGetEntryByIndex(start, &entry, 1);
            AbbPreprocHeadword(entry.head);
            if (AbbFuzzyMatch(pattern, entry.head) == 0) {
                *index = start;
                return 0;
            }
            start--;
        }
    } else {
        *index = s_abb->count - 1;
        while (start <= last) {
            memset(&entry, 0, sizeof(entry));
            ABBREV_EXGetEntryByIndex(start, &entry, 1);
            if (AbbFuzzyMatch(pattern, entry.head) == 0) {
                *index = start;
                return 0;
            }
            start++;
        }
    }
    return 13;
}

static int AbbCompare(unsigned int index, const char *word);
static int AbbCompareIndex(unsigned int index, const char *word);

/* Binary search with compare(index, word); -1 if word is not there and
   nearest is not 1. */
static unsigned int AbbSearch(const char *word, unsigned int last, int nearest,
                             int (*compare)(unsigned int index, const char *word))
{
    unsigned int lo;
    unsigned int hi;
    unsigned int mid;
    int r;

    if (word == 0)
        return 0;
    if (*word == 0)
        return 0;
    if (last == 0)
        return 0;
    if (compare(0, word) > 0 && nearest == 0)
        return -1;
    if (compare(last, word) < 0 && nearest == 0)
        return -1;
    lo = 0;
    hi = last;
    for (;;) {
        if (lo > hi)
            break;
        mid = (lo + hi) >> 1;
        r = compare(mid, word);
        if (r == 0) {
            /* The first of the equal ones. */
            while (compare(mid, word) >= 0) {
                if (compare(mid, word) < 0)
                    return mid - 1;
                mid--;
            }
            return mid + 1;
        }
        if (r < 0) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
            if (mid == 0)
                break;
        }
    }
    if (nearest != 1)
        return -1;
    if (r <= 0 && mid != last)
        mid++;
    return mid;
}

/* The index of word (nearest == 1: or of the word after its place), -1 if
   there is none. Returns 0, 1 without a dictionary. */
/* Residual, 53 lines: registers, and one copy of the address of the compare
   function. Checked: 38 of 40 branch directions are run (the others cannot
   occur) and the harness output is the same. */
int ABBREV_GetIndexByHeadword(const char *word, int nearest, unsigned int *index)
{
    unsigned int i;
    int r;

    if (s_abb == 0)
        return 1;
    i = AbbSearch(word, s_abb->offCount - 1, nearest, AbbCompareIndex);
    if (i == -1) {
        *index = -1;
        return 0;
    }
    r = AbbCompare(i, word);
    if (r == 0)
        r = 0;
    else
        r = r < 0 && i < s_abb->count - 1;
    *index = i + r;
    return 0;
}

static int AbbCompareIndex(unsigned int index, const char *word)
{
    return AbbCompare(index, word);
}

/* Compares entry index's headword with word, both normalised. Vendor quirk: a
   null word, which AbbSearch accepts, crashes here (strlen). */
static int AbbCompare(unsigned int index, const char *word)
{
    struct AbbEntry entry;
    char *buf;
    int ret;

    memset(&entry, 0, sizeof(entry));
    ABBREV_EXGetEntryByIndex(index, &entry, 1);
    AbbPreprocHeadword(entry.head);
    buf = malloc(strlen(word) + 1);
    memset(buf, 0, strlen(word) + 1);
    strcpy(buf, word);
    AbbPreprocHeadword(buf);
    ret = strcmp(entry.head, buf);
    free(buf);
    return ret;
}

/* headOnly == 1: only the headword. Returns 0, 1 (no dictionary), 5 (no such
   entry) or 2 (no memory: the dictionary is closed). */
int ABBREV_EXGetEntryByIndex(unsigned int index, struct AbbEntry *entry, int headOnly)
{
    unsigned int len = 0;
    char tmp[0x800] = "";
    unsigned int bitpos = 0;
    unsigned char *data;

    if (s_abb == 0)
        return 1;
    if (index > s_abb->count - 1)
        return 5;
    fseek(s_abb->fp, s_abb->base + 0x40 + s_abb->offs[index], SEEK_SET);
    fseek(s_abb->fp, len, SEEK_CUR);
    fread(&len, 1, 2, s_abb->fp);
    data = malloc(len);
    if (data == 0) {
        fclose(s_abb->fp);
        if (s_abb->t1) {
            free(s_abb->t1);
            s_abb->t1 = 0;
        }
        free(s_abb);
        s_abb = 0;
        puts("return ERC_ALLOCMEM_FAIL;");
        return 2;
    }
    memset(data, 0, len);
    fread(data, 1, len, s_abb->fp);
    memset(tmp, 0, sizeof(tmp));
    memset(entry, 0, sizeof(*entry));
    unzip_string(s_abb->t1, data, &bitpos, '\t', 0x80, entry->head);
    if (headOnly != 1) {
            unzip_string(s_abb->t1, data, &bitpos, '\t', 0x80, entry->phon);
        if (s_abb->t2Off == 0xffffff)
            unzip_string(s_abb->t1, data, &bitpos, '\n', 0x800, entry->text);
        else
            unzip_mixedstring(s_abb->t1, s_abb->t2, 2, data, &bitpos, '\n', 0x800, entry->text);
    }
    free(data);
    return 0;
}

int ABBREV_EngineUninit(void)
{
    if (s_abb) {
        fclose(s_abb->fp);
        if (s_abb->t1) {
            free(s_abb->t1);
            s_abb->t1 = 0;
        }
        if (s_abb->t2) {
            free(s_abb->t2);
            s_abb->t2 = 0;
        }
        if (s_abb->offs) {
            free(s_abb->offs);
            s_abb->offs = 0;
        }
        free(s_abb);
        s_abb = 0;
        puts("ABBREV_EngineUninit");
    }
    return 0;
}

/* Normalises a headword in place for the comparisons: cuts it at the first
   comma, drops & ' ( ) - . / and folds case. Vendor quirk: 0xa2 should start a
   two-byte character that is dropped or kept as it is, but the unsigned value
   never equals '\xa2' (negative), so its bytes are handled as characters. */
/* Residual, 2 lines: the operand order of one addu. Checked: all branch
   directions outside the dead 0xa2 part are run but one (no characters to
   drop), and the harness output is the same. */
void AbbPreprocHeadword(char *s)
{
    int n1;
    int n2;
    int len;
    int i;
    int j;
    int k;
    char c;
    unsigned char u;

    n1 = strlen((const char *)s_drop);
    n2 = strlen(s_drop2);
    len = strlen(s);
    j = 0;
    for (i = 0; i < len; i++) {
        c = s[i];
        u = c;
        if (c == ',') {
            s[j++] = 0;
            break;
        }
        if (u >= '&' && u <= '/') {
            for (k = 0; k < n1; k++) {
                if (s_drop[k] == u)
                    break;
            }
            if (k < n1)
                continue;
        } else if (u == s_drop2[0]) {
            for (k = 1; k < n2; k++) {
                if ((unsigned char)s_drop2[k] == u)
                    break;
            }
            if (k < n2) {
                i++;
                continue;
            }
            s[j] = c;
            i++;
            s[j + 1] = s[i];
            j += 2;
            continue;
        }
        s[j++] = tolower(c);
    }
    s[j] = 0;
}

unsigned int ABBREV_GetWordCount(void)
{
    if (s_abb == 0)
        return 0;
    return s_abb->count;
}
