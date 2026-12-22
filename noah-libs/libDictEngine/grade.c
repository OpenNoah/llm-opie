/*
 * grade.c: GRADE_*, the graded dictionary (分级词典, FenJDict.bin; used by
 * gradedic and znbdc). File: a 0x40-byte header, then the positions read by
 * GRADE_DictInit; all offsets count from 0x40. Grade 0 is the whole
 * dictionary, grades 1 to 16 are lists, whose 24-bit offsets are at gradeOff +
 * 2 + grade * 3 and count from gradeOff: a 16-bit number of entries, then their
 * 16-bit entry numbers. Entries count from 0 here. An entry is a 16-bit
 * length and a bit stream of byte codes (unzip_*). Nearly the same as
 * fjxx.c. Names of variables, parameters and fields are ours.
 */
#include "engine.h"

/* The positions in the file (0x24 bytes, packed). */
struct GradeHead {
    unsigned int count;         /* +0x00 number of entries */
    unsigned int table1Off;     /* +0x04 */
    unsigned int table1Size;    /* +0x08 */
    unsigned int table2Off;     /* +0x0c */
    unsigned int table2Size;    /* +0x10 */
    unsigned int indexOff;      /* +0x14 24-bit entry offsets */
    unsigned int entryOff;      /* +0x18 entries */
    unsigned int gradeOff;      /* +0x1c the grades */
    int inited;                 /* +0x20 */
} __attribute__((packed));

/* What GRADE_GetEntryByIndex fills (0x2fe bytes). */
struct GradeEntry {
    char word[0x80];
    char attr[0x80];            /* the second to fourth text (their use: */
    char pinyin[0xff];          /* names are guesses) */
    char text[0xff];
};

static FILE *s_fp;
static unsigned char *s_table1;
static unsigned char *s_table2;
static struct GradeHead s_head;

int GRADE_IndexToMainIndex(int grade, int index, unsigned int *entry);
static int GradeGetMainIndex(unsigned int grade, unsigned int index, unsigned int *entry);
unsigned int GRADE_GetEntryCount(unsigned int grade);
int GRADE_GetEntryByIndex(unsigned int grade, unsigned int index, struct GradeEntry *entry);
int GRADE_GetHeadwordByIndex(unsigned int grade, unsigned int index, unsigned int size, char *buf);
unsigned int GRADE_GetEntryIndexByHeadword(unsigned int grade, const char *word, int nearest);
int GRADE_GetWordlistByIndex(unsigned int grade, unsigned int index, unsigned int max, unsigned int size, char *list);
unsigned int GRADE_FuzzySearchIndex(unsigned int grade, struct FuzzySearchContext *ctx, int back, unsigned int size,
                                    char *buf);
int GRADE_DictFinal(void);
int GRADE_DictInit(const char *file);

/* Returns 1, 0 if the file cannot be opened or there is no memory. */
/* Residual, 2 lines: the test of inited is beqz in the vendor's, blez here; it
   is only ever 0 or 1. (!= 0 moves the blocks: 36 lines.) */
int GRADE_DictInit(const char *file)
{
    if (s_head.inited > 0)
        return 1;
    if (s_fp == 0) {
        s_fp = fopen(file, "rb");
        if (s_fp == 0)
            return 0;
    }
    fseek(s_fp, 0x5d, SEEK_SET);
    fread(&s_head.count, 1, 3, s_fp);
    fseek(s_fp, 0x60, SEEK_SET);
    fread(&s_head.table1Off, 1, 3, s_fp);
    s_head.table1Off += 0x40;
    fseek(s_fp, 0x63, SEEK_SET);
    fread(&s_head.table1Size, 1, 2, s_fp);
    fseek(s_fp, 0x65, SEEK_SET);
    fread(&s_head.table2Off, 1, 3, s_fp);
    s_head.table2Off += 0x40;
    fseek(s_fp, 0x68, SEEK_SET);
    fread(&s_head.table2Size, 1, 2, s_fp);
    fseek(s_fp, 0x83, SEEK_SET);
    fread(&s_head.indexOff, 1, 3, s_fp);
    s_head.indexOff += 0x40;
    fseek(s_fp, 0x98, SEEK_SET);
    fread(&s_head.entryOff, 1, 4, s_fp);
    s_head.entryOff += 0x40;
    fseek(s_fp, 0x9c, SEEK_SET);
    fread(&s_head.gradeOff, 1, 4, s_fp);
    s_head.gradeOff += 0x40;
    if (s_table1 == 0) {
        s_table1 = malloc(s_head.table1Size + 1);
        if (s_table1 == 0) {
            fclose(s_fp);
            s_fp = 0;
            return 0;
        }
        memset(s_table1, 0, s_head.table1Size + 1);
        fseek(s_fp, s_head.table1Off, SEEK_SET);
        fread(s_table1, 1, s_head.table1Size, s_fp);
    }
    if (s_table2 == 0) {
        s_table2 = malloc(s_head.table2Size + 1);
        if (s_table2 == 0) {
            fclose(s_fp);
            s_fp = 0;
            if (s_table1) {
                free(s_table1);
                s_table1 = 0;
            }
            return 0;
        }
        memset(s_table2, 0, s_head.table2Size + 1);
        fseek(s_fp, s_head.table2Off, SEEK_SET);
        fread(s_table2, 1, s_head.table2Size, s_fp);
    }
    s_head.inited = 1;
    return 1;
}

/* Returns 1, 0 if no dictionary is open or fclose fails. Vendor quirk: the
   pointers to the tables stay set, so GRADE_DictInit uses the freed tables
   when it opens the dictionary again, and the next GRADE_DictFinal frees them
   a second time. */
int GRADE_DictFinal(void)
{
    int r;

    if (s_head.inited == 0)
        return 0;
    r = fclose(s_fp);
    s_fp = 0;
    s_head.inited = 0;
    if (r != 0) {
        free(s_table1);
        free(s_table2);
        return 0;
    }
    free(s_table1);
    free(s_table2);
    return 1;
}

/* The next (back: previous) match of ctx; buf (size + 1 bytes) gets its
   headword if it fits. Returns its index, -1 if there is none. */
/* Residual, 39 lines: the vendor has separate branches for i + 1 and i - 1,
   this adds 1 or -1; the branch targets follow from that. Checked: 26 of 28
   branch directions run in the harness, identical; not run: no
   place for the prefix, and the first match on the way back. */
unsigned int GRADE_FuzzySearchIndex(unsigned int grade, struct FuzzySearchContext *ctx, int back, unsigned int size,
                                    char *buf)
{
    unsigned int index;
    unsigned int i;
    unsigned int len;
    unsigned int option;
    char word[0x80];
    char head[0x80];

    if (ctx == 0 || buf == 0)
        return -1;
    memset(buf, 0, size + 1);
    if (ctx->total == 0) {
        index = GRADE_GetEntryIndexByHeadword(grade, ctx->prefix, 1);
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
        if (GRADE_GetHeadwordByIndex(grade, i, sizeof(head), head) == 0)
            return -1;
        memset(word, 0, sizeof(word));
        memcpy(word, head, sizeof(word));
        option = GetSortHeadWordOption();
        SetSortHeadWordOption(0x80);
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

unsigned int GRADE_GetEntryCount(unsigned int grade)
{
    unsigned int count = 0;
    unsigned int off;
    unsigned int base;
    unsigned int pos;

    if (grade == 0) {
        count = s_head.count;
    } else if (grade >= 1 && grade <= 16) {
        base = 0;
        off = 0;
        fseek(s_fp, 0x9c, SEEK_SET);
        fread(&base, 1, 4, s_fp);
        pos = base + 0x40;
        fseek(s_fp, pos + 2 + grade * 3, SEEK_SET);
        if (fread(&off, 1, 3, s_fp) != 3)
            return 0;
        fseek(s_fp, pos + off, SEEK_SET);
        fread(&count, 1, 2, s_fp);
    }
    return count;
}

/* Returns the length of the word, 0 on failure. Vendor quirk: a word of size
   bytes or more is looked at one byte past its end (the buffer has size + 1)
   and copied to buf without its end byte: size + 1 bytes. */
int GRADE_GetHeadwordByIndex(unsigned int grade, unsigned int index, unsigned int size, char *buf)
{
    unsigned short main;
    unsigned int off;
    unsigned int len;
    unsigned int bitpos;
    unsigned int i;
    unsigned char *data;
    char *word;
    int c;

    if (size == 0 || buf == 0)
        return 0;
    bitpos = 0;
    len = 0;
    off = 0;
    main = 0;
    if (index > GRADE_GetEntryCount(grade) - 1)
        return 0;
    if (s_head.inited == 0)
        return 0;
    if (GradeGetMainIndex(grade, index, (unsigned int *)&main) == 0)
        return 0;
    if (fseek(s_fp, s_head.indexOff + main * 3, SEEK_SET))
        return 0;
    if (fread(&off, 1, 3, s_fp) != 3)
        return 0;
    off += s_head.entryOff;
    if (fseek(s_fp, off, SEEK_SET))
        return 0;
    if (fread(&len, 1, 2, s_fp) == 0)
        return 0;
    data = malloc(size + 1);
    word = malloc(size + 1);
    memset(data, 0, size + 1);
    memset(word, 0, size + 1);
    if (fseek(s_fp, off + 2, SEEK_SET)) {
        if (word)
            free(word);
        if (data)
            free(data);
        return 0;
    }
    fread(data, 1, len < size ? len : size, s_fp);
    for (i = 0; i < size; i++) {
        word[i] = c = unzip_byte(s_table1, data, &bitpos);
        if (c == '\t') {
            word[i] = 0;
            break;
        }
    }
    if (i < size || word[i] == 0) {
        strcpy(buf, word);
        if (word)
            free(word);
        if (data)
            free(data);
        return strlen(buf);
    }
    if (word)
        free(word);
    if (data)
        free(data);
    return 0;
}

/* Up to max words from index on, 0x80 bytes each; size bytes of list are
   cleared. Returns their number. Vendor quirks: the running number is added to
   the index, so these are the entries index, index + 1, + 3, + 6, + 10 and so
   on; and the last entry of the grade is never included. */
/* Residual, 4 lines: list == 0 returns through another register. Checked: all
   branch directions run in the harness, identical. */
int GRADE_GetWordlistByIndex(unsigned int grade, unsigned int index, unsigned int max, unsigned int size, char *list)
{
    unsigned int last;
    unsigned int i;
    unsigned int p;
    char *q;

    last = GRADE_GetEntryCount(grade) - 1;
    if (list == 0)
        return 0;
    memset(list, 0, size);
    i = 0;
    p = index;
    while (i < max && p < last) {
        GRADE_GetHeadwordByIndex(grade, p, 0x80, list + i * 0x80);
        i++;
        p += i;
    }
    return i;
}

/* The number of entry index of a grade (0: index itself). Vendor quirk: it sets
   32 bits, but the callers pass the address of a 16-bit variable, so the two
   bytes after that are set too (to 0, unless index is above 0xffff). */
static int GradeGetMainIndex(unsigned int grade, unsigned int index, unsigned int *entry)
{
    unsigned int n;

    if (grade == 0) {
        n = index;
    } else {
        if (grade - 1 >= 16)
            return 0;
        if (GRADE_IndexToMainIndex(grade, index, &n) == 0)
            return 0;
    }
    *entry = n;
    return 1;
}

/* Returns 1, 0 on failure. */
int GRADE_GetEntryByIndex(unsigned int grade, unsigned int index, struct GradeEntry *entry)
{
    unsigned int size = 0;
    unsigned int bitpos = 0;
    unsigned int off = 0;
    unsigned short main = 0;
    unsigned char *data;
    int ret;

    if (index > GRADE_GetEntryCount(grade) - 1)
        return 0;
    if (GradeGetMainIndex(grade, index, (unsigned int *)&main) == 0)
        return 0;
    if (s_head.inited == 0)
        return 0;
    if (fseek(s_fp, s_head.indexOff + main * 3, SEEK_SET))
        return 0;
    if (fread(&off, 1, 3, s_fp) != 3)
        return 0;
    off += s_head.entryOff;
    fseek(s_fp, off, SEEK_SET);
    if (fread(&size, 1, 2, s_fp) != 2)
        return 0;
    data = malloc(size + 1);
    if (data == 0)
        return 0;
    if (fseek(s_fp, off + 2, SEEK_SET)) {
        free(data);
        return 0;
    }
    if (fread(data, 1, size, s_fp) != size) {
        free(data);
        return 0;
    }
    memset(entry, 0, sizeof(*entry));
    if (unzip_string(s_table1, data, &bitpos, '\t', 0x80, entry->word) == 0) {
        ret = 0;
    } else if (unzip_mixedstring(s_table1, s_table2, 2, data, &bitpos, '\t', 0x80, entry->attr) == 0) {
        ret = 0;
    } else if (unzip_mixedstring(s_table1, s_table2, 2, data, &bitpos, '\t', 0xff, entry->pinyin) == 0) {
        ret = 0;
    } else {
        ret = unzip_mixedstring(s_table1, s_table2, 2, data, &bitpos, '\n', 0xff, entry->text);
    }
    free(data);
    return ret;
}

/* Entry number index of a grade (1 to 16). Returns 1, 0 on failure. */
/* Residual, 2 lines: the operand order of one addu. */
int GRADE_IndexToMainIndex(int grade, int index, unsigned int *entry)
{
    unsigned int off = 0;
    int base;

    base = s_head.gradeOff;
    fseek(s_fp, base + 2 + grade * 3, SEEK_SET);
    if (fread(&off, 1, 3, s_fp) != 3)
        return 0;
    if (fseek(s_fp, (off + 2) + (base + index * 2), SEEK_SET))
        return 0;
    if (fread(&off, 1, 2, s_fp) != 2)
        return 0;
    *entry = off;
    return 1;
}

/* Binary search; of equal words the first. -1 if word is not there, with
   nearest == 1 the place after it. Vendor quirk: a word equal to those down to
   entry 1 gives 0 without looking at entry 0. */
unsigned int GRADE_GetEntryIndexByHeadword(unsigned int grade, const char *word, int nearest)
{
    char head[0x80] = "";
    unsigned int lo;
    unsigned int hi;
    unsigned int mid;
    unsigned int count;
    unsigned int option;
    int r;

    lo = 0;
    hi = GRADE_GetEntryCount(grade) - 1;
    count = GRADE_GetEntryCount(grade);
    do {
        mid = (lo + hi) >> 1;
        memset(head, 0, sizeof(head));
        if (GRADE_GetHeadwordByIndex(grade, mid, sizeof(head), head) == -1)
            return -1;
        option = GetSortHeadWordOption();
        SetSortHeadWordOption(0x80);
        r = WordCmp(word, head);
        SetSortHeadWordOption(option);
        if (r == 0) {
            while (--mid) {
                memset(head, 0, sizeof(head));
                if (GRADE_GetHeadwordByIndex(grade, mid, sizeof(head), head) == -1)
                    return -1;
                option = GetSortHeadWordOption();
                SetSortHeadWordOption(0x80);
                r = WordCmp(word, head);
                SetSortHeadWordOption(option);
                if (r != 0)
                    return mid + 1;
            }
            return mid;
        }
        if (r < 0) {
            if (mid == 0)
                break;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    } while (lo <= hi);
    if (nearest != 1)
        return -1;
    if (r < 0)
        return mid;
    if (mid == count - 1)
        return mid;
    return mid + 1;
}
