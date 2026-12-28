#ifndef AVT_H
#define AVT_H

#ifdef __cplusplus
extern "C" {
#endif

/* A package of lessons (*.atc, *.atm, *.ate, *.atp, *.ath): a tree of directories, texts, exercises and files. */

enum {
    AVT_OK = 0,
    AVT_E_NOT_INIT = 1,
    AVT_E_OPEN = 2,
    AVT_E_READ = 3,
    AVT_E_MEMORY = 4,
    AVT_E_FORMAT = 5,
    AVT_E_NEWER = 6,
    AVT_E_OLDER = 7,
    AVT_E_PARAM = 8
};

/* RE: a directory; what its items are is in the text file's own letter */
typedef struct tagDir {
    struct tagDir *parent;
    struct tagDir *child;       /* count entries */
    struct tagDir *prev;
    struct tagDir *next;
    char name[256];
    char hasChild;              /* 1: directories, else addr is of the contents */
    char type;                  /* '0', '1': film, ... */
    int count;
    int pos;
    int parentPos;
    int addr;
    int nameAddr;
} tagDir, T_Dir;

typedef struct tagRubric {
    char type;
    char *unused;
    char *question;
    char *option;
    char *answer;
    char *explain;
} tagRubric;

typedef struct tagRubricList {
    int count;
    int *addr;
} tagRubricList;

int AVT_Init(const char *fileName);
void AVT_Fini(void);
int AVT_GetLastError(void);
char *AVT_GetPackageFileName(void);
int AVT_GetSubject(void);
char *AVT_GetTitle(void);
tagDir *AVT_GetRootDir(void);
char *AVT_GetTextByAddr(int addr);
int AVT_GetTextByAddrEx(int addr, char **text);
tagRubric *AVT_GetRubricByAddr(int addr);
void AVT_FreeRubric(tagRubric **rubric);
tagRubricList *AVT_GetRubricListByAddr(int addr);
void AVT_FreeRubricList(tagRubricList **list);
/* Returns the kind of the file */
int AVT_OutputFileByAddr(int addr, const char *fileName);
char *AVT_GetTextBySeparator(char *text, char separator, char **item);

#ifdef __cplusplus
}
#endif

#endif
