/*
 * cwjldirtable.cpp: CWJL dictionary, the breadth-first read of the directory table into
 * _CWJLDictDirectoryTable, directory listings (CWJLGetDirContent) and the
 * per-file word counts (vendor object 0x67f010..0x6865e0, with its comdats).
 *
 * Static helpers (unexported, names are guesses): FindDirNode,
 * ReadDirContent, ReadSubDirs, AddDirNode.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <vector>
#include <queue>
#include "cwjldict.h"

/* Vendor quirks: the type byte is read again for files; a file entry's
 * name buffer is cleared with memset(..., 4) only; the 3-byte first word
 * id is read but DirItem::firstWordId is set to 0. */
static int ReadDirContent(DirContent *dc, _CWJLDictDirNodeItem node, _CWJLDictFileHead *head)
{
    unsigned int addr = node.offset + head->dirTableAddr;
    unsigned char type;
    unsigned char count;
    ReadU8(addr, CWJLGetGlobalFp(), &type);
    if (node.type == 1) {
        if (type == 1) {
            dc->type = type;
            addr++;
            addr = node.name.size() + addr + 1;
            ReadU8(addr, CWJLGetGlobalFp(), &count);
            printf("count is %d\n", count);
            addr++;
            dc->count = count;
            dc->items = (DirItem **)malloc(dc->count * sizeof(DirItem *));
            for (int i = 0; i < count; i++) {
                std::string name;
                DirItem *item = (DirItem *)malloc(sizeof(DirItem));
                memset(item, 0, sizeof(DirItem));
                ReadBytesUntilMark(addr, 8, CWJLGetGlobalFp(), name);
                printf("name is %s\n", name.c_str());
                item->type = dc->type;
                item->name = (char *)malloc(name.size() + 1);
                strcpy(item->name, name.c_str());
                dc->items[i] = item;
                addr = name.size() + addr + 5;
            }
        }
        if (type == 0) {
            ReadU8(addr, CWJLGetGlobalFp(), &type);
            dc->type = type;
            addr++;
            addr = node.name.size() + addr + 1;
            unsigned char count;
            ReadU8(addr, CWJLGetGlobalFp(), &count);
            printf("count is %d\n", count);
            addr++;
            dc->count = count;
            dc->items = (DirItem **)malloc(dc->count * sizeof(DirItem *));
            for (int i = 0; i < count; i++) {
                char name[256];
                char flags[5];
                int j;
                ReadBytesUntilMark(addr, 8, CWJLGetGlobalFp(), name);
                addr = strlen(name) + addr + 1;
                unsigned int wordCount = 0;
                ReadU32(addr, CWJLGetGlobalFp(), &wordCount);
                DirItem *item = (DirItem *)malloc(sizeof(DirItem));
                memset(item, 0, sizeof(DirItem));
                item->name = (char *)malloc(strlen(name) + 1);
                /* Vendor quirk: only the first 4 bytes are cleared. */
                memset(item->name, 0, 4);
                strcpy(item->name, name);
                addr += 4;
                ReadNBytes(addr, 5, CWJLGetGlobalFp(), flags);
                addr += 5;
                unsigned int firstWordId = 0;
                Read3Bytes(addr, CWJLGetGlobalFp(), &firstWordId);
                addr += 3;
                item->wordCount = wordCount;
                item->type = type;
                item->reserved = 0;
                for (j = 0; j < 5; j++) {
                    printf("%x\n", flags[j]);
                    item->flags[j] = flags[j];
                }
                dc->items[i] = item;
            }
        }
        return 0;
    }
    if (node.type == 0)
        return 4;
    return 0;
}

static int FindDirNode(std::string path, _CWJLDictDirectoryTable *table,
                       _CWJLDictDirNodeItem &item)
{
    std::vector<_CWJLDictDirNodeItem> *nodes = &table->nodes;
    for (int i = 0; i < nodes->size(); i++) {
        _CWJLDictDirNodeItem &node = nodes->at(i);
        if (node.path == path) {
            item = nodes->at(i);
            return 1;
        }
    }
    return 0;
}

/* Vendor quirk: returns a 256-byte malloc'ed copy of the root name without
 * checking its length. */
char *CWJLGetDictRootName()
{
    _CWJLDictDirectoryTable *table = CWJLGetGlobalDirectoryTable();
    std::vector<_CWJLDictDirNodeItem> *nodes = &table->nodes;
    _CWJLDictDirNodeItem &root = nodes->at(0);
    char *name = (char *)malloc(0x100);
#ifdef __mips__
    strcpy(name, root.name.c_str());
#else
    strncpy(name, root.name.c_str(), 0xff);
    name[0xff] = 0;
#endif
    return name;
}

static void ReadSubDirs(unsigned int addr, FILE *fp, std::queue<CWJLDirContent> &q,
                        std::string parentPath)
{
    unsigned char type;
    unsigned char count;
    std::string name;
    int i;
    ReadU8(addr, fp, &type);
    addr++;
    ReadBytesUntilMark(addr, 8, fp, name);
    addr += name.size();
    addr++;
    ReadU8(addr, fp, &count);
    addr++;
    if (type == 1) {
        for (i = 0; i < count; i++) {
            CWJLDirContent c;
            ReadBytesUntilMark(addr, 8, fp, c.name);
            addr += c.name.size();
            addr++;
            ReadU32(addr, fp, &c.offset);
            addr += 4;
            c.path = parentPath + "/" + c.name;
            c.type = 1;
            q.push(c);
        }
    }
    if (type == 0) {
        for (i = 0; i < count; i++) {
            CWJLDirContent c;
            ReadBytesUntilMark(addr, 8, fp, c.name);
            addr += c.name.size();
            addr++;
            ReadU32(addr, fp, &c.wordCount);
            addr += 4;
            ReadNBytes(addr, 5, fp, c.flags);
            addr += 5;
            c.path = parentPath + "/" + c.name;
            c.type = 0;
            Read3Bytes(addr, fp, &c.firstWordId);
            addr += 3;
            q.push(c);
        }
    }
}

static void AddDirNode(_CWJLDictDirectoryTable *table, CWJLDirContent *c)
{
    _CWJLDictDirNodeItem item;
    if (c->type == 1) {
        item.offset = c->offset;
        item.type = c->type;
        item.name = c->name;
        item.path = c->path;
        item.wordCount = 0;
        item.firstWordId = 0;
        table->nodes.push_back(item);
    }
    if (c->type == 0) {
        item.offset = 0;
        item.type = c->type;
        item.name = c->name;
        item.path = c->path;
        item.wordCount = c->wordCount;
        item.firstWordId = c->firstWordId;
        table->nodes.push_back(item);
    }
}

int CWJLReadDirectoryTable(_CWJLDictDirectoryTable *table, _CWJLDictFileHead *head)
{
    FILE *fp = CWJLGetGlobalFp();
    unsigned int addr = head->dirTableAddr;
    /* Vendor quirk: read but never used (nor is len). */
    unsigned int length = head->dirTableLength;
    int len;
    std::string unused;
    std::queue<CWJLDirContent> q;
    CWJLDirContent root;
    unsigned char count;
    unsigned char type;
    ReadU8(addr, fp, &type);
    addr++;
    ReadBytesUntilMark(addr, 8, fp, root.name);
    addr += root.name.size();
    addr++;
    ReadU8(addr, fp, &count);
    addr++;
    root.path = "/" + root.name;
    root.offset = 0;
    root.type = 1;
    AddDirNode(table, &root);
    for (int i = 0; i < count; i++) {
        if (type == 1) {
            CWJLDirContent c;
            ReadBytesUntilMark(addr, 8, fp, c.name);
            addr += c.name.size();
            addr++;
            ReadU32(addr, fp, &c.offset);
            addr += 4;
            c.path = root.path + "/" + c.name;
            c.type = 1;
            q.push(c);
        }
        if (type == 0) {
            CWJLDirContent c;
            ReadBytesUntilMark(addr, 8, fp, c.name);
            addr += c.name.size();
            addr++;
            ReadU32(addr, fp, &c.wordCount);
            addr += 4;
            ReadNBytes(addr, 5, fp, c.flags);
            addr += 5;
            c.path = root.path + "/" + c.name;
            c.type = 0;
            Read3Bytes(addr, fp, &c.firstWordId);
            addr += 3;
            q.push(c);
        }
    }
    while (q.size() != 0) {
        CWJLDirContent c = q.front();
        AddDirNode(table, &c);
        if (c.type == 1)
            ReadSubDirs(c.offset + head->dirTableAddr, fp, q, c.path);
        q.pop();
    }
    return 0;
}

unsigned int CWJLGetFileFirstWordId(char *path)
{
    _CWJLDictDirectoryTable *table = CWJLGetGlobalDirectoryTable();
    std::string sPath(path);
    _CWJLDictDirNodeItem item;
    if (!FindDirNode(sPath, table, item))
        return 0;
    if (item.type != 0)
        return 0;
    return item.firstWordId;
}

int CWJLGetDirContent(const char *path, DirContent *dc)
{
    _CWJLDictFileHead *head = CWJLGetGlobalFileHead();
    _CWJLDictDirectoryTable *table = CWJLGetGlobalDirectoryTable();
    std::string sPath(path);
    _CWJLDictDirNodeItem item;
    if (!FindDirNode(sPath, table, item))
        return 4;
    printf("dirItem path %s\n", item.path.c_str());
    return ReadDirContent(dc, item, head);
}

unsigned int CWJLGetWordCountInFile(char *path)
{
    _CWJLDictDirectoryTable *table = CWJLGetGlobalDirectoryTable();
    std::string sPath(path);
    _CWJLDictDirNodeItem item;
    if (!FindDirNode(sPath, table, item))
        return 0;
    if (item.type != 0)
        return 0;
    return item.wordCount;
}

/* Vendor quirk: `item' is a reference to the root node, so every assignment
 * in the search overwrites node 0 of the global directory table. */
char *GetPathNameByID(int id)
{
    char *name = NULL;
    _CWJLDictDirectoryTable *table = CWJLGetGlobalDirectoryTable();
    std::vector<_CWJLDictDirNodeItem> *nodes = &table->nodes;
    _CWJLDictDirNodeItem &item = nodes->at(0);
    int found = -1;
    int i;
    for (i = nodes->size() - 1; i >= 0; i--) {
        item = nodes->at(i);
        if (item.type == 0) {
            int first = CWJLGetFileFirstWordId((char *)item.path.c_str());
            if (id >= first) {
                found = i;
                break;
            }
        }
    }
    if (found != -1) {
        item = nodes->at(found);
        name = (char *)malloc(strlen(item.path.c_str()) + 1);
        strcpy(name, item.path.c_str());
    }
    return name;
}
