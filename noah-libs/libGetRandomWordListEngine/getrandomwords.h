/*
 * getrandomwords.h: libGetRandomWordListEngine, words to choose from beside
 * a given one, out of the longman dictionary. Function names from the
 * library, all others ours.
 */
#ifndef GETRANDOMWORDS_H
#define GETRANDOMWORDS_H

struct RandomWord {
    char head[256];             /* +0x000 the headword */
    char phonetic[256];         /* +0x100 */
    char text[0xb99];           /* +0x200 the definition, cut to this size */
} __attribute__((packed));

/* The caller's list; at least as long as the count asked for. */
struct RandomWordNode {
    struct RandomWord word;
    struct RandomWordNode *next;        /* +0xd99, unaligned */
} __attribute__((packed));

extern "C" {
/* Appends the names of longman.bin and its index to path and index, which must
   hold strings. */
void SWGetDictDataPath(char *path, char *index);
/* Fills in list with up to count (at most 10) entries near word in the
   dictionary; returns their number. */
short GetRandomWordsList(const unsigned char *word, struct RandomWordNode *list, unsigned short count);
}

#endif
