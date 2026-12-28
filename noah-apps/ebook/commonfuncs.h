/*
 * commonfuncs.h: the text engine of ebook: rows of a text file, the four ways of
 * reading by itself, the list of books and the bookmarks. The vendor's own relative of
 * libNflashCtrl's RT_* functions.
 *
 * Reconstructed from the vendor binary; the names of the types, of their members and of
 * the functions nobody calls are ours.
 */
#ifndef COMMONFUNCS_H
#define COMMONFUNCS_H

#include <qwidget.h>
#include <nmal.h>

#define EB_PICTURES "/opt/QtPalmtop/pics/np1000/ebook/"
#define EB_BOOKMARK_FILE "/Settings/EBBookmark.dat"
#define EB_FILEINFO_FILE "/Settings/EBFileInfo.dat"

#ifdef NOAH_HOST_RESIZE
#define EB_ROW_BYTES 1024       /* wider windows have longer rows */
#else
#define EB_ROW_BYTES 80
#endif
#define EB_BOOKMARKS 10         /* of one book */

typedef unsigned char EB_STATUS;
enum {
    EB_SUCCESS = 0,
    EB_CUT_CHAR = 7,
    EB_BAD_PARAM = 8,
    EB_OPEN_ERROR = 10,
    EB_TOO_SHORT = 12,
    EB_BAD_FILE = 18,
    EB_NOT_FOUND = 20,
    EB_NO_BOOKMARKS = 24,
    EB_EMPTY_FILE = 26,
    EB_NO_LIST = 32,
    EB_FAIL = 40,
    EB_CUT_TEXT = 42,
    EB_BAD_ROW = 50
};

/* EB_GetWordType */
enum { EB_LETTER = 0, EB_CHINESE = 1, EB_DIGIT = 2, EB_SPACE = 3, EB_OTHER = 4 };

/* the author's own types; 32 bits everywhere, as in the files */
#ifdef __mips__
#define INT32 long
#define UINT32 unsigned long
#else
#define INT32 int
#define UINT32 unsigned int
#endif

/* pixels */
enum E_FontType { EB_FONT_12 = 12, EB_FONT_16 = 16, EB_FONT_24 = 24 };

enum E_ReadMode {
    EB_READ_COMMON = 0,
    EB_READ_SCROLL = 1,
    EB_READ_JUMP = 2,           /* some words more each time */
    EB_READ_OPEN_CURTAIN = 3,   /* row by row, the page disappears from the top */
    EB_READ_CLOSE_CURTAIN = 4   /* row by row, the page appears */
};

/* the settings of a reader */
typedef struct T_ReadCfg {
    E_ReadMode mode;
    E_FontType fontSize;
    INT32 color;
    INT32 background;           /* 1 to 10: a picture */
    UINT32 words;               /* shown at a time (jump) */
    UINT32 speed;               /* words in a minute */
    QRgb backColor;
} T_ReadCfg;

typedef struct T_TextRead {
    T_ReadCfg cfg;
    int running;                /* 2: paused */
    int checked;                /* 1: the buffer is good for the next EB_CheckBuf */
    int fullScreen;
    int interval;               /* of the timer, ms */
    int unused2c;
    int offset;
    int len;                    /* of the file */
    QPainter *dc;
    QPainter *memDC;
    QFont *logFont;
    int *rows;                  /* offsets of the rows in the file */
    int rowCount;               /* known so far */
    int end;                    /* all of them */
    unsigned char *buf;         /* the whole file */
    int bufLen;
    int bufPos;
    int w;
    int h;
    int rowH;
    int pageRows;
    int first;
    int last;
    unsigned char *text;        /* jump: the end of what is shown */
    int unused78;
    int curtain;                /* rows shown or gone */
    unsigned char *counts;      /* words in the rows */
    UINT32 page;
    UINT32 pages;
} T_TextRead;

/* a book; EBFileInfo.dat holds the members up to flag and then the two names */
typedef struct T_FileInfo {
    unsigned short nameLen;     /* with the 0 */
    unsigned short pathLen;
    UINT32 id;                  /* of its bookmarks */
    unsigned char flag;
    char *name;
    char *path;
    struct T_FileInfo *next;
} T_FileInfo;

/* EBBookmark.dat: ten of them for each book */
typedef struct T_Bookmark {
    UINT32 id;                  /* of the book; 0: free */
    E_FontType fontSize;
    INT32 color;
    INT32 background;
    INT32 row;
    char name[61];
    unsigned char index;        /* 1 to 10 */
    char file[256];
} T_Bookmark;

extern "C" {

extern unsigned char old_gb[92][2];
extern unsigned short new_gb[92];

int EB_GetTopLeftWordOffSet(T_TextRead *read);
unsigned char *EB_GetBookmarkName(T_TextRead *read, int pos);
int EB_GetCurPage(T_TextRead *read);
EB_STATUS EB_InitTextReadVariable(T_TextRead *read);
int EB_BeyondLine(T_TextRead *read, const unsigned char *text, int row);
EB_STATUS EB_ReadBuf(T_TextRead *read, int pos);
int EB_LocateLineNofromCoordinate(T_TextRead *read, int y);
int EB_LocateLineNofromText(T_TextRead *read, const unsigned char *text);
EB_STATUS EB_DealTailEmptyLine(T_TextRead *read);
EB_STATUS EB_CheckTextRead(T_TextRead *read);
EB_STATUS EB_GetLastPage(T_TextRead *read, int *first, int *last);
int EB_GetFileNUM(T_FileInfo **list);
EB_STATUS EB_GetUnUsedTextFileId(T_FileInfo *list, unsigned int *id);
void EB_Empty();
EB_STATUS EB_CheckFileInfo(T_FileInfo *info);
T_FileInfo *EB_GetFileInfobyTextFileId(T_FileInfo *list, unsigned int id);
void *Malloc(size_t size);
T_FileInfo *EB_AddFileInfo(T_FileInfo **list, T_FileInfo *info);
EB_STATUS EB_ChangeCase(char *text, int lower);
char *EB_GetTimeString();
int EB_GetWordType(const char *text);
EB_STATUS EB_CoutWords(const unsigned char *from, const unsigned char *to, int *count);
EB_STATUS EB_CountTimerInterval(T_TextRead *read);
EB_STATUS EB_MoveCurtainWords(T_TextRead *read, unsigned char **text, int *rows);
T_FileInfo *EB_RemoveFileInfobyTextFileId(T_FileInfo *list, unsigned int id);
EB_STATUS EB_ReleaseFileInfoList(T_FileInfo **list);
EB_STATUS EB_ModifyTextFileIdofBoormark(FILE *fp, unsigned int id, int offset);
EB_STATUS EB_AddEmptyBoormarkofOneFile(FILE *fp);
int EB_InsertIntoFile(FILE *fp, int pos, const void *data, int len);
int EB_ReadFile(FILE *fp, void *buf, int *len);
void EB_GetFullFileName(T_FileInfo *info, char *name);
T_FileInfo *EB_FindFileInfo(T_FileInfo **list, const char *name);
int EB_IsExistFileInfo(T_FileInfo **list, const char *name);
T_FileInfo *EB_TakeFileInfo(T_FileInfo **list, const char *name);
EB_STATUS EB_GetFirstWords(unsigned char *text, char *words, int len);
EB_STATUS EB_DecryptNohFile(char *name);
int EB_GetTickCount();
void EB_BitBlt(QPainter *src, int x, int y, int w, int h, QPainter *dst, int dx, int dy, int rop);
int EB_FileExists(const char *name);
void EB_InvertRect(QPainter *dc, int left, int top, int right, int bottom);
EB_STATUS EB_DestroyTextRead(T_TextRead *read);
void EB_SetFont(T_TextRead *read, E_FontType size);
EB_STATUS EB_InitTextRead(T_TextRead *read);
EB_STATUS EB_CreateTextRead(T_TextRead *read, char *name, QWidget *w);
EB_STATUS EB_GetTextWidth(QPainter *dc, const unsigned char *text, int len, int *width);
EB_STATUS EB_TypeSet(QPainter *dc, int width, const unsigned char *text, int len, int whole, int *fit);
EB_STATUS EB_CheckBuf(T_TextRead *read);
EB_STATUS EB_GetOneWordfromScreen(QPainter *dc, unsigned char *text, unsigned char **end, int type, int rowH, int *x, int *y);
EB_STATUS EB_SetColorforWordSelected(T_TextRead *read, int x, int y, int right, int bottom, QRgb color,
                               const unsigned char *word, int len);
EB_STATUS EB_TextOutWithoutSymbols(QPainter *dc, int x, int y, const unsigned char *text, int len);
char *EB_ScreenPoint2DispUnit(char *text, QPainter *dc, NM_RECT *r, int rowH, int *x, int *y);
int EB_GetTextExtentPoint(QPainter *dc, const char *text, int len, int maxWidth, int *fit, int *index,
                          int *pos, NM_SIZE *size);
char *EB_LoadFile(const char *name);
EB_STATUS EB_RemoveBoormark(unsigned int id, unsigned char index);
EB_STATUS EB_AddBoormark(unsigned int id, T_Bookmark *mark);
EB_STATUS EB_RenameBoormark(unsigned int id, T_Bookmark *mark);
EB_STATUS EB_ClearBookmark(unsigned int id);
EB_STATUS EB_GetBookmarkList(unsigned int id, T_Bookmark *marks, const char *file);
EB_STATUS EB_SaveFileInfoList(T_FileInfo **list);
EB_STATUS EB_LoadFileInfoList(T_FileInfo **list);
EB_STATUS EB_DrawPage(T_TextRead *read, QPainter *dc);
EB_STATUS EB_DrawScreen(T_TextRead *read);
void EB_ReturnCommonRead(T_TextRead *read);
EB_STATUS EB_CloseCurtainReadDeal(T_TextRead *read);
EB_STATUS EB_OpenCurtainReadDeal(T_TextRead *read);
EB_STATUS EB_JumpReadDeal(T_TextRead *read);
EB_STATUS EB_ForwardPage(T_TextRead *read);
EB_STATUS EB_ScrollReadDeal(T_TextRead *read);
void EB_OnScrollTimer(T_TextRead *read);

}

#endif
