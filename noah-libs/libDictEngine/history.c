/*
 * history.c: HR*, the history record: the words that the user has looked up
 * last. The names of the exports are the vendor's, all others ours.
 *
 * The file (little-endian, 0xbb0 bytes when all slots are used):
 *   0x000      "History V1.1", 0 to 32 bytes
 *   0x020      struct HRList: a list through 200 slots, the oldest word first
 *   0x664      not written
 *   0x700      200 slots of struct HRWord
 * Vendor quirk: only 199 of the 200 slots are ever used, see HRScan.
 */
#include "engine.h"

#define HR_LIST_POS     0x20
#define HR_WORDS_POS    0x700
#define HR_SLOTS        200
#define HR_NONE         0xffff

struct HRWord {
    unsigned short dict;
    unsigned int index;
} __attribute__((packed));

struct HRSlot {
    unsigned int pos;           /* of the word in the file */
    unsigned short prev;        /* the next older word's slot or HR_NONE */
    unsigned short next;        /* the next newer one */
} __attribute__((packed));

struct HRList {
    unsigned short count;
    unsigned short first;       /* the oldest word's slot or HR_NONE */
    struct HRSlot slots[HR_SLOTS];
} __attribute__((packed));

/* Return values. */
enum {
    HR_OK = 0,
    HR_NO_FILE = 1,
    HR_NO_MEMORY = 2,
    HR_BAD_PARAMETER = 3,
    HR_LIST_NO_MEMORY = 4,
    HR_READ_ERROR = 5,
    HR_WRITE_ERROR = 6,
    HR_SEEK_ERROR = 9,
    HR_NOT_OPEN = 10,
    HR_REMOVE_ERROR = 11
};

/* What HRScan finds. */
enum HRScanResult {
    HR_SCAN_NO_MEMORY = 0,
    HR_SCAN_FREE = 1,           /* a new word, *slot is free */
    HR_SCAN_KNOWN = 2,          /* the word is in *slot */
    HR_SCAN_FULL = 3,           /* a new word, no slot is free */
    HR_SCAN_ERROR = 4
};

static FILE *s_hrFile;
static unsigned char s_hrOpen;

int HRDeleteAll(const char *path);
int HR_Init(const char *path);
#ifdef NOAH_HOST_PORT
void HR_UnInit(void);
#endif

/* Closes the file and removes it, then starts a new one. Vendor bug: the open
   flag stays set, so that HR_Init does nothing: no file is open afterwards, and
   HR_UnInit closes the closed FILE once more (glibc aborts: double free). */
int HRDeleteAll(const char *path)
{
#ifdef NOAH_HOST_PORT           /* a new file is started, nothing closed twice */
    HR_UnInit();
    remove(path);
#else
    fclose(s_hrFile);
    remove(path);
#endif
    return HR_Init(path);
}

/* Writes the header and an empty list. */
static int HRCreate(void)
{
    char head[32] = {0};
    struct HRList *list;
    struct HRSlot *slot;
    int pos;
    int n;
    int i;

    if (s_hrFile == 0)
        return HR_NOT_OPEN;
    strcpy(head, "History V1.1");
    if (fseek(s_hrFile, 0, SEEK_SET) != 0) {
        perror("HR_InitFile");
        fclose(s_hrFile);
        s_hrFile = 0;
        return HR_SEEK_ERROR;
    }
    n = fwrite(head, 1, sizeof(head), s_hrFile);
    if (n != sizeof(head)) {
        printf("file operation(r/w) returns %d, while %d expected\n", n, 32);
        fclose(s_hrFile);
        s_hrFile = 0;
        return HR_WRITE_ERROR;
    }
    list = malloc(sizeof(*list));
    if (list == 0) {
        fclose(s_hrFile);
        s_hrFile = 0;
        return HR_NO_MEMORY;
    }
    memset(list, 0, sizeof(*list));
    list->first = HR_NONE;
    list->count = 0;
    pos = HR_WORDS_POS;
    for (i = 0; i < HR_SLOTS; i++) {
        slot = &list->slots[i];
        slot->pos = pos;
        slot->prev = HR_NONE;
        slot->next = HR_NONE;
        pos += sizeof(struct HRWord);
    }
    if (fseek(s_hrFile, HR_LIST_POS, SEEK_SET) != 0) {
        perror("HR_InitFile");
        fclose(s_hrFile);
        s_hrFile = 0;
        return HR_SEEK_ERROR;   /* vendor bug: list is not freed */
    }
    n = fwrite(list, sizeof(*list), 1, s_hrFile);
    if (n != 1) {
        fclose(s_hrFile);
        s_hrFile = 0;
        printf("file operation(r/w) returns %d, while %d expected\n", n, 1);
        return HR_WRITE_ERROR;  /* vendor bug: list is not freed */
    }
    free(list);
    s_hrOpen = 1;
    return HR_OK;
}

/* Opens the file or creates it; a damaged one is replaced. */
int HR_Init(const char *path)
{
    char head[32];
    int bad;
    int n;

    if (s_hrOpen)
        return HR_OK;
    s_hrOpen = 0;
    s_hrFile = fopen(path, "rb+");
    if (s_hrFile == 0) {
        s_hrFile = fopen(path, "wb+");
        if (s_hrFile == 0)
            return HR_NO_FILE;
        return HRCreate();
    }
    memset(head, 0, sizeof(head));
    bad = 0;
    if (fseek(s_hrFile, 0, SEEK_END) != 0) {
        perror("HR_Init");
        fclose(s_hrFile);
        return HR_SEEK_ERROR;
    }
    if (ftell(s_hrFile) > HR_WORDS_POS + HR_SLOTS * (int)sizeof(struct HRWord)) {
        bad = 1;
    } else {
        if (fseek(s_hrFile, 0, SEEK_SET) != 0) {
            perror("HR_Init");
            fclose(s_hrFile);
            return HR_SEEK_ERROR;
        }
        n = fread(head, 1, sizeof(head), s_hrFile);
        if (n != sizeof(head)) {
            printf("file operation(r/w) returns %d, while %d expected\n", n, 32);
            bad = 1;
        }
        if (strcmp(head, "History V1.1") != 0)
            bad = 1;
    }
    if (bad) {
        printf("history file broken, gonna recreate it\n");
        fclose(s_hrFile);
        s_hrFile = 0;
        if (remove(path) != 0) {
            perror("HR_Init");
            return HR_REMOVE_ERROR;
        }
        s_hrFile = fopen(path, "wb+");
        if (s_hrFile == 0)
            return HR_NO_FILE;
        return HRCreate();
    }
    s_hrOpen = 1;
    return HR_OK;
}

/* Looks for word; *lastSlot is the newest word's slot. Vendor quirks: of the
   200 slots the last one counts as used even if it is free; the check of cur
   comes after used[cur] is written, so that a damaged list overwrites the
   stack; w is not freed after the first two errors. */
static inline enum HRScanResult HRScan(const struct HRWord *word, unsigned short *slot, unsigned short *lastSlot)
{
    unsigned char used[HR_SLOTS];
    struct HRList *list;
    struct HRWord *w;
    unsigned short last = HR_NONE;
    unsigned short found = 0;
    unsigned short cur;
    unsigned short i;
    enum HRScanResult ret = HR_SCAN_FREE;
    int n;

    list = malloc(sizeof(*list));
    if (list == 0)
        return HR_SCAN_NO_MEMORY;
    memset(list, 0, sizeof(*list));
    w = malloc(sizeof(*w));
    if (w == 0) {
        free(list);
        return HR_SCAN_NO_MEMORY;
    }
    if (fseek(s_hrFile, HR_LIST_POS, SEEK_SET) != 0) {
        perror("HR_ScanWordBook");
        free(list);
        return HR_SCAN_ERROR;
    }
    n = fread(list, sizeof(*list), 1, s_hrFile);
    if (n != 1) {
        printf("file operation(r/w) returns %d, while %d expected\n", n, 1);
        free(list);
        return HR_SCAN_ERROR;
    }
    memset(used, 0, sizeof(used));
    cur = list->first;
    while (cur != HR_NONE) {
        used[cur] = 1;
        memset(w, 0, sizeof(*w));
        if (cur >= HR_SLOTS)
            break;
        if (fseek(s_hrFile, list->slots[cur].pos, SEEK_SET) != 0) {
            perror("HR_ScanWordBook");
            free(list);
            free(w);
            *slot = found;
            *lastSlot = HR_NONE;
            return HR_SCAN_ERROR;
        }
        n = fread(w, sizeof(*w), 1, s_hrFile);
        if (n != 1) {
            printf("file operation(r/w) returns %d, while %d expected\n", n, 1);
            free(list);
            free(w);
            *slot = found;
            *lastSlot = HR_NONE;
            return HR_SCAN_ERROR;
        }
        if (word->index == w->index && word->dict == w->dict) {
            ret = HR_SCAN_KNOWN;
            found = cur;
        }
        last = cur;
        cur = list->slots[cur].next;
    }
    if (ret != HR_SCAN_KNOWN) {
        i = 0;
        while (used[i++] == 1) {
            if (i == HR_SLOTS)
                break;
        }
        if (i == HR_SLOTS) {
            found = list->first;
            ret = HR_SCAN_FULL;
        } else {
            found = i - 1;
            ret = HR_SCAN_FREE;
        }
    }
    free(list);
    free(w);
    *slot = found;
    *lastSlot = last;
    return ret;
}

/* Puts the word into the list as the newest one; the parameters are what
   HRScan found. */
static inline int HRWriteWord(const struct HRWord *word, enum HRScanResult ret, unsigned short slot, unsigned short last)
{
    struct HRList *list;
    unsigned short prev;
    unsigned short next;
    unsigned short n;

    list = malloc(sizeof(*list));
    if (list == 0)
        return HR_NO_MEMORY;
    memset(list, 0, sizeof(*list));
    if (fseek(s_hrFile, HR_LIST_POS, SEEK_SET) != 0) {
        perror("HR_WriteWordIntoFile");
        free(list);
        return HR_SEEK_ERROR;
    }
    n = fread(list, 1, sizeof(*list), s_hrFile);
    if (n != sizeof(*list)) {
        /* Vendor bug: the pointer instead of n. */
#ifdef __mips__
        printf("file operation(r/w) returns %d, while %d expected\n", list, 1604);
#else
        printf("file operation(r/w) returns %d, while %d expected\n", (int)n, 1604);
#endif
        free(list);
        return HR_READ_ERROR;
    }
    switch (ret) {
    case HR_SCAN_FREE:
        list->count++;
        if (last == HR_NONE) {
            list->first = 0;
            list->slots[slot].prev = HR_NONE;
        } else if (slot != last) {
            list->slots[slot].prev = last;
            list->slots[last].next = slot;
        }
        list->slots[slot].next = HR_NONE;
        if (fseek(s_hrFile, list->slots[slot].pos, SEEK_SET) != 0) {
            perror("HR_WriteWordIntoFile");
            free(list);
            return HR_SEEK_ERROR;
        }
        n = fwrite(word, 1, sizeof(*word), s_hrFile);
        if (n != sizeof(*word)) {
            free(list);
            return HR_WRITE_ERROR;
        }
        break;
    case HR_SCAN_NO_MEMORY:
        free(list);
        return HR_NO_MEMORY;
    case HR_SCAN_KNOWN:
        next = list->slots[slot].next;
        if (next == HR_NONE) {
            free(list);
            return HR_OK;
        }
        prev = list->slots[slot].prev;
        if (prev == HR_NONE) {
            list->first = next;
            list->slots[next].prev = HR_NONE;
            list->slots[last].next = slot;
            list->slots[slot].prev = last;
            list->slots[slot].next = HR_NONE;
        } else {
            list->slots[next].prev = prev;
            list->slots[prev].next = next;
            list->slots[last].next = slot;
            list->slots[slot].prev = last;
            list->slots[slot].next = HR_NONE;
        }
        break;
    case HR_SCAN_FULL:
        slot = list->first;
        list->slots[last].next = slot;
        next = list->slots[slot].next;
        list->slots[slot].prev = last;
        list->first = next;
        list->slots[next].prev = HR_NONE;
        list->slots[slot].next = HR_NONE;
        if (fseek(s_hrFile, list->slots[slot].pos, SEEK_SET) != 0) {
            perror("HR_WriteWordIntoFile");
            free(list);
            return HR_SEEK_ERROR;
        }
        n = fwrite(word, 1, sizeof(*word), s_hrFile);
        if (n != sizeof(*word)) {
            free(list);
            return HR_WRITE_ERROR;
        }
        break;
    }
    if (fseek(s_hrFile, HR_LIST_POS, SEEK_SET) != 0) {
        perror("HR_WriteWordIntoFile");
        free(list);
        return HR_SEEK_ERROR;
    }
    n = fwrite(list, 1, sizeof(*list), s_hrFile);
    if (n != sizeof(*list)) {
        printf("file operation(r/w) returns %d, while %d expected\n", n, 1);
        free(list);
        return HR_WRITE_ERROR;
    }
    free(list);
    return HR_OK;
}

/* Adds a word as the newest one, or makes it that; the oldest one goes if all
   slots are used. */
/* Residual, 184 lines: the order of the blocks (the error exits of HRScan, the
   cases of HRWriteWord) and two registers. Checked with the harness: output and
   files the same after about 1100 calls (new and known words, all slots used,
   damaged files, failing mallocs). */
int HRAddAWord(const struct HRWord *word)
{
    unsigned short slot = HR_NONE;
    unsigned short last = HR_NONE;
    enum HRScanResult ret;

    if (word == 0)
        return HR_BAD_PARAMETER;
    ret = HRScan(word, &slot, &last);
    return HRWriteWord(word, ret, slot, last);
}

/* num words from the index-th on, the newest one is 0; size is that of buf in
   bytes. Returns their number or an error, which looks the same. Vendor bugs:
   the slots are not checked, so that an empty list or an index that is too big
   reads far behind the list. */
int HRGetWordList(unsigned short index, unsigned short num, struct HRWord *buf, unsigned int size)
{
    struct HRList *list;
    struct HRWord *w;
    unsigned short count;
    unsigned short cur;
    int n;

    if (size < num * sizeof(*buf))
        return 0;
    list = malloc(sizeof(*list));
    if (list == 0)
        return HR_LIST_NO_MEMORY;
    memset(list, 0, sizeof(*list));
    w = malloc(sizeof(*w));
    if (w == 0) {
        free(list);
        return HR_LIST_NO_MEMORY;
    }
    if (fseek(s_hrFile, HR_LIST_POS, SEEK_SET) != 0) {
        free(list);
        free(w);
        perror("HRGetWordList");
        return HR_SEEK_ERROR;
    }
    n = fread(list, sizeof(*list), 1, s_hrFile);
    if (n != 1)
        printf("file operation(r/w) returns %d, while %d expected\n", n, 1);
#ifdef __mips__
    cur = list->first;
    while (list->slots[cur].next != HR_NONE)
        cur = list->slots[cur].next;
    while (index != 0) {
        cur = list->slots[cur].prev;
        index--;
    }
    count = 0;
    while (cur != HR_NONE && count != num) {
#else
    cur = list->first;
    for (n = 0; n < HR_SLOTS && cur < HR_SLOTS && list->slots[cur].next != HR_NONE; n++)
        cur = list->slots[cur].next;
    while (index != 0 && cur < HR_SLOTS) {
        cur = list->slots[cur].prev;
        index--;
    }
    count = 0;
    while (cur < HR_SLOTS && count != num) {
#endif
        memset(w, 0, sizeof(*w));
        if (fseek(s_hrFile, list->slots[cur].pos, SEEK_SET) != 0) {
            perror("HRGetWordList");
            free(list);
            free(w);
            return HR_SEEK_ERROR;
        }
        n = fread(w, sizeof(*w), 1, s_hrFile);
        if (n != 1)
            printf("file operation(r/w) returns %d, while %d expected\n", n, 1);
        memcpy(&buf[count], w, sizeof(*w));
        count++;
        cur = list->slots[cur].prev;
    }
    free(list);
    free(w);
    return count;
}

int HRGetWordNum(unsigned short *num)
{
    int n;

    if (fseek(s_hrFile, HR_LIST_POS, SEEK_SET) != 0) {
        perror("HRGetWordNum");
        return HR_SEEK_ERROR;
    }
    n = fread(num, sizeof(*num), 1, s_hrFile);
    if (n != 1)
        printf("file operation(r/w) returns %d, while %d expected\n", n, 1);
    return HR_OK;
}

void HR_UnInit(void)
{
    if (s_hrOpen) {
        if (s_hrFile != 0) {
            fclose(s_hrFile);
            s_hrFile = 0;
        }
        s_hrOpen = 0;
    }
}
