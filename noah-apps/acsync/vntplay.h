/*
 * vntplay.h: the player of acsync for texts with sound: songs with their words (.mp3 and
 * .lrc), the vendor's sentence files (.vnt/.nwf with .tnt) and dialogues (.nwc, .nws).
 *
 * Related to VP_... of libnflash_ctrl, but another version with structures of its own.
 * Names of functions, structures and data from the program, those of the fields are ours.
 */
#ifndef VNTPLAY_H
#define VNTPLAY_H

#include <nmal.h>

#define VP_NAME 51              /* a role's name with its 0 */
#define VP_TEXT 256
#define VP_ROWS 10              /* rows of a text on the screen */
#ifdef NOAH_HOST_PORT
#define VP_ROW_ENDS 11          /* the end of the last one too */
#else
#define VP_ROW_ENDS VP_ROWS
#endif
#define VP_HINT 129

/* T_VntPlay.kind; 2: .nwf, known only to a function that nobody calls */
enum { VP_LYRIC = 0, VP_TNT = 1, VP_NWF = 2, VP_NWC = 3, VP_NWS = 4 };
/* T_VntPlay.state */
enum {
    VP_PLAYING = 0,
    VP_PAUSED = 5,
    VP_STOPPED = 6,
    VP_FL_PROMPT = 7,           /* after reading: again, compare, ... */
    VP_ACT_SELECT = 8,          /* which role is the user's? */
    VP_ACT_PROMPT = 9           /* after the role play */
};
/* T_VntPlay.show */
enum { VP_SHOW_TEXT = 0, VP_SHOW_CHINESE = 1, VP_SHOW_BOTH = 2 };
/* T_VntPlay.charset, as in the .nwc files */
#define VP_GBK 1
#define VP_LATIN 3
#define VP_KOREAN 9
/* what a ...Process() returns if it has been stopped; else ac_scroll */
#define VP_LEAVE 5

struct T_Role {
    char name[VP_NAME];
    char chinese[VP_NAME];
    T_Role *next;
};

/* the beginning of the three kinds of data */
struct T_VntHead {
    char title[VP_TEXT];        /* the tags of a .lrc file: ti, ar, al, by, of */
    char artist[VP_NAME];
    char album[VP_TEXT];
    char by[VP_NAME];
    NM_LONG offset;             /* ms */
    T_Role *actor;              /* the user's role */
    NM_LONG reserved;
    T_Role *roles;
    T_Role *lastRole;
};

/* .lrc: a row of a song */
struct T_LyricNode {
    T_Role *role;
    NM_LONG time;               /* ms */
    char text[2 * VP_TEXT];
    char chinese[VP_TEXT];
    char *rows[VP_ROW_ENDS];
    char *chineseRows[VP_ROW_ENDS];
    NM_LONG typeset;            /* ? read, never set */
    NM_LONG number;
    T_LyricNode *prev;
    T_LyricNode *next;
};

struct T_Lyric : public T_VntHead {
    T_LyricNode *a;             /* repeat from here ... */
    T_LyricNode *b;             /* ... to here */
    T_LyricNode *cur;
    T_LyricNode *first;
    T_LyricNode *last;
};

/* .tnt: a tree of sentences; read in the order node, left, right */
struct T_TNTFileNode {
    T_TNTFileNode *left;        /* noLeft: the node before in this order */
    T_TNTFileNode *right;       /* noRight: the node after */
    T_TNTFileNode *parent;
    NM_LONG noLeft;
    NM_LONG noRight;
    NM_LONG time;               /* units of 10 ms */
    NM_LONG number;
    char text[VP_TEXT];
    char chinese[VP_TEXT];
    char *rows[VP_ROW_ENDS];
    char *chineseRows[VP_ROW_ENDS];
    NM_LONG typeset;
    T_Role *role;
};

/* a long of the file: 32 bits */
#ifdef __LP64__
typedef int NM_FILE_LONG;
#else
typedef long NM_FILE_LONG;
#endif

struct T_TNTHeader {
    NM_FILE_LONG unused1[2];
    NM_FILE_LONG count;
    NM_FILE_LONG unused2[3];
};

struct T_TNTRecord {
    NM_FILE_LONG unused1;
    NM_FILE_LONG left;                   /* place in the file; -1: none */
    NM_FILE_LONG unused2;
    NM_FILE_LONG right;
    NM_FILE_LONG time;
    NM_FILE_LONG text;                   /* place; the translation comes behind it */
    NM_FILE_LONG textLen;
    NM_FILE_LONG chineseLen;
};

struct T_TNTFile : public T_VntHead {
    T_TNTFileNode *a;
    T_TNTFileNode *b;
    T_TNTFileNode *cur;
    T_TNTHeader header;
    T_TNTFileNode *root;
    T_TNTFileNode *last;
};

/* .nwc, .nws: the sentences of lessons with the sound in the same file */
struct T_NWCFileNode {
    T_Role *role;
    NM_LONG number;
    NM_LONG reserved;
    NM_LONG sound;              /* an MP3 file inside this one */
    NM_LONG soundLen;
    char text[2 * VP_TEXT];
    char chinese[VP_TEXT];
    char *rows[VP_ROW_ENDS];
    char *chineseRows[VP_ROW_ENDS];
    NM_LONG typeset;
    T_NWCFileNode *prev;
    T_NWCFileNode *next;
};

struct T_NWCFile : public T_VntHead {
    T_NWCFileNode *cur;
    T_NWCFileNode *first;
    T_NWCFileNode *last;
};

struct T_VntPlay {
    NM_LONG show;
    char charset;
    NM_LONG fontSize;
    NM_LONG state;
    NM_LONG order;
    NM_LONG kind;
    FILE *fp;                   /* the text */
    void *data;                 /* T_Lyric, T_TNTFile or T_NWCFile */
    NM_LONG len;
    NM_LONG soundKind;          /* 0: a file of its own, 1: in the text's file */
    NM_LONG reserved1;
    char path[256];             /* the sound */
    NM_LONG fd;
    NM_LONG soundPos;
    NM_LONG soundLen;
    NM_LONG time;               /* the current sentence: length and start, ms */
    NM_LONG start;
    NM_LONG mp3On;
    NM_LONG reserved2;
    QPainter *dc;
    QPainter *memDC;
    QFont *font;
    NM_LONG reserved3;
    NM_LONG rowH;
    NM_LONG rows;
    NM_LONG *random;            /* numbers of the sentences */
    NM_LONG count;
    NM_LONG recordNo;           /* of /tmp/test%d.wav */
    NM_LONG koreanFirst;        /* the next row begins with a Korean character */
    NM_LONG noChinese;
    NM_LONG ready;
    NM_LONG isLast;             /* the current sentence: it ends with the sound */
    NM_RECT wordRect;           /* a marked word; cleared, the marking is the windows' */
    NM_LONG promptSel;
    NM_LONG actorSel;
    NM_LONG answer;             /* to the prompt */
    NM_LONG roleCount;
    char hint[VP_HINT];
    NM_LONG moved;              /* another sentence while paused: the sound begins anew */
    NM_LONG stopped;            /* the pause stops the sound */
    NM_LONG promptShown;
    NM_LONG textColor;          /* -1: white on black */
};

#define VP_LRC(vnt) ( (T_Lyric *)(vnt)->data )
#define VP_TREE(vnt) ( (T_TNTFile *)(vnt)->data )
#define VP_DIALOGUE(vnt) ( (T_NWCFile *)(vnt)->data )

/* a hint in the language of the desk, as GBK */
#define VP_GBK_TEXT(buf, text) \
    qstrcpy( buf, QTextCodec::codecForName( "gbk" )->fromUnicode( QObject::tr( text ) ) )

extern T_VntPlay m_tVntPlay;
extern NM_LONG iCurSelBn;       /* the button that is down; -1: the program ends */
extern NM_LONG ac_scroll;       /* a key or button has changed the sentence */
extern char acText[128];        /* the hint of the last action */

void FirstOrderThreading(T_TNTFileNode **pre, T_TNTFileNode *node);
T_TNTFileNode *FirstOrderSuc(T_TNTFileNode *node);
T_TNTFileNode *FirstOrderPre(T_TNTFileNode *node);
int SetAnode(T_VntPlay *vnt);
int SetBnode(T_VntPlay *vnt);
int CompareIsBnodeEnd(T_VntPlay *vnt);
int SetCurNode(T_VntPlay *vnt);
int SetStartBnode(T_VntPlay *vnt);
NM_LONG NM_GetCurPageValue(T_VntPlay *vnt);
int NM_NextPageVntPlay(T_VntPlay *vnt);
int NM_LastPageVntPlay(T_VntPlay *vnt);
NM_LONG NM_CountPagesNum(T_VntPlay *vnt, void *from, void *to);
int NM_SetPageVntPlay(T_VntPlay *vnt, int page);
int setHeadNode(T_VntPlay *vnt);
int setEndNode(T_VntPlay *vnt);
int setRandomNode(T_VntPlay *vnt);
int IsRolePlay();
int InitVntData(T_VntPlay *vnt, QWidget *w, QString &file);
int NM_DestroyVntPlay(T_VntPlay *vnt);
int NM_PlayCurPageVntPlay(T_VntPlay *vnt, const char *hint);
int NM_DrawVntPlay(T_VntPlay *vnt, const char *hint);
int NM_DrawHintStr(T_VntPlay *vnt, const char *hint);
int NM_ClearHint(T_VntPlay *vnt);
void NM_Random(T_VntPlay *vnt);
int NM_CountUnitTimeOut(T_VntPlay *vnt);
int NM_TypeSetVntPlay(T_VntPlay *vnt);
int NM_PlaySound(T_VntPlay *vnt);
int NM_PlayASound(T_VntPlay *vnt);
int NM_PlayABSound(T_VntPlay *vnt);
int NM_PlayCycleSound(T_VntPlay *vnt);
int NM_PauseSound(T_VntPlay *vnt);
int NM_ContinueSound(T_VntPlay *vnt);
int NM_StopSound(T_VntPlay *vnt);
int NM_RecordVoice(T_VntPlay *vnt);
int NM_RecordFLVoice(T_VntPlay *vnt);
int NM_StopRecord(T_VntPlay *vnt);
int NM_PauseRecord(T_VntPlay *vnt);
int NM_ContinueRecord(T_VntPlay *vnt);
int NM_PlayRecord(T_VntPlay *vnt);
int NM_PlayFLRecord(T_VntPlay *vnt);
int NM_StopPlayRecord(T_VntPlay *vnt);
int NM_PausePlayRecord(T_VntPlay *vnt);
int NM_ContinuePlayRecord(T_VntPlay *vnt);
int AC_OnKeyOk(T_VntPlay *vnt);
int AC_OnKeyUpPrompt(T_VntPlay *vnt);
int AC_OnKeyDownPrompt(T_VntPlay *vnt);
int AC_LBUTTONUPOnActorSelect(T_VntPlay *vnt, NM_LONG x, NM_LONG y);
int AC_LBUTTONUPOnACReadPrompt(T_VntPlay *vnt, NM_LONG x, NM_LONG y);
int AC_LBUTTONUPOnFLReadPrompt(T_VntPlay *vnt, NM_LONG x, NM_LONG y);
int AC_FLPromtProess(T_VntPlay *vnt);
int AC_DrawActSelectOnScreen(T_VntPlay *vnt);
int AC_DrawACPromtOnScreen(T_VntPlay *vnt);
int AC_DrawFLPromtOnScreen(T_VntPlay *vnt);
int playNwsDelay(T_VntPlay *vnt);
int playProcess(T_VntPlay *vnt, NM_DWORD ms);
int recordProcess(T_VntPlay *vnt, NM_DWORD ms);
int playRecord(T_VntPlay *vnt, NM_DWORD ms);
int rereadProcess(T_VntPlay *vnt, NM_DWORD ms);
int RreadplayProcess(T_VntPlay *vnt, NM_DWORD ms);
extern "C" void get_words_from_screen(const char *text, QPainter *dc, NM_RECT *r, NM_LONG rowH, NM_LONG x, NM_LONG y,
                                      char *word, NM_LONG size);

#endif
