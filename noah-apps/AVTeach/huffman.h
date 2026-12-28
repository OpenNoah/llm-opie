#ifndef HUFFMAN_H
#define HUFFMAN_H

/* RE: a node of the code tree, six bytes in the package */
typedef struct tagHuffman {
    int max;                    /* the largest code of this length */
    short pos;                  /* place of its character from the first node of the tree */
} __attribute__((packed)) tagHuffman;

void Huffman_Init(tagHuffman *tree1, tagHuffman *tree2);
int Huffman_UnzipByte(tagHuffman *tree, char *data, int *bit);
int Huffman_Unzip(char *data, int len, char *out, int size);

#endif
