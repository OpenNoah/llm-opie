/*
 * exam.h: libnepexam, the exercises of a movie: gap filling, choice, several gaps with
 * choices, listening, reading, true or false, correction, a kind the movie puts together
 * itself (UDF) and rich text with questions in it; the test made of them, with its result,
 * and the menu to repeat a part of it.
 *
 * Names of functions and of T_ExamMenu, T_ChoiceIn, T_FillBlank, T_ListenIn, T_MchoiceIn,
 * T_ReadingIn, T_TorFIn, T_ExamUDFID, T_Correction, _T_RichTextExam, _T_RichTextExamNode and
 * RTE_EXAMSTYLE from the library, the others ours.
 */
#ifndef EXAM_H
#define EXAM_H

#include <qobject.h>
#include <qstring.h>
#include <qtextcodec.h>
#include <qfont.h>
#include <qpixmap.h>
#include <qwidget.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include "../libnflash_ctrl/ctrl.h"

#define EX_RESULTS 200          /* questions of a test */
#define EX_GROUPS 64            /* entries of the menu */
#define EX_READING_ROWS 300
#define EX_FILL_ROWS 100
#define EX_THEMES 30            /* questions of a reading exercise */
#define EX_MCHOICE_PAGES 30
#define EX_NO_ADDR 0xffffff
#define EX_TITLE 20             /* for the number in front of a text, "(12)  " */

/* T_ExamEnv.mode */
enum {
    EX_MODE_PRACTICE = 0,       /* no test: the answer is judged at once */
    EX_MODE_TEST = 1,
    EX_MODE_CORRECT = 2,        /* one question of the test again */
    EX_MODE_ANSWER = 4,         /* its answer is shown */
    EX_MODE_5 = 5,              /* not set anywhere */
    EX_MODE_SCAN = 7            /* the menu looks for the questions, nothing is shown */
};

/* T_ExamEnv.kind and T_ExamResult.kind */
enum {
    EX_FILLBLANK = 101,
    EX_CHOICE = 102,
    EX_MCHOICE = 103,
    EX_LISTEN = 104,
    EX_READING = 105,
    EX_TORF = 106,
    EX_CORRECTION = 107,
    EX_UDF = 108,
    EX_EMPTY = 109,             /* the menu names an address without question */
    EX_START = 110,
    EX_END = 111,
    EX_MENU = 112,
    EX_RICHTEXT = 113
};

/* T_ExamTest.screen: what the end of a test shows */
enum {
    EX_SCREEN_FIRST = 1,        /* the menu: status, statistics, redo, over */
    EX_SCREEN_STATUS = 2,       /* all questions, right or wrong */
    EX_SCREEN_QUESTION = 3,     /* what to do with one: answer, explanation, correct it */
    EX_SCREEN_STAT = 4,
    EX_SCREEN_GROUPS = 5        /* redo: the groups first */
};

/* T_ExamResult.right */
enum { EX_WRONG = 0, EX_RIGHT = 1, EX_NOT_DONE = 2 };

/* T_ExamEnv.soundType */
enum { EX_SOUND_MP3 = 2, EX_SOUND_WAV = 7 };

/* more commands (wParam of NM_MSG_COMMAND): the arrows beside the screen */
enum { EX_CMD_UP = 1003, EX_CMD_DOWN = 1004, EX_CMD_1008 = 1008 };

#define EX_MSG_EDIT_FOCUS 1014  /* to the window; wParam: the widget */
#define EX_MSG_EDIT_GONE 1015
#define EX_MSG_TIME_OVER 10888  /* from the timer of a test */

/* widgets of the program, made by its name "iacmedit" */
enum { EX_EDIT_FILL = 500, EX_EDIT_CORRECTION = 501, EX_EDIT_UDF = 508 };

typedef struct T_ExamResult {
    NM_DWORD id;                /* of the exercise's resource */
    NM_LONG number;             /* of the exercise in the test, from 0 on */
    NM_LONG sub;                /* the question in it, from 1 on; 0: there is only one */
    NM_LONG kind;
    unsigned char answer;       /* from 1 on */
    unsigned char right;
    NM_LONG done;
    NM_DWORD explain;           /* address of the explanation */
    NM_DWORD addr;              /* of the exercise's instruction */
} T_ExamResult;

/* choice */
typedef struct T_ChoiceIn {
    unsigned char answer;       /* from 0 on */
    unsigned char count;        /* of choices */
    unsigned char *question;
    unsigned char *choices;     /* rows, with "[A] " in front */
    unsigned char *text;        /* both */
    NM_LONG shown;              /* where in text the screen begins */
    NM_LONG sel;
    NM_LONG selRow;             /* the row of the first choice */
} T_ChoiceIn;

/* a gap to fill */
typedef struct T_FillBlank {
    unsigned char *answer;
    unsigned char *text;        /* the gap is '_' */
    unsigned char *input;
    unsigned char *res;         /* the resource as it is, not used */
    unsigned char answerLen;
    NM_LONG rows;
    NM_LONG topic;              /* the first row shown */
    NM_LONG promptW;            /* always 0 */
    NM_LONG reserved;
    NM_LONG lens[EX_FILL_ROWS];
    NM_LONG starts[EX_FILL_ROWS];
    NM_BOOL customs[EX_FILL_ROWS];
} T_FillBlank;

/* listening: a choice with sound */
typedef struct T_ListenIn {
    unsigned char answer;
    unsigned char count;
    NM_DWORD soundPos;          /* in the resource */
    unsigned char *choices;     /* as in the resource */
    unsigned char *text;        /* with "[A] " */
    FILE *fp;
    unsigned short choicesLen;
    NM_DWORD soundOffset;       /* in the file */
    NM_DWORD soundLen;
    NM_LONG shown;
    NM_LONG sel;
} T_ListenIn;

/* a text with gaps "[1]", choices for each one */
typedef struct T_MchoiceIn {
    unsigned char count;
    unsigned char *answers;
    unsigned char *counts;      /* of choices */
    unsigned char *theme;       /* the text as in the resource, 0xfe: a gap */
    unsigned char *choices;     /* all of them */
    NM_LONG *choiceStart;       /* where a gap's begin */
    NM_DWORD *holeX;            /* of a gap on the screen */
    unsigned short *holeY;
    unsigned short *holeStart;  /* in text; [0] is 0, so gap i has i + 1 */
    NM_DWORD *holeW;            /* the same */
    unsigned char *reserved;
    unsigned char *text;
    unsigned char *choiceText;  /* those of the last gap shown */
    NM_LONG textLen;
    NM_LONG choicesLen;
    NM_LONG first;              /* gaps on the screen */
    NM_LONG last;
    NM_LONG pageStart[EX_MCHOICE_PAGES];
    NM_LONG pages;
    NM_LONG page;
    NM_LONG start;              /* where in text the screen begins */
    NM_LONG byPage;             /* go to page, not to the current gap */
    NM_LONG shown;
} T_MchoiceIn;

/* true or false */
typedef struct T_TorFIn {
    unsigned char answer;       /* 'T' or not */
    unsigned char *text;
    NM_LONG rows;
    NM_LONG topic;
    NM_LONG sel;                /* 0: true */
    NM_LONG shown;
    NM_LONG trueX;              /* the two words at the bottom */
    NM_LONG falseX;
    NM_LONG trueW;
    NM_LONG falseW;
    NM_LONG buttonY;
    NM_LONG selectW;            /* "please select" beside them */
} T_TorFIn;

/* a text with marked words of which some are wrong */
typedef struct T_Correction {
    unsigned char count;
    unsigned short *reserved;
    unsigned char *theme;       /* the text in pieces, each one ends with 0: the word, the rest */
    unsigned char *answers;     /* the right words, each one ends with 0 */
    unsigned char *modified;    /* theme with the user's word */
    NM_DWORD *holeX;            /* of a mark "[1]" on the screen */
    unsigned short *holeY;
    unsigned short *holeStart;
    NM_DWORD *holeW;
    unsigned char *done;
    unsigned char *text;        /* what is shown */
    unsigned char *reserved2;
    NM_LONG textLen;
    unsigned short answersLen;
    unsigned short themeLen;
    NM_LONG first;              /* marks on the screen */
    NM_LONG last;
    unsigned short from;        /* the word being changed, in theme */
    unsigned short to;
    NM_LONG start;              /* where in text the screen begins */
} T_Correction;

/* reading: a text, questions with choices */
typedef struct T_ReadingIn {
    unsigned char count;
    unsigned char *answers;
    unsigned char *counts;
    NM_LONG *starts;            /* of the questions in the resource, not used */
    unsigned char *text;
    unsigned char *choices[EX_THEMES];
} T_ReadingIn;

/* T_ExamUDFID.kind */
enum { EX_UDF_CHOICE = 0, EX_UDF_TORF = 1, EX_UDF_FILL = 2 };
/* what the movie puts together: .topicKind for all questions, .themeKind for each one */
enum { EX_UDF_NONE = 0, EX_UDF_TEXT = 1, EX_UDF_PICTURE = 2, EX_UDF_SOUND = 3, EX_UDF_MARKED = 4 };

typedef struct T_ExamUDFID {
    unsigned char kind;
    unsigned char topicKind;
    unsigned char themeKind;
    unsigned char count;
    unsigned char topicCount;
    NM_LONG choiceCount;        /* of all questions */
    unsigned char *answers;     /* a byte for each one; EX_UDF_FILL: the words, each one ends with 0 */
    unsigned char *counts;
    NM_LONG soundType;
    NM_DWORD *topicPos;         /* in the resource */
    NM_DWORD *themePos;
    NM_DWORD *picPos;
    QPixmap *topicPics;
    QPixmap *themePics;
    unsigned char *topicText;
    unsigned char *themeText;
    unsigned char *input;
    FILE *fp;
    NM_DWORD soundOffset;
    NM_DWORD soundLen;
} T_ExamUDFID;

/* The menu of a test's groups, from a resource; the user repeats what is chosen. */
typedef struct T_ExamMenu {
    NM_LONG inited;
    NM_DWORD addr;              /* of the menu's instruction */
    NM_DWORD endAddr;
    NM_LONG group;              /* being done */
    NM_LONG count;
    char *names[EX_GROUPS];
    unsigned short first[EX_GROUPS]; /* question */
    unsigned short counts[EX_GROUPS];
    NM_DWORD *addrs;            /* of all questions */
    NM_LONG sub;                /* the question in the exercise to begin with */
    NM_LONG inGroup;            /* the questions are shown, not the groups */
    NM_LONG running;
    NM_LONG w;
    NM_LONG h;
    NM_LONG rowH;
    NM_LONG rows;
    NM_LONG cols;
    NM_LONG colW;
    NM_LONG colX[6];            /* 4 used */
} T_ExamMenu;

typedef enum {
    RTE_SINGLE = 0,             /* one choice */
    RTE_MULTI = 1,
    RTE_TORF = 2,
    RTE_FILL = 3,
    RTE_NONE = 4
} RTE_EXAMSTYLE;

typedef struct _T_RichTextExamNode {
    RTE_EXAMSTYLE style;
    NM_LONG id;
    NM_LONG hasAnswer;
    unsigned char *answer;
    unsigned char *hint;        /* these two not used */
    unsigned char *explain;
    NM_LONG right;
    unsigned char *input;
    T_RowInfo *row;
    struct _T_RichTextExamNode *next;
} _T_RichTextExamNode;

/* _T_RichTextExam.state */
enum RTE_STATE { RTE_BROWSE = 0, RTE_SELECT = 1, RTE_DONE = 2 };

/* rich text with questions as links in it */
typedef struct _T_RichTextExam {
    unsigned char *src;
    unsigned char *text;        /* without the answers */
    NM_DWORD textLen;
    NM_LONG count;
    NM_LONG running;
    NM_LONG cur;                /* id of the question */
    NM_LONG state;
    NM_LONG sel;
    NM_LONG x;
    NM_LONG y;
    NM_LONG w;
    NM_LONG h;
    NM_LONG midX;
    NM_LONG midY;
    NM_LONG fontH;
    QPainter *dc;
    QPainter *memDC;
    T_RowInfo *first;           /* on the screen */
    T_RowInfo *last;
    T_RowInfo *start;
    T_RowInfo *rows;
    _T_RichTextExamNode *nodes;
    _T_RichTextExamNode *node;  /* the last one read */
} _T_RichTextExam;

/* the test */
typedef struct T_ExamTest {
    unsigned short count;       /* of questions */
    unsigned char flags;        /* 0x80: explain at once */
    unsigned short para;        /* not used */
    unsigned short minutes;     /* 0: no limit */
    NM_TIMER timer;
    NM_TIMER delayTimer;        /* never made */
    NM_LONG index;              /* the current question in T_ExamEnv.results */
    NM_LONG number;             /* the current exercise */
    NM_DWORD startAddr;
    NM_DWORD endAddr;
    unsigned char screen;
    NM_DWORD curAddr;           /* EX_MODE_SCAN: the exercise; else the end's instruction */
    NM_LONG running;            /* the start or the end */
    NM_LONG laidOut;            /* T_ExamEndMenus */
    NM_LONG explained;          /* EX_EE_SetExplainAddr() has been called */
} T_ExamTest;

/* the two menus at the end of a test */
typedef struct T_ExamEndMenus {
    NM_LONG firstSel;
    NM_LONG statusSel;          /* set only */
    NM_LONG questionSel;
    NM_LONG firstX;
    NM_LONG firstY;
    NM_LONG firstW[4];
    NM_LONG questionX;
    NM_LONG questionY;
    NM_LONG questionW[4];       /* 3 used */
    NM_LONG fontH;
} T_ExamEndMenus;

/* what the screens of the exercises need to remember */
typedef struct T_ReadingState {
    NM_LONG rows;               /* of the text */
    NM_LONG choiceRows;
    NM_LONG cur;                /* question */
    unsigned char choosing;     /* the question is shown, not the text */
    NM_LONG textTop;            /* the first row shown */
    NM_LONG topic;              /* the same for the question */
    NM_LONG lens[EX_READING_ROWS];
    NM_LONG starts[EX_READING_ROWS];
    NM_BOOL customs[EX_READING_ROWS];
    NM_LONG shown;
    NM_LONG sel;
    NM_LONG selRow;
} T_ReadingState;

typedef struct T_CorrectionState {
    unsigned char editing;
    NM_LONG cur;
    unsigned char right;
    NM_LONG topic;
    NM_LONG rows;
} T_CorrectionState;

typedef struct T_MchoiceState {
    unsigned char choosing;     /* the choices are shown, not the text */
    NM_LONG cur;                /* gap */
    NM_LONG topic;
    NM_LONG rows;
    NM_LONG sel;
    NM_LONG selRow;
} T_MchoiceState;

/* EX_CHOICE and EX_LISTEN */
typedef struct T_ChoiceState {
    NM_LONG topic;
    NM_LONG rows;
} T_ChoiceState;

typedef struct T_UdfState {
    NM_LONG topicRows;
    NM_LONG themeRows;
    NM_LONG pic;                /* of the topic */
    NM_LONG torFSel;
    NM_LONG cur;                /* question */
    NM_LONG topicTop;
    NM_LONG themeTop;           /* a row, or the first picture shown */
    NM_LONG promptW;
    unsigned char onTheme;      /* the question is shown, not the topic */
    NM_LONG sel;
    NM_LONG trueX;              /* as in T_TorFIn */
    NM_LONG falseX;
    NM_LONG trueW;
    NM_LONG falseW;
    NM_LONG buttonY;
    NM_LONG selectW;
} T_UdfState;

/* all of the library's state; the engine allocates it */
typedef struct T_ExamEnv {
    unsigned char mode;
    unsigned char right;        /* the last answer */
    unsigned char kind;         /* of the exercise that gets the messages */
    NM_DWORD returnAddr;        /* where an explanation goes back to */
    NM_LONG running;
    NM_LONG soundOn;
    NM_LONG redo;               /* the menu is used */
    NM_LONG explaining;
    NM_LONG soundType;
    QPainter *dc;
    QPainter *memDC;
    QFont *logFont;
    FILE *fp;
    _T_RichTextExam richText;
    T_ExamTest test;
    T_ExamEndMenus end;
    T_ReadingState reading;
    T_CorrectionState correction;
    T_MchoiceState mchoice;
    T_ChoiceState choice;
    T_ExamMenu menu;
    T_UdfState udf;
    T_FillBlank *fillBlankIn;
    T_ReadingIn *readingIn;
    T_MchoiceIn *mchoiceIn;
    T_TorFIn *torFIn;
    T_Correction *correctionIn;
    T_ChoiceIn *choiceIn;
    T_ListenIn *listenIn;
    T_ExamUDFID *udfIn;
    T_ExamResult *results[EX_RESULTS];
    QPixmap *background;
} T_ExamEnv;

/* the names of the choices */
static const char EX_LETTERS[26][2] = {
    "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M",
    "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z"
};

/* env, or the function ends */
#define EX_ENV \
    env = EX_GetExamEnvPtr(); \
    if (!env) \
        return CTRL_FAIL;

/* vendor bug: the function ends without a value, nobody uses it */
#if __GNUC__ > 4 || defined(__clang__)
#define EX_NO_RETURN return 0;
#else
#define EX_NO_RETURN
#endif

/* a case of a switch with nothing to do; without a statement gcc drops the case, and the
 * vendor's jump tables have it */
#define EX_IGNORE(x) x = x;

#define EX_FREE(p) \
    if (p) { \
        NM_Free(p); \
        p = 0; \
    }

#define EX_ROW (NM_GetFontHeight(env->memDC) + 2)
#define EX_ROWS (NM_SCREEN_H / EX_ROW)

/* env->memDC with the background */
#define EX_CLEAR \
    NM_SetBrushColor(env->memDC, 0xffffff); \
    NM_FillBox(env->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H); \
    NM_SetBkColor(env->memDC, 0xffffff); \
    NM_SetTextColor(env->memDC, 0); \
    NM_FillBoxWithBitmap(env->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H, env->background);

#define EX_SHOW NM_BitBlt(env->memDC, 0, 0, 0, 0, env->dc, 0, 0, 0);

/* The number of the exercise, "(12)  ", at to, which moves on; for a test that is repeated
 * from the menu. more: a declaration; sub: what format needs besides the number. */
#define EX_PUT_NUMBER(to, type, more, format, sub...) \
    if (env->redo) { \
        type title[EX_TITLE] = { 0 }; \
        NM_LONG len = 0; \
        NM_LONG index = 0; \
        NM_LONG number = 0; \
        more \
        index = env->test.index; \
        number = env->results[index]->number; \
        sprintf((char *)title, format, number + 1 , ##sub); \
        len = strlen((char *)title); \
        memcpy(to, title, len); \
        to += len; \
    }
#define EX_NUMBER(to, type, format) \
    { \
        T_ExamEnv *env = 0; \
        EX_ENV \
        EX_PUT_NUMBER(to, type, , format) \
    }

/* ---- the library's interface ----
 * The instructions, NM_Inst*(), return NM_LONG here and unsigned char where the engine
 * calls them. */
extern "C" {
NM_DWORD NM_GetNepExamEnvSize();
NM_LONG NM_ConstructExam();
NM_LONG NM_DestructExam();
NM_LONG NM_OnMsg_Exam(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
/* addr has been reached; not 0: the movie goes on elsewhere */
NM_LONG NM_Leap_Addr(NM_DWORD addr);
}

/* ---- explain.cpp ---- */
void EX_OnDelayTimer(void *arg);
NM_LONG EX_Delay_Command(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG EX_Delay(NM_DWORD ms);
NM_LONG EX_TrueExplainEnd();
NM_LONG EX_TrueExplainStart(NM_DWORD addr);
NM_LONG EX_FindExplain();
NM_LONG EX_FalseEcho(NM_DWORD addr);
NM_LONG EX_TrueEcho(NM_DWORD addr);

/* ---- exam.cpp ---- */
NM_LONG EX_PeekAndGetOtherMsg();
NM_LONG EX_DrawSelectText(QPainter *dc, unsigned char count, NM_LONG sel);
T_ExamEnv *EX_GetExamEnvPtr();
NM_LONG EX_MouseEvent(T_MSG *msg, NM_LONG topic, NM_LONG row, unsigned char count, NM_LONG *sel);
NM_LONG EX_OnMouseClickSelectText(QPainter *dc, unsigned char count, NM_LONG *sel);
NM_LONG EX_OnMouse(T_MSG *msg);
void EX_Prompt();
NM_LONG EX_Exam_Empty();
void EX_SetLeapEnd();
NM_LONG EX_FindCurExamIndex(NM_DWORD addr, NM_LONG *index);
void EX_GetCurExamRange(NM_LONG *first, NM_LONG *count, NM_LONG *group);
NM_LONG EX_Leap_Addr(NM_DWORD addr);
NM_LONG EX_OnMsgExam(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG EX_DestructExam();
NM_LONG EX_ConstructExam();

/* ---- text.cpp ---- */
NM_LONG EX_ER_TypeSet(QPainter *dc, NM_LONG width, unsigned char *text, NM_LONG *lens, NM_LONG
                      *starts, NM_BOOL *customs, NM_LONG *rows);
void EX_Reverse(QPainter *dc, NM_DWORD x, NM_DWORD y, NM_DWORD w, NM_DWORD h);
NM_LONG EX_TypeSetEx(QPainter *dc, NM_LONG width, unsigned char *text, NM_LONG len, NM_LONG *fit,
                     NM_LONG *holeX, NM_LONG *hole, NM_BOOL *custom);
NM_LONG EX_DrawText(QPainter *dc, const unsigned char *text, NM_LONG len, NM_RECT *r, NM_DWORD
                    flags);
NM_LONG EX_ExamTextOutEx(QPainter *dc, NM_LONG x, NM_LONG y, NM_LONG w, NM_LONG h, unsigned char
                         *text, NM_LONG topic, NM_LONG *rows, NM_LONG *start);
NM_LONG EX_ExamTextOut(QPainter *dc, NM_LONG x, NM_LONG y, NM_LONG w, NM_LONG h, unsigned char
                       *text, NM_LONG topic, NM_LONG *rows, NM_LONG *start, NM_LONG *selRow);

/* ---- choice.cpp ---- */
NM_LONG EX_EH_OnKeyOK();
NM_LONG EX_DestroyChoice();
NM_LONG EX_GetChoiceRes(NM_DWORD id, T_ChoiceIn *in);
NM_LONG EX_DrawExamChoice(NM_LONG topic, T_ChoiceIn *in);
NM_LONG EX_EH_DoMouse(T_MSG *msg);
NM_LONG EX_EH_OnKeyDown();
NM_LONG EX_EH_OnKeyUp();
NM_LONG EX_OnMsgExamChoice(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG EX_ExamChoice(NM_DWORD id);

/* ---- fillblank.cpp ---- */
NM_LONG EX_Edit_DoCancel();
NM_LONG EX_DeleteEdit();
NM_LONG EX_FB_OnKeyNo();
NM_LONG EX_CreateEdit(NM_LONG x, NM_LONG y, NM_LONG w, NM_LONG h);
NM_LONG EX_FB_DisplayTheme(QPainter *dc, NM_LONG x, NM_LONG y, NM_LONG right, NM_LONG bottom,
                           unsigned char *text);
NM_LONG EX_DestroyFB();
NM_LONG EX_DrawFillBlank(T_FillBlank *in, NM_LONG topic);
NM_LONG EX_FB_OnKeyDown();
NM_LONG EX_FB_OnKeyUp();
NM_LONG EX_OnMsgExamFillBlank(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG EX_FB_OnKeyOK();
NM_LONG EX_GetFillBlankRes(NM_DWORD id, T_FillBlank *in);
NM_LONG EX_ExamFillBlank(NM_DWORD id);

/* ---- torf.cpp ---- */
NM_LONG EX_ET_OnKeyLeft();
NM_LONG EX_ET_OnKeyRight();
NM_LONG EX_ET_OnKeyOK();
NM_LONG EX_InitTorF();
NM_LONG EX_DrawExamTorF(NM_LONG topic);
NM_LONG EX_ET_OnKeyDown();
NM_LONG EX_ET_OnKeyUp();
NM_LONG EX_OnMsgExamTorF(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG EX_ET_DoMouse(T_MSG *msg);
NM_LONG EX_DestroyTorF();
NM_LONG EX_GetTorFRes(NM_DWORD id, T_TorFIn *in);
NM_LONG EX_ExamTorF(NM_DWORD id);

/* ---- listen.cpp ---- */
void EX_DestroySound();
NM_LONG EX_EL_OnKeyOK();
NM_LONG EX_PlaySound(NM_LONG type, NM_DWORD offset, NM_DWORD len);
NM_LONG EX_DrawExamListen(T_ListenIn *in, NM_LONG topic);
NM_LONG EX_EL_OnKeyDown();
NM_LONG EX_EL_OnKeyUp();
NM_LONG EX_OnMsgExamListen(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG EX_ParseSel(unsigned char *from, unsigned char *to);
NM_LONG EX_DestroyListen();
NM_LONG EX_GetListenRes(NM_DWORD id, T_ListenIn *in);
NM_LONG EX_ExamListen(NM_DWORD id, NM_LONG soundType);

/* ---- mchoice.cpp ---- */
void EX_EM_CountCurPage();
NM_LONG EX_DestroyMchoice();
NM_LONG EX_EM_DisplaySel(QPainter *dc, NM_LONG x, NM_LONG y, NM_LONG w, NM_LONG h, unsigned char
                         *choices, NM_LONG count, NM_LONG topic, NM_LONG *last, NM_LONG *shown);
NM_LONG EX_GetMchoiceRes(NM_DWORD id, T_MchoiceIn *in);
NM_LONG EX_EM_DisplayTheme(QPainter *dc, NM_LONG x, NM_LONG y, NM_LONG right, NM_LONG bottom,
                           T_MchoiceIn *in, NM_LONG cur);
NM_LONG EX_DrawExamMchoice(NM_LONG topic);
NM_LONG EX_EM_DoHadExam();
NM_LONG EX_EM_OnKeyLeft();
NM_LONG EX_EM_OnKeyRight();
NM_LONG EX_EM_OnKeyUp();
NM_LONG EX_EM_OnKeyDown();
NM_LONG EX_EM_OnKeyOK();
NM_LONG EX_EM_DoMouse(T_MSG *msg);
NM_LONG EX_OnMsgExamMchoice(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG EX_EM_InitDisplayTheme(QPainter *dc, T_MchoiceIn *in);
NM_LONG EX_EM_OnKeyNO();
NM_LONG EX_ExamMchoice(NM_DWORD id);

/* ---- reading.cpp ---- */
NM_LONG EX_DestroyRead();
NM_LONG EX_ER_TextOut(QPainter *dc, NM_LONG x, NM_LONG y, unsigned char *text, NM_LONG *lens,
                      NM_LONG *starts, NM_BOOL *customs, NM_LONG from, NM_LONG rows);
NM_LONG EX_DrawExamReading(NM_LONG choosing, NM_LONG topic, T_ReadingIn *in);
NM_LONG EX_ER_DoMouse(T_MSG *msg);
NM_LONG EX_ER_OnKeyLeft();
NM_LONG EX_ER_OnKeyRight();
NM_LONG EX_ER_OnKeyUp();
NM_LONG EX_ER_OnKeyDown();
NM_LONG EX_ER_DoHadExam();
NM_LONG EX_ER_OnKeyOK();
NM_LONG EX_OnMsgExamReading(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG EX_GetReadingRes(T_ReadingIn *in, NM_DWORD id);
NM_LONG EX_ER_OnKeyNO();
NM_LONG EX_ExamReading(NM_DWORD id);

/* ---- correction.cpp ---- */
NM_LONG EX_EC_AnalyseTheme(unsigned char *text, unsigned short len, NM_LONG n, unsigned short *from,
                           unsigned short *to);
NM_LONG EX_MulEdit_DoCancel();
NM_LONG EX_DestroyCorrection();
NM_LONG EX_EC_SetModiTheme(QWidget *edit, unsigned char *theme, unsigned short len, unsigned short
                           from, unsigned short to);
NM_LONG EX_EC_DisplayTheme(QPainter *dc, NM_LONG x, NM_LONG y, NM_LONG right, NM_LONG bottom,
                           T_Correction *in, NM_LONG cur, NM_LONG *start);
NM_LONG EX_GetCnRes(NM_DWORD id, T_Correction *in);
NM_LONG EX_DrawExamCorrection(NM_LONG topic);
NM_LONG EX_OnMsgExamCorrection(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG EX_EC_InitDisplayTheme(QPainter *dc, T_Correction *in);
NM_LONG EX_EC_OnKeyNo();
NM_LONG EX_Cn_DeleteEdit();
NM_LONG EX_Cn_CreateEdit(unsigned char *text);
NM_LONG EX_EC_OnKeyOK();
NM_LONG EX_ExamCorrection(NM_DWORD id);

/* ---- udf.cpp ---- */
NM_LONG EX_EU_PasreText(unsigned char *text, NM_LONG n, NM_LONG *start);
NM_LONG EX_DeleteUdfEdit();
NM_LONG EX_CreateUdfEdit();
void EX_EU_DestroyWindow();
NM_LONG EX_DestoryUDF();
NM_LONG EX_GetUDFRes(unsigned char kind, unsigned char topicKind, unsigned char themeKind, NM_DWORD
                     id, T_ExamUDFID *in);
NM_LONG EX_EU_InitTorF();
NM_LONG EX_EU_DrawTheme(NM_LONG topic);
NM_LONG EX_EU_DrawTopic(NM_LONG topic);
NM_LONG EX_DrawExamUDF(unsigned char kind, unsigned char onTheme, NM_LONG topic);
NM_LONG EX_EU_KeyNO();
NM_LONG EX_EU_DoHadExam();
NM_LONG EX_EU_KeyOK();
NM_LONG EX_EU_OnKeyLeft();
NM_LONG EX_EU_OnKeyRight();
NM_LONG EX_EU_OnKeyUp();
NM_LONG EX_EU_OnKeyDown();
NM_LONG EX_OnMsgExamUDF(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG EX_EU_DrawScreen(unsigned char kind);
NM_LONG EX_ExamUDF(unsigned char kind, unsigned char topicKind, unsigned char themeKind, NM_DWORD
                   id);

/* ---- examstart.cpp ---- */
NM_LONG EX_OnMsgExamStart(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG EX_DestroyExamEnv();
NM_LONG EX_CreateExamEnv();
void EX_OnExamTimer(void *arg);
void EX_CreateTimer();
NM_LONG EX_DrawExamStart();
NM_LONG EX_ExamStart(unsigned char *para);

/* ---- examend.cpp ---- */
void EX_EE_SetExplainAddr();
NM_LONG EX_EE_OVEREXAM();
NM_LONG EX_EE_SeeAnswer();
NM_LONG EX_EE_DrawNoExplain();
NM_LONG EX_EE_SeeExplain();
NM_LONG EX_EE_ChangeError();
NM_LONG EX_InitExamEnd();
NM_LONG EX_EE_DrawStatScreen();
NM_LONG EX_EE_DrawThreeScreen(NM_LONG sel);
NM_LONG EX_EE_OnMsgThree(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG EX_EE_DrawMenuScreen();
NM_LONG EX_EE_OnMsgMenu(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG EX_EE_DrawFirstScreen(NM_LONG sel);
NM_LONG EX_EE_DrawTwoScreen();
NM_LONG EX_EE_OnMsgTwo(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG EX_EE_OnMsgFirst(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG EX_EE_OnMsg(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG EX_EE_OnKeyNO();
NM_LONG EX_EE_OnKeyOK();
NM_LONG EX_EE_OnMouseClick(NM_BOOL *done);
NM_LONG EX_ExamEnd(unsigned char *para);

/* ---- exammenu.cpp ---- */
NM_LONG EX_DrawExam(T_ExamMenu *menu, QPainter *dc);
NM_LONG EX_DrawMenu(T_ExamMenu *menu, QPainter *dc);
NM_LONG EX_InitExamMenu(T_ExamMenu *menu);
NM_LONG EX_DrawScreen(T_ExamMenu *menu);
NM_LONG EX_OnKeyNo(T_ExamMenu *menu);
NM_LONG EX_OnKeyOk(T_ExamMenu *menu);
NM_LONG EX_OnMouseClick(T_ExamMenu *menu, NM_BOOL *done);
NM_LONG EX_OnKeyRight(T_ExamMenu *menu);
NM_LONG EX_OnKeyLeft(T_ExamMenu *menu);
NM_LONG EX_OnKeyDown(T_ExamMenu *menu);
NM_LONG EX_OnKeyUp(T_ExamMenu *menu);
NM_LONG EX_DestroyExamMenu(T_ExamMenu *menu);
NM_LONG EX_InstModiFalse(unsigned char *para);
NM_LONG EX_InitExamList(T_ExamMenu *menu);
NM_LONG EX_ReadNepFile(FILE *fp, NM_DWORD offset, unsigned char *buf, NM_DWORD len);
NM_LONG EX_CreateExamMenu(T_ExamMenu *menu, unsigned char *para);
NM_LONG EX_OnMsgMenu(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG EX_ExamMenu(unsigned char *para);

/* ---- richtext.cpp ---- */
NM_LONG RTE_Init(_T_RichTextExam *exam);
NM_LONG RTE_InitExamNode(_T_RichTextExamNode *node, T_RowInfo *row);
NM_LONG RTE_GetCurFoucsHeight(_T_RichTextExam *exam, T_RowInfo *row);
NM_LONG RTE_GetCurFoucsWidth(T_RowInfo *row);
_T_RichTextExamNode *RTE_SearchExamNode(_T_RichTextExamNode *node, NM_LONG id);
T_RowInfo *RTE_SearchRowInfo(T_RowInfo *first, T_RowInfo *last, NM_LONG id);
T_RowInfo *RTE_SearchPage(T_RowInfo *row, NM_LONG id);
RTE_EXAMSTYLE RTE_ExamStyle(_T_RichTextExam *exam);
NM_LONG RTE_HadDoMchoice(_T_RichTextExam *exam);
NM_LONG RTE_HadDoFB(_T_RichTextExam *exam);
NM_LONG RTE_HadDoTorF(_T_RichTextExam *exam);
NM_LONG RTE_HadDoChoice(_T_RichTextExam *exam);
NM_LONG RTE_HadDoExam(_T_RichTextExam *exam);
NM_LONG RTE_FreeExamNode(_T_RichTextExamNode *node);
NM_LONG RTE_Destroy(_T_RichTextExam *exam);
NM_LONG RTE_DrawHadDoScreen(_T_RichTextExam *exam, _T_RichTextExamNode *node, T_RowInfo *row,
                            RTE_EXAMSTYLE style);
NM_LONG RTE_DrawAllHadDoExam(_T_RichTextExam *exam);
NM_LONG RTE_DrawSelPopScreen(_T_RichTextExam *exam, RTE_EXAMSTYLE style);
NM_LONG RTE_DrawHadDoFoucs(_T_RichTextExam *exam, T_RowInfo *row, RTE_EXAMSTYLE style);
NM_LONG RTE_DrawFoucs(_T_RichTextExam *exam, T_RowInfo *row, RTE_EXAMSTYLE style);
NM_LONG RTE_DrawPopScreen(_T_RichTextExam *exam);
NM_LONG RTE_DrawPage(_T_RichTextExam *exam);
NM_LONG RTE_BackPage(_T_RichTextExam *exam);
NM_LONG RTE_FrowardPage(_T_RichTextExam *exam);
NM_LONG RTE_BackLine(_T_RichTextExam *exam);
NM_LONG RTE_FrowardLine(_T_RichTextExam *exam);
NM_LONG RTE_OnUp(_T_RichTextExam *exam);
NM_LONG RTE_OnDown(_T_RichTextExam *exam);
NM_LONG RTE_OnRight(_T_RichTextExam *exam);
NM_LONG RTE_OnLeft(_T_RichTextExam *exam);
NM_LONG RTE_OnNo(_T_RichTextExam *exam);
NM_LONG RTE_OnOk(_T_RichTextExam *exam);
NM_LONG RTE_OnMsg(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG RTE_InitDraw(_T_RichTextExam *exam);
NM_LONG RTE_Draw(_T_RichTextExam *exam);
NM_LONG RTE_Create(unsigned char *para, _T_RichTextExam *exam);
NM_LONG RichTextExam(unsigned char *para);

#endif
