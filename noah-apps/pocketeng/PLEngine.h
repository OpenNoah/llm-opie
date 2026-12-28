/* libPLEngine.so: reads one package of words (noah-libs/libPLEngine). One package can be open at a time.
   Names of types, members and parameters are ours. */
#ifndef PLENGINE_H
#define PLENGINE_H

#ifdef __cplusplus
extern "C" {
#endif

/* What the functions return */
enum {
    PL_OK = 0,
    PL_NOT_OPEN = 1,
    PL_CANNOT_OPEN = 2,
    PL_BAD_ARGUMENT = 3,        /* also: the caller's room is too small */
    PL_NO_MEMORY = 4,
    PL_BAD_DATA = 5
};

/* The library's items have no gaps between their members. */
#pragma pack(1)
typedef struct {                /* a category or a group */
    int index;
    char name[128];
    int offset;                 /* of its members in the file */
} PLItem;

typedef struct {
    int index;
    int offset;
} PLDivision;

typedef struct {
    char word[256];
    char explain[512];
} PLWord;
#pragma pack()

int PL_EngineInit(const char *path);
int PL_EngineFinal(void);
int PL_GetPackageName(unsigned int size, char *name);
/* The lists: *count is the room in the list, then the number of its items */
int PL_GetCategoryList(unsigned int *count, PLItem *list);
int PL_GetGroupList(const PLItem *category, unsigned int *count, PLItem *list);
int PL_GetDivisionList(const PLItem *group, unsigned int *count, PLDivision *list);
int PL_GetWordIndexList(const PLDivision *division, unsigned int *count, int *list);
int PL_GetWordByIndex(int index, PLWord *word);
/* The word's mp3. *size is the room in data, then the length: 0 if it has none */
int PL_GetPronounce(int index, unsigned int *size, unsigned char *data);
int PL_GetPackageHelp(unsigned int size, char *buf);
int PL_GetCategoryHelp(unsigned int category, unsigned int size, char *buf);
int PL_GetPackageID(int *id);
int PL_GetPackageVersion(unsigned char *version);          /* 3 bytes */
int PL_GetCategoryCount(int *count);
int PL_GetGroupCount(int *count);
int PL_GetWordCount(int *count);

#ifdef __cplusplus
}
#endif

#endif
