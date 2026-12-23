/*
 * ctrl.h: libnflash_ctrl, the instructions of a movie that control it or need
 * the user: subroutines, loops, waiting for keys, menus, dubbing (RPC), texts to read
 * and dialogues (VNT).
 *
 * Names of functions and of some structures from the library, the others ours.
 */
#ifndef CTRL_H
#define CTRL_H

#include "../libnflash_nor_ctrl/norctrl.h"

enum {
    CTRL_SUCCESS = 0,
    CTRL_FAIL = 1,
    CTRL_BAD_STACK = 2,
    CTRL_BAD_INDEX = 3,
    CTRL_NO_ENTRY = 5,
    CTRL_NO_DC = 8,
    CTRL_READ_ERROR = 9,
    CTRL_NO_MEMDC = 11,
    CTRL_NO_MENU = 20
};

/* keys (wParam of NM_MSG_KEYDOWN) */
enum {
    CTRL_KEY_LEFT = 128,
    CTRL_KEY_RIGHT = 129,
    CTRL_KEY_UP = 130,
    CTRL_KEY_DOWN = 131,
    CTRL_KEY_PAGEUP = 132,
    CTRL_KEY_PAGEDOWN = 133,
    CTRL_KEY_OK = 134,
    CTRL_KEY_NO = 142
};

#define CTRL_STACK 40           /* subroutines or loops inside each other */
#define CTRL_NO_ADDR 0xffffff   /* a menu entry without: a line */
#define CTRL_NO_PICTURE 0xffff
#define CTRL_ANY_KEY 255        /* T_KeyProcessParam.key */
#define CTRL_AREA 0xfdfdfd      /* not a key, a click in the area */

typedef struct T_KeyProcessParam {
    NM_LONG key;
    NM_LONG x;
    NM_LONG y;
    NM_LONG w;
    NM_LONG h;
    NM_DWORD addr;
} T_KeyProcessParam;

typedef struct T_Sub {
    NM_DWORD addr;              /* where to go on afterwards */
} T_Sub;

typedef struct T_Loop {
    NM_DWORD addr;              /* its first instruction */
    NM_DWORD times;             /* 0: for ever */
    NM_DWORD done;
} T_Loop;

typedef struct T_PopMenuItem {
    NM_LONG line;               /* not an entry */
    NM_LONG key;
    NM_DWORD addr;
    NM_RECT text;
    NM_RECT image;
    NM_RECT all;
    NM_DWORD picture;
    QPixmap bitmap;
    unsigned char title[31];
} T_PopMenuItem;

typedef struct T_PopMenu {
    NM_DWORD addr;              /* of the instruction */
    NM_LONG count;
    NM_LONG flags;              /* 1 sound at a key, 2 invert the text, 4 the picture, 8 goes round */
    NM_LONG font;
    QRgb textColor;
    QRgb bkColor;
    NM_LONG soundType;          /* 4 MP3, 7 WAV */
    NM_DWORD sound;
    NM_LONG keys;               /* 0, 1: from '1' on, 2: in the data, else none */
    T_PopMenuItem *items;
    QPainter *dc;
    QPainter *memDC;
    QFont *logFont;
    NM_LONG playing;
    FILE *fp;
    FILE *mp3;
    NM_DWORD soundStart;
    NM_DWORD soundLen;
    NM_RECT view;
    NM_LONG maxX;
    NM_LONG maxY;
    NM_LONG scrollX;
    NM_LONG scrollY;
    NM_LONG cur;
} T_PopMenu;

/* what the user is asked: T_Rpc.step */
enum {
    RPC_STEP_NONE = 0,
    RPC_STEP_END = 1,
    RPC_STEP_DEFINE = 2,
    RPC_STEP_DEFINE_END = 3,
    RPC_STEP_SOUND = 4,
    RPC_STEP_DUBBING = 5
};

/* T_Rpc.mode */
enum {
    RPC_ORIGINAL = 0,
    RPC_IMITATE = 1,
    RPC_DUB = 2,
    RPC_PLAY_DUBBED = 3         /* the whole dialogue with what has been recorded */
};

/* T_Rpc.soundSel: what to do in the place of a sound */
enum {
    RPC_SOUND_RECORD = 0,
    RPC_SOUND_LISTEN = 1,
    RPC_SOUND_ORIGINAL = 2,
    RPC_SOUND_GO_ON = 3
};

/* T_Rpc.state */
enum {
    RPC_IDLE = 0,
    RPC_RUNNING = 1,
    RPC_NO_FILE = 3,
    RPC_ERROR = 4
};

/* a dialogue in which the user speaks one of the roles */
typedef struct T_Rpc {
    NM_DWORD addr;              /* of the instruction */
    NM_DWORD next;              /* the instruction after it */
    NM_DWORD end;
    NM_LONG roles;
    NM_LONG role;               /* the user's, from 1 on */
    NM_LONG mode;
    NM_LONG endSel;             /* 0 again, 1 play the dubbed dialogue */
    NM_LONG soundSel;
    NM_LONG curRole;            /* 0: between two definitions */
    FILE *fp;
    FILE *mp3;
    NM_DWORD soundStart;
    NM_DWORD soundLen;
    NM_LONG soundType;          /* 2 MP3, 7 WAV */
    NM_DWORD soundAddr;         /* of the instruction with the sound; names the recording */
    FILE *recordFp;
    NM_LONG recordLen;
    unsigned char record[256];
    NM_LONG recorded;
    NM_LONG state;
    NM_DWORD timeBase;          /* always 0 */
    NM_DWORD timeStart;
    NM_DWORD timeNow;
    NM_LONG mp3On;
    NM_LONG wavOn;
    NM_LONG recordOn;
    QPainter *dc;
    QPainter *memDC;
    QFont *logFont;
    NM_RECT bar;                /* the line at the bottom of the screen */
    NM_LONG barH;
    NM_LONG step;
    NM_LONG busy;               /* the second part of a step: selects a role or runs a sound */
    NM_LONG chosen;             /* the role has been chosen */
} T_Rpc;

/* the state of subctrl.cpp, popmenu.cpp and rpc.cpp; the engine allocates it */
typedef struct T_SubCtrlEnv {
    T_Sub *subs;
    NM_LONG subCount;
    T_Loop *loops;
    NM_LONG loopCount;
    NM_TIMER timer;             /* never made */
    NM_LONG delaying;
    NM_LONG waiting;            /* for a key */
    T_PopMenu menu;
    NM_LONG menuMade;
    NM_LONG menuRunning;
    T_Rpc rpc;
    NM_LONG rpcMade;
    NM_LONG rpcRunning;         /* waits for the user */
} T_SubCtrlEnv;

/* a text to read, with the font in 16 */
typedef struct T_TextRead {
    NM_LONG running;
    NM_LONG option;             /* bit 6 of the parameter; not used */
    NM_LONG autoScroll;
    NM_LONG speed;              /* 0 to 4 */
    NM_LONG period;             /* ms for a line at speed 2 */
    NM_LONG oldAuto;            /* while the settings are shown */
    NM_LONG oldSpeed;
    NM_LONG setting;            /* the settings are shown */
    NM_LONG reserved;
    NM_TIMER timer;
    FILE *fp;
    NM_LONG offset;
    NM_DWORD len;
    QPainter *dc;
    QPainter *memDC;
    QFont *logFont;
    NM_LONG *rows;              /* where they start in the text, RT_ROWS of them (not checked) */
    char *customs;              /* the state of NM_TypeSet there */
    NM_LONG rowCount;
    NM_LONG end;                /* all rows are known */
    unsigned char *buf;         /* RT_BUF bytes of the text */
    NM_LONG bufLen;
    NM_LONG bufPos;
    NM_LONG w;
    NM_LONG h;
    NM_LONG rowH;
    NM_LONG pageRows;
    NM_LONG first;              /* shown */
    NM_RECT oldRect;            /* the word shown inverted */
    NM_RECT rect;
    unsigned char word[100];
} T_TextRead;

/* ---- a dialogue ("VNT") with its translation, sentence ("cell") by sentence ---- */

/* T_VntPlay.mode: what is done with the sentences */
enum {
    VP_NORMAL = 0,
    VP_AB_PLAY = 1,             /* from A to B again and again */
    VP_REPEAT = 2,              /* the sentence once more */
    VP_FL_LISTEN = 3,           /* reading after the speaker: the original, */
    VP_FL_RECORD = 4,           /* the user, */
    VP_FL_CMP_ORIGINAL = 5,     /* both again, */
    VP_FL_CMP_RECORD = 6,
    VP_FL_PROMPT = 7,           /* what next? */
    VP_ACT_SELECT = 8,          /* speaking a role: which one? */
    VP_ACT_LISTEN = 9,          /* another role, */
    VP_ACT_RECORD = 10,         /* the user, */
    VP_ACT_REPEAT = 11,
    VP_ACT_ORIGINAL = 12,       /* the original of the user's */
    VP_ACT_CMP_ORIGINAL = 13,   /* the whole dialogue: another role, */
    VP_ACT_CMP_RECORD = 14,     /* the user's */
    VP_ACT_PROMPT = 15,
    VP_REREAD = 16              /* the sentence until the button is pressed again */
};

/* T_VntPlay.state */
enum { VP_PLAYING = 0, VP_PAUSED = 1, VP_STOPPED = 2 };

/* T_VntPlay.order */
enum { VP_IN_ORDER = 0, VP_THREE_TIMES = 1, VP_BACKWARDS = 2, VP_AT_RANDOM = 3 };

/* T_VntPlay.type: buttons and pictures around the text */
enum { VP_PLAIN = 0, VP_TALKSHOW = 1, VP_SEEHEAR = 2 };

/* the buttons at the bottom */
enum {
    VP_BTN_PLAY,
    VP_BTN_STOP,
    VP_BTN_FOLLOW,
    VP_BTN_ACT,                 /* seehear: repeat */
    VP_BTN_AGAIN,               /* seehear: A-B */
    VP_BTN_ORIGINAL,            /* seehear: order */
    VP_BTN_DISP,                /* text, translation or both */
    VP_BTN_FONT,
    VP_BUTTONS
};

/* pictures, in the order of InitPicture()'s names; _CLK: pressed, _GRY: grey */
enum {
    VP_PIC_BTN_CLOSE, VP_PIC_TITLEBAR_BG,
    VP_PIC_3TIMES, VP_PIC_3TIMES_CLK, VP_PIC_3TIMES_GRY,
    VP_PIC_A, VP_PIC_A_CLK, VP_PIC_A_GRY,
    VP_PIC_AB, VP_PIC_AB_CLK, VP_PIC_AB_GRY,
    VP_PIC_ACT, VP_PIC_ACT_CLK, VP_PIC_ACT_GRY,
    VP_PIC_B, VP_PIC_B_CLK, VP_PIC_B_GRY,
    VP_PIC_BG,
    VP_PIC_BUTTON, VP_PIC_BUTTON_CLK, VP_PIC_BUTTON_GRY,
    VP_PIC_CHI, VP_PIC_CHI_CLK, VP_PIC_CHI_GRY,
    VP_PIC_CHI_ENG, VP_PIC_CHI_ENG_CLK, VP_PIC_CHI_ENG_GRY,
    VP_PIC_CONVERSE, VP_PIC_CONVERSE_CLK, VP_PIC_CONVERSE_GRY,
    VP_PIC_DISORDER, VP_PIC_DISORDER_CLK, VP_PIC_DISORDER_GRY,
    VP_PIC_ENG, VP_PIC_ENG_CLK, VP_PIC_ENG_GRY,
    VP_PIC_FOLLOW, VP_PIC_FOLLOW_CLK, VP_PIC_FOLLOW_GRY,
    VP_PIC_FONT, VP_PIC_FONT_CLK, VP_PIC_FONT_GRY,
    VP_PIC_FOREIGN, VP_PIC_FOREIGN_CLK, VP_PIC_FOREIGN_GRY,
    VP_PIC_INORDER, VP_PIC_INORDER_CLK, VP_PIC_INORDER_GRY,
    VP_PIC_ORIGINAL, VP_PIC_ORIGINAL_CLK, VP_PIC_ORIGINAL_GRY,
    VP_PIC_PAUSE_GRY, VP_PIC_PAUSE, VP_PIC_PAUSE_CLK,
    VP_PIC_PLAY, VP_PIC_PLAY_CLK, VP_PIC_PLAY_GRY,
    VP_PIC_READAGAIN, VP_PIC_READAGAIN_CLK, VP_PIC_READAGAIN_GRY,
    VP_PIC_REPEAT, VP_PIC_REPEAT_CLK, VP_PIC_REPEAT_GRY,
    VP_PIC_STOP, VP_PIC_STOP_CLK, VP_PIC_STOP_GRY,
    VP_PIC_VOLUME, VP_PIC_VOLUME_CLK, VP_PIC_VOLUME_GRY,
    VP_PIC_HELP, VP_PIC_SORT, VP_PIC_FILL, VP_PIC_SORT_GRY, VP_PIC_FILL_GRY,
    VP_PICS
};

#define VP_ACTORS 4
#define VP_ACTOR_NAME 15
#define VP_BUF 1000             /* bytes of text in memory */
#define VP_PAGES 20             /* screens for one sentence */
#define VP_SEGMENTS 100         /* pieces of rows, two for each row */

/* numbers in the file: 3 bytes, 0xffffff: none */
typedef struct T_VntHeadFormat {
    unsigned char reserved[12];
    unsigned char count[3];     /* of cells */
    unsigned char soundEnd[3];  /* ms */
    unsigned char cells[3];     /* where they are from the beginning */
    unsigned char text[3];
    unsigned char sound[3];
} T_VntHeadFormat;

typedef struct T_VntCellFormat {
    unsigned char parent[3];    /* cells, from the place of the first one */
    unsigned char child[3];
    unsigned char prev[3];
    unsigned char next[3];
    unsigned char sound[3];     /* ms */
    unsigned char text[3];
    unsigned char textLen[3];
    unsigned char memoLen[3];   /* the translation, after the text */
} T_VntCellFormat;

typedef struct T_VntCell {
    NM_LONG parent;
    NM_LONG child;
    NM_LONG prev;
    NM_LONG next;
    NM_DWORD addr;
    NM_DWORD sound;
    NM_DWORD soundLen;
    NM_DWORD text;
    NM_LONG textLen;
    NM_LONG memoLen;
} T_VntCell;

/* of all cells */
typedef struct T_VntCellInfo {
    NM_DWORD text;
    NM_DWORD textLen;
    NM_DWORD memoLen;
    NM_LONG actor;              /* from 1 on */
    NM_LONG addr;
} T_VntCellInfo;

/* a piece of a row, beside the hole in the text */
typedef struct T_VntSegment {
    NM_LONG x;
    NM_LONG y;
    NM_LONG w;
    NM_LONG start;              /* in T_VntPlay.text or .memo */
    NM_LONG len;
    NM_BOOL custom;             /* the state of NM_TypeSet */
} T_VntSegment;

typedef struct T_VntPlay {
    NM_LONG running;
    NM_LONG dispMode;           /* 0 both, 1 the translation, 2 nothing */
    NM_LONG mode;
    NM_LONG abState;            /* 1 A is set, 2 A and B */
    T_VntCellInfo *cells;
    NM_DWORD abFrom;
    NM_DWORD abTo;
    T_VntCell cell;
    NM_LONG cellCount;
    NM_LONG curCell;
    FILE *fp;
    NM_LONG offset;
    NM_LONG len;
    NM_LONG cellsPos;
    NM_LONG textPos;
    NM_LONG soundPos;
    NM_LONG soundEnd;
    NM_LONG wholeTextLen;
    NM_LONG soundType;          /* 2 MP3, 7 WAV */
    NM_LONG mp3On;
    NM_LONG wavOn;
    QPainter *dc;
    QPainter *memDC;
    QFont *logFont;
    QPixmap *pics[VP_PICS];
    NM_LONG type;
    NM_RECT buttons[VP_BUTTONS];
    NM_LONG state;
    NM_DWORD recordStart;       /* NM_GetTickCount(), so in units of 10 ms ... */
    NM_DWORD recordNow;
    NM_DWORD pauseStart;
    NM_DWORD pauseEnd;
    NM_DWORD pauseTime;
    NM_LONG promptSel;
    NM_LONG actorSel;
    unsigned char actors[VP_ACTORS][VP_ACTOR_NAME];
    short actorCount;
    NM_LONG actor;              /* the user's */
    short lastActCell;
    short times;                /* VP_THREE_TIMES */
    short randomNext;
    NM_LONG order;
    short *randomCells;
    NM_LONG pageCount;
    NM_LONG page;
    NM_DWORD *pageStarts;
    NM_LONG *pageCustoms;
    NM_LONG textRows;
    T_VntSegment *textSegs;
    NM_LONG memoRows;
    T_VntSegment *memoSegs;
    unsigned char *buf;         /* the file's text from bufPos on: text and translation by turns */
    NM_LONG bufLen;
    NM_LONG bufPos;
    unsigned char *text;        /* apart */
    NM_LONG textLen;
    unsigned char *memo;
    NM_LONG memoLen;
    NM_RECT area;               /* for the text */
    NM_RECT hole;               /* what it must leave free */
    NM_LONG holeMode;           /* 1: there is a hole */
    NM_RECT parts[4];           /* area without hole */
    NM_LONG partCount;
    NM_LONG rowH;
    NM_LONG rows;
    QRgb textColor;
    QRgb selColor;
    NM_LONG noSel;              /* the current sentence is not marked */
    NM_LONG startSound;
    NM_LONG started;
    NM_DWORD startedSound;      /* not used */
    NM_RECT wordRect;
    NM_LONG interrupted;        /* by a word to look up */
    char word[100];
} T_VntPlay;

/* the state of textread.cpp and vntplay.cpp; the engine allocates it */
typedef struct T_EBookEnv {
    T_TextRead text;
    T_VntPlay vnt;
} T_EBookEnv;

/* env, or the function ends */
#define CTRL_ENV \
    env = SC_GetEnvPtr(); \
    if (!env) \
        return CTRL_FAIL;

/* The head of a loop that waits for the user, while (1): ends it when running is 0, and does
 * nothing while the movie is paused. */
#define CTRL_WAIT(running) \
    if (!(running)) \
        break; \
    if (NM_GetEngineStatus() != NM_ENGINE_PLAYING) { \
        NM_NeplayerProcess(); \
        continue; \
    }

/* followed by a statement: if the key is among the messages, it is taken out and ... */
#define CTRL_IF_KEY(msg, key) \
    msg.message = NM_MSG_KEYDOWN; \
    msg.wParam = key; \
    if (NM_PeekAndGetMsg(&msg) == 0)

/* the place of a click */
#define CTRL_X(lParam) ((short)(lParam))
#define CTRL_Y(lParam) ((short)(unsigned short)((lParam) >> 16))

#define RT_MSG_SCROLL 1100      /* from the timer of textread.cpp */

/* the translated text in GBK */
#define CTRL_TR(to, text) \
    qstrcpy((char *)to, QTextCodec::codecForName("gbk")->fromUnicode(QObject::tr(text)));

/* ---- the library's interface ----
 * The instructions, NM_Inst*(), return NM_LONG here and unsigned char where the engine
 * calls them. */
extern "C" {
NM_DWORD NM_GetNflashControlEnvSize();
NM_DWORD NM_GetEbookEnvSize();
NM_LONG NM_ConstructSubCtrl();
NM_LONG NM_DestructSubCtrl();
void NM_OnMsg_SubCtrl(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG NM_ConstructEBook();
NM_LONG NM_DestructEBook();
NM_LONG NM_OnMsg_EBook(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
}

/* ---- tool.cpp ---- */
enum ARROW_TYPE { ARROW_LEFT = 0, ARROW_RIGHT = 1 };

/* fread() at offset; returns the bytes read, -1 on error */
NM_DWORD NM_ReadNepFile(FILE *fp, NM_DWORD offset, unsigned char *buf, NM_DWORD len);
NM_LONG IsAnyKeyPressed();
void DrawArrow(QPainter *dc, NM_RECT *r, ARROW_TYPE type);
/* The key a command of the player's buttons stands for; not 0: none */
NM_LONG NM_Command2Key(NM_DWORD cmd, NM_DWORD *key);

/* ---- subctrl.cpp ---- */
NM_LONG SC_Construct();
NM_LONG SC_Destruct();
NM_LONG SC_OnMsg(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG SC_Play();
NM_LONG SC_Pause();
NM_LONG SC_Skip();
NM_LONG SC_Delay(NM_DWORD ms);
void SC_OnDelayTimer(void *);
NM_LONG SC_CallSub(NM_DWORD addr);
NM_LONG SC_PushSubStack(T_Sub *sub);
NM_LONG SC_SubEnd();
NM_LONG SC_PopSubStack(T_Sub *sub);
NM_LONG SC_LoopTimes(NM_DWORD times);
NM_LONG SC_LoopEnd();
NM_LONG SC_LoopBreak();
NM_LONG SC_PushLoopStack(T_Loop *loop);
NM_LONG SC_PopLoopStack(T_Loop *loop);
NM_LONG SC_KeyProcess(NM_DWORD count, T_KeyProcessParam *params);
NM_LONG SC_GroupLevel(NM_DWORD level);
NM_LONG SC_GroupLevelEnd();
T_SubCtrlEnv *SC_GetEnvPtr();
NM_LONG SC_Goto(NM_DWORD addr);
NM_DWORD SC_GetEnvSize();

/* ---- popmenu.cpp ---- */
/* version: of the movie, "V1.00" or "V0.99" (coordinates of one byte) */
NM_LONG PM_PopMenu(unsigned char *para, unsigned char *version);
NM_LONG PM_CreatePopMenu(T_PopMenu *menu, unsigned char *para, unsigned char *version);
NM_LONG PM_DestroyPopMenu(T_PopMenu *menu);
NM_LONG PM_OnMsg(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG PM_OnKeyDown(T_PopMenu *menu, NM_BOOL *used);
NM_LONG PM_OnMouseClick(T_PopMenu *menu, NM_BOOL *used);
NM_LONG PM_DrawScreen(T_PopMenu *menu);
NM_LONG PM_DrawPopMenu(T_PopMenu *menu, QPainter *dc);
NM_LONG PM_JumpTo(T_PopMenu *menu, NM_LONG item);
NM_LONG PM_CallMentry(T_PopMenu *menu, NM_DWORD addr);
NM_LONG PM_StopSound(T_PopMenu *menu);
NM_LONG PM_MentryEnd();
NM_LONG PM_InitPopMenu(T_PopMenu *menu);

/* ---- listmenu.cpp ---- */
NM_LONG NM_OnMsg_ListMenu(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG SC_ListMenu(unsigned char *para);
NM_LONG SC_ReturnListMenu();

/* ---- rpc.cpp ---- */
NM_LONG RPC_Rpc(unsigned char *para);
NM_LONG RPC_RpcEnd(unsigned char *para);
NM_LONG RPC_RpcDefine(unsigned char *para);
NM_LONG RPC_RpcDefineEnd(unsigned char *para);
NM_LONG RPC_RpcPlaySound(unsigned char *para);
NM_LONG RPC_CreateRpc(T_Rpc *rpc, unsigned char *para);
NM_LONG RPC_InitRpc(T_Rpc *rpc);
NM_LONG RPC_DestroyRpc(T_Rpc *rpc);
NM_LONG RPC_PlayMyselfSound(T_Rpc *rpc);
NM_LONG RPC_BackupScreen(T_Rpc *);                              /* the line; the argument is not used */
NM_LONG RPC_RestoreScreen(T_Rpc *);
NM_LONG RPC_OnMsg(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG RPC_RpcDefineOnNo(T_Rpc *rpc);
NM_LONG RPC_OnClick(T_Rpc *rpc, NM_LONG x, NM_LONG y);
NM_LONG RPC_OnClickRpcDefine(T_Rpc *rpc, NM_LONG x, NM_LONG y);
NM_LONG RPC_OnKey(T_Rpc *rpc, NM_LONG key);
NM_LONG RPC_OnKeyRpcDefine(T_Rpc *rpc, NM_LONG key);
NM_LONG RPC_RpcDefineOnOk(T_Rpc *rpc);
NM_LONG RPC_OnKeyRpcEnd(T_Rpc *rpc, NM_LONG key);
NM_LONG RPC_OnKeyRpcPlaySound(T_Rpc *rpc, NM_LONG key);
NM_LONG RPC_OnClickRpcPlaySound(T_Rpc *rpc, NM_LONG x, NM_LONG y);
NM_LONG RPC_RpcPlaySoundOnOk(T_Rpc *rpc);
NM_LONG RPC_UpdatePlaySoundStatus(T_Rpc *rpc);
NM_LONG RPC_DrawScreen(T_Rpc *rpc);
NM_LONG RPC_DrawRpcDefine(T_Rpc *rpc, QPainter *dc);
NM_LONG RPC_DrawRpcEnd(T_Rpc *rpc, QPainter *dc);
NM_LONG RPC_DrawRpcPlaySound(T_Rpc *rpc, QPainter *dc);
NM_LONG RPC_OnClickRpcEnd(T_Rpc *rpc, NM_LONG x, NM_LONG y);
NM_LONG RPC_OnPlaySound(T_Rpc *rpc);
NM_LONG RPC_OnPlaySoundOk(T_Rpc *rpc);
NM_LONG RPC_GetCurCmdDubbingInfo(T_Rpc *rpc);
NM_LONG RPC_PlayDubbing(T_Rpc *rpc);
NM_LONG RPC_StopSound(T_Rpc *rpc);
NM_LONG RPC_IsSoundIdle(T_Rpc *rpc);
/* Is the original sound to be played, not the user's? */
NM_LONG RPC_IsExecOldSound(T_Rpc *rpc);
NM_LONG RPC_RpcEndOnOk(T_Rpc *rpc);
NM_LONG RPC_RpcPlaySoundOnNo(T_Rpc *rpc);
NM_LONG RPC_RpcEndOnNo(T_Rpc *rpc);
/* n (1 to 4) equal parts side by side */
NM_LONG RPC_DivRect(const NM_RECT *r, NM_RECT *parts, NM_LONG n);

/* ---- ebook.cpp ---- */
NM_LONG EB_Construct();
NM_LONG EB_Destruct();
NM_LONG EB_OnMsg(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
T_EBookEnv *EB_GetEnvPtr();
NM_DWORD EB_GetEnvSize();

/* ---- textread.cpp ---- */
NM_LONG RT_OnMsg(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG RT_ReadText(unsigned char *para);
NM_LONG RT_CreateTextRead(T_TextRead *read, unsigned char *para);
NM_LONG RT_DestroyTextRead(T_TextRead *read);
NM_LONG RT_InitTextRead(T_TextRead *read);
NM_LONG RT_PlayTextRead(T_TextRead *read);
NM_LONG RT_PauseTextRead(T_TextRead *read);
NM_LONG RT_OnKeyOk(T_TextRead *read);
NM_LONG RT_OnKeyNo(T_TextRead *read);
NM_LONG RT_SetScrollTimer(T_TextRead *read);
NM_LONG RT_DelScrollTimer(T_TextRead *read);
void RT_OnScrollTimer(void *);
NM_LONG RT_OnKeyDown(T_TextRead *read);
NM_LONG RT_ForwardLine(T_TextRead *read);
NM_LONG RT_OnKeyUp(T_TextRead *read);
NM_LONG RT_BackLine(T_TextRead *read);
NM_LONG RT_OnKeyRight(T_TextRead *read);
NM_LONG RT_OnKeyPagedown(T_TextRead *read);
NM_LONG RT_ForwardPage(T_TextRead *read);
NM_LONG RT_OnKeyLeft(T_TextRead *read);
NM_LONG RT_OnKeyPageup(T_TextRead *read);
NM_LONG RT_BackPage(T_TextRead *read);
/* The rows of the page shown are known and their text is in the buffer. */
NM_LONG RT_CheckBuf(T_TextRead *read);
NM_LONG RT_ReadBuf(T_TextRead *read, NM_LONG pos);
NM_LONG RT_DrawScreen(T_TextRead *read);
NM_LONG RT_DrawPage(T_TextRead *read, QPainter *dc);
NM_LONG RT_DrawSetting(T_TextRead *read, QPainter *dc);
NM_LONG RT_SkipTextRead(T_TextRead *read);

/* ---- vntplay.cpp ----
 * VP_LBUTTONUP*: a click; 0: it was for this function. */
#define VP_FUNC(name) NM_LONG name(T_VntPlay *vnt)
#define VP_CLICK(name) NM_LONG name(T_VntPlay *vnt, NM_LONG x, NM_LONG y)
NM_LONG VP_CreateVntPlay(T_VntPlay *vnt, unsigned char *para, NM_BOOL extended);
VP_FUNC(InitPicture);
NM_LONG Vnt_InitBgPicture(QPixmap *picture, unsigned char *name);       /* 1: loaded */
VP_FUNC(VP_GetActorName);
/* The number of the role whose name begins the text; -1: none. */
short VP_SelectName(unsigned char *text, T_VntPlay *vnt);
VP_FUNC(VP_DestroyVntPlay);
VP_CLICK(VP_LBUTTONUP);
VP_CLICK(VP_LBUTTONUPFont);
VP_FUNC(VP_InitVntPlay);
VP_FUNC(VP_Record);
VP_FUNC(VP_OnSoundIdle);
VP_FUNC(VP_OnKeyRight);
VP_FUNC(VP_OnKeyPagedown);
VP_FUNC(VP_OnKeyDown);
VP_FUNC(VP_OnKeyOk);
VP_CLICK(VP_LBUTTONUPOnFLReadPrompt);
VP_FUNC(VP_PlayNextCell);
VP_FUNC(VP_SkipVntPlay);
VP_CLICK(VP_LBUTTONUPFLRead);
VP_CLICK(VP_LBUTTONUPOnActorNormal);
VP_FUNC(VP_PlayVntPlay);
VP_FUNC(VP_OnKeyLeft);
VP_FUNC(VP_OnKeyPageup);
VP_FUNC(VP_OnKeyUp);
VP_FUNC(VP_PlayPrevCell);
VP_FUNC(VP_PlayFinish);
VP_CLICK(VP_LBUTTONUPStop);
VP_FUNC(VP_ActRecordFinish);
VP_FUNC(VP_ActPlayRecordFinish);
VP_CLICK(VP_LBUTTONUPOnACReadPrompt);
VP_CLICK(VP_LBUTTONUPOnActorSelect);
VP_CLICK(VP_LBUTTONUPReapt);
VP_CLICK(VP_LBUTTONUPAct);
VP_CLICK(VP_LBUTTONUPPlay);
NM_LONG VP_PlayCell(T_VntPlay *vnt, NM_LONG addr);
NM_LONG VP_ReadCell(T_VntPlay *vnt, NM_LONG addr, T_VntCell *cell);
VP_FUNC(VP_GetWholeTextLen);                                            /* and all cells */
NM_DWORD VP_Get3ByteToDWord(unsigned char *p);                          /* 0 for ffffff */
NM_LONG VP_ReadHeadFormat(T_VntPlay *vnt, T_VntHeadFormat *head);
NM_LONG VP_ReadCellFormat(T_VntPlay *vnt, NM_LONG addr, T_VntCellFormat *cell);
VP_FUNC(VP_PlayCurCell);
VP_FUNC(VP_OnCellChange);
NM_LONG VP_FillTextBuf(T_VntPlay *vnt, NM_LONG pos);
VP_FUNC(VP_RecordFLVoice);
VP_FUNC(VP_PlayFLRecordVoice);
NM_LONG VP_RecordActVoice(T_VntPlay *vnt, short cell);
NM_LONG VP_PlayActRecordVoice(T_VntPlay *vnt, short cell);
VP_FUNC(VP_PauseVntPlay);
VP_FUNC(VP_StopSound);
VP_FUNC(VP_CurrentUnitIsOver);
VP_FUNC(VP_IsSoundIdle);
NM_LONG VP_PlaySoundSE(T_VntPlay *vnt, NM_DWORD start, NM_DWORD end);   /* these two not used */
/* Sets the text (or with 0 the translation, from the current cell on) in the rows. */
NM_LONG VP_LayoutScreen(T_VntPlay *vnt, NM_LONG start, NM_BOOL text, NM_BOOL custom);
VP_CLICK(VP_LBUTTONUPDispMode);
VP_FUNC(VP_ChangeDispMode);
VP_FUNC(VP_OnKeyUpPrompt);
VP_FUNC(VP_OnKeyDownPrompt);
VP_FUNC(VP_DrawScreen);
VP_FUNC(VP_DrawPromtTextOnScreen);
VP_FUNC(VP_DrawACPromtOnScreen);
VP_FUNC(VP_DrawFLPromtOnScreen);
VP_FUNC(VP_DrawActSelectOnScreen);
VP_FUNC(VP_DrawPicOnScreen);
VP_FUNC(VP_DrawButton0OnScreen);
VP_FUNC(VP_DrawButton1OnScreen);
VP_FUNC(VP_DrawButton25OnScreen);
VP_FUNC(VP_DrawButton6OnScreen);
NM_LONG VP_DrawVntText(T_VntPlay *vnt, QPainter *dc);
NM_LONG VP_DrawVntMemoText(T_VntPlay *vnt, QPainter *dc);
VP_FUNC(VP_GetDisOrderNum);
VP_FUNC(VP_JudegWord);                                                  /* 1: no Chinese in it */
VP_FUNC(VP_AB);
VP_FUNC(VP_ReRead);
VP_FUNC(VP_Repeat);
VP_FUNC(VP_CalcDrawArea);
NM_LONG VP_IsCharInCurScreen(T_VntPlay *vnt, NM_LONG pos);
/* The places of the current cell in text and memo; not 0: it is not there as a whole. */
NM_LONG VP_GetCurCellTextInfo(T_VntPlay *vnt, NM_LONG *text, NM_LONG *textLen, NM_LONG *memo, NM_LONG *memoLen);
short VP_GetActorNumber(T_VntPlay *vnt);
NM_LONG VP_PlayVnt(unsigned char *para, NM_BOOL extended);
NM_LONG VP_OnMsg(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);

/* ---- the program's ---- */
extern "C" {
int setVolume(int volume);
int StopRecordWAV();
}

#endif
