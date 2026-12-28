#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "avt.h"
#include "huffman.h"

#define HEAD 0x40

/* The numbers in the file are little endian */
typedef struct {
    char fileName[300];
    char inited;
    FILE *file;
    struct {
        char sign[9];           /* "video" */
        char version[56];       /* "0.1" */
        char sign2[8];          /* "video" */
        char title[22];
        char subject;
        char tree1Addr[3];
        char tree1Len[2];
        char tree2Addr[3];
        char tree2Len[2];
        char unused1[25];
        char indexAddr[3];      /* three bytes for each text and list */
        char unused2[18];
        int dirAddr;
        int textAddr;
        int rubricAddr;
        int fileAddr;
        char unused3[24];
    } head;
    tagDir *root;
    int dirPos;
    int namePos;
    char *tree1;
    char *tree2;
} tagPackage;

static int s_lastError = AVT_E_NOT_INIT;
static char s_fileName[256] = "";
static tagPackage *s_package;

int charn2int(char *s, char n);
int avt_init_lasterror(void);
static int getDirs(tagDir *dir, tagDir **child);
static void freeDirs(tagDir *dir);
static char *unzipText(char *data, int len);

int AVT_Init(const char *fileName)
{
    int len;
    int addr;
    char version[4];
    float ver;
    AVT_Fini();
    if (!fileName) {
        s_lastError = AVT_E_PARAM;
        return s_lastError;
    }
#ifndef __mips__
    if (strlen(fileName) >= 256) {      /* Vendor bug: not checked */
        s_lastError = AVT_E_OPEN;
        return s_lastError;
    }
#endif
    memset(s_fileName, 0, 256);
    strcpy(s_fileName, fileName);
    s_package = (tagPackage *)malloc(sizeof(tagPackage));
    if (!s_package) {
        s_lastError = AVT_E_MEMORY;
        return s_lastError;
    }
    memset(s_package, 0, sizeof(tagPackage));
    s_package->file = fopen(fileName, "rb");
    if (!s_package->file) {
        s_lastError = AVT_E_OPEN;
        return s_lastError;
    }
    strcpy(s_package->fileName, fileName);
    if (fread(&s_package->head, sizeof(s_package->head), 1, s_package->file) != 1
        || strncmp(s_package->head.sign, "video", 5) != 0 || strncmp(s_package->head.sign2, "video", 5) != 0) {
        s_lastError = AVT_E_FORMAT;
        return s_lastError;
    }
    strncpy(version, s_package->head.version, 3);
    version[3] = 0;
    ver = atof(version);
    if (ver - 0.1 > 0.01) {
        s_lastError = AVT_E_NEWER;
        return s_lastError;
    }
    if (ver < -0.01) {                  /* Vendor bug: meant is ver - 0.1, so no package is too old */
        s_lastError = AVT_E_OLDER;
        return s_lastError;
    }
    len = charn2int(s_package->head.tree1Len, 2);
    addr = charn2int(s_package->head.tree1Addr, 3);
    if (fseek(s_package->file, addr + HEAD, SEEK_SET) != 0) {
        s_lastError = AVT_E_READ;
        return s_lastError;
    }
    s_package->tree1 = (char *)malloc(len);
    fread(s_package->tree1, 1, len, s_package->file);
    len = charn2int(s_package->head.tree2Len, 2);
    addr = charn2int(s_package->head.tree2Addr, 3);
    if (fseek(s_package->file, addr + HEAD, SEEK_SET) != 0) {
        s_lastError = AVT_E_READ;
        return s_lastError;
    }
    s_package->tree2 = (char *)malloc(len);
    fread(s_package->tree2, 1, len, s_package->file);
    Huffman_Init((tagHuffman *)s_package->tree1, (tagHuffman *)s_package->tree2);
    s_package->inited = 1;
    s_lastError = AVT_OK;
    printf("AVT_Init Over\n");
    return s_lastError;
}

void AVT_Fini(void)
{
    if (s_package) {
#ifdef __mips__
        if (!s_package->root) {         /* Vendor bug: the condition is the wrong way round */
#else
        if (s_package->root) {
#endif
            freeDirs(s_package->root);
            free(s_package->root);
            s_package->root = 0;
        }
        if (s_package->file) {
            fclose(s_package->file);
            s_package->file = 0;
        }
        free(s_package);
        s_package = 0;
    }
    s_lastError = AVT_E_NOT_INIT;
}

int AVT_GetLastError(void)
{
    return s_lastError;
}

char *AVT_GetPackageFileName(void)
{
    return s_fileName;
}

int avt_init_lasterror(void)
{
    if (s_package) {
        if (!s_package->inited)
            s_lastError = AVT_E_FORMAT;
        else
            s_lastError = AVT_OK;
    } else {
        s_lastError = AVT_E_NOT_INIT;
    }
    return s_lastError;
}

int AVT_GetSubject(void)
{
    s_lastError = avt_init_lasterror();
    if (s_lastError != AVT_OK)
        return -1;
    return s_package->head.subject;
}

char *AVT_GetTitle(void)
{
    s_lastError = avt_init_lasterror();
    if (s_lastError != AVT_OK)
        return 0;
    return s_package->head.title;
}

tagDir *AVT_GetRootDir(void)
{
    s_lastError = avt_init_lasterror();
    if (s_lastError != AVT_OK)
        return 0;
    if (!s_package->root) {
        if (fseek(s_package->file, s_package->head.dirAddr + HEAD, SEEK_SET) != 0) {
            s_lastError = AVT_E_READ;
            return 0;
        }
        fread(&s_package->dirPos, 8, 1, s_package->file);
        s_package->root = (tagDir *)malloc(sizeof(tagDir));
        memset(s_package->root, 0, sizeof(tagDir));
        s_package->root->parent = 0;
        s_package->root->prev = 0;
        s_package->root->next = 0;
        s_package->root->hasChild = 1;
        s_package->root->name[0] = '/';
        s_package->root->type = '0';
        s_package->root->pos = -1;
        s_package->root->count = 0;
        s_package->root->addr = 0;
        s_package->root->child = 0;
        s_package->root->nameAddr = 0;
        getDirs(s_package->root, &s_package->root->child);
    }
    return s_package->root;
}

static int getDirs(tagDir *dir, tagDir **child)
{
    tagDir *dirs;
    int i;
    s_lastError = avt_init_lasterror();
    if (s_lastError != AVT_OK)
        return -1;
    if (fseek(s_package->file, s_package->head.dirAddr + s_package->dirPos + HEAD + dir->addr, SEEK_SET) != 0) {
        s_lastError = AVT_E_READ;
        return -1;
    }
    fread(&dir->pos, 4, 1, s_package->file);
    fread(&dir->count, 2, 1, s_package->file);
    if (dir->count != 0) {
        dirs = (tagDir *)malloc(dir->count * sizeof(tagDir));
        memset(dirs, 0, dir->count * sizeof(tagDir));
        dir->child = dirs;
        for (i = 0; i < dir->count; i++) {
            dirs[i].parent = dir;
            dirs[i].child = 0;
            if (i > 0)
                dirs[i].prev = &dirs[i - 1];
            else
                dirs[i].prev = 0;
            if (i < dir->count - 1)
                dirs[i].next = &dirs[i + 1];
            else
                dirs[i].next = 0;
            dirs[i].name[0] = 0;
            dirs[i].hasChild = 1;
            dirs[i].type = '0';
            dirs[i].count = 0;
            dirs[i].pos = dir->addr + i * 4;
            dirs[i].parentPos = dir->pos;
            dirs[i].addr = 0;
            dirs[i].nameAddr = 0;
        }
        for (i = 0; i < dir->count; i++)
            fread(&dirs[i].hasChild, 1, 1, s_package->file);
        for (i = 0; i < dir->count; i++)
            fread(&dirs[i].nameAddr, 4, 1, s_package->file);
        for (i = 0; i < dir->count; i++)
            fread(&dirs[i].addr, 4, 1, s_package->file);
        for (i = 0; i < dir->count; i++) {
            int len = 0;
            char *name;
            int j;
            fseek(s_package->file, s_package->head.dirAddr + s_package->namePos + HEAD + dirs[i].nameAddr, SEEK_SET);
            fread(&len, 2, 1, s_package->file);
            name = (char *)malloc(len + 1);     /* Vendor bug: never freed */
            memset(name, 0, len + 1);
            fread(name, 1, len, s_package->file);
            /* "name\ntype" */
            j = 0;
#ifndef __mips__
            if (len > 255)              /* Vendor bug: longer than the field */
                len = 255;
#endif
            while (name[j] != '\n' && name[j] != 0 && j < len) {
                dirs[i].name[j] = name[j];
                j++;
            }
            if (name[j] == '\n')
                dirs[i].type = name[j + 1];
#ifndef __mips__
            free(name);
#endif
        }
        for (i = 0; i < dir->count; i++) {
            if (dirs[i].hasChild == 1)
                getDirs(&dirs[i], &dirs[i].child);
        }
        *child = dirs;
    }
    return 0;
}

static void freeDirs(tagDir *dir)
{
    int i;
    if (!dir)
        return;
    for (i = 0; i < dir->count; i++)
        freeDirs(&dir->child[i]);
    if (dir->child) {
        free(dir->child);
        dir->child = 0;
    }
}

int charn2int(char *s, char n)
{
    int v = 0;
    memcpy(&v, s, n);
    return v;
}

/* Vendor bug: a text longer than 2047 bytes is unpacked twice */
static char *unzipText(char *data, int len)
{
    int size = 0x800;
    int n;
    char *text;
    while (1) {
        text = (char *)malloc(size);
        memset(text, 0, size);
        n = Huffman_Unzip(data, len, text, size);
#ifndef __mips__
        if (n == size) {                /* Vendor bug: no end */
            size++;
            free(text);
            continue;
        }
#endif
        if (n <= size)
            break;
        size = n + 1;
        free(text);
    }
    return text;
}

/* Vendor bug: the last code of a packed text is read beyond its end */
#ifdef __mips__
#define packedText(len) ((char *)malloc(len))
#else
#define packedText(len) ((char *)calloc((len) + 8, 1))
#endif

char *AVT_GetTextByAddr(int no)
{
    int addr;
    int len = 0;
    char *data;
    char *text;
    char *p;
    s_lastError = avt_init_lasterror();
    if (s_lastError != AVT_OK)
        return 0;
    addr = charn2int(s_package->head.indexAddr, 3);
    if (fseek(s_package->file, addr + no * 3 + HEAD, SEEK_SET) != 0) {
        s_lastError = AVT_E_READ;
        return 0;
    }
    addr = 0;
    fread(&addr, 3, 1, s_package->file);
    if (fseek(s_package->file, s_package->head.textAddr + HEAD + addr, SEEK_SET) != 0) {
        s_lastError = AVT_E_READ;
        return 0;
    }
    fread(&len, 2, 1, s_package->file);
    data = packedText(len);
    fread(data, 1, len, s_package->file);
    text = unzipText(data, len);
    free(data);
    for (p = text; *p != '\n' && *p != 0; p++)
        ;
    *p = 0;
    return text;
}

/* Not called */
int AVT_GetTextByAddrEx(int no, char **text)
{
    int addr = 0;
    int len = 0;
    char *data;
    s_lastError = avt_init_lasterror();
    if (s_lastError != AVT_OK)
        return s_lastError;
    addr = charn2int(s_package->head.indexAddr, 3);
    if (fseek(s_package->file, addr + no * 3 + HEAD, SEEK_SET) != 0) {
        s_lastError = AVT_E_READ;
        return s_lastError;
    }
    fread(&addr, 3, 1, s_package->file);
    if (fseek(s_package->file, s_package->head.textAddr + HEAD + addr, SEEK_SET) != 0) {
        s_lastError = AVT_E_READ;
        return s_lastError;
    }
    fread(&len, 2, 1, s_package->file);
    data = (char *)malloc(len + 1);             /* Vendor bug: never freed, and the wrong one is cleared */
#ifdef __mips__
    memset(*text, 0, len + 1);
#else
    memset(data, 0, len + 1);
#endif
    fread(data, 1, len, s_package->file);
    *text = unzipText(data, len);
#ifndef __mips__
    free(data);
#endif
    s_lastError = AVT_OK;
    return s_lastError;
}

/* The end of the item in the text */
char *AVT_GetTextBySeparator(char *text, char separator, char **item)
{
    char *p = text;
    char *s;
    while (*p != separator && *p != 0)
        p++;
    s = (char *)malloc(p - text + 1);
    memset(s, 0, p - text + 1);
    strncpy(s, text, p - text);
    *item = s;
    return p;
}

tagRubric *AVT_GetRubricByAddr(int addr)
{
    tagRubric *rubric;
    int len = 0;
    char *data;
    char *text;
    char *p;
    char *item;
    s_lastError = avt_init_lasterror();
    if (s_lastError != AVT_OK)
        return 0;
    if (fseek(s_package->file, s_package->head.rubricAddr + HEAD + addr, SEEK_SET) != 0) {
        s_lastError = AVT_E_READ;
        return 0;
    }
    rubric = (tagRubric *)malloc(sizeof(tagRubric));
    if (rubric) {
        memset(rubric, 0, sizeof(tagRubric));
        fread(&len, 2, 1, s_package->file);
        data = packedText(len);
        fread(data, 1, len, s_package->file);
        text = unzipText(data, len);
        item = 0;
        p = AVT_GetTextBySeparator(text, '\t', &item);
        rubric->type = atoi(item);
        free(item);
        item = 0;
        p = AVT_GetTextBySeparator(p + 1, '\t', &rubric->question);
        p = AVT_GetTextBySeparator(p + 1, '\t', &rubric->option);
        p = AVT_GetTextBySeparator(p + 1, '\t', &rubric->answer);
        p = AVT_GetTextBySeparator(p + 1, '\n', &rubric->explain);
        free(data);
        free(text);
    } else {
        s_lastError = AVT_E_MEMORY;
    }
    return rubric;
}

void AVT_FreeRubric(tagRubric **rubric)
{
    if (rubric && *rubric) {
        if ((*rubric)->unused) {
            free((*rubric)->unused);
            (*rubric)->unused = 0;
        }
        if ((*rubric)->question) {
            free((*rubric)->question);
            (*rubric)->question = 0;
        }
        if ((*rubric)->option) {
            free((*rubric)->option);
            (*rubric)->option = 0;
        }
        if ((*rubric)->answer) {
            free((*rubric)->answer);
            (*rubric)->answer = 0;
        }
        if ((*rubric)->explain) {
            free((*rubric)->explain);
            (*rubric)->explain = 0;
        }
        free(*rubric);
        *rubric = 0;
    }
}

tagRubricList *AVT_GetRubricListByAddr(int no)
{
    int addr;
    int i;
    tagRubricList *list;
    s_lastError = avt_init_lasterror();
    if (s_lastError != AVT_OK)
        return 0;
    addr = charn2int(s_package->head.indexAddr, 3);
    if (fseek(s_package->file, addr + no * 3 + HEAD, SEEK_SET) != 0) {
        s_lastError = AVT_E_READ;
        return 0;
    }
    addr = 0;
    fread(&addr, 3, 1, s_package->file);
    if (fseek(s_package->file, s_package->head.textAddr + HEAD + addr, SEEK_SET) != 0) {
        s_lastError = AVT_E_READ;
        return 0;
    }
    list = (tagRubricList *)malloc(sizeof(tagRubricList));
    if (!list) {
        s_lastError = AVT_E_MEMORY;
    } else {
        memset(list, 0, sizeof(tagRubricList));
        fread(&list->count, 2, 1, s_package->file);
        list->addr = (int *)malloc(list->count * sizeof(int));
        if (!list->addr) {
            free(list);
            list = 0;
            s_lastError = AVT_E_MEMORY;
        } else {
            memset(list->addr, 0, list->count * sizeof(int));
            for (i = 0; i < list->count; i++)
                fread(&list->addr[i], 3, 1, s_package->file);
        }
    }
    return list;
}

void AVT_FreeRubricList(tagRubricList **list)
{
    if (list && *list) {
        if ((*list)->addr) {
            free((*list)->addr);
            (*list)->addr = 0;
        }
        free(*list);
        *list = 0;
    }
}

int AVT_OutputFileByAddr(int addr, const char *fileName)
{
    char type = 0;
    int len = 0;
    int n;
    char buf[1024];
    FILE *file;
    s_lastError = avt_init_lasterror();
    if (s_lastError != AVT_OK)
        return type;
    if (!fileName) {
        s_lastError = AVT_E_PARAM;
        return type;
    }
    if (fseek(s_package->file, s_package->head.fileAddr + HEAD + addr, SEEK_SET) != 0) {
        s_lastError = AVT_E_READ;
        return type;
    }
    file = fopen(fileName, "wb");
    if (!file) {
        s_lastError = AVT_E_OPEN;
        return type;
    }
    fread(&type, 1, 1, s_package->file);
    fread(&len, 4, 1, s_package->file);
    while (len > 0) {
        n = len > 1024 ? 1024 : len;
        fread(buf, 1, n, s_package->file);
        fwrite(buf, 1, n, file);
        len -= n;
    }
    fclose(file);
    s_lastError = AVT_OK;
    return type;
}
