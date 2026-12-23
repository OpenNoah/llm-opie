/*
 * clsfyengine.h: the part of libDictEngine's classified idioms engine
 * (Clsfy*, FenLDict.bin) that classdic uses. Signatures from the library's
 * code (clsfy.c, which also describes the file); the names of the fields are
 * ours.
 */
#ifndef CLSFYENGINE_H
#define CLSFYENGINE_H

/* One child of a node. */
struct ClsfyItem {
    unsigned char node;         /* +0x00 1: a node (more items), else a text; the
                                   engine writes this byte only, not the next three */
    unsigned char unused[3];
    unsigned int name;          /* +0x04 offset in the names */
    unsigned int addr;          /* +0x08 a node: its offset; a text: its index */
    char text[0x20];            /* +0x0c the name (GBK) */
};

/* A node, filled by ClsfyGetInvtyByIndex: the engine writes the low 16 bits
   of count and as many items as the file says, without a limit. */
struct ClsfyInvty {
    unsigned int count;
    struct ClsfyItem item[256];
};

/* The library returns a pointer; the vendor's app took it for an int (it only
   compares it with 0). */
#ifndef NOAH_NARROW
#if defined(__LP64__) || defined(_WIN64)
#define NOAH_NARROW(narrow, vendor) narrow
#else
#define NOAH_NARROW(narrow, vendor) vendor
#endif
#endif

extern "C" {
int ClsfyInit(const char *file);
void ClsfyUnInit(void);
/* addr: a node's offset, 0 is the root. */
void ClsfyGetInvtyByIndex(unsigned int addr, struct ClsfyInvty *inv);
/* A text (GBK, at most 0x24f5 bytes with its NUL). Returns its end in buf, 0
   if it is longer. */
NOAH_NARROW(char *, int) ClsfyGetTextContByAddr(unsigned int index, char *buf);
}

#endif
