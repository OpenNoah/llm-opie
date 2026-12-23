/*
 * engine.h: libNeplayerEngine's own state, and what the program must have.
 */
#ifndef ENGINE_H
#define ENGINE_H

#include "neplayerengine.h"

/* The start of a movie (64 bytes) */
typedef struct {
    char aucId[8];
    char aucVersion[5];         /* "V1.00", or V2 with offsets of three bytes */
    unsigned char ucLCDDescrip; /* 1, 2 */
    unsigned char aucColor[2];
    unsigned char aucLCDSeg[2];
    unsigned char aucLCDCom[2];
    unsigned char ucCodecType;  /* 2, 3 */
    unsigned char aucReserved[9];
    unsigned char aucXor[2];
    unsigned char aucReserved2[32];
} T_FILEHEAD;

/* The places of the parts of a movie; none: 0xffffffff, V2 0xffffff */
typedef struct {
    NM_DWORD dwFieldTag;
    NM_DWORD dwField[3];
    NM_DWORD dwFieldInst;
    NM_DWORD dwFieldRes[5];     /* resources of the kinds 1 to 5 */
} T_FIELDINDEX;

typedef struct {
    NM_DWORD dwMagic;           /* 0xabcdef01 once a file is open */
    NM_DWORD dwCmdAddr;
    unsigned short wCmdLen;
    FILE *fpCurfile;
    int fd;                     /* the same file; only opened and closed here */
    NM_DWORD dwReserved;
    unsigned char *pInstBuf;
    NM_DWORD dwInstLen;
    T_FILEHEAD tHead;
    unsigned char ucFieldCount;
    T_FIELDINDEX tFieldIndex;
    NM_DWORD dwGroupLevel;
    unsigned char ucLeap;       /* 0xff: NM_SetCurCmdAddr() has been used */
    unsigned char ucStatus;
    NM_LONG nVolumeHandle;
    NM_LONG nVolume;
    char aucHash[36];           /* HashDevice(), 32 digits */
} T_ENGINE;

typedef struct T_MSGNODE {
    T_MSG msg;
    struct T_MSGNODE *next;
} T_MSGNODE;

typedef struct {
    void *pSubCtrlEnv;
    void *pNorCtrlEnv;
    void *pNepExamEnv;
    void *pReserved1;
    void *pEBookEnv;
    void *pStudyWordEnv;
    void *pBBSEnv;
    T_ENGINE *ptEngine;
    NM_TASK hTask;
    T_MSGNODE *pMsgHead;
    T_MSGNODE *pMsgTail;
    NM_SEMAPHORE hMsgSem;
    void *pReserved2;
    NM_SEMAPHORE hStatusSem;
    QWidget *hWnd;
    char cReserved;
    char szFile[256];
    NM_DWORD dwOffset;          /* of the movie in the file */
    NM_DWORD dwLength;
    NM_DWORD dwVntType;
    NM_DWORD dwReserved3;
    QPainter *hMemDC;           /* the off-screen copy of the window */
} T_NEPLAYERENGINE;

extern "C" T_NEPLAYERENGINE g_tNeplayerEngine;

#define NM_SAFE_FREE(p) \
    if (p) { \
        NM_Free(p); \
        p = 0; \
    }

/* "V1", three characters are compared */
#define NM_IS_V1() (!memcmp("V1.00", g_tNeplayerEngine.ptEngine->tHead.aucVersion, 3))

/* ---- the program's ---- */
extern "C" {
void NM_InstPlayMedia(unsigned char *para);
void NM_InstPlaySound(unsigned char *para);
NM_DWORD NM_GetEbookEnvSize();
NM_DWORD NM_GetNepExamEnvSize();
NM_DWORD NM_GetNflashControlEnvSize();
NM_DWORD NM_GetNorNflashControlEnvSize();
void NM_ConstructSubCtrl();
void ConstructNorCtrl();
void NM_ConstructExam();
void NM_DestructSubCtrl();
void DestructNorCtrl();
void NM_DestructExam();
NM_LONG NM_OnMsg_GDICtrl(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG NM_OnMsg_SubCtrl(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG NM_OnMsg_EBook(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG NM_OnMsg_Exam(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG NM_OnMsg_RichText(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG NM_OnMsg_VBBS(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
/* Has the instruction at addr been left out? */
NM_LONG NM_Leap_Addr(NM_DWORD addr);

/* The protection: 1 = success. */
#ifdef NOAH_HOST_PORT
/* the reader's result is looked at (0: failure); on the device it is what fread() left */
#define NOAH_FREAD_RESULT int
#else
#define NOAH_FREAD_RESULT void
#endif
typedef NOAH_FREAD_RESULT (*NOAH_FREAD)(NM_DWORD, unsigned char *, NM_DWORD, NM_DWORD *, void *);
NM_LONG createNePlay(NOAH_FREAD read, NM_DWORD len, char *hash, void *arg);
NM_LONG getXorValueForPlay(unsigned char *key);
NM_LONG noah_decrypt(NM_DWORD pos, NM_DWORD len, unsigned char *buf, NM_DWORD *done);
}
NM_DWORD NM_GetStudyWordsEnvSize();
NM_DWORD NM_GetBBSEnvSize();
int NM_IsInBBS();
NM_LONG NM_OnMsg_StudyWord(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG NM_OnMsg_BBS(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);

#endif
