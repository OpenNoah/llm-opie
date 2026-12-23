/*
 * neplayerengine.h: libNeplayerEngine, the core of the vendor's animation player
 * (neplayer): it reads .nwf movies, runs their instructions and sets text. The
 * instructions themselves, NM_Inst*(), are in the program that links it.
 *
 * Function names from the library, other names ours unless a message of the
 * library has them.
 */
#ifndef NEPLAYERENGINE_H
#define NEPLAYERENGINE_H

#include "../libOSAL/osal.h"
#include "../libAbstractLayer/nmal.h"

#define NM_SCREEN_W 320
#define NM_SCREEN_H 240

/* results; the functions of libOSAL have others */
enum {
    NM_SUCCESS = 0,
    NM_FAIL = 1,
    NM_NO_MEMORY = 2,
    NM_NO_MESSAGE = 5,
    NM_BAD_PARAM = 6,
    NM_CUT_CHAR = 7             /* NM_GetTextWidth: half a character at the end */
};

/* what the player does: NM_GetEngineStatus() */
enum {
    NM_ENGINE_STOPPED = 0,
    NM_ENGINE_PLAYING = 1,
    NM_ENGINE_PAUSED = 2,
    NM_ENGINE_READY = 3,        /* a file is loaded, no thread yet */
    NM_ENGINE_END = 4           /* the movie is over */
};

/* messages; numbers as in MiniGUI */
enum {
    NM_MSG_LBUTTONDOWN = 1,
    NM_MSG_LBUTTONUP = 2,
    NM_MSG_MOUSEMOVE = 4,
    NM_MSG_KEYDOWN = 16,
    NM_MSG_KEYUP = 18,
    NM_MSG_CLOSE = 102,
    NM_MSG_SETCURSOR = 177,
    NM_MSG_COMMAND = 288,
    NM_MSG_TIMER = 291,
    NM_MSG_FINISHED = 1001      /* to the window: the thread is about to end */
};

/* wParam of NM_MSG_COMMAND */
enum {
    NM_CMD_1001 = 1001,         /* ignored */
    NM_CMD_REPLAY_TAG = 1002,
    NM_CMD_PREV_TAG = 1006,
    NM_CMD_NEXT_TAG = 1007,
    NM_CMD_STOP = 1009,
    NM_CMD_PAUSE = 1012,
    NM_CMD_CONTINUE = 1013
};

/* kinds of resources: NM_GetResourcePtr() */
enum {
    NM_RES_1 = 1,
    NM_RES_2 = 2,
    NM_RES_IMAGE = 3,
    NM_RES_4 = 4,
    NM_RES_5 = 5
};

typedef struct T_MSG {
    QWidget *hwnd;
    NM_DWORD message;
    NM_WPARAM wParam;
    NM_LPARAM lParam;
} T_MSG;

/* A row of rich text; a list. x, y and sizes in pixels. */
struct T_LINK {
    NM_LONG id;
    NM_LONG x;
    NM_LONG type;
};

struct T_RowInfo {
    NM_DWORD offset : 24;       /* in the text */
    NM_DWORD len : 11;          /* bytes */
    unsigned short height : 10;
    unsigned short picY : 9;    /* the part of the picture shown starts here */
    unsigned short picX : 9;
    unsigned short picH : 9;    /* the size of the picture, 0: none */
    unsigned short picW : 9;
    NM_DWORD align : 4;         /* 1 inline, 2 left, 3 centre, 4 right */
    NM_DWORD valign : 4;        /* of the text beside: 0 top, 1 middle, 2 bottom */
    unsigned short textH : 10;
    unsigned short *sub;        /* rows of text beside a picture: their number, then for each one */
                                /* length << 8 | height; vendor: room for 15, not checked */
    unsigned char style;        /* at the end of the row: low half 7 in custom characters, */
                                /* 0x10 dots below, 0x20 a word to look up */
    unsigned char spacing;      /* extra height */
    QRgb penColor;
    QRgb bkColor;
    QFont font;
    T_RowInfo *prev;
    T_RowInfo *next;
    T_LINK *link;
    T_RowInfo();
};

extern "C" {
/* ---- instr.cpp: instructions ---- */
typedef unsigned char (*NM_INSTPROC)(unsigned char *para);
typedef struct T_INST {
    unsigned short wCmd;
    unsigned short wLen;        /* 0xff: in the file */
    NM_DWORD dwFlags;
    NM_INSTPROC pfn;
} T_INST;
NM_LONG NM_InstFunc(unsigned short wCmd, T_INST *inst);         /* 0: found */
/* May the key (0x80 ...) go to the instruction being executed? 0: no */
NM_LONG NM_CurCmdResKey(NM_LONG key);

/* ---- engine.cpp ---- */
NM_LONG NM_EngineConstruct();                                   /* 0: failure */
NM_LONG NM_EngineDestruct();
/* Plays length bytes at offset of file, or all of it if length is 0. file 0:
   again. Returns 0 or an error. */
NM_LONG NM_Play(const unsigned char *file, NM_DWORD offset, NM_DWORD length, NM_DWORD type);
NM_LONG NM_Stop(unsigned char status);
void NM_MainThreadCreate();
void NM_KeJianUnInit();
NM_LONG NM_InitNeplayer();
NM_LONG NM_UnInitNeplayer();
void NM_NeplayerProcess();
void NM_NeplayerMain(NM_WPARAM wParam, NM_LPARAM lParam);
NM_U32 NM_PlayNeplayer(void *arg);                              /* the thread */
NM_LONG NM_KeJianInit(const unsigned char *file, NM_DWORD offset, NM_DWORD length, NM_DWORD type);
NM_TASK NM_GetEngineTask();
void NM_InitVolume(NM_LONG handle);
void NM_TerminataVolume();
NM_LONG NM_SetVolume(NM_LONG volume);                           /* does nothing */
NM_LONG NM_GetVolume();
void NM_PlayMediaForRPC(unsigned char *para);
void NM_PlaySoundForRPC(unsigned char *para);
void HashDevice(const char *manufacturer, const char *model, const char *sn, char *hash);
NM_LONG InitInstBuf();
NM_LONG UnInitInstBuf();
NM_LONG NM_GetCmdBuf(char **buf);
/* The exam (1 to 8, 9: NM_InstTExplain, 0: none) at addr and its length. */
NM_LONG NM_ScanNepExamInst(NM_DWORD addr, NM_DWORD *len, NM_DWORD *kind);
/* Addresses in the instructions; -1: none */
NM_DWORD NM_GetNextTag();
NM_DWORD NM_GetCurTag();
NM_DWORD NM_GetPreTag();

/* ---- env.cpp: state and messages ---- */
unsigned short NM_GETWORD(const unsigned char *p);
unsigned short NM_GETHLWORD(const unsigned char *p);            /* high byte first */
NM_DWORD NM_Get3ByteToDWord(const unsigned char *p);
NM_DWORD NM_Get4ByteToDWord(const unsigned char *p);
void *NM_GetSubCtrlEnvPtr();
void *NM_GetBBSEnvPtr();
void *NM_GetStudyWordEnvPtr();
void *NM_GetEBookEnvPtr();
void *NM_GetSubNorCtrlEnvPtr();
void *NM_GetNEPEnvPtr();
NM_LONG NM_GetCurCmdAddr(NM_DWORD *addr);
unsigned short GetCurCmdLen();
NM_LONG NM_FindCmdAddr(unsigned short wCmd, NM_DWORD *addr);    /* from the current one on */
NM_LONG NM_FindLoopEndAddr(NM_DWORD *addr);
NM_LONG NM_FindExamEndAddr(NM_DWORD *addr);
NM_LONG NM_FindRpcEndAddr(NM_DWORD *addr);
NM_LONG NM_FindRpcDefineEndAddr(NM_DWORD *addr);
NM_LONG NM_FindGroupLevelEndAddr(NM_DWORD *addr);
NM_LONG NM_HwndRegist(QWidget *w);
QWidget *NM_GetWindow();
NM_DWORD NM_GetVntPlayType();
unsigned char NM_GetXORCode();
void NM_SetGroupLevel(NM_DWORD level);
NM_DWORD NM_GetGroupLevel();
unsigned short NM_GetCurCmdBufLen();
char *NM_GetFileName();
FILE *NM_GetMp3IntHandle();
void NM_SetEngineStatus(unsigned char status);
NM_DWORD NM_GetEngineStatus();
NM_LONG NM_PeekMessage(T_MSG *msg);
NM_LONG NM_ConstructNeplayerMemDC();
NM_LONG NM_GetNextCmdAddr(NM_DWORD *addr);
NM_LONG NM_SetCurCmdAddr(NM_DWORD addr);
/* fread() of the encrypted file; returns the number of bytes */
NM_DWORD NM_FileRead(void *buf, NM_DWORD size, NM_DWORD n, FILE *fp);
NM_LONG NM_GetMessage(T_MSG *msg);
NM_LONG NM_PeekAndGetMsg(T_MSG *msg);
NM_LONG NM_PutMessage(T_MSG msg);
unsigned char NM_DestructMsgQuene();
unsigned char NM_ConstructMsgQuene();

/* ---- richtext.cpp: text ---- */
/* Text is GBK with control codes:
   05 10 s        font size s (0 to 7)           05 11 c   text colour c (0 to 15)
   05 12 c        background                     05 13 f   style (1 italic, 2 bold,
   05 14 h        extra row height                         4 underline, 8 strike out, 10 dots)
   05 17 ff/0     end / start of words to look up
   05 15 i i a 05 picture i (16 bits), a: alignment << 4 | valign
   06 c           a pinyin letter, 08 c a phonetic one, 07 ... 07 phonetic symbols
   0b 10 t ... 0b a link of type t */
int NM_GetCustomCharWidth(int type);
QRgb NM_GetColorByIndex(unsigned char index);
T_RowInfo *forwardRow(T_RowInfo *first, T_RowInfo *last, unsigned short h);
T_RowInfo *backwardRow(T_RowInfo *first, T_RowInfo *last, unsigned short h);
T_RowInfo *forwardPage(T_RowInfo *first, T_RowInfo *last, unsigned short h);
T_RowInfo *backwardPage(T_RowInfo *first, T_RowInfo *last, unsigned short h);
T_RowInfo *leftMove(T_RowInfo *first, T_RowInfo *last, unsigned short w);
T_RowInfo *rightMove(T_RowInfo *first, T_RowInfo *last, unsigned short w);
T_RowInfo *mallocRtRow();
void freeRtRow(T_RowInfo *row);
unsigned char NM_GetTextWidth(QPainter *dc, const unsigned char *text, NM_LONG len, NM_LONG *width,
                              NM_LONG custom);
/* The word at *x, *y of a text shown in *r (0: outside) goes to word, its place to *r. */
void get_words_from_screen(const char *text, QPainter *dc, NM_RECT *r, NM_LONG rowH, NM_LONG x,
                           NM_LONG y, char *word, NM_LONG size);
/* The bytes of text that fit in width. */
NM_LONG NM_TypeSet(QPainter *dc, NM_LONG width, const unsigned char *text, NM_LONG len, NM_LONG whole,
                   NM_LONG *fit, NM_LONG *custom);
NM_LONG NM_GetBitmapExt(unsigned char type, char *ext);
void NM_RestoreScreen();
void NM_ClearScreen();
void NM_Prompt(const unsigned char *text, NM_LONG clear);
NM_LONG NM_DrawCustomChar(QPainter *dc, NM_LONG x, NM_LONG y, NM_LONG ch, NM_LONG type);
NM_LONG NM_RowTextOut(QPainter *dc, NM_LONG x, NM_LONG y, const unsigned char *text, NM_LONG len,
                      NM_LONG custom);
NM_LONG NM_GetResourcePtr(NM_LONG kind, NM_LONG id, FILE **fp, NM_LONG *offset, NM_DWORD *len);
NM_LONG NM_RichText_Textout(QPainter *dc, NM_RECT *r, const unsigned char *text, NM_LONG len,
                            T_RowInfo *row, unsigned short *width, unsigned short *height);
NM_LONG NM_RichText_Typeset(QPainter *dc, NM_LONG width, const unsigned char *text, NM_LONG len,
                            NM_LONG whole, T_RowInfo **row, NM_LONG *fit);
NM_LONG NM_GetImageByID(unsigned short id, QPixmap *image);
}

#endif
