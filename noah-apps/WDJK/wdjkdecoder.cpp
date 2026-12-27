#include <string.h>
#include "wdjkdecoder.h"

// One level of a tree: the first code of it, where its bytes start. Six bytes each, not aligned.
struct Tag_Level
{
    unsigned int   first;
    unsigned short start;
};

// The next num bits as a number of size bytes. Not used (vendor).
int WDJKDecoder::getBits(unsigned char *data, unsigned long *bit, unsigned int num, unsigned int size, void *out)
{
    unsigned long value = 0;
    for (unsigned int i = 0; i < num; i++) {
        value = value << 1;
        value += ((data[*bit >> 3] >> (7 - (*bit & 7))) & 1);
        (*bit)++;
    }
    memcpy(out, &value, size);
    return 1;
}

char WDJKDecoder::unzip_byte(unsigned char *tree, unsigned char *data, unsigned long *bit)
{
    Tag_Level level;
    unsigned char *p = tree;
    unsigned long code = 0;
    do {
        code = (code << 1) + ((data[*bit >> 3] >> (7 - (*bit & 7))) & 1);
        (*bit)++;
        memcpy(&level, p, 6);
        p += 6;
    } while (code < level.first);
    return tree[level.start + code - level.first];
}

// mark changes between the two trees. Not used (vendor).
int WDJKDecoder::unzip_string(unsigned char *tree1, unsigned char *tree2, unsigned char mark, unsigned char *data,
                              unsigned long *bit, char end, unsigned long size, unsigned char *out)
{
    unsigned char *tree = tree1;
    unsigned long i = 0;
    do {
        char ch = unzip_byte(tree, data, bit);
        if ((char)mark == ch) {
            if (tree == tree1)
                tree = tree2;
            else
                tree = tree1;
        } else {
            if (ch == end)
                return 1;
            *out++ = ch;
        }
        i++;
    } while (i < size);
    return 0;
}

// Not used (vendor)
int WDJKDecoder::unzip_string(unsigned char *tree, unsigned char *data, unsigned long *bit, char end,
                              unsigned long size, unsigned char *out)
{
    unsigned long i = 0;
    do {
        char ch = unzip_byte(tree, data, bit);
        if (ch == end)
            return 1;
        *out++ = ch;
        i++;
    } while (i < size);
    return 0;
}

int WDJKDecoder::unzip_mixedstring(unsigned char *tree1, unsigned char *tree2, unsigned char mark,
                                   unsigned char *data, unsigned short size, char end, std::vector<char> &out)
{
    unsigned char *tree = tree1;
    unsigned long bit = 0;
    do {
        char ch = unzip_byte(tree, data, &bit);
        if (ch == (char)mark) {
            if (tree == tree1)
                tree = tree2;
            else
                tree = tree1;
        } else {
            if (ch == end)
                return 1;
            out.push_back(ch);
        }
    } while ((bit >> 3) <= size);
    return 0;
}
