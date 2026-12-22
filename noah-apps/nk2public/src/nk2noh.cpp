// NK2 NOH data pack API (see nk2noh.h). Vendor object 11, first part (0x43a550..0x43fb40).
//
// The unexported functions without a vendor name (unreferenced globals and the file-local
// helpers) have our names.

#include "nk2noh.h"
#include "nk2readzip.h"

#include <qstring.h>
#include <qtextcodec.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <list>
#include <vector>

// The search engine of libbtsoft.so (created and destroyed by the library's create() and
// destroy()).
class NOHSearchFunc
{
public:
    // Searches text (UCS-2 characters, byte-swapped, one per unsigned int, 0-terminated);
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

static const char s_sortBodyIndex[] = "/topic.math/sort_body.index";
static const char s_dataFile[] = "/topic.math/data";
static const char s_sortKpidIndex[] = "/topic.math/sort_kpid.index";
static const char s_sortIsbnIndex[] = "/topic.math/sort_isbn.index";
// The pack key (header magic) of each T_NOH_DATA_PACK.
static const char s_packKeys[4][5] = { "", "WIKI", "BOOK", "COMP" };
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
    unsigned long list;
};

// The knowledge-point sizes found so far (sorted by offset), and the last one asked for.
static unsigned long s_kpCacheOffset = (unsigned long)-1;
static unsigned long s_kpCacheSize = (unsigned long)-1;

static void *s_dlHandle;
static unsigned long s_searchFlag;              // counts the searches
// The file name results of the last search (wiki packs): returned first by
// NK2_NOH_GetNextPageResult(), and left out of the engine's results.
static unsigned long s_nameCount;
static unsigned long s_nameIndex;
static tagFileItemStruct *s_nameResults;
static NOHCreateFunc s_create;
static NOHDestroyFunc s_destroy;
static NOHSearchFunc *s_pSearchFunc;
static tagDataPackInfo s_info;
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
static int intersectFileItems(tagFileItemStruct *list, int count, tagFileItemStruct *other,
                              unsigned long otherCount)
{
    if (!list || !other || !count)
        return 0;
    unsigned long j = 0;
    int removed = 0;
    for (int i = 0; i < count; i++, list++) {
        while (j < otherCount && other[j].offset <= list->offset) {
            if (other[j].offset == list->offset)
                goto next;
            j++;
        }
        list->offset = (unsigned long)-1;
        removed++;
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
        } else if (c >= '0' && c <= '9') {
            do
                i++;
            while ((unsigned char)text[i] >= '0' && (unsigned char)text[i] <= '9');
        } else {
            do {
                i++;
                c = text[i];
            } while (c != 0 && c <= 0x80 && !(c >= '0' && c <= '9'));
        }
        count++;
        if (count == 0x7fffffff)
            return 0x7fffffff;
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

unsigned long NK2_NOH_GetNextPageResult(unsigned long count, tagFileItemStruct **result)
{
    if (!s_inited || !s_pSearchFunc) {
        s_error = 5;
        return (unsigned long)-1;
    }
    unsigned int size = 0;
    unsigned int offset = 0;
    *result = (tagFileItemStruct *)malloc(count * sizeof(tagFileItemStruct));
    if (!*result) {
        s_error = 6;
        return (unsigned long)-1;
    }
    unsigned long n = 0;
    if (s_nameResults) {
        while (s_nameIndex < s_nameCount) {
            if (n >= count)
                return n;
            (*result)[n++] = s_nameResults[s_nameIndex++];
        }
    }
    if (n < count) {
        while (s_pSearchFunc->GetNext(&offset, &size)) {
            bool found = false;
            if (s_nameResults && s_nameCount) {
                for (unsigned long i = 0; i < s_nameCount; i++) {
                    if (s_nameResults[i].offset == offset) {
                        found = true;
                        break;
                    }
                }
            }
            if (!found) {
                (*result)[n].offset = offset;
                (*result)[n].size = size;
                n++;
            }
            if (n >= count)
                return n;
        }
    }
    return n;
}

int NK2_NOH_GetDataPackInfo(tagDataPackInfo *info, long withTitle)
{
    if (!info) {
        s_error = 7;
        return 0;
    }
    int ret;
    if (!s_inited) {
        ret = 0;
        s_error = 5;
    } else {
        *info = s_info;
        if (!withTitle) {
            info->title = 0;
            info->titleSize = 0;
            return 1;
        }
        info->title = (char *)malloc(info->titleSize);
        if (!info->title) {
            s_error = 6;
            ret = 0;
        } else {
            memcpy(info->title, s_info.title, info->titleSize);
            ret = 1;
        }
    }
    return ret;
}

// Name search in a book pack. Returns the number of results, -1 on errors.
static unsigned long searchBookName(const char *name, tagFileItemStruct **result)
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
    unsigned long indexOffset = 0;
    unsigned long indexSize = 0;
    unsigned long dataOffset = 0;
    unsigned long dataSize = 0;
    unsigned long len = 4;
    if (s_zip->findFile(s_sortKpidIndex, &indexOffset, &indexSize)
        && s_zip->findFile(s_dataFile, &dataOffset, &dataSize)) {
        char *entries = 0;
        if (s_zip->readFile(indexOffset, &len, &entries) && len == 4) {
            long count = 0;
            memcpy(&count, entries, 4);
            if (entries) {
                free(entries);
                entries = 0;
            }
            len = count * 12;
            if (!s_zip->readFile(indexOffset + 4, &len, &entries)
                || count * 12 != (long)len) {
                s_error = s_zip->m_error;
                return -1;
            }
            long ret;
            int low = 1;
            int high = count;
            while (low <= high) {
                int mid = (low + high) / 2;
                char *e = entries + (mid - 1) * 12;
                char key[7] = "";
                unsigned short n = 0;
                unsigned long list = 0;
                memcpy(key, e, 6);
                memcpy(&n, e + 6, 2);
                memcpy(&list, e + 8, 4);
                char *buf;
                int r;
                if (key[0] == 0) {
                    unsigned long keyOffset;
                    len = key[1];
                    memcpy(&keyOffset, key + 2, 4);
                    buf = 0;
                    if (!s_zip->readFile(indexOffset + keyOffset, &len, &buf))
                        goto failed;
                    r = strcasecmp(name, buf);
                    if (buf) {
                        free(buf);
                        buf = 0;
                    }
                } else {
                    r = strcasecmp(name, key);
                }
                if (r == 0) {
                    len = n * sizeof(tagFileItemStruct);
                    buf = 0;
                    if (!s_zip->readFile(indexOffset + list, &len, &buf))
                        goto failed;
                    *result = (tagFileItemStruct *)malloc(n * sizeof(tagFileItemStruct));
                    for (int i = 0; i < n; i++) {
                        unsigned long offset = 0;
                        unsigned long size = 0;
                        memcpy(&offset, buf + i * sizeof(tagFileItemStruct), 4);
                        memcpy(&size, buf + i * sizeof(tagFileItemStruct) + 4, 4);
                        offset += dataOffset;
                        (*result)[i].offset = offset;
                        (*result)[i].size = size;
                    }
                    if (buf) {
                        free(buf);
                        buf = 0;
                    }
                    ret = n;
                    goto done;
                }
                if (r < 0)
                    high = mid - 1;
                else
                    low = mid + 1;
            }
            ret = 0;
            goto done;
failed:
            ret = -1;
            s_error = s_zip->m_error;
done:
            if (entries) {
                free(entries);
                entries = 0;
            }
            return ret;
        }
    }
    s_error = s_zip->m_error;
    return -1;
}

// The ISBN index (name ours: inlined into NK2_NOH_SeniorSearch(), its only caller).
static unsigned long searchIsbn(const char *name, tagFileItemStruct **result)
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
    unsigned long indexOffset = 0;
    unsigned long indexSize = 0;
    unsigned long dataOffset = 0;
    unsigned long dataSize = 0;
    unsigned long size = 4;
    if (s_zip->findFile(s_sortIsbnIndex, &indexOffset, &indexSize)
        && s_zip->findFile(s_dataFile, &dataOffset, &dataSize)) {
        char *entries = 0;
        if (s_zip->readFile(indexOffset, &size, &entries) && size == 4) {
            long count = 0;
            memcpy(&count, entries, 4);
            if (entries) {
                free(entries);
                entries = 0;
            }
            size = count * 12;
            if (!s_zip->readFile(indexOffset + 4, &size, &entries)
                || count * 12 != (long)size) {
                s_error = s_zip->m_error;
                return -1;
            }
            long ret;
            int low = 1;
            int high = count;
            while (low <= high) {
                int mid = (low + high) / 2;
                char *e = entries + (mid - 1) * 12;
                char key[7] = "";
                unsigned short n = 0;
                unsigned long list = 0;
                memcpy(key, e, 6);
                memcpy(&n, e + 6, 2);
                memcpy(&list, e + 8, 4);
                char *buf;
                unsigned long len;
                int r;
                if (key[0] == 0) {
                    unsigned long keyOffset;
                    len = key[1];
                    memcpy(&keyOffset, key + 2, 4);
                    buf = 0;
                    if (!s_zip->readFile(indexOffset + keyOffset, &len, &buf))
                        goto failed;
                    r = strcasecmp(name, buf);
                    if (buf) {
                        free(buf);
                        buf = 0;
                    }
                } else {
                    r = strcasecmp(name, key);
                }
                if (r == 0) {
                    len = n * sizeof(tagFileItemStruct);
                    buf = 0;
                    if (!s_zip->readFile(indexOffset + list, &len, &buf))
                        goto failed;
                    *result = (tagFileItemStruct *)malloc(n * sizeof(tagFileItemStruct));
                    for (int i = 0; i < n; i++) {
                        unsigned long offset = 0;
                        unsigned long size = 0;
                        memcpy(&offset, buf + i * sizeof(tagFileItemStruct), 4);
                        memcpy(&size, buf + i * sizeof(tagFileItemStruct) + 4, 4);
                        offset += dataOffset;
                        (*result)[i].offset = offset;
                        (*result)[i].size = size;
                    }
                    if (buf) {
                        free(buf);
                        buf = 0;
                    }
                    ret = n;
                    goto done;
                }
                if (r < 0)
                    high = mid - 1;
                else
                    low = mid + 1;
            }
            ret = 0;
            goto done;
failed:
            ret = -1;
            s_error = s_zip->m_error;
done:
            if (entries) {
                free(entries);
                entries = 0;
            }
            return ret;
        }
    }
    s_error = s_zip->m_error;
    return -1;
}

// Name search in a wiki pack: the name index is a sorted array of {name offset, data
// offset, size}; all entries with the name. Returns their number, -1 on errors.
static unsigned long searchWikiName(const char *name, tagFileItemStruct **result)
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
    unsigned long index[5];     // index offset, size; data offset, size; read length
    index[0] = 0;
    index[1] = 0;
    index[2] = 0;
    index[3] = 0;
    if (s_zip->findFile(s_sortKpidIndex, &index[0], &index[1])
        && s_zip->findFile(s_dataFile, &index[2], &index[3])) {
        unsigned long *entries = 0;
        index[4] = 4;
        if (s_zip->readFile(index[0], &index[4], (char **)&entries) && index[4] == 4) {
            unsigned long count = *entries;
            if (entries) {
                free(entries);
                entries = 0;
            }
            index[4] = count * 12;
            if (!s_zip->readFile(index[0] + 4, &index[4], (char **)&entries)
                || count * 12 != index[4]) {
                s_error = s_zip->m_error;
                return -1;
            }
            long ret;
            int low = 1;
            int high = count;
            while (low <= high) {
                int mid = (low + high) / 2;
                unsigned long len = 0x100;
                char *entryName = 0;
                if (!s_zip->readFile(index[0] + entries[(mid - 1) * 3], &len, &entryName)) {
                    ret = -1;
                    s_error = s_zip->m_error;
                    goto done;
                }
                int r = strcasecmp(name, entryName);
                if (entryName) {
                    free(entryName);
                    entryName = 0;
                }
                if (r == 0) {
                    // Vendor quirk: the first and the last entry are never part of a run.
                    int matches = 1;
                    int first;
                    for (first = mid - 1; first > 1; first--) {
                        len = 0x100;
                        if (!s_zip->readFile(index[0] + entries[(first - 1) * 3], &len,
                                             &entryName)) {
                            ret = -1;
                            s_error = s_zip->m_error;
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
                    unsigned long last;
                    for (last = mid + 1; last < count; last++) {
                        len = 0x100;
                        if (!s_zip->readFile(index[0] + entries[(last - 1) * 3], &len,
                                             &entryName)) {
                            ret = -1;
                            s_error = s_zip->m_error;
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
                    int n = 0;
                    for (int i = first + 1; i <= (int)(last - 1); i++) {
                        tagFileItemStruct item;
                        item.offset = entries[(i - 1) * 3 + 1] + index[2];
                        item.size = entries[(i - 1) * 3 + 2];
                        (*result)[n++] = item;
                    }
                    ret = matches;
                    goto done;
                }
                if (r < 0)
                    high = mid - 1;
                else
                    low = mid + 1;
            }
            ret = 0;
done:
            if (entries)
                free(entries);
            return ret;
        }
    }
    s_error = s_zip->m_error;
    return -1;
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
    if (s_info.type == NOH_DATA_BOOK || s_info.type == NOH_DATA_COMP)
        return searchBookName(name, result);
    return searchWikiName(name, result);
}

// The entries of a folder record of the folder tree (sort_body.index): a 9-byte header
// {type, offset, entry count}, the folder name, then per entry {type, offset, size} and
// the name.
static int listDir(unsigned long folder, std::list<tagDirSubItemStruct> &items)
{
    unsigned long index[3];
    index[0] = 0;
    index[1] = 0;
    if (s_zip->findFile(s_sortBodyIndex, &index[0], &index[1])) {
        unsigned char *buf;
        index[2] = 9;
        buf = 0;
        if (s_zip->readFile(folder + index[0], &index[2], (char **)&buf) && index[2] == 9) {
            tagDirSubItemStruct dir;
            memset(&dir, 0, sizeof(dir));
            dir.type = buf[0];
            memcpy(&dir.offset, buf + 1, 4);
            memcpy(&dir.size, buf + 5, 4);
            if (buf) {
                free(buf);
                buf = 0;
            }
            if (dir.type > 1)
                return 0;
            index[2] = dir.size * 0x109 - 9;
            if (!s_zip->readFile(folder + index[0] + 9, &index[2], (char **)&buf)) {
                s_error = s_zip->m_error;
                return 0;
            }
            unsigned char *p = buf;
            while (*p)
                p++;
            for (unsigned long i = 0; i < dir.size - 1; i++) {
                tagDirSubItemStruct item;
                memset(item.name, 0, sizeof(item));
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
    }
    s_error = s_zip->m_error;
    return 0;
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
    while (*path == '/')
        path++;
    for (;;) {
        char name[256];
        memset(name, 0, sizeof(name));
        char *q = name;
        while (*path != '/' && *path != '\0')
            *q++ = *path++;
        if (name[0] != '\0') {
            std::list<tagDirSubItemStruct> items;
            if (!listDir(*folder, items))
                return 0;
            std::list<tagDirSubItemStruct>::iterator it;
            for (it = items.begin(); it != items.end(); ++it)
                if (it->type == NOH_ITEM_FOLDER && strcasecmp(it->name, name) == 0)
                    break;
            if (it == items.end())
                return 0;
            *folder = it->offset;
        }
        if (*path == '/')
            path++;
        if (*path == '\0')
            return 1;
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
    if (!text || mode > 1) {
        s_error = 7;
        return (unsigned long)-1;
    }
    int status = 0;
    QString s = QTextCodec::codecForName("GBK")->toUnicode(text);
    unsigned int n = s.length() + 1;
    unsigned int *ucs = (unsigned int *)malloc(n * sizeof(unsigned int));
    if (!ucs) {
        s_error = 6;
    } else {
        memset(ucs, 0, n * sizeof(unsigned int));
        for (unsigned int i = 0; i < n - 1; i++)
            ucs[i] = (s.at(i).cell() << 8) | s.at(i).row();
    }
    if (s_pSearchFunc) {
        s_destroy(s_pSearchFunc);
        s_pSearchFunc = 0;
    }
    s_pSearchFunc = s_create();
    unsigned long count = s_pSearchFunc->Search(&s_info, ucs, mode, 0, &status);
    printf("ggt---s_pSearchFunc->Search1 %d\n", count);
    if (ucs)
        free(ucs);
    unsigned long ret;
    if (status > 10000) {
        if (status < 10004) {
            s_error = 1;
            return (unsigned long)-1;
        }
        if (status < 10007) {
            count = 0;
            ret = 0;
            goto out;
        }
    }
    ret = count;
    if (max < count)
        ret = max;
out:
    if (total)
        *total = count;
    return ret;
}

unsigned long NK2_NOH_Search(const char *text, unsigned long *flag)
{
    unsigned long total;
    s_error = 0;
    if (!s_inited) {
        total = (unsigned long)-1;
        s_error = 5;
    } else if (!text || !flag) {
        total = (unsigned long)-1;
        s_error = 7;
    } else {
        total = 0;
        printf("searching %s ...\n", text);
        if (s_nameResults) {
            free(s_nameResults);
            s_nameResults = 0;
        }
        s_nameIndex = 0;
        s_nameCount = 0;
        if (s_info.type == NOH_DATA_BOOK || s_info.type == NOH_DATA_COMP) {
            // Books: the titles first.
            long n = searchEngine(text, NOH_MAX_RESULTS, 0, &total);
            if (n == -1)
                return (unsigned long)-1;
            if (n != 0) {
                *flag = ++s_searchFlag;
                return total;
            }
        } else if (s_info.type == NOH_DATA_WIKI) {
            long n = searchWikiName(text, &s_nameResults);
            if (n == -1)
                return (unsigned long)-1;
            s_nameCount = n;
            printf("ggt-文件名搜索到的个数: %ld...\n", n);
        }
        long n = searchEngine(text, NOH_MAX_RESULTS, 1, &total);
        if (n == -1) {
            total = (unsigned long)-1;
        } else {
            printf("ggt-文件内容搜索到的个数: %ld...%ld\n", n, total);
            if (s_nameCount < NOH_MAX_RESULTS && total < s_nameCount)
                total = s_nameCount;
            *flag = ++s_searchFlag;
        }
    }
    return total;
}

void NK2_NOH_GetEngineVersion(char *version)
{
    if (version)
        strcpy(version, "V1.3.0 20070629");
}

void NK2_NOH_Unload()
{
    if (s_nameResults) {
        free(s_nameResults);
        s_nameResults = 0;
    }
    s_nameIndex = 0;
    s_nameCount = 0;
    if (s_pSearchFunc) {
        s_destroy(s_pSearchFunc);
        s_pSearchFunc = 0;
    }
    if (s_dlHandle) {
        dlclose(s_dlHandle);
        s_dlHandle = 0;
    }
    if (s_zip) {
        delete s_zip;
        s_zip = 0;
    }
    if (s_info.title) {
        free(s_info.title);
        s_info.title = 0;
    }
    s_kpCacheSize = (unsigned long)-1;
    s_kpCacheOffset = (unsigned long)-1;
    s_kpSizes.clear();
    s_inited = 0;
}

// Checks the pack key and reads info.cfg and title.gif into info.
static int loadPackInfo(NK2ReadZip *zip, T_NOH_DATA_PACK type, tagDataPackInfo *info)
{
    if (!zip || !info || type < NOH_DATA_WIKI || type > NOH_DATA_COMP) {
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
    if (!file || type < NOH_DATA_WIKI || type > NOH_DATA_COMP || !info) {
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
    int ret = 0;
    s_error = 0;
    if (!s_inited) {
        s_error = 5;
    } else if (pack && item) {
        if (!s_zip->findFile("/help.nwf", &item->offset, &item->size)) {
            s_error = s_zip->m_error;
        } else {
            strcpy(pack, s_info.path);
            ret = 1;
        }
    } else {
        s_error = 7;
    }
    return ret;
}

tagFileItemStruct NK2_NOH_GetFileIndexInPack(const char *name)
{
    tagFileItemStruct item;
    item.offset = (unsigned long)-1;
    item.size = (unsigned long)-1;
    s_error = 0;
    if (!s_inited)
        s_error = 5;
    else if (!name)
        s_error = 7;
    else if (!s_zip->findFile(name, &item.offset, &item.size))
        s_error = s_zip->m_error;
    return item;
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
                // Packs from version 2 on need the newer engine.
                const char *p = s_info.version;
                while (*p != '\0' && (unsigned int)(*p - '0') > 9)
                    p++;
                if (atoi(p) < 2)
                    s_dlHandle = dlopen("libbtsoft.so", RTLD_LAZY);
                else
                    s_dlHandle = dlopen("libbtsoft.2.0.0.so", RTLD_LAZY);
                if (s_dlHandle) {
                    s_create = (NOHCreateFunc)dlsym(s_dlHandle, "create");
                    s_destroy = (NOHDestroyFunc)dlsym(s_dlHandle, "destroy");
                    if (s_create && s_destroy) {
                        printf("loading data OK!\n");
                        s_kpSizes.clear();
                        s_inited = 1;
                        return 1;
                    }
                    s_error = 10;
                    dlclose(s_dlHandle);
                    s_dlHandle = 0;
                } else {
                    s_error = 9;
                }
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
    if (!name || offset == (unsigned long)-1) {
        s_error = 7;
        return 0;
    }
    char start[100] = "";
    char *buf = 0;
    unsigned long len = 0x400;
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

tagFileItemStruct NK2_NOH_GetFileIndex(const char *name)
{
    tagFileItemStruct item;
    s_error = 0;
    item.offset = (unsigned long)-1;
    item.size = (unsigned long)-1;
    if (!s_inited) {
        s_error = 5;
    } else if (!name) {
        s_error = 7;
    } else {
        char buf[257];
        memset(buf, 0, sizeof(buf));
        tagFileItemStruct *results = 0;
        long n = searchEngine(name, (unsigned long)-1, 0, 0);
        if (n != -1 && (n = NK2_NOH_GetNextPageResult(n, &results)) != -1) {
            for (long i = 0; i < n; i++) {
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
    return item;
}

unsigned long NK2_NOH_SeniorSearch(const tagBookInfoStruct *info, unsigned long max,
                                   tagFileItemStruct **result)
{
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
    if (info->name[0]) {
        nameCount = searchBookName((const char *)info->name, &nameResults);
        if (nameCount == (unsigned long)-1) {
            ret = (unsigned long)-1;
            goto out;
        }
        if (nameCount == 0) {
            ret = 0;
            goto out;
        }
    } else if (!isbn && !hasText) {
        s_error = 7;
        return (unsigned long)-1;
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
        unsigned int offset = 0;
        unsigned int size = 0;
        unsigned long n = 0;
        textCount = searchEngine((const char *)info->text, (unsigned long)-1, 1, &n);
        if (textCount != (unsigned long)-1 && textCount != 0) {
            textResults = (tagFileItemStruct *)malloc(textCount * sizeof(tagFileItemStruct));
            if (!textResults)
                goto noMemory;
            n = 0;
            while (s_pSearchFunc->GetNext(&offset, &size) && n < textCount) {
                textResults[n].offset = offset;
                textResults[n].size = size;
                n++;
            }
            textCount = n;
        }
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
        strcat(sub.path, folder->path);
        strcat(sub.path, it->name);
        sub.path[strlen(sub.path)] = '/';
        sub.folder = it->offset;
        if (!exact) {
            if (strstr(it->name, name))
                result.push_back(sub);
        } else if (strcasecmp(it->name, name) == 0) {
            result.push_back(sub);
        }
        if (!folderSearch(name, &sub, result, exact))
            return 0;
    }
    return 1;
}

int NK2_NOH_FolderSearch(const char *name, const char *path, char **folders)
{
    s_error = 0;
    unsigned long folder = 0;
    if (!findFolder(path, &folder))
        return s_error ? -1 : 0;
    tagFolderItem start;
    memset(start.path, 0, sizeof(start));
    if (path[0] != '/')
        start.path[0] = '/';
    strcat(start.path, path);
    int len = strlen(start.path);
    if (start.path[len - 1] != '/')
        start.path[len] = '/';
    start.folder = folder;
    std::list<tagFolderItem> result;
    int ret = -1;
    if (folderSearch(name, &start, result, 1)) {
        if (result.size() != 0) {
            *folders = (char *)malloc(result.size() * 256);
            memset(*folders, 0, result.size() * 256);
            int i = 0;
            for (std::list<tagFolderItem>::iterator it = result.begin(); it != result.end();
                 ++it, i += 256)
                strcat(*folders + i, it->path);
        }
        ret = result.size();
    }
    return ret;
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
    strcat(start.path, path);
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
            if (!s_zip->findFile(s_sortBodyIndex, &bodyOffset, &bodySize)
                || !s_zip->findFile(s_dataFile, &dataOffset, &dataSize)) {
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
    if (item.size == (unsigned long)-1) {
        if (!getKpSize(item.offset, size, 0)) {
            s_error = 7;
            return (unsigned long)-1;
        }
    } else {
        *size = item.size;
    }
    return *size / NOH_PAGE_SIZE + (*size % NOH_PAGE_SIZE ? 1 : 0);
}

unsigned long NK2_NOH_GetGeneralFileContent(tagFileItemStruct item, char **content)
{
    s_error = 0;
    if (!s_inited) {
        s_error = 5;
        return (unsigned long)-1;
    }
    unsigned long len = 0;
    if (item.size == (unsigned long)-1) {
        if (!getKpSize(item.offset, &len, 0)) {
            s_error = 7;
            return (unsigned long)-1;
        }
    } else {
        len = item.size;
    }
    if (!s_zip->readFile(item.offset, &len, content)) {
        s_error = s_zip->m_error;
        return (unsigned long)-1;
    }
    return len;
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
    if (item.size == (unsigned long)-1) {
        if (!getKpSize(item.offset, &size, 0))
            goto badParam;
    } else {
        size = item.size;
    }
    rest = size % NOH_PAGE_SIZE;
    pages = size / NOH_PAGE_SIZE + (rest ? 1 : 0);
    {
        if (page >= pages) {
            if (buf)
                free(buf);
badParam:
            s_error = 7;
            return -1;
        }
        bool last = page == pages - 1;
        unsigned long pageLen = (last && rest) ? rest : NOH_PAGE_SIZE;
        len = page * NOH_PAGE_SIZE + pageLen;
        if (!s_zip->readFileAndDecrypt(item.offset, &len, &buf)) {
            s_error = s_zip->m_error;
            return -1;
        }
        char *p = buf + page * NOH_PAGE_SIZE;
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
        char *e = buf + len;
        if (last) {
            e = strstr(p, "]]> </qb>");
            if (!e && !(e = strstr(p, "]]></qb>")))
                e = p + pageLen;
        }
        long n = e - p;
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
    if (item.size == (unsigned long)-1) {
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

unsigned long NK2_NOH_GetCoursewareName(tagFileItemStruct item, char **name)
{
    s_error = 0;
    if (!s_inited) {
        s_error = 5;
        return -1;
    }
    long len = 0;
    char *buf = 0;
    if (item.size == (unsigned long)-1) {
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
    char *p = strstr(buf, "<pr");
    if (p) {
        p = strstr(p, "><![CDATA[");
        if (p) {
            p += strlen("><![CDATA[");
        } else {
            // Vendor quirk: searches the null pointer.
            p = strchr(p, '>');
            if (!p)
                goto failed;
            p++;
        }
        char *e = strstr(p, "]]></pr>");
        if ((!e && !(e = strstr(p, "</pr>"))) || p == e) {
            if (buf)
                free(buf);
            len = 0;
        } else {
            len = e - p;
            *name = (char *)malloc(len + 1);
            if (!*name) {
                if (buf)
                    free(buf);
                len = -1;
                s_error = 6;
            } else {
                memcpy(*name, p, len);
                (*name)[len] = '\0';
                if (buf)
                    free(buf);
            }
        }
        return len;
    }
failed:
    if (buf)
        free(buf);
    len = -1;
    s_error = 4;
    return len;
}

int NK2_NOH_GetDirContent(const char *path, tagDirContentStruct *content)
{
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
    int ret;
    if (items.size() == 0) {
        ret = 0;
    } else {
        unsigned long dataOffset, dataSize, bodyOffset, bodySize;
        if (!s_zip->findFile(s_sortBodyIndex, &bodyOffset, &bodySize)
            || !s_zip->findFile(s_dataFile, &dataOffset, &dataSize)) {
            ret = 0;
            s_error = s_zip->m_error;
        } else {
            strcpy(content->path, path);
            content->hasFolders = items.front().type != NOH_ITEM_FILE;
            content->count = items.size();
            tagDirSubItemStruct *p =
                (tagDirSubItemStruct *)malloc(items.size() * sizeof(tagDirSubItemStruct));
            memset(p, 0, items.size() * sizeof(tagDirSubItemStruct));
            content->items = p;
            for (std::list<tagDirSubItemStruct>::iterator it = items.begin(); it != items.end();
                 ++it, p++) {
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
    return ret;
}
