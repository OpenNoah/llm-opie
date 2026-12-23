/*
 * clsfy.c: Clsfy*, the classified idioms (classdic: Data/FenLDict.bin). The
 * file's header is 0x40 bytes; offsets in the file count from its end. At
 * 0x98 three of them: the classification table, the index of the texts
 * (24-bit offsets, by entry) and the texts. The classification table starts
 * with the offsets (from itself) of the nodes and of the node names. Names
 * of variables, parameters and fields are ours.
 */
#include "engine.h"

/* One child of a node. */
struct ClsfyItem {
    unsigned int leaf;          /* +0x00 one byte in the file; its meaning is not known */
    unsigned int name;          /* +0x04 offset in the names */
    unsigned int addr;          /* +0x08 offset in the nodes */
    char text[0x20];            /* +0x0c the name (GBK) */
};

/* A node: what ClsfyGetInvtyByIndex fills. Only the low 16 bits of count
   are written. */
struct ClsfyInvty {
    unsigned int count;
    struct ClsfyItem item[1];
};

static FILE *s_clsfyFile;
/* File offsets of the parts. */
static struct {
    unsigned int table;         /* the classification table */
    unsigned int nodes;
    unsigned int names;
    unsigned int textIndex;
    unsigned int texts;
} s_clsfy;

unsigned int ClsfyGetInvtyAddrByIndex(unsigned int index);
unsigned int ClsfyGetTextContAddrByIndex(unsigned int index);
int ClsfyGetInvtyNameByIndex(unsigned int index, char *buf);

unsigned int ClsfyGetParentAddrByAddr(unsigned int index);
char *ClsfyGetTextContByAddr(unsigned int index, char *buf);
void ClsfyGetInvtyByIndex(unsigned int index, struct ClsfyInvty *inv);
void ClsfyUnInit(void);
int ClsfyInit(const char *file);

int ClsfyInit(const char *file)
{
    if (s_clsfyFile == 0) {
        s_clsfyFile = fopen(file, "rb");
        if (s_clsfyFile == 0)
            return 0;
    }
    fseek(s_clsfyFile, 0x98, SEEK_SET);
    fread(&s_clsfy.table, 1, 4, s_clsfyFile);
    s_clsfy.table += 0x40;
    fseek(s_clsfyFile, 0x9c, SEEK_SET);
    fread(&s_clsfy.textIndex, 1, 4, s_clsfyFile);
    s_clsfy.textIndex += 0x40;
    fseek(s_clsfyFile, 0xa0, SEEK_SET);
    fread(&s_clsfy.texts, 1, 4, s_clsfyFile);
    s_clsfy.texts += 0x40;
    fseek(s_clsfyFile, s_clsfy.table, SEEK_SET);
    fread(&s_clsfy.nodes, 1, 4, s_clsfyFile);
    s_clsfy.nodes += s_clsfy.table;
    fseek(s_clsfyFile, s_clsfy.table + 4, SEEK_SET);
    fread(&s_clsfy.names, 1, 4, s_clsfyFile);
    s_clsfy.names += s_clsfy.table;
    return 1;
}

/* Despite its name it takes an index (as ClsfyGetTextContAddrByIndex). The
   text is preceded by its 32-bit length, terminator included. Returns the
   end of the text in buf, 0 if it is over 0x24f5 bytes. */
/* Residual, 9 lines: the vendor returns an error through a second epilogue. Checked:
   both directions of the branch are run and the harness output is the same. */
char *ClsfyGetTextContByAddr(unsigned int index, char *buf)
{
    unsigned int len = 0;
    unsigned int addr;

#ifdef NOAH_HOST_PORT
    if (s_clsfyFile == 0)
        return 0;
#endif
    addr = ClsfyGetTextContAddrByIndex(index);
    fseek(s_clsfyFile, addr, SEEK_SET);
    fread(&len, 1, 4, s_clsfyFile);
#ifdef NOAH_HOST_PORT
    if (len == 0)
        return 0;
#endif
    if (len > 0x24f5)
        return 0;
    addr += 4;
    fseek(s_clsfyFile, addr, SEEK_SET);
    fread(buf, 1, len, s_clsfyFile);
    buf[len - 1] = 0;
    return buf + len;
}

unsigned int ClsfyGetTextContAddrByIndex(unsigned int index)
{
    unsigned int off = 0;

    fseek(s_clsfyFile, index * 3 + s_clsfy.textIndex, SEEK_SET);
    fread(&off, 1, 3, s_clsfyFile);
    return off + s_clsfy.texts;
}

void ClsfyUnInit(void)
{
    if (s_clsfyFile) {
        fclose(s_clsfyFile);
        s_clsfyFile = 0;
    }
}

/* index: a node's offset. In the file: a 32-bit parent offset, the 16-bit
   number of children, then their leaf bytes, names and node offsets. */
void ClsfyGetInvtyByIndex(unsigned int index, struct ClsfyInvty *inv)
{
    unsigned int parent = 0;
    int addr;
    unsigned int pos;
    unsigned int n;
    unsigned int i;

#ifdef NOAH_HOST_PORT
    inv->count = 0;
    if (s_clsfyFile == 0)
        return;
#endif
    addr = index + s_clsfy.nodes;
    fseek(s_clsfyFile, addr, SEEK_SET);
    fread(&parent, 1, 4, s_clsfyFile);
    addr += 4;
    fseek(s_clsfyFile, addr, SEEK_SET);
    fread(&inv->count, 1, 2, s_clsfyFile);
    addr += 2;
    n = inv->count;
#ifdef NOAH_HOST_PORT
    if (n > 256)                /* the room classdic has */
        n = inv->count = 0;
#endif
    pos = addr;
    for (i = 0; i < n; i++) {
        fseek(s_clsfyFile, pos, SEEK_SET);
        fread(&inv->item[i].leaf, 1, 1, s_clsfyFile);
        pos++;
    }
    addr += n;
    pos = addr;
    for (i = 0; i < n; i++) {
        fseek(s_clsfyFile, pos, SEEK_SET);
        fread(&inv->item[i].name, 1, 4, s_clsfyFile);
        pos += 4;
    }
    addr += n * 4;
    for (i = 0; i < n; i++) {
        fseek(s_clsfyFile, addr + i * 4, SEEK_SET);
        fread(&inv->item[i].addr, 1, 4, s_clsfyFile);
    }
    for (i = 0; i < n; i++)
        ClsfyGetInvtyNameByIndex(inv->item[i].name, inv->item[i].text);
}

int ClsfyGetInvtyNameByIndex(unsigned int index, char *buf)
{
    char name[0x20] = { 0 };

    fseek(s_clsfyFile, index + s_clsfy.names, SEEK_SET);
    fread(name, 1, 0x20, s_clsfyFile);
    strncpy(buf, name, 0x20);
#ifdef NOAH_HOST_PORT
    buf[0x1f] = 0;
#endif
    return 1;
}

unsigned int ClsfyGetParentAddrByAddr(unsigned int index)
{
    return index + s_clsfy.nodes;
}

unsigned int ClsfyGetInvtyAddrByIndex(unsigned int index)
{
    return index + s_clsfy.nodes;
}
