/*
 * usr.c: Usr_*, the user dictionary: the words that the user enters. The names
 * of the exports are the vendor's, all others ours.
 *
 * The file (little-endian; at most 1000 words, sorted without regard to case):
 *   0x00       "Noah", 0; "USRDIC" (its first byte is 0, see Usr_AddWord);
 *              "V1.00"
 *   0x10       the number of words (16 bits)
 *   0x12       the position of the index (24 bits; always 0x19)
 *   0x15       the position of the data (24 bits)
 *   0x18       0xff
 *   index      for each word: the entry's length (a byte: the word's + 5), the
 *              record's offset in the data (24 bits), the word, 0
 *   data       for each word: the record's length (16 bits), the word, 10, the
 *              phonetics, 10, the explanation, 0
 * Every change writes a new file next to it and renames that.
 */
#include "engine.h"

#include <unistd.h>

#define USR_MAX_WORDS   1000
#define USR_HEADER_LEN  0x19
#define USR_BUF_LEN     2000

/* What Usr_GetContent fills and Usr_AddWord takes. */
struct UsrWord {
    char word[128];
    char phonetics[90];         /* +0x80 */
    char text[256];             /* +0xda */
};

/* An element of the lists. */
struct UsrListWord {
    unsigned char index[2];     /* little-endian */
    char word[128];
};

/* Return values. */
enum {
    USR_OK = 0,
    USR_ERROR = 1,
    USR_EXISTS = 2,
    USR_FOUND = 3,
    USR_NOT_FOUND = 4,
    USR_NO_FILE = 5,
    USR_FULL = 7
};

static char s_usrFile[256];
static char s_usrTmpFile[256];

int Usr_AddWord(const struct UsrWord *word, unsigned short *index);
int Usr_DelWord(unsigned short index, unsigned short *newIndex);
unsigned short Usr_GetWordCount(void);
#ifdef NOAH_HOST_PORT
int Usr_GetContent(unsigned short index, struct UsrWord *word);
#endif
static void UsrSync(void);
static int UsrFind(const char *word, int *index);
static void UsrLower(char *s);

/* path is the file; its directory is created. Vendor quirk: path goes to a
   shell as it is. */
int Usr_EngineInit(const char *path)
{
    char cmd[256];
    int len;
    int i;

    if (path == 0)
        return USR_ERROR;
    memset(cmd, 0, sizeof(cmd));
    if (*path == 0)
        return USR_ERROR;
    memset(s_usrFile, 0, sizeof(s_usrFile));
    strcpy(s_usrFile, path);
    len = strlen(s_usrFile);
    i = len;
    while (s_usrFile[i] != '/') {
        if (i <= 1)
            return USR_ERROR;
        i--;
    }
    memset(s_usrTmpFile, 0, sizeof(s_usrTmpFile));
    memcpy(s_usrTmpFile, s_usrFile, i);
    memset(cmd, 0, sizeof(cmd));
    strcpy(cmd, " cd  /  ");
    system(cmd);
    memset(cmd, 0, sizeof(cmd));
    strcpy(cmd, " mkdir -p ");
    strcat(cmd, s_usrTmpFile);
    system(cmd);
    memset(cmd, 0, sizeof(cmd));
    strcpy(cmd, " cd  ");
    strcat(cmd, s_usrTmpFile);
    system(cmd);
    strcat(s_usrTmpFile, "/USR_AimFile$.bin");
    return USR_OK;
}

int Usr_ModifyWord(unsigned short index, const struct UsrWord *word, unsigned short *newIndex)
{
#ifdef NOAH_HOST_PORT
    /* The old entry stays if the new one can't be added. */
    struct UsrWord old;
    unsigned short oldIndex;
    int pos;
    int ret;

    if (word->word[0] == 0 || Usr_GetContent(index, &old) != USR_OK)
        return USR_ERROR;
    if (UsrFind(word->word, &pos) == USR_FOUND && pos != index)
        return USR_EXISTS;
    if (Usr_DelWord(index, newIndex) != USR_OK)
        return USR_ERROR;
    ret = Usr_AddWord(word, newIndex);
    if (ret != USR_OK)
        Usr_AddWord(&old, &oldIndex);
    return ret;
#else
    Usr_DelWord(index, newIndex);
    return Usr_AddWord(word, newIndex);
#endif
}

/* Copies the next n bytes of f to g, step at a time; buf has USR_BUF_LEN
   bytes. */
static inline void UsrCopy(FILE *g, FILE *f, int n, int step, char *buf)
{
    int done;

    for (done = 0; done < n; done += step) {
        if (done + step < n) {
            memset(buf, 0, USR_BUF_LEN);
            fread(buf, step, 1, f);
            fwrite(buf, step, 1, g);
        } else {
            memset(buf, 0, USR_BUF_LEN);
            fread(buf, n - done, 1, f);
            fwrite(buf, n - done, 1, g);
            break;
        }
    }
}

/* Adds a word; *index becomes its index. Vendor quirks: the strings are not
   checked against the size of the local copies; an entry shorter than 5 bytes
   in a damaged file makes the length for fread negative (Usr_DelWord and the
   functions that read have the same). */
/* Residual, 106 lines: the stack slots of the pointers to text, head and
   phonetics, the order of the arguments' loads before the fwrite calls, and
   the order of the two tests at the end of UsrCopy's loop. Checked by reading
   both disassemblies, every block paired, and with the
   harness: files compared byte by byte after about 1000 calls, with 1999 to
   2001 and 3999 to 4001 bytes to copy, damaged files and failing mallocs. */
int Usr_AddWord(const struct UsrWord *word, unsigned short *index)
{
    char ch;
    int count = 0;
    int indexPos = 0;
    int dataPos = 0;
    int newIndexPos = 0;
    int newDataPos = 0;
    int offset = 0;
    int entryLen = 0;
    int recordLen = 0;
    int len = 0;
    int len2 = 0;
    int pos = -1;
    int i;
    char text[256];
    char head[128];
    char phonetics[90];
    int wordLen;
    int phoneticsLen;
    int textLen;
    int size;
    int oldIndexPos;
    int oldDataPos;
    int found;
    int delta;
    int step;
    int n;
    FILE *f;
    FILE *g;
    char *buf;

    f = fopen(s_usrFile, "ab+");
    if (f == 0)
        return USR_ERROR;
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fclose(f);
    if (size < USR_HEADER_LEN) {
        int newIndexPos = 0;
        int newDataPos = 0;

        f = fopen(s_usrFile, "wb");
        if (f != 0) {
            /* Vendor bug: "V1.00" is copied with its 0 into 5 bytes, so that
               the type's first byte becomes 0. */
            struct {
                char name[5];
                char version[5];
                char type[6];
            } names;
            unsigned short zero;
            unsigned char end;

            fseek(f, 0, SEEK_END);
            size = ftell(f);
            for (i = 0; i < USR_HEADER_LEN; i++)
                fputc(0, f);
            newIndexPos = ftell(f) - size;
            newDataPos = newIndexPos;
            memset(names.name, 0, sizeof(names.name));
            memset(names.type, 0, 6);
            memset(names.version, 0, sizeof(names.version));
            zero = 0;
            strcpy(names.name, "Noah");
#if __GNUC__ > 4 || defined(__clang__)
            memcpy(names.type, "USRDIC", 6);
#else
            memcpy(names.type, "USRDIC", 7);    /* Vendor quirk: the 0 goes behind the struct (phonetics, not set yet) */
#endif
            memcpy(names.version, "V1.00", 6);
            rewind(f);
            fwrite(names.name, 5, 1, f);
            fwrite(names.type, 6, 1, f);
            fwrite(names.version, 5, 1, f);
            fwrite(&zero, 2, 1, f);
            fwrite(&newIndexPos, 3, 1, f);
            fwrite(&newDataPos, 3, 1, f);
            end = 0xff;
            fwrite(&end, 1, 1, f);
            ftell(f);
            fclose(f);
            UsrSync();
        }
    } else {
        if (Usr_GetWordCount() >= USR_MAX_WORDS)
            return USR_FULL;
    }
    f = fopen(s_usrFile, "rb");
    if (f == 0)
        return USR_ERROR;
    remove(s_usrTmpFile);
    g = fopen(s_usrTmpFile, "ab");
    if (g == 0) {
        fclose(f);
        return USR_ERROR;
    }
    wordLen = strlen(word->word);
    phoneticsLen = strlen(word->phonetics);
    textLen = strlen(word->text);
    if (wordLen <= 0) {
        fclose(f);
        fclose(g);
        remove(s_usrTmpFile);
        return USR_ERROR;
    }
    memset(head, 0, sizeof(head));
    memset(phonetics, 0, sizeof(phonetics));
    memset(text, 0, sizeof(text));
#ifdef __mips__
    strcpy(head, word->word);
    strcpy(phonetics, word->phonetics);
    strcpy(text, word->text);
#else
    strncpy(head, word->word, sizeof(head) - 1);
    strncpy(phonetics, word->phonetics, sizeof(phonetics) - 1);
    strncpy(text, word->text, sizeof(text) - 1);
#endif
    entryLen = wordLen + 5;
    recordLen = wordLen + phoneticsLen + (textLen + 5);
    found = UsrFind(head, &pos);
    if (found == USR_FOUND) {
        fclose(f);
        fclose(g);
        remove(s_usrTmpFile);
        return USR_EXISTS;
    }
    if (found == USR_NO_FILE) {
        fclose(f);
        fclose(g);
        remove(s_usrTmpFile);
        return USR_ERROR;
    }
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    rewind(f);
    rewind(g);
    for (i = 0; i < 0x10; i++) {
        fread(&ch, 1, 1, f);
        fwrite(&ch, 1, 1, g);
    }
    fread(&count, 2, 1, f);
    count++;
    fwrite(&count, 2, 1, g);
    fread(&indexPos, 3, 1, f);
    newIndexPos = indexPos;
    fwrite(&newIndexPos, 3, 1, g);
    fread(&dataPos, 3, 1, f);
    newDataPos = dataPos + entryLen;
    fwrite(&newDataPos, 3, 1, g);
    fread(&ch, 1, 1, f);
    fwrite(&ch, 1, 1, g);
    oldDataPos = dataPos;
    oldIndexPos = indexPos;
    buf = malloc(USR_BUF_LEN);
    if (buf == 0) {
        fclose(f);
        fclose(g);
        remove(s_usrTmpFile);
        free(buf);
        return USR_ERROR;
    }
    if (pos >= count) {
        fclose(f);
        fclose(g);
        remove(s_usrTmpFile);
        free(buf);
        return USR_ERROR;
    }
    if (pos == count - 1) {
        /* Behind the last word. */
        n = oldDataPos - oldIndexPos;
        memset(buf, 0, USR_BUF_LEN);
        if (n < USR_BUF_LEN)
            step = n;
        else
            step = USR_BUF_LEN;
        fseek(f, indexPos, SEEK_SET);
        UsrCopy(g, f, n, step, buf);
        fwrite(&entryLen, 1, 1, g);
        offset = size + entryLen - newDataPos;
        fwrite(&offset, 3, 1, g);
        fwrite(head, wordLen, 1, g);
        ch = 0;
        fwrite(&ch, 1, 1, g);
        n = size - oldDataPos;
        memset(buf, 0, USR_BUF_LEN);
        if (n < USR_BUF_LEN)
            step = n;
        else
            step = USR_BUF_LEN;
        fseek(f, dataPos, SEEK_SET);
        UsrCopy(g, f, n, step, buf);
        fwrite(&recordLen, 2, 1, g);
        fwrite(head, wordLen, 1, g);
        ch = 10;
        fwrite(&ch, 1, 1, g);
        fwrite(phonetics, phoneticsLen, 1, g);
        ch = 10;
        fwrite(&ch, 1, 1, g);
        fwrite(text, textLen, 1, g);
        ch = 0;
        fwrite(&ch, 1, 1, g);
    } else {
        fseek(f, indexPos, SEEK_SET);
        delta = 0;
        for (i = 0; i < count; i++) {
            if (pos == i) {
                /* The new entry has the offset of the one it goes before. */
                fseek(f, 1, SEEK_CUR);
                fread(&offset, 3, 1, f);
                fseek(f, -4, SEEK_CUR);
                fwrite(&entryLen, 1, 1, g);
                fwrite(&offset, 3, 1, g);
                fwrite(head, wordLen, 1, g);
                ch = 0;
                fwrite(&ch, 1, 1, g);
                delta = recordLen;
                i++;
                if (i >= count)
                    break;
            }
            fread(&len, 1, 1, f);
            fwrite(&len, 1, 1, g);
            fread(&offset, 3, 1, f);
            offset += delta;
            fwrite(&offset, 3, 1, g);
            memset(buf, 0, USR_BUF_LEN);
            fread(buf, len - 5, 1, f);
            fwrite(buf, len - 5, 1, g);
            fread(&ch, 1, 1, f);
            fwrite(&ch, 1, 1, g);
            if (ftell(f) > size) {
                fclose(f);
                fclose(g);
                remove(s_usrTmpFile);
                free(buf);
                return USR_ERROR;
            }
        }
        fseek(f, dataPos, SEEK_SET);
        for (i = 0; i < count; i++) {
            if (pos == i) {
                i++;
                fwrite(&recordLen, 2, 1, g);
                fwrite(head, wordLen, 1, g);
                ch = 10;
                fwrite(&ch, 1, 1, g);
                fwrite(phonetics, phoneticsLen, 1, g);
                ch = 10;
                fwrite(&ch, 1, 1, g);
                fwrite(text, textLen, 1, g);
                ch = 0;
                fwrite(&ch, 1, 1, g);
                if (i >= count)
                    break;
            }
            memset(buf, 0, USR_BUF_LEN);
            fread(&len2, 2, 1, f);
            fseek(f, -2, SEEK_CUR);
            fread(buf, len2, 1, f);
            fwrite(buf, len2, 1, g);
            if (ftell(f) > size) {
                fclose(f);
                fclose(g);
                remove(s_usrTmpFile);
                free(buf);
                return USR_ERROR;
            }
        }
    }
    n = ftell(g);
    fclose(f);
    fclose(g);
    free(buf);
    if (n == size + entryLen + recordLen) {
        remove(s_usrFile);
        rename(s_usrTmpFile, s_usrFile);
        *index = pos;
        UsrSync();
        return USR_OK;
    }
    remove(s_usrTmpFile);
    UsrSync();
    return USR_ERROR;
}

/* Deletes a word; *newIndex becomes index. */
int Usr_DelWord(unsigned short index, unsigned short *newIndex)
{
    char ch;
    int count = 0;
    int indexPos = 0;
    int dataPos = 0;
    int newIndexPos = 0;
    int newDataPos = 0;
    int offset = 0;
    int entryLen = 0;
    int recordLen = 0;
    int len = 0;
    int len2 = 0;
    int size;
    int delta;
    int i;
    int pos = index;
    FILE *f;
    FILE *g;
    char *buf;

    f = fopen(s_usrFile, "rb");
    if (f == 0)
        return USR_ERROR;
    fseek(f, 0, SEEK_END);
    if (ftell(f) <= USR_HEADER_LEN) {
        fclose(f);
        return USR_ERROR;
    }
    remove(s_usrTmpFile);
    g = fopen(s_usrTmpFile, "ab");
    if (g == 0) {
        fclose(f);
        return USR_ERROR;
    }
    fseek(f, 0x10, SEEK_SET);
    fread(&count, 2, 1, f);
    if (pos < 0 || pos >= count) {
        fclose(f);
        fclose(g);
        remove(s_usrTmpFile);
        UsrSync();
        return USR_ERROR;
    }
    fseek(f, 0x10, SEEK_SET);
    fread(&count, 2, 1, f);
    fread(&indexPos, 3, 1, f);
    fread(&dataPos, 3, 1, f);
    fseek(f, indexPos, SEEK_SET);
    for (i = 0; i < pos; i++) {
        fread(&len, 1, 1, f);
        fseek(f, len - 1, SEEK_CUR);
        if (ftell(f) > dataPos) {
            fclose(f);
            fclose(g);
            remove(s_usrTmpFile);
            UsrSync();
            return USR_ERROR;
        }
    }
    ftell(f);
    fread(&entryLen, 1, 1, f);
    fread(&offset, 3, 1, f);
    fseek(f, dataPos + offset, SEEK_SET);
    fread(&recordLen, 2, 1, f);
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    rewind(f);
    rewind(g);
    for (i = 0; i < 0x10; i++) {
        fread(&ch, 1, 1, f);
        fwrite(&ch, 1, 1, g);
    }
    count--;
    fwrite(&count, 2, 1, g);
    newIndexPos = indexPos;
    fwrite(&newIndexPos, 3, 1, g);
    newDataPos = dataPos - entryLen;
    fwrite(&newDataPos, 3, 1, g);
    ch = 0xff;
    fwrite(&ch, 1, 1, g);
    fseek(f, indexPos, SEEK_SET);
    buf = malloc(USR_BUF_LEN);
    if (buf == 0) {
        fclose(f);
        fclose(g);
        remove(s_usrTmpFile);
        UsrSync();
        return USR_ERROR;
    }
    delta = 0;
    for (i = 0; i < count + 1; i++) {
        if (i == pos) {
            i++;
            fread(&len, 1, 1, f);
            fseek(f, len - 1, SEEK_CUR);
            delta = recordLen;
            if (i == count + 1)
                break;
        }
        fread(&len, 1, 1, f);
        fwrite(&len, 1, 1, g);
        fread(&offset, 3, 1, f);
        offset -= delta;
        fwrite(&offset, 3, 1, g);
        memset(buf, 0, USR_BUF_LEN);
        fread(buf, len - 5, 1, f);
        fwrite(buf, len - 5, 1, g);
        fread(&ch, 1, 1, f);
        fwrite(&ch, 1, 1, g);
        if (ftell(f) > size) {
            /* Vendor bug: buf is not freed. */
            fclose(f);
            fclose(g);
            remove(s_usrTmpFile);
            UsrSync();
            return USR_ERROR;
        }
    }
    fseek(f, dataPos, SEEK_SET);
    for (i = 0; i < count + 1; i++) {
        if (i == pos) {
            i++;
            fread(&len2, 2, 1, f);
            fseek(f, len2 - 2, SEEK_CUR);
            if (i == count + 1)
                break;
        }
        fread(&len2, 2, 1, f);
        fseek(f, -2, SEEK_CUR);
        memset(buf, 0, USR_BUF_LEN);
        fread(buf, len2, 1, f);
        fwrite(buf, len2, 1, g);
        if (ftell(f) > size) {
            fclose(f);
            fclose(g);
            remove(s_usrTmpFile);
            free(buf);
            return USR_ERROR;
        }
    }
    i = ftell(g);
    fclose(f);
    fclose(g);
    free(buf);
    if (i == size - entryLen - recordLen) {
        remove(s_usrFile);
        rename(s_usrTmpFile, s_usrFile);
        *newIndex = index;
        UsrSync();
        return USR_OK;
    }
    remove(s_usrTmpFile);
    UsrSync();
    return USR_ERROR;
}

/* Writes everything to the flash. */
static void UsrSync(void)
{
    sync();
    system(" cat /proc/jz/ssfdc ");
}

int Usr_GetContent(unsigned short index, struct UsrWord *word)
{
    char ch[2];
    char end[2];
    int count = 0;
    int indexPos = 0;
    int dataPos = 0;
    int offset = 0;
    int len = 0;
    int recordLen = 0;
    char head[128];
    char phonetics[90];
    char text[256];
    int i;
    int pos = index;
    FILE *f;

    f = fopen(s_usrFile, "rb");
    if (f == 0)
        return USR_ERROR;
    fseek(f, 0, SEEK_END);
    if (ftell(f) <= USR_HEADER_LEN) {
        fclose(f);
        return USR_ERROR;
    }
    fseek(f, 0x10, SEEK_SET);
    fread(&count, 2, 1, f);
    fread(&indexPos, 3, 1, f);
    fread(&dataPos, 3, 1, f);
    if (pos < 0 || pos >= count) {
        fclose(f);
        return USR_ERROR;
    }
    fseek(f, indexPos, SEEK_SET);
    for (i = 0; i < count; i++) {
        if (i == pos)
            break;
        fread(&len, 1, 1, f);
        fseek(f, len - 1, SEEK_CUR);
        if (ftell(f) > dataPos) {
            fclose(f);
            return USR_ERROR;
        }
    }
    fread(&len, 1, 1, f);
    fread(&offset, 3, 1, f);
    fseek(f, dataPos + offset, SEEK_SET);
    /* Vendor quirk: the length includes its own two bytes, but these are not
       counted here (the 0 at the end stops the loops). */
    fread(&recordLen, 2, 1, f);
    end[0] = 10;
    end[1] = 0;
    memset(head, 0, sizeof(head));
    i = 0;
    while (i < recordLen) {
        memset(ch, 0, sizeof(ch));
        fread(ch, 1, 1, f);
        if (strcmp(ch, end) == 0) {
            i++;
            break;
        }
        strcat(head, ch);
        i++;
    }
    end[0] = 10;
    memset(phonetics, 0, sizeof(phonetics));
    while (i < recordLen) {
        memset(ch, 0, sizeof(ch));
        fread(ch, 1, 1, f);
        if (strcmp(ch, end) == 0) {
            i++;
            break;
        }
        strcat(phonetics, ch);
        i++;
    }
    end[0] = 0;
    memset(text, 0, sizeof(text));
    while (i < recordLen) {
        memset(ch, 0, sizeof(ch));
        fread(ch, 1, 1, f);
        i++;
        if (strcmp(ch, end) == 0)
            break;
        strcat(text, ch);
    }
    fclose(f);
    memset(word->word, 0, sizeof(word->word));
    memset(word->phonetics, 0, sizeof(word->phonetics));
    memset(word->text, 0, sizeof(word->text));
    strcpy(word->word, head);
    strcpy(word->phonetics, phonetics);
    strcpy(word->text, text);
    return USR_OK;
}

/* *index becomes the index of word or, if it is not there, that of the first
   word after it (the last word if there is none). */
int Usr_GetIndexByHeadword(const char *word, int *index)
{
    int pos = 0;
    int count;
    int ret;

    count = Usr_GetWordCount();
    ret = UsrFind(word, &pos);
    if (pos >= count) {
        pos = count - 1;
        ret = USR_NOT_FOUND;
    }
    *index = pos;
    if (count == 0)
        ret = USR_NO_FILE;
    return ret;
}

/* Looks for word; *index becomes its index, or that of the first word after
   it. Vendor quirks: after the comparison with the first word of the file,
   word is in lower case and only equals a word that is stored in lower case, so
   that a stored word with capitals is not found (and can be added again) unless
   it is the first one; the file stays open if the word is found. */
static int UsrFind(const char *word, int *index)
{
    int count = 0;
    int len = 0;
    int indexPos = 0;
    int dataPos = 0;
    char head[256];
    char key[256];
    int same;
    int order;
    int i;
    FILE *f;
#ifdef NOAH_HOST_PORT
    int first = -1;             /* a word that differs in case only */
#endif

    *index = -1;
    memset(key, 0, sizeof(key));
#ifdef __mips__
    strcpy(key, word);
#else
    strncpy(key, word, sizeof(key) - 1);
#endif
    f = fopen(s_usrFile, "rb");
    if (f == 0)
        return USR_NO_FILE;
    fseek(f, 0, SEEK_END);
    if (ftell(f) < USR_HEADER_LEN) {
        fclose(f);
        return USR_NO_FILE;
    }
    fseek(f, 0x10, SEEK_SET);
    fread(&count, 2, 1, f);
    fread(&indexPos, 3, 1, f);
    fread(&dataPos, 3, 1, f);
    fseek(f, indexPos, SEEK_SET);
    for (i = 0; i < count; i++) {
        fread(&len, 1, 1, f);
        fseek(f, 3, SEEK_CUR);
        memset(head, 0, sizeof(head));
        fread(head, len - 5, 1, f);
        fseek(f, 1, SEEK_CUR);
#ifdef NOAH_HOST_PORT
        /* A stored word with capitals is found as well. */
        same = strcmp(head, word);
#else
        same = strcmp(head, key);
#endif
        UsrLower(head);
        UsrLower(key);
        order = strcmp(head, key);
        if (same == 0) {
            *index = i;
#ifdef NOAH_HOST_PORT
            fclose(f);
#endif
            return USR_FOUND;
        }
#ifdef NOAH_HOST_PORT
        if (order == 0) {
            if (first < 0)
                first = i;
            continue;
        }
#else
        if (order == 0)
            break;
#endif
        if (order > 0)
            break;
        if (ftell(f) > dataPos) {
            fclose(f);
            return USR_NO_FILE;
        }
    }
    fclose(f);
    *index = i;
#ifdef NOAH_HOST_PORT
    if (first >= 0)
        *index = first;
#endif
    return USR_NOT_FOUND;
}

static void UsrLower(char *s)
{
    char *p = s;
    unsigned int len;
    unsigned int i;

    len = strlen(s);
    for (i = 0; *p != 0 && i < len; i++, p++) {
        if (*p >= 'A' && *p <= 'Z')
            *p += 'a' - 'A';
    }
}

/* The num words before index. Returns their number, or 1 on failure. Vendor
   quirks: the index that is stored with the words counts from index instead of
   from the first of them; index must be less than the number of words. */
unsigned short Usr_GetDataPreByIndex(unsigned short index, unsigned short num, struct UsrListWord *list)
{
    int count = 0;
    int indexPos = 0;
    int dataPos = 0;
    int len = 0;
    char head[128];
    int first;
    int n;
    int i;
    unsigned short number;
    FILE *f;

    f = fopen(s_usrFile, "rb");
    if (f == 0)
        return USR_ERROR;
    fseek(f, 0, SEEK_END);
    if (ftell(f) <= USR_HEADER_LEN) {
        fclose(f);
        return USR_ERROR;
    }
    fseek(f, 0x10, SEEK_SET);
    fread(&count, 2, 1, f);
    fread(&indexPos, 3, 1, f);
    fread(&dataPos, 3, 1, f);
    if (index >= count) {
        fclose(f);
        return USR_ERROR;
    }
    first = index - num;
    if (first < 0)
        first = 0;
    fseek(f, indexPos, SEEK_SET);
    for (i = 0; i < first; i++) {
        fread(&len, 1, 1, f);
        fseek(f, len - 1, SEEK_CUR);
        if (ftell(f) > dataPos) {
            fclose(f);
            return USR_ERROR;
        }
    }
    n = index - first;
    memset(list, 0, num * sizeof(*list));
    for (i = 0; i < n; i++) {
        fread(&len, 1, 1, f);
        fseek(f, 3, SEEK_CUR);
        memset(head, 0, sizeof(head));
        fread(head, 1, len - 5, f);
        fseek(f, 1, SEEK_CUR);
        if (i >= num)
            return USR_ERROR;
        strcpy(list[i].word, head);
        number = (index + i) & 0xffff;
        list[i].index[0] = number;
        list[i].index[1] = number >> 8;
    }
    fclose(f);
    return n;
}

/* The num words from index on. Returns their number, or 1 on failure. */
unsigned short Usr_GetDataNextByIndex(unsigned short index, unsigned short num, struct UsrListWord *list)
{
    int count = 0;
    int indexPos = 0;
    int dataPos = 0;
    int len = 0;
    char head[128];
    int n;
    int i;
    unsigned short number;
    FILE *f;

    f = fopen(s_usrFile, "rb");
    if (f == 0)
        return USR_ERROR;
    fseek(f, 0, SEEK_END);
    if (ftell(f) <= USR_HEADER_LEN) {
        fclose(f);
        return USR_ERROR;
    }
    fseek(f, 0x10, SEEK_SET);
    fread(&count, 2, 1, f);
    fread(&indexPos, 3, 1, f);
    fread(&dataPos, 3, 1, f);
    if (index > count) {
        fclose(f);
        return USR_ERROR;
    }
    if (index + num > count)
        n = count - index;
    else
        n = num;
    fseek(f, indexPos, SEEK_SET);
    for (i = 0; i < index; i++) {
        fread(&len, 1, 1, f);
        fseek(f, len - 1, SEEK_CUR);
        if (ftell(f) > dataPos) {
            fclose(f);
            return USR_ERROR;
        }
    }
    memset(list, 0, num * sizeof(*list));
    for (i = 0; i < n; i++) {
        fread(&len, 1, 1, f);
        fseek(f, 3, SEEK_CUR);
        memset(head, 0, sizeof(head));
        fread(head, 1, len - 5, f);
        fseek(f, 1, SEEK_CUR);
        if (i >= num)
            return USR_ERROR;
        strcpy(list[i].word, head);
        number = (index + i) & 0xffff;
        list[i].index[0] = number;
        list[i].index[1] = number >> 8;
    }
    fclose(f);
    return n;
}

/* The number of words, 0 if there is no file. */
unsigned short Usr_GetWordCount(void)
{
    int count = 0;
    FILE *f;

    f = fopen(s_usrFile, "rb");
    if (f == 0)
        return count;
    fseek(f, 0, SEEK_END);
    if (ftell(f) <= USR_HEADER_LEN) {
        fclose(f);
        return count;
    }
    fseek(f, 0x10, SEEK_SET);
    fread(&count, 2, 1, f);
    fclose(f);
    return count;
}

/* Does nothing. */
int Usr_EngineUninit(void)
{
    return 0;
}
