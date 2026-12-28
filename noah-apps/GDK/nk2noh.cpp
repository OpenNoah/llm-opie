// NK2 NOH data pack API (see nk2noh.h). GDK's version of ../nk2public/src/nk2noh.cpp: the search engine is
// loaded for each search, packs of type NOH_DATA_GDK have the themes (numbered, sort_isbn.index) and points of knowledge
// (kp*.index); the NK2_GDK_ functions, the synonyms (/dms/thes.bin) and NK2_NOH_CopyFile() are only here.
//
// The unexported functions without a vendor name (unreferenced globals and the file-local
// helpers) have our names.

#include "nk2noh.h"
#include "nk2readzip.h"
#include <iostream>

#include <qstring.h>
#include <qtextcodec.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <list>
#include <vector>
#include <qpe/noahrootfs.h>
#include <qprocess.h>

// The search engine of libbtsoft.so (created and destroyed by the library's create() and
// destroy()).
class NOHSearchFunc
{
public:
    // Searches text (UCS-2 characters, one per unsigned int, 0-terminated);
    // mode 0: file names, 1: file contents. Returns the number of results; status > 10000
    // reports a failure.
    virtual unsigned long Search(tagDataPackInfo *info, unsigned int *text, unsigned long mode,
                                 int reserved, int *status) = 0;
    // The next result; 0 at the end.
    virtual int GetNext(unsigned int *offset, unsigned int *size) = 0;
};

typedef NOHSearchFunc *(*NOHCreateFunc)();
typedef void (*NOHDestroyFunc)(NOHSearchFunc *);

// GetFileContent()/the unreferenced page count function: the page size (a single page).
#define NOH_PAGE_SIZE 0xffffffffUL

// Search result limits.
#define NOH_MAX_RESULTS 1000

static const char s_thesFile[] = "/dms/thes.bin";
static const char s_themeIndex[] = "/topic.math/sort_isbn.index";      // the vendor has this name twice
// The points of knowledge of each T_NOH_KP.
static const char s_kpIndex[6][30] = {
    "/topic.math/kpmain.index",
    "/topic.math/kpquestion.index",
    "/topic.math/kpanswer.index",
    "/topic.math/mtanswer.index",
    "/topic.math/kpgraph.index",
    "/topic.math/lygraph.index",
};
static const char s_sortBodyIndex[] = "/topic.math/sort_body.index";
static const char s_dataFile[] = "/topic.math/data";
static const char s_sortKpidIndex[] = "/topic.math/sort_kpid.index";
static const char s_sortIsbnIndex[] = "/topic.math/sort_isbn.index";
// The pack key (header magic) of each T_NOH_DATA_PACK.
static const char s_packKeys[4][5] = { "", "WIKI", "BOOK", "DGDK" };
static const char s_encodings[4][8] = { "GB2312", "GB18030", "UNICODE", "UTF-8" };
static const char s_errorStrings[12][50] = {
    "没错误！",
    "文件打开失败！",
    "无效文件！",
    "读文件出错！",
    "文件数据有误！",
    "数据包没有初始化！",
    "内存不足！",
    "参数出错！",
    "无效指针！",
    "加载动态库失败！",
    "加载函数失败！",
    "解密出错！"
};

// An entry of the book name and ISBN indexes: the key (inline when it fits, otherwise
// {0, length, offset}), the number of results and the offset of their list.
struct NOHBookIndexEntry {
    char key[6];
    unsigned short count;
    nk2_ulong32 list;
};

// The knowledge-point sizes found so far (sorted by offset), and the last one asked for.
static nk2_ulong32 s_kpCacheOffset = (nk2_ulong32)-1;
static unsigned long s_kpCacheSize = (unsigned long)-1;

static unsigned long s_searchFlag;              // counts the searches
// The file name results of the last search (wiki packs): returned first by
// NK2_NOH_GetNextPageResult(), and left out of the engine's results.
static unsigned long s_nameCount;
static unsigned long s_nameIndex;
static NOHCreateFunc s_create;
static void *s_dlHandle;
static NOHDestroyFunc s_destroy;
static tagDataPackInfo s_info;
static tagFileItemStruct *s_nameResults;
static NOHSearchFunc *s_pSearchFunc;
static int s_inited;
static NK2ReadZip *s_zip;
static int s_error;
static std::vector<tagFileItemStruct> s_kpSizes;

int NK2_NOH_GetLastError()
{
    return s_error;
}

const char *NK2_NOH_GetLastErrorString()
{
    return s_errorStrings[s_error];
}

// Unreferenced; the name is ours.
int NK2_NOH_Reserved()
{
    return 0;
}

unsigned long NK2_NOH_GetSearchFlag()
{
    return s_searchFlag;
}

// qsort() order of results: by offset.
static int compareFileItem(const void *a, const void *b)
{
    const tagFileItemStruct *x = (const tagFileItemStruct *)a;
    const tagFileItemStruct *y = (const tagFileItemStruct *)b;
    if (x->offset > y->offset)
        return 1;
    if (x->offset == y->offset)
        return 0;
    return -1;
}

// Marks the results of list (sorted) that are not in other (sorted) with offset -1;
// returns their number.
static int intersectFileItems(tagFileItemStruct *list, unsigned long count, tagFileItemStruct *other,
                              unsigned long otherCount)
{
    int removed = 0;
    if (!list || !other || !count)
        return removed;
    unsigned long j = 0;
    for (unsigned long i = 0; i < count; i++) {
        bool found = false;
        for (; j < otherCount; j++) {
            if (list[i].offset < other[j].offset)
                break;
            if (list[i].offset == other[j].offset) {
                found = true;
                break;
            }
        }
        if (!found) {
            list[i].offset = (nk2_ulong32)-1;
            removed++;
        }
next:
        ;
    }
    return removed;
}

// Unreferenced; the name is ours.
int NK2_NOH_Reserved(tagFileItemStruct)
{
    return 0;
}

// Copies an info.cfg value (up to the end of the line).
static void copyValue(char *dst, const char *src)
{
    while (*src != '\0' && *src != '\n')
        *dst++ = *src++;
    *dst = '\0';
}

// The number of words in GBK text (a run of digits or of other ASCII characters, or a
// Chinese character); -1 for no text. Unreferenced; the name is ours.
int NK2_NOH_GetWordCount(const char *text)
{
    if (!text)
        return -1;
    int count = 0;
    int i = 0;
    while (text[i]) {
        unsigned char c = text[i];
        if (c > 0x80) {
            i += 2;
        } else if (!(c >= '0' && c <= '9')) {
            do {
                i++;
            } while (text[i] != 0 && (unsigned char)text[i] <= 0x80 && !((unsigned char)text[i] >= '0' && (unsigned char)text[i] <= '9'));
        } else {
            do
                i++;
            while ((unsigned char)text[i] >= '0' && (unsigned char)text[i] <= '9');
        }
        count++;
        if (count == 0x7fffffff)
            break;
    }
    return count;
}

// The pack's version string. Unreferenced; the name is ours.
int NK2_NOH_GetDataVersion(char *version)
{
    if (!version) {
        s_error = 7;
        return 0;
    }
    if (!s_inited) {
        s_error = 5;
        return 0;
    }
    strcpy(version, s_info.version);
    return 1;
}

// The first count results. Of a name search (s_nameResults): those.
unsigned long NK2_GDK_GetResult(unsigned long count, tagFileItemStruct **result)
{
    if (!s_inited || !s_pSearchFunc) {
        s_error = 5;
        return (unsigned long)-1;
    }
    unsigned int offset = 0;
    unsigned int size = 0;
    *result = (tagFileItemStruct *)malloc(count * sizeof(tagFileItemStruct));
    if (!*result) {
        s_error = 6;
        return (unsigned long)-1;
    }
#ifndef __mips__
    memset(*result, 0xff, count * sizeof(tagFileItemStruct));   // see the end
#endif
    if (s_nameResults) {
        for (unsigned long i = 0; i < count; i++)
            (*result)[i] = s_nameResults[i];
        return count;
    }
    unsigned long n = 0;
    while (n < count) {
        if (!s_pSearchFunc->GetNext(&offset, &size))
            break;
        if (s_nameResults) {
            unsigned long i;
            for (i = 0; i < count; i++) {
                if (s_nameResults[i].offset == offset)
                    break;
            }
            if (i < count)
                continue;
        }
        (*result)[n].offset = offset;
        (*result)[n].size = size;
        n++;
    }
    return count;       // vendor: also when there are fewer
}

unsigned long NK2_NOH_GetNextPageResult(unsigned long count, tagFileItemStruct **result)
{
    if (!s_inited || !s_pSearchFunc) {
        s_error = 5;
        return (unsigned long)-1;
    }
    unsigned int offset = 0;
    unsigned int size = 0;
    unsigned long n = 0;
    *result = (tagFileItemStruct *)malloc(count * sizeof(tagFileItemStruct));
    if (!*result) {
        s_error = 6;
        return (unsigned long)-1;
    }
    if (s_nameResults) {
        tagFileItemStruct *p = *result;
        while (s_nameIndex < s_nameCount && n < count) {
            p[n] = s_nameResults[s_nameIndex];
            n++;
            s_nameIndex++;
        }
    }
    if (n >= count)
        return n;
    while (n < count) {
        if (!s_pSearchFunc->GetNext(&offset, &size))
            break;
        if (s_nameResults && s_nameCount) {
            unsigned long i;
            for (i = 0; i < s_nameCount; i++) {
                if (s_nameResults[i].offset == offset)
                    break;
            }
            if (i < s_nameCount)
                continue;
        }
        (*result)[n].offset = offset;
        (*result)[n].size = size;
        n++;
    }
    return n;
}

int NK2_NOH_GetDataPackInfo(tagDataPackInfo *info, long withTitle)
{
    if (!info) {
        s_error = 7;
        return 0;
    }
    if (!s_inited) {
        s_error = 5;
        return 0;
    }
    memcpy(info, &s_info, sizeof(s_info));
    if (!withTitle) {
        info->titleSize = 0;
        info->title = 0;
        return 1;
    }
    info->title = (char *)malloc(info->titleSize);
    if (!info->title) {
        s_error = 6;
        return 0;
    }
    memcpy(info->title, s_info.title, info->titleSize);
    return 1;
}

// Name search in a book pack. Returns the number of results, -1 on errors.
static unsigned long searchBookName(const char *name, tagFileItemStruct **result)
{
    s_error = 0;
    if (!s_inited) {
        s_error = 5;
        return (unsigned long)-1;
    }
    if (!name) {
        s_error = 7;
        return (unsigned long)-1;
    }
    unsigned long indexOffset = 0;
    unsigned long indexSize = 0;
    unsigned long dataOffset = 0;
    unsigned long dataSize = 0;
    if (!s_zip->findFile(s_sortKpidIndex, &indexOffset, &indexSize)) {
        s_error = s_zip->m_error;
        return (unsigned long)-1;
    }
    if (!s_zip->findFile(s_dataFile, &dataOffset, &dataSize)) {
        s_error = s_zip->m_error;
        return (unsigned long)-1;
    }
    unsigned long len;
    char *entries = 0;
    len = 4;
    if (!s_zip->readFile(indexOffset, &len, &entries) || len != 4) {
        s_error = s_zip->m_error;
        return (unsigned long)-1;
    }
    unsigned long count = 0;
    memcpy(&count, entries, 4);
    if (entries) {
        free(entries);
        entries = 0;
    }
    len = count * 12;
    if (!s_zip->readFile(indexOffset + 4, &len, &entries) || len != count * 12) {
        s_error = s_zip->m_error;
        return (unsigned long)-1;
    }
    unsigned long ret;
    int low = 1;
    int high = count;
    while (low <= high) {
        int mid = (low + high) / 2;
        unsigned short n = 0;
        char key[7] = "";
        nk2_ulong32 list = 0;
        memcpy(key, entries + (mid - 1) * 12, 6);
        memcpy(&n, entries + (mid - 1) * 12 + 6, 2);
        memcpy(&list, entries + (mid - 1) * 12 + 8, 4);
        char *buf;
        unsigned long size;
        int r;
        if (key[0] == 0) {
            nk2_ulong32 keyOffset;
            size = key[1];
            memcpy(&keyOffset, key + 2, 4);
            buf = 0;
            if (!s_zip->readFile(indexOffset + keyOffset, &size, &buf)) {
                s_error = s_zip->m_error;
                ret = (unsigned long)-1;
                goto done;
            }
            r = strcasecmp(name, buf);
            if (buf) {
                free(buf);
                buf = 0;
            }
        } else {
            r = strcasecmp(name, key);
        }
        if (r == 0) {
            int num = n;
            size = num * sizeof(tagFileItemStruct);
            buf = 0;
            if (!s_zip->readFile(indexOffset + list, &size, &buf)) {
                s_error = s_zip->m_error;
                ret = (unsigned long)-1;
                goto done;
            }
            *result = (tagFileItemStruct *)malloc(n * sizeof(tagFileItemStruct));
            for (int i = 0; i < n; i++) {
                nk2_ulong32 itemOffset = 0;
                nk2_ulong32 itemSize = 0;
                memcpy(&itemOffset, buf + i * sizeof(tagFileItemStruct), 4);
                memcpy(&itemSize, buf + i * sizeof(tagFileItemStruct) + 4, 4);
                itemOffset += dataOffset;
                (*result)[i].offset = itemOffset;
                (*result)[i].size = itemSize;
            }
            if (buf) {
                free(buf);
                buf = 0;
            }
            ret = num;
            goto done;
        }
        if (r < 0)
            high = mid - 1;
        else
            low = mid + 1;
    }
    ret = 0;
done:
    if (entries) {
        free(entries);
        entries = 0;
    }
    return ret;
}

// The ISBN index (name ours: inlined into NK2_NOH_SeniorSearch(), its only caller).
static unsigned long searchIsbn(const char *name, tagFileItemStruct **result)
{
    s_error = 0;
    if (!s_inited) {
        s_error = 5;
        return (unsigned long)-1;
    }
    if (!name) {
        s_error = 7;
        return (unsigned long)-1;
    }
    unsigned long indexOffset = 0;
    unsigned long indexSize = 0;
    unsigned long dataOffset = 0;
    unsigned long dataSize = 0;
    if (!s_zip->findFile(s_sortIsbnIndex, &indexOffset, &indexSize)) {
        s_error = s_zip->m_error;
        return (unsigned long)-1;
    }
    if (!s_zip->findFile(s_dataFile, &dataOffset, &dataSize)) {
        s_error = s_zip->m_error;
        return (unsigned long)-1;
    }
    unsigned long len;
    char *entries = 0;
    len = 4;
    if (!s_zip->readFile(indexOffset, &len, &entries) || len != 4) {
        s_error = s_zip->m_error;
        return (unsigned long)-1;
    }
    unsigned long count = 0;
    memcpy(&count, entries, 4);
    if (entries) {
        free(entries);
        entries = 0;
    }
    len = count * 12;
    if (!s_zip->readFile(indexOffset + 4, &len, &entries) || len != count * 12) {
        s_error = s_zip->m_error;
        return (unsigned long)-1;
    }
    unsigned long ret;
    int low = 1;
    int high = count;
    while (low <= high) {
        int mid = (low + high) / 2;
        unsigned short n = 0;
        char key[7] = "";
        nk2_ulong32 list = 0;
        memcpy(key, entries + (mid - 1) * 12, 6);
        memcpy(&n, entries + (mid - 1) * 12 + 6, 2);
        memcpy(&list, entries + (mid - 1) * 12 + 8, 4);
        char *buf;
        unsigned long size;
        int r;
        if (key[0] == 0) {
            nk2_ulong32 keyOffset;
            size = key[1];
            memcpy(&keyOffset, key + 2, 4);
            buf = 0;
            if (!s_zip->readFile(indexOffset + keyOffset, &size, &buf)) {
                s_error = s_zip->m_error;
                ret = (unsigned long)-1;
                goto done;
            }
            r = strcasecmp(name, buf);
            if (buf) {
                free(buf);
                buf = 0;
            }
        } else {
            r = strcasecmp(name, key);
        }
        if (r == 0) {
            int num = n;
            size = num * sizeof(tagFileItemStruct);
            buf = 0;
            if (!s_zip->readFile(indexOffset + list, &size, &buf)) {
                s_error = s_zip->m_error;
                ret = (unsigned long)-1;
                goto done;
            }
            *result = (tagFileItemStruct *)malloc(n * sizeof(tagFileItemStruct));
            for (int i = 0; i < n; i++) {
                nk2_ulong32 itemOffset = 0;
                nk2_ulong32 itemSize = 0;
                memcpy(&itemOffset, buf + i * sizeof(tagFileItemStruct), 4);
                memcpy(&itemSize, buf + i * sizeof(tagFileItemStruct) + 4, 4);
                itemOffset += dataOffset;
                (*result)[i].offset = itemOffset;
                (*result)[i].size = itemSize;
            }
            if (buf) {
                free(buf);
                buf = 0;
            }
            ret = num;
            goto done;
        }
        if (r < 0)
            high = mid - 1;
        else
            low = mid + 1;
    }
    ret = 0;
done:
    if (entries) {
        free(entries);
        entries = 0;
    }
    return ret;
}

// Name search in a wiki pack: the name index is a sorted array of {name offset, data
// offset, size}; all entries with the name. Returns their number, -1 on errors.
static unsigned long searchWikiName(const char *name, tagFileItemStruct **result)
{
    s_error = 0;
    if (!s_inited) {
        s_error = 5;
        return (unsigned long)-1;
    }
    if (!name) {
        s_error = 7;
        return (unsigned long)-1;
    }
    unsigned long indexOffset = 0;
    unsigned long indexSize = 0;
    unsigned long dataOffset = 0;
    unsigned long dataSize = 0;
    if (!s_zip->findFile(s_sortKpidIndex, &indexOffset, &indexSize)) {
        s_error = s_zip->m_error;
        return (unsigned long)-1;
    }
    if (!s_zip->findFile(s_dataFile, &dataOffset, &dataSize)) {
        s_error = s_zip->m_error;
        return (unsigned long)-1;
    }
    unsigned long len;
    char *entries = 0;
    len = 4;
    if (!s_zip->readFile(indexOffset, &len, &entries) || len != 4) {
        s_error = s_zip->m_error;
        return (unsigned long)-1;
    }
    unsigned long count = 0;
    memcpy(&count, entries, 4);
    if (entries) {
        free(entries);
        entries = 0;
    }
    len = count * 12;
    if (!s_zip->readFile(indexOffset + 4, &len, &entries) || len != count * 12) {
        s_error = s_zip->m_error;
        return (unsigned long)-1;
    }
    unsigned long ret = 0;
    int low = 1;
    int high = count;
    while (low <= high) {
        int mid = (low + high) / 2;
        char *entryName;
        nk2_ulong32 nameOffset = 0;
        unsigned long nameLen = 256;
        entryName = 0;
        memcpy(&nameOffset, entries + (mid - 1) * 12, 4);
        if (!s_zip->readFile(indexOffset + nameOffset, &nameLen, &entryName)) {
            s_error = s_zip->m_error;
            ret = (unsigned long)-1;
            goto done;
        }
        int r = strcasecmp(name, entryName);
        if (entryName) {
            free(entryName);
            entryName = 0;
        }
        if (r == 0) {
            // Vendor quirk: the first and the last entry are never part of a run.
            unsigned long matches = 1;
            int last = mid + 1;
            int first = mid - 1;
            while ( true ) {
                if ( first <= 1 )
                    break;
                memcpy(&nameOffset, entries + (first - 1) * 12, 4);
                nameLen = 256;
                if (!s_zip->readFile(indexOffset + nameOffset, &nameLen, &entryName)) {
                    s_error = s_zip->m_error;
                    ret = (unsigned long)-1;
                    goto done;
                }
                r = strcasecmp(name, entryName);
                if (entryName) {
                    free(entryName);
                    entryName = 0;
                }
                if (r != 0)
                    break;
                matches++;
                first--;
            }
            for (; last < count; last++) {
                memcpy(&nameOffset, entries + (last - 1) * 12, 4);
                nameLen = 256;
                if (!s_zip->readFile(indexOffset + nameOffset, &nameLen, &entryName)) {
                    s_error = s_zip->m_error;
                    ret = (unsigned long)-1;
                    goto done;
                }
                r = strcasecmp(name, entryName);
                if (entryName) {
                    free(entryName);
                    entryName = 0;
                }
                if (r != 0)
                    break;
                matches++;
            }
            *result = (tagFileItemStruct *)malloc(matches * sizeof(tagFileItemStruct));
            int start = first + 1;
            int end = last - 1;
            int n = 0;
            for (int i = start; i <= end; i++) {
                nk2_ulong32 offset = 0;
                nk2_ulong32 size = 0;
                memcpy(&offset, entries + (i - 1) * 12 + 4, 4);
                memcpy(&size, entries + (i - 1) * 12 + 8, 4);
                offset += dataOffset;
                (*result)[n].offset = offset;
                (*result)[n].size = size;
                n++;
            }
            ret = matches;
            goto done;
        }
        if (r < 0)
            high = mid - 1;
        else
            low = mid + 1;
    }
done:
    if (entries)
        free(entries);
    return ret;
}

unsigned long NK2_NOH_SearchFileName(const char *name, tagFileItemStruct **result)
{
    s_error = 0;
    if (!s_inited) {
        s_error = 5;
        return (unsigned long)-1;
    }
    if (!name) {
        s_error = 7;
        return (unsigned long)-1;
    }
    if (s_info.type == NOH_DATA_BOOK)
        return searchBookName(name, result);
    return searchWikiName(name, result);
}

// The entries of a folder record of the folder tree (sort_body.index): a 9-byte header
// {type, offset, entry count}, the folder name, then per entry {type, offset, size} and
// the name.
static int listDir(unsigned long folder, std::list<tagDirSubItemStruct> &items)
{
    unsigned long offset = 0;
    unsigned long size = 0;
    unsigned long len;
    char *buf;
    if (!s_zip->findFile(s_sortBodyIndex, &offset, &size)) {
        s_error = s_zip->m_error;
        return 0;
    }
    len = 9;
    buf = 0;
    if (!s_zip->readFile(folder + offset, &len, &buf) || len != 9) {
        s_error = s_zip->m_error;
        return 0;
    }
    tagDirSubItemStruct dir;
    memset(&dir, 0, sizeof(dir));
    dir.type = buf[0];
    memcpy(&dir.offset, buf + 1, 4);
    memcpy(&dir.size, buf + 5, 4);
    if (buf) {
        free(buf);
        buf = 0;
    }
    switch (dir.type) {
    case 0:
    case 1:
        break;
    default:
        return 0;
    }
    len = dir.size * 0x109 - 9;
    if (!s_zip->readFile(folder + offset + 9, &len, &buf)) {
        s_error = s_zip->m_error;
        return 0;
    }
    char *p = buf;
    while (*p)
        p++;
    for (unsigned long i = 0; i < dir.size - 1; i++) {
        tagDirSubItemStruct item;
        memset(&item, 0, sizeof(item));
        item.type = p[1];
        memcpy(&item.offset, p + 2, 4);
        memcpy(&item.size, p + 6, 4);
        p += 10;
        char *q = item.name;
        while (*p)
            *q++ = *p++;
        items.push_back(item);
    }
    if (buf)
        free(buf);
    return 1;
}

// The folder record of a folder path ("a/b/c", folder names case-insensitive).
static int findFolder(const char *path, unsigned long *folder)
{
    if (!path) {
        s_error = 7;
        return 0;
    }
    *folder = 0;
    s_error = 0;
    int i = 0;
    while (path[i] == '/')
        i++;
    const char *p = path + i;
    for (;;) {
        char name[256];
        memset(name, 0, sizeof(name));
        char *q = name;
        while (*p != '/' && *p != '\0')
            *q++ = *p++;
        if (name[0] != '\0') {
            std::list<tagDirSubItemStruct> items;
            if (!listDir(*folder, items))
                return 0;
            bool found = false;
            for (std::list<tagDirSubItemStruct>::iterator it = items.begin(); it != items.end(); ++it) {
                if (it->type == NOH_ITEM_FOLDER && strcasecmp(it->name, name) == 0) {
                    *folder = it->offset;
                    found = true;
                    break;
                }
            }
            if (!found)
                return 0;
        }
        if (*p == '/')
            p++;
        if (*p == 0)
            return 1;
    }
}

static void unloadEngine()
{
    if (s_pSearchFunc) {
        s_destroy(s_pSearchFunc);
        s_pSearchFunc = 0;
    }
    if (s_dlHandle) {
        dlclose(s_dlHandle);
        s_dlHandle = 0;
    }
}


// Runs the search engine on text (GBK); returns at most max of the results (fetched with
// s_pSearchFunc->GetNext()), and their number in *total.
static unsigned long searchEngine(const char *text, unsigned long max, unsigned long mode,
                                  unsigned long *total)
{
    s_error = 0;
    if (total)
        *total = (unsigned long)-1;
    if (!s_inited) {
        s_error = 5;
        return (unsigned long)-1;
    }
    if (!text) {
        s_error = 7;
        return (unsigned long)-1;
    }
    int status = 0;
    unloadEngine();
    if (s_info.type == NOH_DATA_GDK) {
        s_dlHandle = dlopen("libbtsoft_gdk.so", RTLD_LAZY);
#ifdef NOAH_HOST_PORT           // the firmware has no such file; our libbtsoft can do it
        if (!s_dlHandle)
            s_dlHandle = dlopen("libbtsoft.so", RTLD_LAZY);
#endif
    } else {
        // Packs from version 2 on need the newer engine.
        const char *p = s_info.version;
        while (*p != '\0' && (unsigned int)(*p - '0') > 9)
            p++;
        if (atoi(p) < 2)
            s_dlHandle = dlopen("libbtsoft.so", RTLD_LAZY);
        else
            s_dlHandle = dlopen("libbtsoft.2.0.0.so", RTLD_LAZY);
    }
    if (!s_dlHandle) {
        s_error = 9;
        return (unsigned long)-1;
    }
    s_create = (NOHCreateFunc)dlsym(s_dlHandle, "create");
    s_destroy = (NOHDestroyFunc)dlsym(s_dlHandle, "destroy");
    if (!s_create || !s_destroy) {
        s_error = 10;
        dlclose(s_dlHandle);
        s_dlHandle = 0;
        return (unsigned long)-1;
    }
    s_pSearchFunc = s_create();
    unsigned int *ucs;
    {
        QString s = QTextCodec::codecForName("GBK")->toUnicode(text);
        unsigned int n = s.length() + 1;
        ucs = (unsigned int *)malloc(n * sizeof(unsigned int));
        if (!ucs) {
            s_error = 6;
        } else {
            memset(ucs, 0, n * sizeof(unsigned int));
            for (unsigned int i = 0; i < n - 1; i++)
                ucs[i] = s.at(i).unicode();
        }
    }
#ifdef NOAH_HOST_ROOTFS
    // The engine takes the path, the first member, and opens it itself.
    tagDataPackInfo info = s_info;
    {
        const QCString path = noahHostPathC(s_info.path);
        if (path.length() >= sizeof(info.path)) {
            free(ucs);
            s_error = 1;
            return (unsigned long)-1;
        }
        strcpy(info.path, path);
    }
    unsigned long count = s_pSearchFunc->Search(&info, ucs, mode, 0, &status);
#else
    unsigned long count = s_pSearchFunc->Search(&s_info, ucs, mode, 0, &status);
#endif
    if (ucs)
        free(ucs);
    switch (status) {
    case 10001:
    case 10002:
    case 10003:
        s_error = 1;
        return (unsigned long)-1;
    case 10004:
    case 10005:
    case 10006:
        count = 0;
        break;
    }
    if (total)
        *total = count;
    return count > max ? max : count;
}

// All results (at most max) of a search.
static unsigned long searchAll(const char *text, unsigned long max, tagFileItemStruct **result,
                               unsigned long mode)
{
    unsigned int offset = 0;
    unsigned int size = 0;
    unsigned long n = 0;
    unsigned long count = searchEngine(text, max, mode, &n);
    if (count != (unsigned long)-1 && count != 0) {
        *result = (tagFileItemStruct *)malloc(count * sizeof(tagFileItemStruct));
        if (!*result) {
            s_error = 6;
            return (unsigned long)-1;
        }
        n = 0;
        while (s_pSearchFunc->GetNext(&offset, &size) && n < count) {
            (*result)[n].offset = offset;
            (*result)[n].size = size;
            n++;
        }
        count = n;
    }
    return count;
}

unsigned long NK2_GDK_SearchKpName(T_NOH_KP kp, const char *text, tagFileItemStruct **result)
{
    s_error = 0;
    if (!s_inited) {
        s_error = 5;
        return (unsigned long)-1;
    }
    if (kp == NOH_KP_MAIN)
        return searchAll(text, NOH_MAX_RESULTS, result, 3);
    if (kp == NOH_KP_QUESTION)
        return searchAll(text, NOH_MAX_RESULTS, result, 5);
    if (kp == NOH_KP_ANSWER)
        return searchAll(text, NOH_MAX_RESULTS, result, 6);
    return 0;
}

unsigned long NK2_NOH_Search(const char *text, unsigned long *flag)
{
    s_error = 0;
    if (!s_inited) {
        s_error = 5;
        return (unsigned long)-1;
    }
    if (!text || !flag) {
        s_error = 7;
        return (unsigned long)-1;
    }
    unsigned long total = 0;
    printf("searching %s ...\n", text);
    if (s_nameResults) {
        free(s_nameResults);
        s_nameResults = 0;
    }
    s_nameCount = 0;
    s_nameIndex = 0;
    long n;
    if (s_info.type == NOH_DATA_BOOK) {
        // Books: the titles first.
        n = searchEngine(text, NOH_MAX_RESULTS, 0, &total);
        if (n == -1)
            return (unsigned long)-1;
        if (n != 0) {
            s_searchFlag++;
            *flag = s_searchFlag;
            return total;
        }
    } else if (s_info.type == NOH_DATA_WIKI) {
        n = searchWikiName(text, &s_nameResults);
        if (n == -1)
            return (unsigned long)-1;
        s_nameCount = n;
    }
    n = searchEngine(text, NOH_MAX_RESULTS, 1, &total);
    if (n == -1)
        return (unsigned long)-1;
    if (s_nameCount < NOH_MAX_RESULTS && total < s_nameCount)
        total = s_nameCount;
    *flag = ++s_searchFlag;
    return total;
}

void NK2_NOH_GetEngineVersion(char *version)
{
    if (version)
        strcpy(version, "V1.4.0 20070924");
}

void NK2_NOH_Unload()
{
    if (s_nameResults) {
        free(s_nameResults);
        s_nameResults = 0;
    }
    s_nameIndex = 0;
    s_nameCount = 0;
    unloadEngine();
    if (s_zip) {
        delete s_zip;
        s_zip = 0;
    }
    if (s_info.title) {
        free(s_info.title);
        s_info.title = 0;
    }
    s_kpCacheOffset = (nk2_ulong32)-1;
    s_kpCacheSize = (unsigned long)-1;
    s_kpSizes.clear();
    s_inited = 0;
}

// Checks the pack key and reads info.cfg and title.gif into info.
static int loadPackInfo(NK2ReadZip *zip, T_NOH_DATA_PACK type, tagDataPackInfo *info)
{
    if (!zip || !info || type < NOH_DATA_WIKI || type > NOH_DATA_GDK) {
        s_error = 7;
        return 0;
    }
    if (strcmp(zip->m_head.magic, s_packKeys[type]) != 0) {
        s_error = 2;
        return 0;
    }
    char *buf = 0;
    unsigned long size = 0;
    if (zip->readFile("/info.cfg", &buf, &size)) {
        buf[size - 1] = '\0';
        char *p = strstr(buf, "version=");
        if (p)
            copyValue(info->version, p + 8);
        p = strstr(buf, "create=");
        if (p) {
            copyValue(info->create, p + 7);
            for (unsigned int i = 0; i < strlen(info->create); i++)
                if (info->create[i] == '.' || info->create[i] == '/')
                    info->create[i] = '-';
        }
        p = strstr(buf, "name=");
        if (p)
            copyValue(info->name, p + 5);
        if (buf) {
            free(buf);
            buf = 0;
        }
        if (zip->readFile("/title.gif", &buf, &size)) {
            info->titleSize = size;
            info->title = (char *)malloc(size);
            if (!info->title) {
                s_error = 6;
                if (buf)
                    free(buf);
                return 0;
            }
            memcpy(info->title, buf, size);
            if (buf) {
                free(buf);
                buf = 0;
            }
            info->packSize = zip->m_size;
            info->type = type;
            strcpy(info->path, zip->m_file);
            strcpy(info->encoding, s_encodings[0]);
            return 1;
        }
    }
    s_error = zip->m_error;
    return 0;
}

int NK2_NOH_FileIsType(const char *file, T_NOH_DATA_PACK type, tagDataPackInfo *info)
{
    s_error = 0;
    if (!file || type < NOH_DATA_WIKI || type > NOH_DATA_GDK || !info) {
        s_error = 7;
        return 0;
    }
    if (s_inited && strcasecmp(file, s_info.path) == 0) {
        if (type != s_info.type)
            return 0;
        *info = s_info;
        info->title = (char *)malloc(info->titleSize);
        if (!info->title) {
            s_error = 6;
            return 0;
        }
        memcpy(info->title, s_info.title, info->titleSize);
        return 1;
    }
    NK2ReadZip zip(file, s_packKeys[type]);
    int ret;
    s_error = zip.m_error;
    if (zip.m_error == 0)
        ret = loadPackInfo(&zip, type, info);
    else
        ret = 0;
    return ret;
}

// Unreferenced; the name is ours.
void NK2_NOH_PrintLastError()
{
    printf(s_errorStrings[s_error]);
    printf("\n");
}

int NK2_NOH_GetHelpFile(char *pack, tagFileItemStruct *item)
{
    s_error = 0;
    if (!s_inited) {
        s_error = 5;
        return 0;
    }
    if (!pack || !item) {
        s_error = 7;
        return 0;
    }
    if (!s_zip->findFile("/help.nwf", &item->offset, &item->size)) {
        s_error = s_zip->m_error;
        return 0;
    }
    strcpy(pack, s_info.path);
    return 1;
}

// The file is sorted: {number of names, {offset of the name's list}..}; each name takes 256 bytes.
unsigned long NK2_NOH_GetThesList(const char *name, char **list)
{
    s_error = 0;
    if (!s_inited) {
        s_error = 5;
        return -1;
    }
    if (!name) {
        s_error = 7;
        return -1;
    }
    NK2ReadZip *zip = s_zip;
    char text[256] = "";
    unsigned long offset = 0;
    unsigned long size = 0;
    nk2_ulong32 num = 0;
    nk2_ulong32 pos = 0;
    nk2_ulong32 self = 0;
    char *buf = 0;
    if (!zip->findFile(s_thesFile, &offset, &size))
        return 0;
    if (!s_zip->readFile(offset, &size, &buf)) {
        s_error = s_zip->m_error;
        return -1;
    }
    memcpy(&num, buf, 4);
    int low = 0;
    int high = num - 1;
    offset = 0;
    num = 0;
    while (low <= high) {
        int mid = (low + high) / 2;
        pos = mid * 8 + 4;
        memcpy(&self, buf + pos, 4);
        memset(text, 0, sizeof(text));
        memcpy(text, buf + self, sizeof(text));
        int r = strcasecmp(name, text);
        if (r == 0) {
            memcpy(&offset, buf + pos + 4, 4);
            memcpy(&num, buf + offset, 4);
            break;
        }
        if (r > 0)
            low = mid + 1;
        else
            high = mid - 1;
    }
    if (num > 1) {
        size = (num - 1) * 256;
        *list = (char *)malloc(size);
        if (!*list) {
            if (buf)
                free(buf);
            s_error = 6;
            return -1;
        }
        memset(*list, 0, size);
        pos = 0;
        for (unsigned long i = 0; i < num; i++) {
            memcpy(&pos, buf + i * 4 + offset + 4, 4);
            if (pos != self) {
                memcpy(text, buf + pos, sizeof(text));
                if (i != 0)
                    strcat(*list, "\t");
                strcat(*list, text);
            }
        }
        if (buf)
            free(buf);
        return num - 1;
    }
    if (buf)
        free(buf);
    return 0;
}

int NK2_NOH_CopyFile(const char *name, const char *file)
{
    s_error = 0;
    if (!s_inited) {
        s_error = 5;
        return 0;
    }
    if (!name || !file) {
        s_error = 7;
        return 0;
    }
    unsigned long offset = 0;
    unsigned long size = 0;
    char *buf = 0;
    if (!s_zip->findFile(name, &offset, &size)) {
        s_error = s_zip->m_error;
        return 0;
    }
    if (!s_zip->readFile(offset, &size, &buf)) {
        s_error = s_zip->m_error;
        return 0;
    }
    FILE *fp = fopen(NOAH_PATH_C(file), "wb");
    if (!fp) {
        // vendor: buf is not freed
#ifndef __mips__
        free(buf);
#endif
        printf("Cannot open file %s for write!\n", file);
        s_error = 1;
        return 0;
    }
    fwrite(buf, size, 1, fp);
    fclose(fp);
    if (buf)
        free(buf);
    return 1;
}

int NK2_GDK_GetThemeAttr(unsigned long index, tagGdkAttrStruct *attr)
{
    s_error = 0;
    if (!s_inited) {
        s_error = 5;
        return 0;
    }
    if (!attr) {
        s_error = 7;
        return 0;
    }
    unsigned long offset = 0;
    unsigned long size = 0;
    unsigned long num = 0;
    unsigned long len = 0;
    unsigned long value = 0;
    char name[256] = "";
    memset(attr, 0, sizeof(*attr));
    if (!s_zip->findFile(s_themeIndex, &offset, &size)) {
        s_error = s_zip->m_error;
        return 0;
    }
    len = 4;
    num = 0;
    s_zip->readFile(offset, &len, (void *)&num);
    if (index >= num) {
        s_error = 7;
        return 0;
    }
    len = 4;
    value = 0;
    s_zip->readFile(offset + index * 12 + 12, &len, (void *)&value);
    if ((nk2_ulong32)value == (nk2_ulong32)-1)
        return 1;
    offset += value;
    for (int kp = 0; kp < 6; kp++) {
        len = 2;
        value = 0;
        s_zip->readFile(offset, &len, (void *)&value);
        attr->count[kp] = value;
        num = value;
#ifdef __mips__
        attr->names[kp] = (char *)malloc(num * 256);
#else
        attr->names[kp] = (char *)malloc(num * 256 + 1);        // Vendor bug: no room for the end if num is 0
#endif
        strcpy(attr->names[kp], "");    // vendor: before the test
        if (!attr->names[kp]) {
            s_error = 6;
            return 0;
        }
        for (unsigned long i = 0; i < num; i++) {
            offset += 2;
            len = 2;
            value = 0;
            s_zip->readFile(offset, &len, (void *)&value);
            unsigned long id = value;
            unsigned long kpOffset = 0;
            unsigned long kpSize = 0;
            unsigned long kpCount = 0;
            unsigned long kpName = 0;
            if (!s_zip->findFile(s_kpIndex[kp], &kpOffset, &kpSize)) {
                s_error = s_zip->m_error;
                return 0;
            }
            kpSize = 4;
            kpCount = 0;
            s_zip->readFile(kpOffset, &kpSize, (void *)&kpCount);
            if (id >= kpCount) {
                s_error = 4;
                return 0;
            }
            kpSize = 4;
            kpName = 0;
            s_zip->readFile(kpOffset + id * 8 + 4, &kpSize, (void *)&kpName);
            kpSize = 256;
            s_zip->readFile(kpOffset + kpName, &kpSize, (void *)name);
            if (name[0]) {
                strcat(attr->names[kp], name);
                strcat(attr->names[kp], "\t");
            } else {
                attr->count[kp]--;
            }
        }
        offset += 2;
    }
    return 1;
}

unsigned long NK2_GDK_FindKpName(T_NOH_KP kp, const char *name, tagFileItemStruct **result)
{
    s_error = 0;
    if (!s_inited) {
        s_error = 5;
        return -1;
    }
    if (!name || kp < NOH_KP_MAIN || kp > NOH_KP_LYGRAPH) {
        s_error = 7;
        return -1;
    }
    char *buf;
    char *items = 0;
    unsigned long offset = 0;
    unsigned long size = 0;
    unsigned long themeOffset = 0;
    unsigned long themeSize = 0;
    unsigned long dataOffset = 0;
    unsigned long dataSize = 0;
    unsigned long num = 0;
    unsigned long len = 0;
    unsigned long count = 0;
    unsigned long themes = 0;
    unsigned long pos = 0;
    nk2_ulong32 list = (nk2_ulong32)-1;
    NK2ReadZip *zip = s_zip;
    char text[256] = "";
    buf = 0;
    if (!zip->findFile(s_kpIndex[kp], &offset, &size))
        return 0;
    len = 4;
    count = 0;
    s_zip->readFile(offset, &len, (void *)&count);
    len = count * 8;
    if (!s_zip->readFile(offset + 4, &len, &buf)) {
        s_error = s_zip->m_error;
        return -1;
    }
    int low = 0;
    int high = count - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        memcpy(&pos, (nk2_ulong32 *)(buf + mid * 8), 4);
        len = 256;
        memset(text, 0, sizeof(text));
        s_zip->readFile(offset + pos, &len, (void *)text);
        int r = strcasecmp(name, text);
        if (r == 0) {
            memcpy(&list, (nk2_ulong32 *)(buf + mid * 8 + 4), 4);
            break;
        }
        if (r > 0)
            low = mid + 1;
        else
            high = mid - 1;
    }
    if (buf) {
        free(buf);
        buf = 0;
    }
    if (list == (nk2_ulong32)-1)
        return 0;
    len = 2;
    num = 0;
    s_zip->readFile(offset + list, &len, (void *)&num);
    if (num == 0)
        return 0;
    if (!s_zip->findFile(s_dataFile, &dataOffset, &dataSize)) {
        s_error = s_zip->m_error;
        return 0;
    }
    if (!s_zip->findFile(s_themeIndex, &themeOffset, &themeSize)) {
        s_error = s_zip->m_error;
        return -1;
    }
    len = 4;
    themes = 0;
    s_zip->readFile(themeOffset, &len, (void *)&themes);
    len = themes * 12;
    if (!s_zip->readFile(themeOffset + 4, &len, &items)) {
        s_error = s_zip->m_error;
        return -1;
    }
    len = num * 2;
    if (!s_zip->readFile(offset + 2 + list, &len, &buf)) {
        s_error = s_zip->m_error;
        return -1;
    }
    *result = (tagFileItemStruct *)malloc(num * sizeof(tagFileItemStruct));
    s_nameResults = (tagFileItemStruct *)malloc(num * sizeof(tagFileItemStruct));
    if (!*result) {
        s_error = 6;
        return -1;
    }
    unsigned long i, n;
    for (i = 0, n = 0; i < num; i++) {
        pos = 0;
        memcpy(&pos, buf + i * 2, 2);
        if (pos >= themes) {
            if (buf) {
                free(buf);
                buf = 0;
            }
            if (items) {
                free(items);
                items = 0;
            }
            if (*result) {
                free(*result);
                *result = 0;
            }
            s_error = 4;
            return -1;
        }
        memcpy(&(*result)[n].offset, items + pos * 12, 4);
        memcpy(&s_nameResults[n].offset, items + pos * 12, 4);
        if ((*result)[n].offset != (nk2_ulong32)-1) {
            (*result)[n].offset += dataOffset;
            memcpy(&(*result)[n].size, items + pos * 12 + 4, 4);
            memcpy(&s_nameResults[n].size, items + pos * 12 + 4, 4);
            n++;
        }
    }
    num = n;
    if (buf) {
        free(buf);
        buf = 0;
    }
    if (items)
        free(items);
    return num;
}

int NK2_GDK_GetPathName(tagFileItemStruct item, char *path)
{
    s_error = 0;
    if (!s_inited) {
        s_error = 5;
        return 0;
    }
    if (!path || item.offset == (nk2_ulong32)-1) {
        s_error = 7;
        return 0;
    }
    char *buf = 0;
    char start[100] = "";
    char end[100] = "";
    unsigned long len = item.size;
    if (!s_zip->readFileAndDecrypt(item.offset, &len, &buf)) {
        s_error = s_zip->m_error;
        return 0;
    }
    if (buf[0] == '<' && buf[1] == 'q') {
        strcpy(start, "<desc type=\"2\"><![CDATA[");
        strcpy(end, "]]></desc>");
        char *p = strstr(buf, start);
        if (!p) {
            if (buf)
                free(buf);
            s_error = 4;
            return 0;
        }
#ifdef __mips__
        memcpy(path, p + strlen(start), 256);
#else
        strncpy(path, p + strlen(start), 255);  // Vendor bug: reads behind the end of a short theme
#endif
        path[255] = '\0';
        char *e = strstr(path, end);
        if (e)
            *e = '\0';
        if (buf)
            free(buf);
        return 1;
    }
    s_error = 7;
    free(buf);
    return 0;
}

int NK2_NOH_Init(const char *file, T_NOH_DATA_PACK type)
{
    s_error = 0;
    if (!file || type <= 0 || type >= 4) {
        s_error = 7;
        return 0;
    }
    if (s_inited) {
        if (strcasecmp(file, s_info.path) == 0)
            return 1;
        printf("Unload last engine before initializing this!\n");
        s_error = 7;
        return 0;
    }
        printf("loading data %s...\n", file);
        memset(&s_info, 0, sizeof(s_info));
        s_zip = new NK2ReadZip(file, s_packKeys[type]);
        if (!s_zip) {
            s_error = 6;
        } else {
            s_error = s_zip->m_error;
            if (s_error == 0 && loadPackInfo(s_zip, type, &s_info)) {
                printf("loading data OK!\n");
                s_kpSizes.clear();
                s_inited = 1;
                return 1;
            }
        }
        printf("loading data failed!\n");
    NK2_NOH_Unload();
    return 0;
}

int NK2_NOH_GetFileName(unsigned long offset, char *name)
{
    s_error = 0;
    if (!s_inited) {
        s_error = 5;
        return 0;
    }
    if (!name || (nk2_ulong32)offset == (nk2_ulong32)-1) {
        s_error = 7;
        return 0;
    }
    char *buf = 0;
    unsigned long len = 0x400;
    char start[100] = "";
    char end[100] = "";
    if (!s_zip->readFileAndDecrypt(offset, &len, &buf)) {
        s_error = s_zip->m_error;
        return 0;
    }
    if (buf[0] == '<' && buf[1] == 'q') {
        if (s_info.type == NOH_DATA_WIKI) {
            strcpy(start, "<qb><![CDATA[<h>");
            strcpy(end, "</h>");
        } else {
            strcpy(start, "<kp name=\"");
            strcpy(end, "\" kpid=");
        }
        char *p = strstr(buf, start);
        if (!p) {
            if (buf)
                free(buf);
            s_error = 4;
            return 0;
        }
        memcpy(name, p + strlen(start), 256);
        name[255] = '\0';
        char *e = strstr(name, end);
        if (e)
            *e = '\0';
        if (buf)
            free(buf);
        return 1;
    }
    s_error = 7;
    free(buf);
    return 0;
}

// GDK packs: name is a theme's number. An item with offset -2: no such theme.
tagFileItemStruct NK2_NOH_GetFileIndex(const char *name)
{
    tagFileItemStruct item;
    s_error = 0;
    item.offset = (nk2_ulong32)-1;
    item.size = (nk2_ulong32)-1;
    if (!s_inited) {
        s_error = 5;
    } else if (!name) {
        s_error = 7;
    } else {
        unsigned long n = 0;
        tagFileItemStruct *results = 0;
        unsigned long dataOffset = 0;
        unsigned long offset = 0;
        unsigned long size = 0;
        char buf[257];
        memset(buf, 0, sizeof(buf));
        if (s_info.type == NOH_DATA_GDK) {
            if (s_zip->findFile(s_dataFile, &dataOffset, &size)) {
                unsigned long number = atoi(name);
                if (s_zip->findFile(s_themeIndex, &offset, &size)) {
                    size = 4;
                    n = 0;
                    s_zip->readFile(offset, &size, (void *)&n);
                    if (number < n) {
                        offset += number * 12 + 4;
                        size = 4;
                        n = 0;
                        s_zip->readFile(offset, &size, (void *)&n);
                        if ((nk2_ulong32)n != (nk2_ulong32)-1) {
                            offset += 4;
                            item.offset = n + dataOffset;
                            size = 4;
                            n = 0;
                            s_zip->readFile(offset, &size, (void *)&n);
                            item.size = n;
                        }
                    } else {
                        item.offset = (nk2_ulong32)-2;
                    }
                }
            }
        } else {
            n = searchEngine(name, (unsigned long)-1, 0, 0);
            if (n != (unsigned long)-1
                && (n = NK2_NOH_GetNextPageResult(n, &results)) != (unsigned long)-1) {
                for (unsigned long i = 0; i < n; i++) {
                    if (!NK2_NOH_GetFileName(results[i].offset, buf)) {
                        if (s_error)
                            break;
                    } else if (strcasecmp(buf, name) == 0) {
                        memmove(&item, &results[i], sizeof(item));
                        break;
                    }
                }
                if (results)
                    free(results);
            }
        }
    }
    return item;
}

unsigned long NK2_NOH_SeniorSearch(const tagBookInfoStruct *info, unsigned long max,
                                   tagFileItemStruct **result)
{
    // RE: same behaviour, not instruction-identical: block order and registers.
    s_error = 0;
    if (!s_inited) {
        s_error = 5;
        return (unsigned long)-1;
    }
    if (!info) {
        s_error = 7;
        return (unsigned long)-1;
    }
    bool isbn = info->isbn[0] != 0;
    bool hasText = info->text[0] != 0;
    tagFileItemStruct *nameResults = 0;
    unsigned long nameCount = 0;
    unsigned long isbnCount = 0;
    tagFileItemStruct *isbnResults = 0;
    tagFileItemStruct *textResults = 0;
    unsigned long textCount = 0;
    unsigned long ret;
    if (!info->name[0]) {
        if (!isbn && !hasText) {
            s_error = 7;
            return (unsigned long)-1;
        }
    } else {
        nameCount = searchBookName((const char *)info->name, &nameResults);
        if (nameCount == (unsigned long)-1) {
            ret = (unsigned long)-1;
            goto out;
        }
        if (nameCount == 0) {
            ret = 0;
            goto out;
        }
    }
    if (isbn) {
        unsigned long count = searchIsbn((const char *)info->isbn, &isbnResults);
        isbnCount = count;
        if (isbnCount == (unsigned long)-1) {
            ret = (unsigned long)-1;
            goto out;
        }
        if (isbnCount == 0) {
            ret = 0;
            goto out;
        }
    }
    if (hasText) {
        textCount = searchAll((const char *)info->text, (unsigned long)-1, &textResults, 1);
        if (textCount == (unsigned long)-1) {
            ret = (unsigned long)-1;
            goto out;
        }
        if (textCount == 0) {
            ret = 0;
            goto out;
        }
    }
    // The results of the first search that ran, less those not found by the others.
    if (!nameResults) {
        if (isbnResults) {
            nameResults = isbnResults;
            nameCount = isbnCount;
            isbnResults = textResults;
            isbnCount = textCount;
            textResults = 0;
            textCount = 0;
        } else {
            nameResults = textResults;
            nameCount = textCount;
            textResults = 0;
        }
    } else if (!isbnResults) {
        isbnResults = textResults;
        isbnCount = textCount;
        textResults = 0;
        textCount = 0;
    }
    if (isbnResults) {
        qsort(nameResults, nameCount, sizeof(tagFileItemStruct), compareFileItem);
        qsort(isbnResults, isbnCount, sizeof(tagFileItemStruct), compareFileItem);
        unsigned long removed = intersectFileItems(nameResults, nameCount, isbnResults, isbnCount);
        if (removed) {
            if (removed >= nameCount) {
                ret = 0;
                goto out;
            }
            qsort(nameResults, nameCount, sizeof(tagFileItemStruct), compareFileItem);
            nameCount -= removed;
        }
        if (textResults) {
            qsort(textResults, textCount, sizeof(tagFileItemStruct), compareFileItem);
            removed = intersectFileItems(nameResults, nameCount, textResults, textCount);
            if (removed) {
                if (nameCount == removed) {
                    ret = 0;
                    goto out;
                }
                qsort(nameResults, nameCount, sizeof(tagFileItemStruct), compareFileItem);
                nameCount -= removed;
            }
        }
    }
    {
        // Vendor quirk: at most NOH_MAX_RESULTS results are returned, but the full count.
        unsigned long n = nameCount;
        if (n > NOH_MAX_RESULTS)
            n = NOH_MAX_RESULTS;
        *result = (tagFileItemStruct *)malloc(n * sizeof(tagFileItemStruct));
        if (*result) {
            memcpy(*result, nameResults, n * sizeof(tagFileItemStruct));
            ret = nameCount;
            goto out;
        }
    }
noMemory:
    ret = (unsigned long)-1;
    s_error = 6;
out:
    if (nameResults) {
        free(nameResults);
        nameResults = 0;
    }
    if (isbnResults)
        free(isbnResults);
    if (textResults)
        free(textResults);
    return ret;
}

// Adds the folders below folder named name (exact: case-insensitive match, otherwise
// substring) to result, recursively.
static int folderSearch(const char *name, const tagFolderItem *folder,
                        std::list<tagFolderItem> &result, int exact)
{
    std::list<tagDirSubItemStruct> items;
    if (!listDir(folder->folder, items))
        return 0;
    for (std::list<tagDirSubItemStruct>::iterator it = items.begin(); it != items.end(); ++it) {
        if (it->type != NOH_ITEM_FOLDER)
            continue;
        tagFolderItem sub;
        memset(&sub, 0, sizeof(sub));
        strcat(sub.path + strlen(sub.path), folder->path);
        strcat(sub.path + strlen(sub.path), it->name);
        sub.path[strlen(sub.path)] = '/';
        sub.folder = it->offset;
        if (exact) {
            if (strcasecmp(it->name, name) == 0)
                result.push_back(sub);
        } else {
            if (strstr(it->name, name))
                result.push_back(sub);
        }
        if (!folderSearch(name, &sub, result, exact))
            return 0;
    }
    return 1;
}

unsigned long NK2_NOH_FolderSearch(const char *name, const char *path, char **folders)
{
    s_error = 0;
    unsigned long folder = 0;
    if (!findFolder(path, &folder)) {
        return s_error == 0 ? 0 : -1;
    }
    tagFolderItem start;
    memset(&start, 0, sizeof(start));
    if (path[0] != '/')
        start.path[0] = '/';
    strcat(start.path + strlen(start.path), path);
    int len = strlen(start.path);
    if (start.path[len - 1] != '/')
        start.path[len] = '/';
    start.folder = folder;
    std::list<tagFolderItem> result;
    if (!folderSearch(name, &start, result, 0))
        return -1;
    if (result.size() != 0) {
        *folders = (char *)malloc(result.size() * 256);
        memset(*folders, 0, result.size() * 256);
        int i = 0;
        for (std::list<tagFolderItem>::iterator it = result.begin(); it != result.end();
             ++it, i += 256)
            strcat(*folders + i, it->path);
    }
    return result.size();
}

// The content of the first folder found below path named name. Unreferenced.
int NK2_NOH_FolderSearch(const char *name, const char *path, tagDirContentStruct *content)
{
    s_error = 0;
    unsigned long folder = 0;
    if (!findFolder(path, &folder))
        return 0;
    tagFolderItem start;
    memset(start.path, 0, sizeof(start));
    if (path[0] != '/')
        start.path[0] = '/';
    strcat(start.path + strlen(start.path), path);
    int len = strlen(start.path);
    if (start.path[len - 1] != '/')
        start.path[len] = '/';
    start.folder = folder;
    std::list<tagFolderItem> result;
    int ret = 0;
    if (folderSearch(name, &start, result, 1) && result.size() != 0) {
        std::list<tagDirSubItemStruct> items;
        if (!listDir(result.front().folder, items))
            return 0;
        if (items.size() != 0) {
            unsigned long dataOffset, dataSize, bodyOffset, bodySize;
            if (!s_zip->findFile(s_sortBodyIndex, &bodyOffset, &bodySize)) {
                ret = 0;
                s_error = s_zip->m_error;
            } else if (!s_zip->findFile(s_dataFile, &dataOffset, &dataSize)) {
                ret = 0;
                s_error = s_zip->m_error;
            } else {
                strcpy(content->path, result.front().path);
                content->hasFolders = items.front().type != NOH_ITEM_FILE;
                content->count = items.size();
                tagDirSubItemStruct *p =
                    (tagDirSubItemStruct *)malloc(items.size() * sizeof(tagDirSubItemStruct));
                memset(p, 0, items.size() * sizeof(tagDirSubItemStruct));
                content->items = p;
                for (std::list<tagDirSubItemStruct>::iterator it = items.begin();
                     it != items.end(); ++it, p++) {
                    strcpy(p->name, it->name);
                    if (it->type == NOH_ITEM_FILE)
                        p->offset = it->offset + dataOffset;
                    else
                        p->offset = it->offset + bodyOffset;
                    p->type = it->type;
                    p->reserved[0] = it->reserved[0];
                    p->reserved[1] = it->reserved[1];
                    p->reserved[2] = it->reserved[2];
                    p->size = it->size;
                }
                ret = 1;
            }
        }
    }
    return ret;
}

// The size of the knowledge point at offset (+ 1 KB), cached. With index: only looks it
// up, and stores where it belongs in s_kpSizes.
static int getKpSize(unsigned long offset, unsigned long *size, int *index)
{
    if (!size) {
        s_error = 7;
        return 0;
    }
    if (s_kpCacheOffset == offset) {
        *size = s_kpCacheSize;
        if (index)
            *index = -1;
        return 1;
    }
    int found = 0;
    int high = s_kpSizes.size() - 1;
    int low = 0;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (s_kpSizes[mid].offset == offset) {
            *size = s_kpSizes[mid].size;
            found = 1;
            break;
        }
        if (s_kpSizes[mid].offset < offset)
            low = mid + 1;
        else
            high = mid - 1;
    }
    if (index) {
        *index = low;
        if (!found)
            return 0;
    } else if (!found) {
        if (!s_zip->readKpTextSize(offset, size)) {
            s_error = s_zip->m_error;
            return 0;
        }
        *size += 0x400;
        tagFileItemStruct item;
        item.offset = offset;
        item.size = *size;
        s_kpSizes.insert(s_kpSizes.begin() + low, item);
        found = 1;
    }
    s_kpCacheOffset = offset;
    s_kpCacheSize = *size;
    return found;
}

// The number of pages of a file (see NOH_PAGE_SIZE). Unreferenced; the name is ours.
unsigned long NK2_NOH_GetFilePageCount(tagFileItemStruct item, unsigned long *size)
{
    s_error = 0;
    if (!s_inited) {
        s_error = 5;
        return 0;
    }
    if (!size) {
        s_error = 7;
        return 0;
    }
    if (item.size == (nk2_ulong32)-1) {
        if (!getKpSize(item.offset, size, 0)) {
            s_error = 7;
            return (unsigned long)-1;
        }
    } else {
        *size = item.size;
    }
    unsigned long pages = *size / NOH_PAGE_SIZE;
    if (*size % NOH_PAGE_SIZE)
        pages++;
    return pages;
}

unsigned long NK2_NOH_GetFileContent(tagFileItemStruct item, unsigned long page, char **content)
{
    s_error = 0;
    if (!s_inited) {
        s_error = 5;
        return 0;
    }
    unsigned long size = 0;
    char *buf = 0;
    unsigned long len = 0;
    unsigned long rest, pages;
    if (item.size == (nk2_ulong32)-1) {
        if (!getKpSize(item.offset, &size, 0)) {
            s_error = 7;
            return -1;
        }
    } else {
        size = item.size;
    }
    pages = size / NOH_PAGE_SIZE;
    rest = size % NOH_PAGE_SIZE;
    if (rest)
        pages++;
    if (page >= pages) {
        if (buf)
            free(buf);
        s_error = 7;
        return -1;
    }
    bool last = pages - 1 == page;
    if (!last || rest == 0)
        rest = NOH_PAGE_SIZE;       // now: this page's length
    len = page * NOH_PAGE_SIZE + rest;
    if (!s_zip->readFileAndDecrypt(item.offset, &len, &buf)) {
        s_error = s_zip->m_error;
        return -1;
    }
    char *p = buf + page * NOH_PAGE_SIZE;
    char *e = buf + len;
    if (page == 0) {
        p = strstr(p, "<qb><![CDATA[");
        int type = s_info.type;
        if (type == NOH_DATA_WIKI) {
            if (!p)
                goto failed;
            p = strstr(p, "</h>");
        }
        if (!p) {
failed:
            if (buf)
                free(buf);
            s_error = 4;
            return -1;
        }
        if (type == NOH_DATA_WIKI)
            p += strlen("</h>");
        else
            p += strlen("<qb><![CDATA[");
    }
    if (last) {
        e = strstr(p, "]]> </qb>");
        if (!e && !(e = strstr(p, "]]></qb>")))
            e = p + rest;
    }
    unsigned long n = e - p;
    *content = (char *)malloc(n + 1);
    if (!*content) {
        s_error = 6;
        if (buf)
            free(buf);
        return -1;
    }
    memcpy(*content, p, n);
    (*content)[n] = '\0';
    if (buf)
        free(buf);
    return n;
}

unsigned long NK2_NOH_GetFileAllContent(tagFileItemStruct item, char **content)
{
    s_error = 0;
    if (!s_inited) {
        s_error = 5;
        return -1;
    }
    long len = 0;
    char *buf = 0;
    if (item.size == (nk2_ulong32)-1) {
        if (!getKpSize(item.offset, (unsigned long *)&len, 0)) {
            s_error = 7;
            return -1;
        }
    } else {
        len = item.size;
    }
    if (!s_zip->readFileAndDecrypt(item.offset, (unsigned long *)&len, &buf)) {
        s_error = s_zip->m_error;
        return -1;
    }
    char *p = strstr(buf, "<qb><![CDATA[");
    int type = s_info.type;
    if (type == NOH_DATA_WIKI) {
        if (!p)
            goto failed;
        p = strstr(p, "</h>");
    }
    if (p) {
        if (type == NOH_DATA_WIKI)
            p += strlen("</h>");
        else
            p += strlen("<qb><![CDATA[");
        char *e = strstr(p, "]]> </qb>");
        if (!e && !(e = strstr(p, "]]></qb>")))
            e = buf + len;
        len = e - p;
        *content = (char *)malloc(len + 1);
        if (!*content) {
            if (buf)
                free(buf);
            s_error = 6;
            return -1;
        }
        memcpy(*content, p, len);
        (*content)[len] = '\0';
        if (buf)
            free(buf);
        return len;
    }
failed:
    if (buf)
        free(buf);
    s_error = 4;
    return -1;
}

int NK2_NOH_GetDirContent(const char *path, tagDirContentStruct *content)
{
    // RE: same behaviour, not instruction-identical: block order and registers.
    s_error = 0;
    if (!path) {
        s_error = 7;
        return 0;
    }
    if (!s_zip || s_zip->m_error != 0) {
        s_error = 5;
        return 0;
    }
    unsigned long folder = 0;
    if (!findFolder(path, &folder))
        return 0;
    std::list<tagDirSubItemStruct> items;
    if (!listDir(folder, items))
        return 0;
    unsigned long n = items.size();
    if (n == 0)
        return 0;
    unsigned long dataOffset, dataSize, bodyOffset, bodySize;
    if (!s_zip->findFile(s_sortBodyIndex, &bodyOffset, &bodySize)) {
        s_error = s_zip->m_error;
        return 0;
    }
    if (!s_zip->findFile(s_dataFile, &dataOffset, &dataSize)) {
        s_error = s_zip->m_error;
        return 0;
    }
            strcpy(content->path, path);
            content->hasFolders = items.front().type != NOH_ITEM_FILE;
            content->count = items.size();
            tagDirSubItemStruct *p =
                (tagDirSubItemStruct *)malloc(items.size() * sizeof(tagDirSubItemStruct));
            memset(p, 0, items.size() * sizeof(tagDirSubItemStruct));
            content->items = p;
            std::list<tagDirSubItemStruct>::iterator it;
            for (it = items.begin(); it != items.end(); ++it) {
                strcpy(p->name, (*it).name);
                if ((*it).type == NOH_ITEM_FILE)
                    p->offset = (*it).offset + dataOffset;
                else
                    p->offset = (*it).offset + bodyOffset;
                p->type = (*it).type;
                    p->reserved[0] = (*it).reserved[0];
                    p->reserved[1] = (*it).reserved[1];
                    p->reserved[2] = (*it).reserved[2];
                p->size = (*it).size;
                p++;
            }
    return 1;
}
