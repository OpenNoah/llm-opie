// The Huffman code of the older index libraries.

#ifndef WDJKDECODER_H
#define WDJKDECODER_H

#include <vector>

class WDJKDecoder
{
public:
    int getBits(unsigned char *data, unsigned long *bit, unsigned int num, unsigned int size, void *out);
    char unzip_byte(unsigned char *tree, unsigned char *data, unsigned long *bit);
    int unzip_string(unsigned char *tree1, unsigned char *tree2, unsigned char mark, unsigned char *data,
                     unsigned long *bit, char end, unsigned long size, unsigned char *out);
    int unzip_string(unsigned char *tree, unsigned char *data, unsigned long *bit, char end,
                     unsigned long size, unsigned char *out);
    int unzip_mixedstring(unsigned char *tree1, unsigned char *tree2, unsigned char mark, unsigned char *data,
                          unsigned short size, char end, std::vector<char> &out);
};

#endif // WDJKDECODER_H
