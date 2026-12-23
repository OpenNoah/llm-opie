// NK2 NOH: the book/encyclopedia data pack API of the NK2 framework. A pack (see
// nk2readzip.h) holds the knowledge-point files, a folder tree (topic.math/sort_body.index),
// name and ISBN indexes and the full-text index; the full-text search runs in a plug-in
// engine (libbtsoft.so, loaded with dlopen). One pack is open at a time.
//
// Function and type names are the vendor's (from the dynamic symbols of HandBookcase and
// the other vendor apps that link the same code); member names are ours. Error codes are
// the vendor's (see NK2_NOH_GetLastErrorString()).

#ifndef NK2NOH_H
#define NK2NOH_H

#include "nk2types.h"

enum T_NOH_DATA_PACK {
    NOH_DATA_WIKI = 1,
    NOH_DATA_BOOK = 2,
    NOH_DATA_COMP = 3
};

// Folder tree entry types.
#define NOH_ITEM_FOLDER 2
#define NOH_ITEM_FILE 3

// A file in the pack: its data offset and size (size -1: not known yet).
struct tagFileItemStruct {
    nk2_ulong32 offset;
    nk2_ulong32 size;
};

struct tagDataPackInfo {
    char path[256];             // the pack file
    char name[256];             // info.cfg name=
    char version[8];            // info.cfg version=
    char create[16];            // info.cfg create= ('.' and '/' replaced by '-')
    char encoding[8];           // always "GB2312"
    T_NOH_DATA_PACK type;
    nk2_ulong32 packSize;
    nk2_ulong32 titleSize;      // title.gif
    char *title;
};

// Advanced search: the results matching all non-empty fields.
struct tagBookInfoStruct {
    unsigned char name[256];
    unsigned char isbn[256];
    unsigned char text[256];    // full-text search
};

struct tagDirSubItemStruct {
    char name[256];
    nk2_ulong32 offset;         // in tagDirContentStruct: the data offset in the pack
    nk2_ulong32 size;
    unsigned char type;         // NOH_ITEM_*
    unsigned char reserved[3];
};

struct tagDirContentStruct {
    char path[512];
    int hasFolders;             // the first entry is not a file
    nk2_ulong32 count;
    tagDirSubItemStruct *items; // malloc'ed
};

// A folder found by NK2_NOH_FolderSearch().
struct tagFolderItem {
    char path[256];
    nk2_ulong32 folder;         // its folder record
};

int NK2_NOH_GetLastError();
const char *NK2_NOH_GetLastErrorString();
unsigned long NK2_NOH_GetSearchFlag();
int NK2_NOH_Init(const char *file, T_NOH_DATA_PACK type);
void NK2_NOH_Unload();
int NK2_NOH_FileIsType(const char *file, T_NOH_DATA_PACK type, tagDataPackInfo *info);
int NK2_NOH_GetDataPackInfo(tagDataPackInfo *info, long withTitle);
void NK2_NOH_GetEngineVersion(char *version);
int NK2_NOH_GetHelpFile(char *pack, tagFileItemStruct *item);
tagFileItemStruct NK2_NOH_GetFileIndexInPack(const char *name);
tagFileItemStruct NK2_NOH_GetFileIndex(const char *name);
unsigned long NK2_NOH_Search(const char *text, unsigned long *flag);
#ifdef NOAH_HOST_PORT
// Host-native builds: whether the search engine is missing (it exists only as MIPS code);
// packs open without it, searches fail with error 9.
bool NK2_NOH_NoEngine();
#endif
unsigned long NK2_NOH_GetNextPageResult(unsigned long count, tagFileItemStruct **result);
unsigned long NK2_NOH_SearchFileName(const char *name, tagFileItemStruct **result);
unsigned long NK2_NOH_SeniorSearch(const tagBookInfoStruct *info, unsigned long max,
                                   tagFileItemStruct **result);
int NK2_NOH_GetFileName(unsigned long offset, char *name);
unsigned long NK2_NOH_GetCoursewareName(tagFileItemStruct item, char **name);
unsigned long NK2_NOH_GetFileAllContent(tagFileItemStruct item, char **content);
unsigned long NK2_NOH_GetFileContent(tagFileItemStruct item, unsigned long page, char **content);
unsigned long NK2_NOH_GetGeneralFileContent(tagFileItemStruct item, char **content);
int NK2_NOH_GetDirContent(const char *path, tagDirContentStruct *content);
unsigned long NK2_NOH_FolderSearch(const char *name, const char *path, char **folders);
int NK2_NOH_FolderSearch(const char *name, const char *path, tagDirContentStruct *content);

#endif // NK2NOH_H
