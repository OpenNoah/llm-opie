/*
 * nwe.c: where the words are in a lesson of animations (.nwe, already decrypted).
 *
 * The byte at 0x40 gives the size of the addresses (4 bytes if it is 8, else 3), these follow
 * from 0x41 on. A section is a row of records: tag, length (16 bits each), data. The records of a
 * word: its text in the third TAG_TEXT, "word\nexplanation"; a TAG_SOUND with the sound's
 * number; TAG_END.
 *
 * RE: an object of C++ by gcc 3.3.1, whose C compiler is all we have: the three functions without
 * extern "C" get their C++ names here.
 */
#include <string.h>
#include "nwe.h"

#define getStrValue     _Z11getStrValuePhjj
#define ifWordNwe       _Z9ifWordNwePhj
#define getStrFromStr   _Z13getStrFromStrPhjjS_j

enum {
    TAG_SOUND = 0x101,
    TAG_103 = 0x103,
    TAG_106 = 0x106,
    TAG_TEXT = 0x117,
    TAG_119 = 0x119,
    TAG_END = 0x11d,
    TAG_11F = 0x11f
};

unsigned int getStrValue(unsigned char *str, unsigned int pos, unsigned int n);
unsigned int ifWordNwe(unsigned char *data, unsigned int pos);

int anasyleNoahNweTidy(unsigned char *data, unsigned char *sounds, unsigned int *table, unsigned int size)
{
    unsigned int pos;
    unsigned int next;
    unsigned int width = 4;
    unsigned int n = 0;
    unsigned int part;
    unsigned int tag;
    unsigned int len;
    unsigned int start;
    unsigned int i;

    if (data[64] != 8)
        width = 3;
    pos = getStrValue(data, width * 4 + 65, width);
    getStrValue(data, width * 7 + 65, width);
    pos = ifWordNwe(data, pos);
    if (pos == 0)
        return 0;
    for (;;) {
        if ((n + 1) * 6 > size)
            return -1;
        part = 0;
        do {
            tag = getStrValue(data, pos, 2);
            pos += 2;
            len = getStrValue(data, pos, 2);
            pos += 2;
            if (tag == TAG_TEXT)
                part++;
            if ((tag == TAG_TEXT && (part == 2 || part == 3)) || tag == TAG_SOUND) {
                next = pos + len;
                if (tag == TAG_TEXT && part == 3) {
                    start = pos + 13;
                    i = start;
                    while (i < next - 4 && data[i] != '\n')
                        i++;
                    table[n * 6 + 1] = i - start;
                    table[n * 6] = start;
                    i = next - 4;
                    while (i > start && data[i] != '\n')
                        i--;
                    i++;
                    table[n * 6 + 3] = len - (i - start) - 17;
                    table[n * 6 + 2] = i;
                    table[n * 6 + 4] = 0;
                    table[n * 6 + 5] = 0;
                }
                if (tag == TAG_SOUND && table[n * 6 + 4] == 0 && table[n * 6 + 5] == 0 && part >= 3 && part < 5) {
                    pos = getStrValue(data, pos + 1, 2) * width;
                    table[n * 6 + 4] = getStrValue(sounds, pos + 2, width);
                    pos += width + 2;
                    table[n * 6 + 5] = getStrValue(sounds, pos, width) - table[n * 6 + 4];
                }
                pos = next - 4;
            } else {
                pos = pos + len - 4;
            }
        } while (tag != TAG_END);
        if (part != 3 && part != 4)
            return n;
        n++;
    }
}

int anasyleNoahNwe(unsigned char *data, unsigned int *table, unsigned int size)
{
    unsigned int pos;
    unsigned int next;
    unsigned int n = 0;
    unsigned int width = 4;
    unsigned int sounds;
    unsigned int part;
    unsigned int tag;
    unsigned int len;
    unsigned int start;
    unsigned int i;

    if (data[64] != 8)
        width = 3;
    pos = getStrValue(data, width * 4 + 65, width);
    sounds = getStrValue(data, width * 7 + 65, width);
    pos = ifWordNwe(data, pos);
    if (pos == 0)
        return 0;
    for (;;) {
        if ((n + 1) * 6 > size)
            return -1;
        part = 0;
        do {
            tag = getStrValue(data, pos, 2);
            pos += 2;
            len = getStrValue(data, pos, 2);
            pos += 2;
            if (tag == TAG_TEXT)
                part++;
            if ((tag == TAG_TEXT && (part == 2 || part == 3)) || tag == TAG_SOUND) {
                next = pos + len;
                if (tag == TAG_TEXT && part == 3) {
                    start = pos + 13;
                    i = start;
                    while (i < next - 4 && data[i] != '\n')
                        i++;
                    table[n * 6 + 1] = i - start;
                    table[n * 6] = start;
                    i = next - 4;
                    while (i > start && data[i] != '\n')
                        i--;
                    i++;
                    table[n * 6 + 3] = len - (i - start) - 17;
                    table[n * 6 + 2] = i;
                    table[n * 6 + 4] = 0;
                    table[n * 6 + 5] = 0;
                }
                if (tag == TAG_SOUND && table[n * 6 + 4] == 0 && table[n * 6 + 5] == 0 && part >= 3 && part < 5) {
                    pos = sounds + getStrValue(data, pos + 1, 2) * width;
                    table[n * 6 + 4] = getStrValue(data, pos + 2, width);
                    pos += width + 2;
                    table[n * 6 + 5] = getStrValue(data, pos, width) - table[n * 6 + 4];
                }
                pos = next - 4;
            } else {
                pos = pos + len - 4;
            }
        } while (tag != TAG_END);
        if (part != 3 && part != 4)
            return n;
        n++;
    }
}

/* n bytes at pos as a number, the lowest first */
unsigned int getStrValue(unsigned char *str, unsigned int pos, unsigned int n)
{
    unsigned int value = 0;
    unsigned int i;

    for (i = 0; i < n; i++)
        value += str[pos + i] << (i * 8);
    return value;
}

/* The end of the head of the words' section if its records are the expected ones, else 0 */
unsigned int ifWordNwe(unsigned char *data, unsigned int pos)
{
    unsigned int tags[32] = {0};
    unsigned int i = 0;
    unsigned int tag;
    unsigned int len;

    tags[0] = TAG_106;
    tags[1] = TAG_103;
    tags[2] = TAG_SOUND;
    tags[3] = TAG_119;
    tags[4] = TAG_106;
    tags[5] = TAG_11F;
    tags[6] = TAG_106;
    tags[7] = TAG_103;
    tags[8] = TAG_END;

    do {
        tag = getStrValue(data, pos, 2);
        pos += 2;
        len = getStrValue(data, pos, 2);
        pos += len - 2;
        if (tag != TAG_106 && tag != TAG_11F) {
            while (tags[i] != 0 && tags[i] != tag)
                i++;
            if (tags[i] == TAG_END)
                return pos;
        }
    } while (tags[i] != 0);
    return 0;
}

int getStrFromStr(unsigned char *str, unsigned int pos, unsigned int len, unsigned char *to, unsigned int size)
{
    unsigned int i = 0;
    int ret = 0;

    if (size >= len) {
        memset(to, 0, size);
        for (; i < len; i++)
            to[i] = str[pos + i];
        ret = 1;
    }
    return ret;
}
