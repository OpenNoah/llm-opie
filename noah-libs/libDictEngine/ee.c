/*
 * ee.c: EE_*, the English-English dictionary (eedic: EngEng.bin), and the
 * XX* wildcard helpers. File: a 0x40-byte header, then (offsets count from
 * 0x40) the type, 0x1c bytes, the 24-bit number of entries, two 24-bit
 * offsets with 16-bit lengths (at 0x60 of the file: the tables of unzip_string and
 * unzip_mixedstring), at 0x83 the offset of the 24-bit entry offsets, at 0x98
 * the 32-bit base of the entries. An entry is a 16-bit length and a bit
 * stream of four strings. Names of variables, parameters and fields are ours.
 */
#include "engine.h"

#include <ctype.h>

/* ASCII lower case. */
#define LC(c) (((c) >= 'A' && (c) <= 'Z') ? (char)((c) + ' ') : (c))

/* The open dictionary (0x94 bytes). The 24-bit values are read into the low
   bytes of cleared words. */
struct EEDict {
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

/* What the entry functions fill (0x980 bytes). */
struct EEEntry {
    char head[0x80];
    char phon[0x80];            /* +0x80 the third string */
    char text[0x800];           /* +0x100 */
    char attr[0x80];            /* +0x900 the second string */
};

/* A record of the word list functions. */
struct EEWord {
    unsigned short index;
    char word[0x80];
} __attribute__((packed));

static struct EEDict *s_ee;

int XXFuzzyMatch(const char *pattern, const char *word);
void XXPreprocHeadword(char *s);
char *strFuzzystr(const char *s, const char *pattern);
int EE_GetIndexByHeadword(const char *word, int nearest, unsigned int *index);
int EE_EXGetEntryByIndex(unsigned int index, struct EEEntry *entry, int headOnly);
int EE_EXGetEntryByHeadword(const char *word, struct EEEntry *entry, int headOnly);
int EE_GetWordListByIndex(unsigned int index, int delta, unsigned int n, unsigned int max,
                          struct EEWord *list);
int EE_GetIndexByFuzzyHeadword(const char *pattern, unsigned int start, int back,
                               unsigned int *index);
int EE_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);

/* Removes runs: "**" becomes "*"; of a run of '*' and '?' the '?' come
   first. */
void PreprocFuzzyword(char *s)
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
   regard to ASCII case. Returns 0 (match), -1 or -2 (no memory). */
/* Residual, 66 lines: the order of the blocks of the last loop. Checked: 41
   of 42 branch directions are run (the other cannot occur) and the harness
   output is the same. */
int XXFuzzyMatch(const char *pattern, const char *word)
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
                }
                t = strFuzzystr(s, part[i]);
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
char *strFuzzystr(const char *s, const char *pattern)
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
int EE_EngineInit(const char *file)
{
    unsigned int i;

    if (s_ee)
        return 0;
    s_ee = malloc(sizeof(*s_ee));
    if (s_ee == 0) {
        puts("return ERC_ALLOCMEM_FAIL;");
        return 2;
    }
    memset(s_ee, 0, sizeof(*s_ee));
    s_ee->fp = fopen(file, "rb");
    if (s_ee->fp == 0) {
        free(s_ee);
        s_ee = 0;
        puts("return ERC_FILE_OPEN_FAIL;");
        return 3;
    }
    fseek(s_ee->fp, 0, SEEK_SET);
    if (fread(s_ee->head, 0x40, 1, s_ee->fp) != 1) {
        fclose(s_ee->fp);
        if (s_ee) {
            free(s_ee);
            s_ee = 0;
        }
        puts("return ERC_FILE_HEAD_READ_FAIL;");
        return 4;
    }
    fseek(s_ee->fp, 0x40, SEEK_SET);
    fread(&s_ee->type, 1, 1, s_ee->fp);
    fread(s_ee->info, 0x1c, 1, s_ee->fp);
    if (fread(&s_ee->count, 3, 1, s_ee->fp) != 1) {
        fclose(s_ee->fp);
        if (s_ee) {
            free(s_ee);
            s_ee = 0;
        }
        puts("return ERC_HEADWORD_COUNT_READ_FAIL;");
        return 6;
    }
    fseek(s_ee->fp, 0x60, SEEK_SET);
    if (fread(&s_ee->t1Off, 3, 1, s_ee->fp) != 1) {
        fclose(s_ee->fp);
        if (s_ee) {
            free(s_ee);
            s_ee = 0;
        }
        puts("return ERC_ZIP_TABLE_OFFSET_READ_FAIL;");
        return 7;
    }
    if (fread(&s_ee->t1Len, 2, 1, s_ee->fp) != 1) {
        fclose(s_ee->fp);
        if (s_ee) {
            free(s_ee);
            s_ee = 0;
        }
        puts("return ERC_ZIP_TABLE_SIZE_READ_FAIL;");
        return 8;
    }
    if (fread(&s_ee->t2Off, 3, 1, s_ee->fp) != 1) {
        fclose(s_ee->fp);
        if (s_ee) {
            free(s_ee);
            s_ee = 0;
        }
        puts("return ERC_ZIP_TABLE_OFFSET_READ_FAIL;");
        return 7;
    }
    if (fread(&s_ee->t2Len, 2, 1, s_ee->fp) != 1) {
        fclose(s_ee->fp);
        if (s_ee) {
            free(s_ee);
            s_ee = 0;
        }
        puts("return ERC_ZIP_TABLE_SIZE_READ_FAIL;");
        return 8;
    }
    fseek(s_ee->fp, 0x83, SEEK_SET);
    if (fread(&s_ee->offsOff, 3, 1, s_ee->fp) != 1) {
        fclose(s_ee->fp);
        if (s_ee) {
            free(s_ee);
            s_ee = 0;
        }
        puts("return ERC_INDEX_TABLE_OFFSET_READ_FAIL;");
        return 9;
    }
    s_ee->offCount = s_ee->count;
    s_ee->offs = malloc(s_ee->offCount * 4);
    if (s_ee->offs == 0) {
        fclose(s_ee->fp);
        if (s_ee) {
            free(s_ee);
            s_ee = 0;
        }
        puts("return ERC_ALLOCMEM_FAIL;");
        return 2;
    }
    memset(s_ee->offs, 0, s_ee->offCount * 4);
    fseek(s_ee->fp, s_ee->offsOff + 0x40, SEEK_SET);
    for (i = 0; i < s_ee->offCount; i++)
        fread(&s_ee->offs[i], 3, 1, s_ee->fp);
    if (fread(&s_ee->end, 3, 1, s_ee->fp) != 1) {
        fclose(s_ee->fp);
        if (s_ee) {
            free(s_ee);
            s_ee = 0;
        }
        puts("return ERC_LAST_INDEX_READ_FAIL;");
        return 12;
    }
    fseek(s_ee->fp, 0x98, SEEK_SET);
    if (fread(&s_ee->base, 4, 1, s_ee->fp) != 1) {
        fclose(s_ee->fp);
        if (s_ee) {
            free(s_ee);
            s_ee = 0;
        }
        puts("return ERC_MAIN_ADDR_SIZE_READ_FAIL;");
        return 11;
    }
    s_ee->t1 = malloc(s_ee->t1Len);
    if (s_ee->t1 == 0) {
        fclose(s_ee->fp);
        if (s_ee) {
            free(s_ee);
            s_ee = 0;
        }
        puts("return ERC_ALLOCMEM_FAIL;");
        return 2;
    }
    memset(s_ee->t1, 0, s_ee->t1Len);
    fseek(s_ee->fp, s_ee->t1Off + 0x40, SEEK_SET);
    if (fread(s_ee->t1, s_ee->t1Len, 1, s_ee->fp) != 1) {
        fclose(s_ee->fp);
        if (s_ee->t1) {
            free(s_ee->t1);
            s_ee->t1 = 0;
        }
        free(s_ee);
        s_ee = 0;
        puts("return ERC_ZIP_TABLE_DATA_FAIL;");
        return 10;
    }
    s_ee->t2 = malloc(s_ee->t2Len);
    if (s_ee->t2 == 0) {
        fclose(s_ee->fp);
        if (s_ee) {
            free(s_ee);
            s_ee = 0;
        }
        puts("return ERC_ALLOCMEM_FAIL;");
        return 2;
    }
    memset(s_ee->t2, 0, s_ee->t2Len);
    if (s_ee->t2Off != 0xffffff) {
        fseek(s_ee->fp, s_ee->t2Off + 0x40, SEEK_SET);
        if (fread(s_ee->t2, s_ee->t2Len, 1, s_ee->fp) != 1) {
            fclose(s_ee->fp);
            if (s_ee->t2) {
                free(s_ee->t2);
                s_ee->t2 = 0;
            }
            free(s_ee);
            s_ee = 0;
            puts("return ERC_ZIP_TABLE_DATA_FAIL;");
            return 10;
        }
    }
    return 0;
}

int EE_GetWordListByHeadword(const char *word, int delta, unsigned int n, unsigned int max,
                             struct EEWord *list)
{
    unsigned int index;

    if (s_ee == 0)
        return 1;
    index = 0;
    EE_GetIndexByHeadword(word, 1, &index);
    return EE_GetWordListByIndex(index, delta, n, max, list);
}

/* The words from index + delta on: n, at most max. Vendor quirk: the end is
   limited to count + 1, not count; the entries after the last are empty. */
int EE_GetWordListByIndex(unsigned int index, int delta, unsigned int n, unsigned int max,
                          struct EEWord *list)
{
    struct EEEntry entry;
    unsigned int i;
    unsigned int end;
    unsigned int k;
    struct EEWord *p;

    if (s_ee == 0)
        return 1;
    i = index + delta;
    if (i > s_ee->count)
        i = s_ee->count - 1;
    end = i + n;
    if (end > s_ee->count + 1)
        end = s_ee->count + 1;
    p = list;
    for (k = 0; i < end && k < max; i++, k++) {
        memset(&entry, 0, sizeof(entry));
        p->index = i;
        EE_EXGetEntryByIndex(i, &entry, 1);
        strcpy(p->word, entry.head);
        p++;
    }
    return 0;
}

/* The first n words that match a pattern. */
/* Residual, 4 lines: the order of three instructions at the start. Checked:
   all branch directions that can occur are run and the harness output is the
   same. */
int EE_GetFirstWordListByFuzzyHeadword(const char *pattern, unsigned int n, struct EEWord *list)
{
    struct EEEntry entry;
    unsigned int index;
    unsigned int k;

    k = 0;
    for (index = 0; index <= s_ee->count - 1; index++) {
        if (k >= n)
            break;
        if (EE_GetIndexByFuzzyHeadword(pattern, index, 0, &index) == 0) {
            k++;
            memset(&entry, 0, sizeof(entry));
            EE_EXGetEntryByIndex(index, &entry, 1);
            list->index = index;
            strcpy(list->word, entry.head);
            list++;
        }
    }
    return 0;
}

int EE_GetEntryByIndex(unsigned int index, struct EEEntry *entry)
{
    return EE_EXGetEntryByIndex(index, entry, 0);
}

/* The next (back: previous) match of ctx; buf gets its headword if it fits.
   Returns its index, -1 if there is none. */
/* Residual, 47 lines: the vendor has separate branches for i + 1 and i - 1,
   this adds 1 or -1; the branch targets follow from that. Checked: 35 of 36
   branch directions are run (the other cannot occur) and the harness output
   is the same. */
unsigned int EE_FuzzySearchIndex(struct FuzzySearchContext *ctx, int back, unsigned int size,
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
        if (EE_GetIndexByHeadword(ctx->prefix, 1, &index) || index == -1)
            return -1;
    } else if (back == 0) {
        index = ctx->current + 1;
    } else {
        index = ctx->current - 1;
    }
    i = index;
    for (;;) {
        memset(head, 0, sizeof(head));
        if (EE_GetHeadwordByIndex(i, sizeof(head), head))
            return -1;
        memset(word, 0, sizeof(word));
        memcpy(word, head, sizeof(word));
        XXPreprocHeadword(word);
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

/* Returns 0; 1 without a dictionary, else EE_EXGetEntryByIndex's error. */
int EE_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf)
{
    struct EEEntry entry;
    int ret;

    if (s_ee == 0)
        return 1;
    if (size < 0x80 || buf == 0)
        return 0;
    memset(&entry, 0, sizeof(entry));
    ret = EE_EXGetEntryByIndex(index, &entry, 1);
    if (ret == 0) {
        memset(buf, 0, size);
        strcpy(buf, entry.head);
    }
    return ret;
}

int EE_GetEntryByHeadword(const char *word, struct EEEntry *entry)
{
    return EE_EXGetEntryByHeadword(word, entry, 0);
}

int EE_EXGetEntryByHeadword(const char *word, struct EEEntry *entry, int headOnly)
{
    unsigned int index;

    if (s_ee == 0)
        return 1;
    EE_GetIndexByHeadword(word, 1, &index);
    EE_EXGetEntryByIndex(index, entry, headOnly);
    return 0;
}

/* The first match of pattern from index on (back == 1: down from it). start 0
   begins at the pattern's first letter. Returns 0 or 13 (none). */
int EE_GetIndexByFuzzyHeadword(const char *pattern, unsigned int start, int back,
                               unsigned int *index)
{
    unsigned int first = 0;
    unsigned int last = s_ee->count - 1;
    char word[2] = "";
    struct EEEntry entry;

    word[1] = 0;
    if (*pattern != '*' && *pattern != '?') {
        if (start == 0) {
            if (back == 1)
                word[0] = *(unsigned char *)pattern + 1;
            else
                word[0] = *(unsigned char *)pattern;
            EE_GetIndexByHeadword(word, 1, &start);
        }
        if (back == 1) {
            word[0] = *(unsigned char *)pattern;
            EE_GetIndexByHeadword(word, 1, &first);
        } else {
            word[0] = *(unsigned char *)pattern + 1;
            EE_GetIndexByHeadword(word, 1, &last);
        }
    }
    if (start > s_ee->count - 1)
        start = s_ee->count - 1;
    if (back == 1) {
        *index = 0;
        /* Vendor quirk: with first == 0 this only ends by a match (start
           wraps). */
        while (start >= first) {
            memset(&entry, 0, sizeof(entry));
            EE_EXGetEntryByIndex(start, &entry, 1);
            XXPreprocHeadword(entry.head);
            if (XXFuzzyMatch(pattern, entry.head) == 0) {
                *index = start;
                return 0;
            }
            start--;
        }
    } else {
        *index = s_ee->count - 1;
        while (start <= last) {
            memset(&entry, 0, sizeof(entry));
            EE_EXGetEntryByIndex(start, &entry, 1);
            if (XXFuzzyMatch(pattern, entry.head) == 0) {
                *index = start;
                return 0;
            }
            start++;
        }
    }
    return 13;
}

static int EECompare(unsigned int index, const char *word);
static int EECompareIndex(unsigned int index, const char *word);

/* Binary search with compare(index, word); -1 if word is not there and
   nearest is not 1. */
static unsigned int EESearch(const char *word, unsigned int last, int nearest,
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
        if (r == 0)
            return mid;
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
/* Residual, 48 lines: registers, and one copy of the address of the compare
   function. Checked: 35 of 36 branch directions are run (the other cannot
   occur) and the harness output is the same. */
int EE_GetIndexByHeadword(const char *word, int nearest, unsigned int *index)
{
    unsigned int i;
    int r;

    if (s_ee == 0)
        return 1;
    i = EESearch(word, s_ee->offCount - 1, nearest, EECompareIndex);
    if (i == -1) {
        *index = -1;
        return 0;
    }
    r = EECompare(i, word);
    if (r == 0)
        r = 0;
    else
        r = r < 0 && i < s_ee->count - 1;
    *index = i + r;
    return 0;
}

static int EECompareIndex(unsigned int index, const char *word)
{
    return EECompare(index, word);
}

/* Compares entry index's headword with word, both normalised. Vendor quirk: a
   null word, which EESearch accepts, crashes here (strlen). */
static int EECompare(unsigned int index, const char *word)
{
    struct EEEntry entry;
    char *buf;
    int ret;

    memset(&entry, 0, sizeof(entry));
    EE_EXGetEntryByIndex(index, &entry, 1);
    XXPreprocHeadword(entry.head);
    buf = malloc(strlen(word) + 1);
    memset(buf, 0, strlen(word) + 1);
    strcpy(buf, word);
    XXPreprocHeadword(buf);
    ret = strcmp(entry.head, buf);
    free(buf);
    return ret;
}

/* headOnly == 1: only the headword. Returns 0, 1 (no dictionary), 5 (no such
   entry) or 2 (no memory: the dictionary is closed). */
int EE_EXGetEntryByIndex(unsigned int index, struct EEEntry *entry, int headOnly)
{
    unsigned int len = 0;
    char tmp[0x800] = "";
    unsigned int bitpos = 0;
    unsigned char *data;

    if (s_ee == 0)
        return 1;
    if (index > s_ee->count - 1)
        return 5;
    fseek(s_ee->fp, s_ee->base + 0x40 + s_ee->offs[index], SEEK_SET);
    fseek(s_ee->fp, len, SEEK_CUR);
    fread(&len, 1, 2, s_ee->fp);
    data = malloc(len);
    if (data == 0) {
        fclose(s_ee->fp);
        if (s_ee->t1) {
            free(s_ee->t1);
            s_ee->t1 = 0;
        }
        free(s_ee);
        s_ee = 0;
        puts("return ERC_ALLOCMEM_FAIL;");
        return 2;
    }
    memset(data, 0, len);
    fread(data, 1, len, s_ee->fp);
    memset(tmp, 0, sizeof(tmp));
    memset(entry, 0, sizeof(*entry));
    unzip_string(s_ee->t1, data, &bitpos, '\t', 0x80, entry->head);
    if (headOnly != 1) {
        unzip_string(s_ee->t1, data, &bitpos, '\t', 0x80, entry->attr);
        unzip_string(s_ee->t1, data, &bitpos, '\t', 0x80, entry->phon);
        if (s_ee->t2Off == 0xffffff)
            unzip_string(s_ee->t1, data, &bitpos, '\n', 0x800, entry->text);
        else
            unzip_mixedstring(s_ee->t1, s_ee->t2, 2, data, &bitpos, '\n', 0x800, entry->text);
    }
    free(data);
    return 0;
}

int EE_EngineUninit(void)
{
    if (s_ee) {
        fclose(s_ee->fp);
        if (s_ee->t1) {
            free(s_ee->t1);
            s_ee->t1 = 0;
        }
        if (s_ee->t2) {
            free(s_ee->t2);
            s_ee->t2 = 0;
        }
        if (s_ee->offs) {
            free(s_ee->offs);
            s_ee->offs = 0;
        }
        free(s_ee);
        s_ee = 0;
        puts("EE_EngineUninit");
    }
    return 0;
}

/* Normalises a headword in place for the comparisons: cuts it at the first
   comma, folds case, drops ' - . / and the control characters 0x0b to 0x12 and
   0x1c, and replaces 0x13 to 0x1f by plain letters. */
void XXPreprocHeadword(char *s)
{
    char plain[13] = { ' ', 'o', 'a', 'a', 'c', 'e', 'i', 'e', 'n', ' ', 'e', 'a', 'i' };
    int len;
    int i;
    int j;
    char c;

    len = strlen(s);
    for (i = 0; i < len; i++) {
        if (s[i] == ',') {
            s[i] = 0;
            break;
        }
    }
    len = strlen(s);
    for (i = 0; i < len; i++)
        s[i] = tolower(s[i]);
    len = strlen(s);
    j = 0;
    for (i = 0; i < len; i++) {
        c = s[i];
        s[j] = c;
        switch (c) {
        case 0x1c:
        case '\'':
        case '-':
        case '.':
        case '/':
            j--;
            break;
        default:
            if (c >= 0x0b && c <= 0x12)
                j--;
        }
        j++;
    }
    s[j] = 0;
    len = strlen(s);
    for (i = 0; i < len; i++) {
        if (s[i] >= 0x13 && s[i] <= 0x1f)
            s[i] = plain[s[i] - 0x13];
    }
}

unsigned int EE_GetWordCount(void)
{
    if (s_ee == 0)
        return 0;
    return s_ee->count;
}
