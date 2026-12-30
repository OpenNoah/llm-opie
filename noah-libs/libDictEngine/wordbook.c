/*
 * wordbook.c: WB*, the word book: groups of words that the user collects, one
 * set of groups for each of two books (0 English, 1 Chinese). The names of the
 * exports are the vendor's, all others ours.
 *
 * The file (little-endian):
 *   0x00       struct WBHeader
 *   0x40       struct WBBook for each book
 *   0x80       for each book: 50 x struct WBGroup, then for each group 100 x
 *              struct WBEntry. A book's part is written when its first group is
 *              made; until then it is not there or zeros.
 * Groups and entries are linked lists through their slots, WB_NONE ends them.
 */
#include "engine.h"

#define WB_BOOKS_POS    0x40
#define WB_DATA_POS     0x80
#define WB_GROUPS       50      /* of a book */
#define WB_WORDS        100     /* of a group */
#define WB_NAME_LEN     32
#define WB_NONE         0xffff

/* The callers' tagWord. */
struct WBWord {
    unsigned short dict;
    unsigned int index;
} __attribute__((packed));

struct WBHeader {
    char magic[16];             /* "WordBook.bin" */
    unsigned int version;       /* +0x10 0x10001 */
    unsigned int date;          /* +0x14 0x20061226 */
    unsigned short books;       /* +0x18 */
    unsigned short groups;      /* +0x1a of a book */
    unsigned short words;       /* +0x1c of a group */
    unsigned int booksPos;      /* +0x1e */
} __attribute__((packed));

struct WBBook {
    unsigned short count;       /* of its groups */
    unsigned short first;       /* the first group's slot */
    unsigned short def;         /* the default group's slot or WB_NONE */
    unsigned int groupsPos;     /* +6 */
} __attribute__((packed));

struct WBGroup {
    unsigned short next;
    unsigned short count;       /* of its words */
    unsigned int wordsPos;      /* +4 */
    unsigned short first;       /* +8 the first word's slot */
    char name[WB_NAME_LEN];     /* +0xa */
} __attribute__((packed));

struct WBEntry {
    struct WBWord word;
    unsigned short prev;        /* +6 */
    unsigned short next;
} __attribute__((packed));

/* Return values. */
enum {
    WB_NO_MEMORY = 0,
    WB_CREATE_ERROR = 1,
    WB_BOOK_ERROR = 2,
    WB_OPEN_ERROR = 3,
    WB_NEW_GROUP_ERROR = 4,
    WB_GROUP_EXISTS = 5,
    WB_BOOK_FULL = 6,
    WB_RENAME_ERROR = 7,
    WB_NEW_NAME_EXISTS = 8,
    WB_DELETE_GROUP_ERROR = 9,
    WB_NUM_ERROR = 10,
    WB_LIST_ERROR = 11,
    WB_SET_DEFAULT_ERROR = 12,
    WB_GET_DEFAULT_ERROR = 13,
    WB_NO_DEFAULT = 14,
    WB_GROUP_ERROR = 15,
    WB_ADD_ERROR = 16,
    WB_WORD_EXISTS = 17,
    WB_GROUP_FULL = 18,
    WB_DELETE_WORD_ERROR = 19,
    WB_WORD_ERROR = 20,
    WB_TOTAL_ERROR = 21,
    WB_OK = 22
};

static FILE *s_wbFile;
static unsigned char s_wbOpen;

static int WBReadBook(int dict, struct WBBook *book);
static int WBFindGroup(int dict, const char *name, struct WBGroup *found, int *groupPos);
static int WBWriteNewGroup(int dict, struct WBBook *book, const char *name, unsigned short last, unsigned short slot);
int WBGetGroupNum(int dict, unsigned short *num);

/* Writes the header and the empty books. */
/* Residual, 4 lines: when the counter is set to 0. */
static int WBCreateFile(void)
{
    struct WBHeader *header;
    struct WBBook *book;
    int size;
    unsigned short i;
    int pos;
    short n;

    header = malloc(sizeof(*header));
    if (header == 0)
        return WB_NO_MEMORY;
    memset(header, 0, sizeof(*header));
    strcpy(header->magic, "WordBook.bin");
    header->date = 0x20061226;
    header->version = 0x10001;
    header->books = 2;
    header->groups = WB_GROUPS;
    header->words = WB_WORDS;
    header->booksPos = WB_BOOKS_POS;
    fseek(s_wbFile, 0, SEEK_SET);
    n = fwrite(header, 1, sizeof(*header), s_wbFile);
    if (n != sizeof(*header)) {
        free(header);
        return WB_CREATE_ERROR;
    }
    book = malloc(sizeof(*book));
    if (book == 0) {
        free(header);
        return WB_NO_MEMORY;
    }
    size = header->groups * (header->words * sizeof(struct WBEntry) + sizeof(struct WBGroup));
    memset(book, 0, sizeof(*book));
    book->first = WB_NONE;
    book->def = WB_NONE;
    pos = WB_DATA_POS;
    fseek(s_wbFile, header->booksPos, SEEK_SET);
    for (i = 0; i < header->books; i++) {
        book->groupsPos = pos;
        pos += size;
        n = fwrite(book, 1, sizeof(*book), s_wbFile);
        if (n != sizeof(*book)) {
            free(book);
            free(header);
            return WB_CREATE_ERROR;
        }
    }
    free(header);
    free(book);
    return WB_OK;
}

/* Opens the file or creates it; a damaged one is replaced. Vendor bug: the
   damaged file's FILE stays open. */
int WBInit(const char *path)
{
    unsigned short num1[2];
    unsigned short num0[2];
    char magic[16];
    int bad;
    int ret1;
    int ret0;
    int ret;

    if (s_wbOpen)
        return WB_OK;
    s_wbFile = fopen(path, "rb+");
    if (s_wbFile == 0) {
        s_wbFile = fopen(path, "wb+");
        if (s_wbFile == 0)
            return WB_OPEN_ERROR;
        fclose(s_wbFile);
        s_wbFile = fopen(path, "rb+");
        ret = WBCreateFile();
        if (ret != WB_OK) {
            remove(path);
            return ret;
        }
        s_wbOpen = 1;
    } else {
        memset(magic, 0, sizeof(magic));
        fseek(s_wbFile, 0, SEEK_SET);
        fread(magic, 1, sizeof(magic), s_wbFile);
        bad = strcmp(magic, "WordBook.bin");
        ret1 = WBGetGroupNum(1, num1);
        ret0 = WBGetGroupNum(0, num0);
        if (bad != 0 || ret1 != WB_OK || ret0 != WB_OK) {
            remove(path);
            s_wbFile = fopen(path, "wb+");
            if (s_wbFile == 0)
                return WB_OPEN_ERROR;
            ret = WBCreateFile();
            if (ret != WB_OK) {
                fclose(s_wbFile);
                remove(path);
                return ret;
            }
        }
    }
    s_wbOpen = 1;
    return WB_OK;
}

void WBUnInit(void)
{
    if (s_wbOpen) {
        fclose(s_wbFile);
        s_wbOpen = 0;
    }
}

/* Vendor bug: only half of the old name is cleared: the end of a long one stays
   in the file behind the new one's 0. */
/* Residual, 138 lines (17 without the names of registers): the vendor keeps the
   address of group.name on the stack and loads the constant 1 before the loop. Checked
   with the harness: the files are the same; and by reading, every block paired. */
int WBRenameAGroup(int dict, const char *oldName, const char *newName)
{
    struct WBGroup group;
    struct WBBook *book;
    unsigned short found;
    unsigned short cur;
    unsigned short count;
    int pos;
    short n;

    book = malloc(sizeof(*book));
    if (book == 0)
        return WB_NO_MEMORY;
    memset(book, 0, sizeof(*book));
    if ( WBReadBook(dict, book) != WB_OK ) {
        free(book);
        return WB_RENAME_ERROR;
    }
    if ( book->count == 0 ) {
        free(book);
        return WB_RENAME_ERROR;
    }
    if (strcmp(oldName, newName) == 0) {
        free(book);
        return WB_OK;
    }
    count = book->count;
    cur = book->first;
    found = WB_NONE;
    pos = book->groupsPos + cur * sizeof(struct WBGroup);
    while (count--) {
        memset(&group, 0, sizeof(group));
        fseek(s_wbFile, pos, SEEK_SET);
        n = fread(&group, sizeof(group), 1, s_wbFile);
        if (n != 1) {
            free(book);
            return WB_RENAME_ERROR;
        }
        if (strcmp(newName, group.name) == 0) {
            free(book);
            return WB_NEW_NAME_EXISTS;
        }
        if (strcmp(oldName, group.name) == 0)
            found = cur;
        cur = group.next;
        pos = book->groupsPos + cur * sizeof(struct WBGroup);
    }
    if (found == WB_NONE) {
        free(book);
        return WB_RENAME_ERROR;
    }
    pos = book->groupsPos + found * sizeof(struct WBGroup);
    memset(&group, 0, sizeof(group));
    fseek(s_wbFile, pos, SEEK_SET);
    n = fread(&group, sizeof(group), 1, s_wbFile);
    if (n != 1) {
        free(book);
        return WB_RENAME_ERROR;
    }
    memset(group.name, 0, 16);      /* vendor bug: not all of it */
    strcpy(group.name, newName);
    fseek(s_wbFile, pos, SEEK_SET);
    n = fwrite(&group, 1, sizeof(group), s_wbFile);
    if (n != sizeof(group)) {
        free(book);
        return WB_RENAME_ERROR;
    }
    free(book);
    return WB_OK;
}

/* size: of name, at least WB_NAME_LEN. */
int WBGetDefaultGroup(int dict, char *name, unsigned short size)
{
    struct WBGroup group;
    struct WBBook *book;
    short n;

    if (size < WB_NAME_LEN)
        return WB_NUM_ERROR;
    book = malloc(sizeof(*book));
    if (book == 0)
        return WB_NO_MEMORY;
    memset(book, 0, sizeof(*book));
    if (WBReadBook(dict, book) != WB_OK) {
        free(book);
        return WB_NUM_ERROR;
    }
    if (book->def == WB_NONE) {
        free(book);
        return WB_NO_DEFAULT;
    }
    if (book->count != 0) {
        memset(&group, 0, sizeof(group));
        fseek(s_wbFile, book->groupsPos + book->def * sizeof(struct WBGroup), SEEK_SET);
        n = fread(&group, sizeof(group), 1, s_wbFile);
        if (n == 1) {
            memset(name, 0, size);
            strcpy(name, group.name);
            free(book);
            return WB_OK;
        }
    }
    free(book);
    return WB_GET_DEFAULT_ERROR;
}

/* The first free slot of a book. */
static int WBFreeSlot(const unsigned char *used)
{
    int i;

    for (i = 0; i < WB_WORDS; i++) {
        if (used[i] == 0)
            return i;
    }
    return 0;
}

/* Vendor quirk: slots read from the file are not checked: a damaged one writes
   behind used[] (also in WBAddWordToGroup). */
/* Residual, 175 lines (21 without the names of registers): where gcc loads the
   constants -1, 42 and 0xffff, and a mask of the free slot to 16 bits. Checked
   with the harness: the files are the same; and by reading, every block paired. */
int WBCreateNewGroup(int dict, const char *name)
{
    unsigned char used[100];
    struct WBGroup group;
    struct WBBook *book;
    unsigned short last;
    int pos;
    unsigned short i;
    int ret;
    int words;
    short n;

    book = malloc(sizeof(*book));
    if (book == 0)
        return WB_NO_MEMORY;
    memset(book, 0, sizeof(*book));
    if (WBReadBook(dict, book) != WB_OK) {
        free(book);
        return WB_NEW_GROUP_ERROR;
    }
    if (book->count >= WB_GROUPS) {
        free(book);
        return WB_BOOK_FULL;
    }
    if (book->count != 0) {
        last = book->first;
        memset(used, 0, sizeof(used));
#ifndef __mips__
        if (last >= WB_GROUPS) {
            ret = WB_NEW_GROUP_ERROR;
            goto out;
        }
#endif
        used[last] = 1;
        pos = book->groupsPos + last * sizeof(struct WBGroup);
        for (;;) {
            memset(&group, 0, sizeof(group));
            fseek(s_wbFile, pos, SEEK_SET);
            n = fread(&group, sizeof(group), 1, s_wbFile);
            if (n != 1) {
                ret = WB_NEW_GROUP_ERROR;
                goto out;
            }
            if (strcmp(name, group.name) == 0) {
                ret = WB_GROUP_EXISTS;
                goto out;
            }
            if (group.next == WB_NONE)
                break;
            last = group.next;
#ifndef __mips__
            if (last >= WB_GROUPS || used[last]) {
                ret = WB_NEW_GROUP_ERROR;
                goto out;
            }
#endif
            used[last] = 1;
            pos = book->groupsPos + last * sizeof(struct WBGroup);
        }
        ret = WBWriteNewGroup(dict, book, name, last, WBFreeSlot(used));
    } else {
        /* The book's first group: writes all the empty groups. */
        pos = book->groupsPos;
        memset(&group, 0, sizeof(group));
        group.next = WB_NONE;
        group.first = WB_NONE;
        group.count = 0;
        fseek(s_wbFile, pos, SEEK_SET);
        words = pos + WB_GROUPS * sizeof(struct WBGroup);
        for (i = 0; i < WB_GROUPS; i++) {
            group.wordsPos = words;
            n = fwrite(&group, 1, sizeof(group), s_wbFile);
            if (n != sizeof(group)) {
                ret = WB_NEW_GROUP_ERROR;
                goto out;
            }
            words += WB_WORDS * sizeof(struct WBEntry);
        }
        book->def = WB_NONE;
        book->first = 0;
        ret = WBWriteNewGroup(dict, book, name, WB_NONE, 0);
    }
out:
    free(book);
    return ret;
}

/* Makes the group in slot and puts it behind the one in last. Vendor quirk:
   the name's length is not checked. */
static int WBWriteNewGroup(int dict, struct WBBook *book, const char *name, unsigned short last, unsigned short slot)
{
    struct WBGroup *group;
    int pos;
    short n;

    group = malloc(sizeof(*group));
    if (group == 0)
        return WB_NO_MEMORY;
    pos = book->groupsPos + slot * sizeof(struct WBGroup);
    memset(group, 0, sizeof(*group));
    fseek(s_wbFile, pos, SEEK_SET);
    n = fread(group, sizeof(*group), 1, s_wbFile);
    if (n != 1) {
        free(group);
        return WB_NEW_GROUP_ERROR;
    }
    group->next = WB_NONE;
    group->first = WB_NONE;
    group->count = 0;
    memset(group->name, 0, sizeof(group->name));
#ifdef __mips__
    strcpy(group->name, name);
#else
    strncpy(group->name, name, sizeof(group->name) - 1);
#endif
    fseek(s_wbFile, pos, SEEK_SET);
    n = fwrite(group, 1, sizeof(*group), s_wbFile);
    if (n != sizeof(*group)) {
        free(group);
        return WB_NEW_GROUP_ERROR;
    }
    if (last != WB_NONE) {
        pos = book->groupsPos + last * sizeof(struct WBGroup);
        memset(group, 0, sizeof(*group));
        fseek(s_wbFile, pos, SEEK_SET);
        n = fread(group, sizeof(*group), 1, s_wbFile);
        if (n != 1) {
            free(group);
            return WB_NEW_GROUP_ERROR;
        }
        group->next = slot;
        fseek(s_wbFile, pos, SEEK_SET);
        n = fwrite(group, 1, sizeof(*group), s_wbFile);
        if (n != sizeof(*group)) {
            free(group);
            return WB_NEW_GROUP_ERROR;
        }
    }
    book->count++;
    fseek(s_wbFile, WB_BOOKS_POS + dict * sizeof(struct WBBook), SEEK_SET);
    n = fwrite(book, 1, sizeof(*book), s_wbFile);
    if (n != sizeof(*book)) {
        free(group);
        return WB_NEW_GROUP_ERROR;
    }
    free(group);
    return WB_OK;
}

/* If it is the default group, the first one becomes that. */
/* Residual, 118 lines (21 without the names of registers): the vendor loads the
   constant 1 before the loop; reloads of s_wbFile's address. Checked
   with the harness: the files are the same; and by reading, every block paired. */
int WBDeleteAGroup(int dict, const char *name)
{
    struct WBGroup group;
    struct WBBook *book;
    unsigned short prev;
    unsigned short cur;
    unsigned short next;
    unsigned short count;
    int pos;
    short n;

    book = malloc(sizeof(*book));
    if (book == 0)
        return WB_NO_MEMORY;
    memset(book, 0, sizeof(*book));
    if (WBReadBook(dict, book) != WB_OK || book->count == 0) {
        free(book);
        return WB_DELETE_GROUP_ERROR;
    }
    count = book->count;
    cur = book->first;
    prev = WB_NONE;
    pos = book->groupsPos + cur * sizeof(struct WBGroup);
    while (count--) {
        memset(&group, 0, sizeof(group));
        fseek(s_wbFile, pos, SEEK_SET);
        n = fread(&group, sizeof(group), 1, s_wbFile);
        if (n != 1) {
            free(book);
            return WB_DELETE_GROUP_ERROR;
        }
        if (strcmp(group.name, name) == 0)
            goto found;
        prev = cur;
        cur = group.next;
        pos = book->groupsPos + cur * sizeof(struct WBGroup);
    }
    free(book);
    return WB_DELETE_GROUP_ERROR;
found:
    next = group.next;
    if (prev == WB_NONE) {
        book->first = next;
    } else {
        pos = book->groupsPos + prev * sizeof(struct WBGroup);
        memset(&group, 0, sizeof(group));
        fseek(s_wbFile, pos, SEEK_SET);
        n = fread(&group, sizeof(group), 1, s_wbFile);
        if (n != 1) {
            free(book);
            return WB_DELETE_GROUP_ERROR;
        }
        group.next = next;
        fseek(s_wbFile, pos, SEEK_SET);
        n = fwrite(&group, 1, sizeof(group), s_wbFile);
        if (n != sizeof(group)) {
            free(book);
            return WB_DELETE_GROUP_ERROR;
        }
    }
    if (book->def == cur)
        book->def = book->first;
    book->count--;
    fseek(s_wbFile, WB_BOOKS_POS + dict * sizeof(struct WBBook), SEEK_SET);
    n = fwrite(book, 1, sizeof(*book), s_wbFile);
    if (n != sizeof(*book)) {
        free(book);
        return WB_DELETE_GROUP_ERROR;
    }
    free(book);
    return WB_OK;
}

/* Residual, 46 lines: registers only. Checked with the harness. */
int WBSetDefaultGroup(int dict, const char *name)
{
    struct WBGroup group;
    struct WBBook *book;
    unsigned short cur;
    unsigned short count;
    int pos;
    short n;

    book = malloc(sizeof(*book));
    if (book == 0)
        return WB_NO_MEMORY;
    memset(book, 0, sizeof(*book));
    if ( WBReadBook(dict, book) != WB_OK ) {
        free(book);
        return WB_SET_DEFAULT_ERROR;
    }
    if ( book->count == 0 ) {
        free(book);
        return WB_SET_DEFAULT_ERROR;
    }
    count = book->count;
    cur = book->first;
    pos = book->groupsPos + cur * sizeof(struct WBGroup);
    while (count--) {
        memset(&group, 0, sizeof(group));
        fseek(s_wbFile, pos, SEEK_SET);
        n = fread(&group, sizeof(group), 1, s_wbFile);
        if (n != 1) {
            free(book);
            return WB_SET_DEFAULT_ERROR;
        }
        if (strcmp(group.name, name) == 0)
            break;
        cur = group.next;
        pos = book->groupsPos + cur * sizeof(struct WBGroup);
    }
    if (cur != WB_NONE) {
        book->def = cur;
        fseek(s_wbFile, WB_BOOKS_POS + dict * sizeof(struct WBBook), SEEK_SET);
        n = fwrite(book, 1, sizeof(*book), s_wbFile);
        if (n == sizeof(*book)) {
            free(book);
            return WB_OK;
        }
    }
    free(book);
    return WB_SET_DEFAULT_ERROR;
}

/* No default group from now on. */
int WBDefaultGroupCacel(int dict)
{
    struct WBBook *book;
    short n;

    book = malloc(sizeof(*book));
    if (book == 0)
        return WB_NO_MEMORY;
    memset(book, 0, sizeof(*book));
    if (WBReadBook(dict, book) != WB_OK) {
        free(book);
        return WB_SET_DEFAULT_ERROR;
    }
    book->def = WB_NONE;
    fseek(s_wbFile, WB_BOOKS_POS + dict * sizeof(struct WBBook), SEEK_SET);
    n = fwrite(book, 1, sizeof(*book), s_wbFile);
    if (n != sizeof(*book)) {
        free(book);
        return WB_SET_DEFAULT_ERROR;
    }
    free(book);
    return WB_OK;
}

int WBDeleteWordFromGroup(int dict, const char *name, const struct WBWord *word)
{
    struct WBGroup group;
    struct WBEntry entry;
    int groupPos = 0;
    unsigned short prev;
    unsigned short next;
    unsigned short cur;
    unsigned short count;
    int pos;
    short n;

    if (WBFindGroup(dict, name, &group, &groupPos) != WB_OK || group.count == 0)
        return WB_DELETE_WORD_ERROR;
    count = group.count;
    cur = group.first;
    prev = WB_NONE;
    next = WB_NONE;
    pos = group.wordsPos + cur * sizeof(struct WBEntry);
    while (count--) {
        memset(&entry, 0, sizeof(entry));
        fseek(s_wbFile, pos, SEEK_SET);
        n = fread(&entry, sizeof(entry), 1, s_wbFile);
        if (n != 1)
            return WB_DELETE_WORD_ERROR;
        if (memcmp(&entry, word, sizeof(*word)) == 0) {
            prev = entry.prev;
            next = entry.next;
            break;
        }
        cur = entry.next;
        pos = group.wordsPos + cur * sizeof(struct WBEntry);
    }
    if (cur == WB_NONE)
        return WB_DELETE_WORD_ERROR;
    if (prev != WB_NONE) {
        pos = group.wordsPos + prev * sizeof(struct WBEntry);
        memset(&entry, 0, sizeof(entry));
        fseek(s_wbFile, pos, SEEK_SET);
        n = fread(&entry, sizeof(entry), 1, s_wbFile);
        if (n != 1)
            return WB_DELETE_WORD_ERROR;
        entry.next = next;
        fseek(s_wbFile, pos, SEEK_SET);
        n = fwrite(&entry, 1, sizeof(entry), s_wbFile);
        if (n != sizeof(entry))
            return WB_DELETE_WORD_ERROR;
    } else {
        group.first = next;
    }
    if (next != WB_NONE) {
        pos = group.wordsPos + next * sizeof(struct WBEntry);
        memset(&entry, 0, sizeof(entry));
        fseek(s_wbFile, pos, SEEK_SET);
        n = fread(&entry, sizeof(entry), 1, s_wbFile);
        if (n != 1)
            return WB_DELETE_WORD_ERROR;
        entry.prev = prev;
        fseek(s_wbFile, pos, SEEK_SET);
        n = fwrite(&entry, 1, sizeof(entry), s_wbFile);
        if (n != sizeof(entry))
            return WB_DELETE_WORD_ERROR;
    }
    group.count--;
    fseek(s_wbFile, groupPos, SEEK_SET);
    n = fwrite(&group, 1, sizeof(group), s_wbFile);
    if (n != sizeof(group))
        return WB_DELETE_WORD_ERROR;
    return WB_OK;
}

/* Residual, 30 lines: registers, one mask to 16 bits and one jump. Checked
   with the harness: the files are the same; and by reading, every block paired. */
int WBAddWordToGroup(int dict, const char *name, const struct WBWord *word)
{
    unsigned char used[WB_WORDS];
    struct WBGroup group;
    struct WBEntry entry;
    int groupPos = 0;
    unsigned short last;
    unsigned short slot;
    int cur;
    int pos;
    short n;
    int i;
    int gpos;       /* groupPos again: closer to the vendor's code */

    if (WBFindGroup(dict, name, &group, &groupPos) != WB_OK)
        return WB_ADD_ERROR;
    if (group.count >= WB_WORDS)
        return WB_GROUP_FULL;
    last = WB_NONE;
    if (group.count == 0) {
        slot = 0;
    } else {
        cur = group.first;
        memset(used, 0, sizeof(used));
#ifndef __mips__
        if (cur >= WB_WORDS)
            return WB_ADD_ERROR;
#endif
        used[cur] = 1;
        pos = group.wordsPos + cur * sizeof(struct WBEntry);
        for (;;) {
            memset(&entry, 0, sizeof(entry));
            fseek(s_wbFile, pos, SEEK_SET);
            n = fread(&entry, sizeof(entry), 1, s_wbFile);
            if (1 != n)
                return WB_ADD_ERROR;
            if (memcmp(&entry, word, sizeof(*word)) == 0)
                return WB_WORD_EXISTS;
            used[cur] = 1;
            last = cur;
            cur = entry.next;
            if (cur == WB_NONE)
                break;
#ifndef __mips__
            if (cur >= WB_WORDS || used[cur])
                return WB_ADD_ERROR;
#endif
            pos = group.wordsPos + cur * sizeof(struct WBEntry);
        }
        for (i = 0; i < WB_WORDS; i++) {
            if (used[i] == 0)
                break;
        }
        if (i == WB_WORDS)
            slot = WB_NONE;
        else
            slot = i;
    }
    gpos = groupPos;
    memset(&entry, 0, sizeof(entry));
    entry.next = WB_NONE;
    entry.word = *word;
    entry.prev = last;
    fseek(s_wbFile, slot * sizeof(struct WBEntry) + group.wordsPos, SEEK_SET);
    n = fwrite(&entry, 1, sizeof(entry), s_wbFile);
    if (n != sizeof(entry))
        return WB_ADD_ERROR;
    if (last != WB_NONE) {
        memset(&entry, 0, sizeof(entry));
        pos = group.wordsPos + last * sizeof(struct WBEntry);
        fseek(s_wbFile, pos, SEEK_SET);
        n = fread(&entry, sizeof(entry), 1, s_wbFile);
        if (n != 1)
            return WB_ADD_ERROR;
        entry.next = slot;
        fseek(s_wbFile, pos, SEEK_SET);
        n = fwrite(&entry, 1, sizeof(entry), s_wbFile);
        if (n != sizeof(entry))
            return WB_ADD_ERROR;
    } else {
        group.first = 0;
    }
    group.count++;
    fseek(s_wbFile, gpos, SEEK_SET);
    n = fwrite(&group, 1, sizeof(group), s_wbFile);
    if (n != sizeof(group))
        return WB_ADD_ERROR;
    return WB_OK;
}

/* The number of the group's words. */
int WBGetTotalNumOfGroup(int dict, const char *name, unsigned short *total)
{
    struct WBGroup group;
    int pos = 0;

    if (WBFindGroup(dict, name, &group, &pos) != WB_OK)
        return WB_TOTAL_ERROR;
    *total = group.count;
    return WB_OK;
}

/* Up to num of the group's words into list (size bytes); *count: words read. */
int WBReadWordListFromGroup(int dict, const char *name, unsigned short num, unsigned short *count, struct WBWord *list, unsigned short size)
{
    struct WBGroup group;
    struct WBEntry entry;
    int groupPos;
    int pos;
    short n;

    if (size < num * sizeof(*list))
        return WB_WORD_ERROR;
    groupPos = 0;
    if (WBFindGroup(dict, name, &group, &groupPos) != WB_OK)
        return WB_WORD_ERROR;
    if (group.count == 0)
        return WB_WORD_ERROR;
    *count = 0;
    pos = group.wordsPos + group.first * sizeof(struct WBEntry);
    while (num != 0) {
        memset(&entry, 0, sizeof(entry));
        fseek(s_wbFile, pos, SEEK_SET);
        n = fread(&entry, sizeof(entry), 1, s_wbFile);
        if (n != 1)
            return WB_WORD_ERROR;
        memcpy(&list[*count], &entry, sizeof(*list));
        (*count)++;
        num--;
        if (entry.next == WB_NONE)
            break;
        pos = group.wordsPos + entry.next * sizeof(struct WBEntry);
    }
    return WB_OK;
}

/* Reads the group with that name; *groupPos: its position in the file. */
static int WBFindGroup(int dict, const char *name, struct WBGroup *found, int *groupPos)
{
    struct WBGroup group;
    struct WBBook *book;
    unsigned short count;
    int pos;
    short n;

    book = malloc(sizeof(*book));
    if (book == 0)
        return WB_NO_MEMORY;
    memset(book, 0, sizeof(*book));
    if (WBReadBook(dict, book) != WB_OK) {
        free(book);
        return WB_GROUP_ERROR;
    }
    count = book->count;
    pos = book->groupsPos + book->first * sizeof(struct WBGroup);
    while (count != 0) {
        memset(&group, 0, sizeof(group));
        fseek(s_wbFile, pos, SEEK_SET);
        n = fread(&group, sizeof(group), 1, s_wbFile);
        if (n != 1) {
            free(book);
            return WB_GROUP_ERROR;
        }
        if (strcmp(group.name, name) == 0) {
            memset(found, 0, sizeof(*found));
            *found = group;
            *groupPos = pos;
            free(book);
            return WB_OK;
        }
        pos = book->groupsPos + group.next * sizeof(struct WBGroup);
        count--;
    }
    free(book);
    return WB_GROUP_ERROR;
}

/* The number of the book's groups. */
int WBGetGroupNum(int dict, unsigned short *num)
{
    struct WBBook *book;

    book = malloc(sizeof(*book));
    if (book == 0)
        return WB_NO_MEMORY;
    memset(book, 0, sizeof(*book));
    if (WBReadBook(dict, book) != WB_OK) {
        free(book);
        return WB_NUM_ERROR;
    }
    *num = book->count;
    free(book);
    return WB_OK;
}

/* num names of WB_NAME_LEN bytes into list (size bytes); *count: names read.
   Vendor quirks: num must not be more than there are groups (WB_LIST_ERROR,
   though the names are there); book is not freed if there is no group. */
/* Residual, 10 lines: two registers exchanged. */
int WBReadGroupList(int dict, unsigned short num, unsigned short *count, char *list, unsigned short size)
{
    struct WBGroup group;
    struct WBBook *book;
    int pos;
    short n;

    if (size < num * WB_NAME_LEN)
        return WB_LIST_ERROR;
    memset(list, 0, size);
    book = malloc(sizeof(*book));
    if (book == 0)
        return WB_NO_MEMORY;
    memset(book, 0, sizeof(*book));
    if (WBReadBook(dict, book) != WB_OK) {
        free(book);
        return WB_LIST_ERROR;
    }
    if (book->count == 0) {
        *count = 0;
        return WB_OK;
    }
    *count = 0;
    pos = book->groupsPos + book->first * sizeof(struct WBGroup);
    while (num--) {
        memset(&group, 0, sizeof(group));
        fseek(s_wbFile, pos, SEEK_SET);
        n = fread(&group, sizeof(group), 1, s_wbFile);
        if (n != 1) {
            free(book);
            return WB_LIST_ERROR;
        }
        memcpy(list + *count * WB_NAME_LEN, group.name, WB_NAME_LEN);
        (*count)++;
        pos = book->groupsPos + group.next * sizeof(struct WBGroup);
    }
    free(book);
    return WB_OK;
}

/* The index-th word of all groups, from 1 on. Vendor quirks: index 0 gives
   what is on the stack; WB_OK without a word if index is too big. */
int WBGetWordByIndex(int dict, unsigned short index, struct WBWord *word)
{
    struct WBBook book;
    struct WBEntry entry;
    struct WBGroup group;
    unsigned short total;
    unsigned short count;
    int pos;
    short n;

    memset(&book, 0, sizeof(book));
#ifndef __mips__
    memset(&entry, 0, sizeof(entry));
#endif
    if (WBReadBook(dict, &book) != WB_OK)
        return WB_NUM_ERROR;
    total = 0;
    count = book.count;
    pos = book.groupsPos + book.first * sizeof(struct WBGroup);
    while (count--) {
        memset(&group, 0, sizeof(group));
        fseek(s_wbFile, pos, SEEK_SET);
        n = fread(&group, sizeof(group), 1, s_wbFile);
        if (n != 1)
            return WB_GROUP_ERROR;
        if (total + group.count >= index) {
            count = index - total;
            pos = group.wordsPos + group.first * sizeof(struct WBEntry);
            while (count--) {
                memset(&entry, 0, sizeof(entry));
                fseek(s_wbFile, pos, SEEK_SET);
                n = fread(&entry, sizeof(entry), 1, s_wbFile);
                if (n != 1)
                    return WB_WORD_ERROR;
                pos = group.wordsPos + entry.next * sizeof(struct WBEntry);
            }
            memcpy(word, &entry, sizeof(*word));
            return WB_OK;
        }
        total += group.count;
        pos = book.groupsPos + group.next * sizeof(struct WBGroup);
    }
    return WB_OK;
}

/* The number of words in all groups of the book. */
int WBGetWordNum(int dict, unsigned short *num)
{
    struct WBGroup group;
    struct WBBook book;
    unsigned short count;
    int pos;
    short n;

    *num = 0;
    memset(&book, 0, sizeof(book));
    if (WBReadBook(dict, &book) != WB_OK)
        return WB_NUM_ERROR;
    count = book.count;
    pos = book.groupsPos + book.first * sizeof(struct WBGroup);
    while (count--) {
        memset(&group, 0, sizeof(group));
        fseek(s_wbFile, pos, SEEK_SET);
        n = fread(&group, sizeof(group), 1, s_wbFile);
        if (n != 1)
            return WB_GROUP_ERROR;
        *num += group.count;
        pos = book.groupsPos + group.next * sizeof(struct WBGroup);
    }
    return WB_OK;
}

static int WBReadBook(int dict, struct WBBook *book)
{
    short n;

    fseek(s_wbFile, WB_BOOKS_POS + dict * sizeof(struct WBBook), SEEK_SET);
    n = fread(book, sizeof(*book), 1, s_wbFile);
    if (n != 1)
        return WB_BOOK_ERROR;
    return WB_OK;
}
