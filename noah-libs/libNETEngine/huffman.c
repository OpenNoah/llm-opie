/*
 * huffman.c: the byte table of the dictionaries' Huffman coding (one of the
 * three helper units of libNETEngine_EC/_CE; libDictEngine has the same
 * functions, built at -O2). A table is an array of packed 5-byte entries
 * (struct HfmCode) sorted by code; Decode looks a code up by binary search.
 */
#include <stdlib.h>
#include "nethelp.h"

/* Stores entry index of a table of count entries. 1: stored, 0: index out of range. */
int PutCode(struct HfmCode *table, unsigned int count, unsigned int code, char ch,
            unsigned int index)
{
    if (index < count) {
        table[index].code = code;
        table[index].ch = ch;
        return 1;
    }
    return 0;
}

/* qsort comparison by code. */
static int CompareHfmCode(const void *a, const void *b)
{
    if (((const struct HfmCode *)a)->code > ((const struct HfmCode *)b)->code)
        return 1;
    else if (((const struct HfmCode *)a)->code < ((const struct HfmCode *)b)->code)
        return -1;
    else
        return 0;
}

void SortHuffmantable(struct HfmCode *table, unsigned int count)
{
    qsort(table, count, sizeof(struct HfmCode), CompareHfmCode);
}

/* Looks code up in a table of count entries sorted by code: 1 and the byte in
   *ch when found, else 0. The first entry is tested on its own first. */
int Decode(struct HfmCode *table, unsigned int count, unsigned int code, char *ch)
{
    unsigned int low = 0;
    unsigned int high = count - 1;
    unsigned int mid;

    if (table[0].code == code) {
        *ch = table[0].ch;
        return 1;
    }
    while (low <= high) {
        mid = (low + high) >> 1;
        if (table[mid].code > code) {
            if (mid == 0)
                break;
            high = mid - 1;
        } else if (table[mid].code < code) {
            low = mid + 1;
        } else {
            *ch = table[mid].ch;
            return 1;
        }
    }
    return 0;
}
