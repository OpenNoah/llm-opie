/*
 * cwjldirtable.cpp: CWJL dictionary header and directory table: the
 * header dump, the breadth-first read of the directory table into
 * _CWJLDictDirectoryTable, directory listings (CWJLGetDirContent) and the
 * per-file word counts (vendor 0x67e8d0..0x6865e0).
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

void DumpHeadInfo(_CWJLDictFileHead *head)
{
    int i;
    printf("NOAH标志: ");
    for (i = 0; i < 4; i++)
        putchar(head->noahFlag[i]);
    putchar('\n');
    printf("NP880标志: ");
    for (i = 0; i < 6; i++)
        putchar(head->np880Flag[i]);
    putchar('\n');
    printf("版本标识: ");
    for (i = 0; i < 2; i++)
        putchar(head->versionFlag[i]);
    putchar('\n');
    printf("文件类型标志: ");
    for (i = 0; i < 4; i++)
        putchar(head->typeFlag[i]);
    putchar('\n');
    printf("文件创建时间: %d月%d日%d年%d点\n",
           head->createDate[0], head->createDate[1],
           head->createDate[2], head->createDate[3]);
    printf("文件ID: %x\n", head->fileId);
    printf("文件长度: %x\n", head->fileLength);
    printf("主库目录表地址: %x\n", head->dirTableAddr);
    printf("主库目录表长度: %x\n", head->dirTableLength);
    printf("主库az索引表地址: %x\n", head->azIndexAddr);
    printf("主库序号索引表地址: %x\n", head->seqIndexAddr);
    printf("主库索引单词个数: %d\n", head->indexWordCount);
    printf("主库中最后一个单词地址: %x\n", head->lastWordAddr);
    printf("主库地址: %x\n", head->mainLibAddr);
    printf("主库长度: %x\n", head->mainLibLength);
    printf("例证库地址: %x\n", head->exampleLibAddr);
    printf("例证库长度: %x\n", head->exampleLibLength);
    printf("图片库地址: %x\n", head->picLibAddr);
    printf("图片库长度: %x\n", head->picLibLength);
    printf("句型库地址: %x\n", head->sentenceLibAddr);
    printf("句型库长度: %x\n", head->sentenceLibLength);
    printf("用法库地址: %x\n", head->usageLibAddr);
    printf("用法库长度: %x\n", head->usageLibLength);
}

int CWJLReadHeadInfo(_CWJLDictFileHead *head)
{
    if (!ReadNBytes(0, sizeof(_CWJLDictFileHead), CWJLGetGlobalFp(), head))
        return 0x80;
    DumpHeadInfo(head);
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
    strcpy(name, root.name.c_str());
    return name;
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
