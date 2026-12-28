#include <string.h>
#include "huffman.h"

static tagHuffman *s_tree1;     /* one byte */
static tagHuffman *s_tree2;     /* Chinese: the second byte */

void Huffman_Init(tagHuffman *tree1, tagHuffman *tree2)
{
    s_tree1 = tree1;
    s_tree2 = tree2;
}

int Huffman_UnzipByte(tagHuffman *tree, char *data, int *bit)
{
    int i = 0;
    int code;
    int max;
    short pos;
    code = (data[*bit / 8] >> (7 - *bit % 8)) & 1;
    (*bit)++;
    memcpy(&max, &tree[i].max, 4);
    memcpy(&pos, &tree[i].pos, 2);
    while (code < max) {
        i++;
        code = code * 2 + ((data[*bit / 8] >> (7 - *bit % 8)) & 1);
        (*bit)++;
        memcpy(&max, &tree[i].max, 4);
        memcpy(&pos, &tree[i].pos, 2);
    }
    return ((char *)tree)[code + pos - max];
}

/* Returns the length, also if there is no room for all */
int Huffman_Unzip(char *data, int len, char *out, int size)
{
    int bit = 0;
    int n = 0;
    tagHuffman *tree = s_tree1;
    while (len * 8 - bit > 0) {
        int c = Huffman_UnzipByte(tree, data, &bit);
        if (c == 2) {
            if (tree == s_tree1)
                tree = s_tree2;
            else
                tree = s_tree1;
        } else {
            if (n < size)
                *out++ = c;
            n++;
        }
    }
    return n;
}
