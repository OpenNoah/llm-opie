/*
 * studywords.h: libNepStudyWords, learning words with a movie: five games that take their
 * words from the movie or from the word lists of the dictionaries, and writing drawn stroke
 * by stroke (BBS).
 *
 *   QLookWords    words flash up, then have to be found among others
 *   ListenWords   a word is spoken, one of four eggs has its meaning
 *   PokeWords     pairs of cards, word and meaning
 *   StarsWar      a word has to be typed before its meaning reaches the left side
 *   WordLine      lines between words and meanings
 *
 * Names of functions and of global variables, CS_NODE_STRUCT, E_WordsStings, tempEntry,
 * tagAnimateFrame, tagWordList_ and T_HandWriteStruct from the library, the others ours.
 */
#ifndef STUDYWORDS_H
#define STUDYWORDS_H

#include <qobject.h>
#include <qstring.h>
#include <qtextcodec.h>
#include <qfont.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qwidget.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "../libnflash_ctrl/ctrl.h"
#include "../libGetRandomWordListEngine/getrandomwords.h"
#include "../libspeakword/speakword.h"

/* T_StudyWordEnv.game */
enum {
    SW_GAME_QLOOK = 1,
    SW_GAME_LISTEN = 2,
    SW_GAME_POKE = 3,
    SW_GAME_STARSWAR = 4,
    SW_GAME_WORDLINE = 5
};

/* T_StudyWordEnv.state */
enum {
    SW_STATE_LOAD = 109,
    SW_STATE_SETTING = 110,     /* the settings of a game */
    SW_STATE_PROMPT = 111,
    SW_STATE_SHOW = 112,        /* QLookWords: the words flash up */
    SW_STATE_PLAY = 113,
    SW_STATE_ANSWER = 114,      /* ListenWords: the word and its meaning */
    SW_STATE_FINISH = 115,      /* the animation at the end */
    SW_STATE_BROWSE = 116,      /* PokeWords: the cards are shown one by one */
    SW_STATE_FINISHED = 117,
    SW_STATE_DICT = 118         /* the choice of dictionary and unit */
};

/* messages from the timers, and SW_MSG_2153 while something is being written */
enum {
    SW_MSG_BROWSE = 2148,
    SW_MSG_COUNT = 2149,
    SW_MSG_ANIMATE = 2150,
    SW_MSG_STARS = 2151,
    SW_MSG_PROMPT = 2152,
    SW_MSG_2153 = 2153,
    SW_MSG_2155 = 2155
};

/* the texts of the settings, NM_JudgeSettingWord(); up to SW_POSTGRADUATE a dictionary each */
typedef enum {
    SW_EASY, SW_MIDDLE, SW_HARD,
    SW_PICTURE_1, SW_PICTURE_2, SW_PICTURE_3, SW_PICTURE_4, SW_PICTURE_5,
    SW_STYLE_1, SW_STYLE_2, SW_STYLE_3, SW_STYLE_4, SW_STYLE_5,
    SW_PRIMARY_F_G1, SW_PRIMARY_S_G1, SW_PRIMARY_F_G2, SW_PRIMARY_S_G2, SW_PRIMARY_F_G3,
    SW_PRIMARY_S_G3, SW_PRIMARY_F_G4, SW_PRIMARY_S_G4, SW_PRIMARY_F_G5, SW_PRIMARY_S_G5,
    SW_PRIMARY_F_G6, SW_PRIMARY_S_G6,
    SW_JUNIOR_F_G1, SW_JUNIOR_S_G1, SW_JUNIOR_F_G2, SW_JUNIOR_S_G2, SW_JUNIOR_F_G3, SW_JUNIOR_S_G3,
    SW_HIGH_F_G1, SW_HIGH_S_G1, SW_HIGH_F_G2, SW_HIGH_S_G2, SW_HIGH_F_G3, SW_HIGH_S_G3,
    SW_CET4, SW_CET6, SW_TOEFL, SW_GRE, SW_GMAT, SW_IELTS, SW_POSTGRADUATE
} E_WordsStings;

/* a choice of a setting; a ring */
typedef struct CS_NODE_STRUCT {
    struct CS_NODE_STRUCT *prev;
    struct CS_NODE_STRUCT *next;
    NM_LONG id;
    E_WordsStings word;
    unsigned short value;
} CS_NODE_STRUCT;

/* The words to learn, a list: the first one is only the number of nodes, then word and
 * meaning in turn (QLookWords: words only). */
typedef struct T_WordNode {
    char *text;
    struct T_WordNode *next;
    unsigned short index;
} T_WordNode;

/* a picture of an animation; a ring */
struct tagAnimateFrame {
    QPixmap pic;
    tagAnimateFrame *next;
};

/* an egg or a card */
typedef struct T_Card {
    unsigned char *text;
    NM_BOOL open;
    NM_BOOL done;
} T_Card;

typedef struct T_LookWord {
    unsigned char text[68];
    NM_BOOL marked;
} T_LookWord;

typedef struct T_Setting {
    unsigned short level;       /* 1 to 3 */
    unsigned short back;        /* the picture behind, 0 to 4 */
    unsigned short style;       /* 301 to 305 */
} T_Setting;

typedef struct T_ListenWords {
    T_Card *cards;              /* the word, its meaning and three others */
    unsigned short order[4];
    unsigned short sel;
    NM_BOOL hit;                /* the right egg has been smashed */
    NM_BOOL missed;             /* a wrong one */
    QPainter *memDC;
    QPainter *dc;
    NM_BOOL noVoice;
} T_ListenWords;

typedef struct T_QLookWords {
    T_LookWord *words;          /* those shown, then as many others */
    unsigned short sel;
    unsigned short order[6];
    QPainter *memDC;
    QPainter *dc;
} T_QLookWords;

typedef struct T_PokeWords {
    T_Card *cards;              /* the words, then the meanings */
    unsigned short order[12];
    unsigned short count;       /* of cards */
    unsigned short sel;
    unsigned short pairs;       /* found */
    unsigned short time;        /* left, in seconds */
    unsigned short losses;
    unsigned short browse;      /* cards shown so far */
    NM_TIMER countTimer;
    NM_TIMER browseTimer;
    NM_TIMER promptTimer;
    NM_BOOL prompting;
    NM_BOOL counting;           /* the timer redraws the screen: no key may */
    NM_BOOL selecting;          /* the other way round */
    QPainter *memDC;
    QPainter *dc;
} T_PokeWords;

typedef struct T_StudyWordEnv {
    T_WordNode *words;
    T_WordNode *cur;            /* the first one not used yet */
    CS_NODE_STRUCT *level;      /* the settings, the current one of each ring */
    CS_NODE_STRUCT *back;
    CS_NODE_STRUCT *style;
    CS_NODE_STRUCT *dict;
    unsigned short state;
    unsigned short left;        /* words */
    unsigned short total;
    unsigned short done;
    unsigned short right;
    unsigned short wrong;
    QFont *font;
    NM_BOOL last;               /* no more words */
    NM_BOOL quit;
    unsigned short settingSel;
    unsigned short dictSel;
    NM_BOOL stopAnimate;
    tagAnimateFrame *animate;
    tagAnimateFrame *frame;
    NM_LONG rounds;             /* of the animation */
    NM_TIMER animateTimer;
    NM_LONG reserved1;
    QPixmap *titlePic;
    QPixmap *reserved2;
    QPixmap *closePic;
    QPixmap *leftPic;
    QPixmap *rightPic;
    QPixmap *buttonPic;
    QPixmap *settingPic;
    QPixmap *helpPic;
    CS_NODE_STRUCT items[44];
    NM_LONG game;
    T_Setting setting;
    NM_BOOL settingFirst;       /* these two are set, nothing depends on them */
    NM_BOOL dictFirst;
    NM_BOOL paused;             /* nor on this one */
    NM_TASK task;
    NM_LONG byMenu;             /* not by a movie: the words are from a dictionary */
    unsigned short groups;      /* units of the dictionary */
    unsigned short group;
    unsigned short lastGroup;   /* words in the last one */
    T_ListenWords listen;
    T_QLookWords look;
    T_PokeWords poke;
} T_StudyWordEnv;

/* ---- writing ---- */
/* The marks of a movie, NM_InstBBSTag(): their addresses, 3 bytes each. */
typedef struct T_BBSTags {
    unsigned char *addrs;
    NM_DWORD len;
    unsigned short cur;
    unsigned short count;
    unsigned short time;        /* the last one's, in 100 ms */
    NM_DWORD start;             /* times in ms */
    NM_DWORD paused;            /* in all */
} T_BBSTags;

typedef struct T_BBSEnv {
    NM_SEMAPHORE sem;           /* released by the timer */
    T_BBSTags *tags;
    QPainter *dc;
    QPainter *memDC;
    NM_BOOL leap;               /* the movie goes on elsewhere */
    NM_BOOL stop;
    NM_BOOL busy;
    NM_BOOL running;
} T_BBSEnv;

typedef struct T_HandWriteStruct {
    QRgb color;
    unsigned char lineWidth;
    unsigned short x;
    unsigned short y;
    NM_DWORD len;
    unsigned char *data;        /* a step each: high 5 bits time, low 3 direction */
} T_HandWriteStruct;

/* ---- StarsWar, WordLine ---- */
typedef struct tagWordList_ {
    char word[256];
    char mean[2969];
    union {
        struct tagWordList_ *next;
        NM_LONG width;          /* StarsWar: of the meaning on the screen, 0: shot down */
        NM_LONG id;             /* WordLine */
    };
} tagWordList_;

/* a ring */
typedef struct T_QueueItem {
    tagWordList_ *word;
    struct T_QueueItem *next;
} T_QueueItem;

typedef struct T_StarFormation {
    T_QueueItem *top;
    T_QueueItem *mid;
    T_QueueItem *bot;
} T_StarFormation;

typedef struct T_Missile {
    NM_LONG x;
    NM_LONG y;
    NM_LONG w;
    NM_LONG h;
    NM_LONG out;                /* it has left the screen */
    T_StarFormation *formation;
    NM_RECT rc;
} T_Missile;

typedef struct T_WordAndGroup {
    NM_LONG lib;
    NM_LONG beginChar;
    NM_LONG group;
} T_WordAndGroup;

typedef struct T_Difficulty {
    NM_LONG level;
    NM_LONG back;
} T_Difficulty;

typedef struct NM_POINT {
    NM_LONG x;
    NM_LONG y;
} NM_POINT;

/* a word of a dictionary */
struct tempEntry {
    char word[256];
    char phonetic[256];
    char mean[2969];
};

#define SW_FREE(p) \
    if (p) { \
        NM_Free(p); \
        p = 0; \
    }

#define SW_DELETE(p) \
    if (p) { \
        delete p; \
        p = 0; \
    }

extern "C" {
/* the other libraries */
int FJXX_DictInit(const char *file);
int FJXX_DictFinal();
int znbdc_GetFenzuCountIndex(int dict, unsigned short *last);
int GetEntryByGradTeamIndex(void *group, NM_LONG index, void *entry);
int InitMp3();
int DestroyMp3();
int StopMp3();
int IsMp3OnIdle();
int PauseMp3Play();
int ContinueMp3Play();
int mp3_set_volume(int volume);
int PlayMP3_Buf(unsigned char *data, unsigned int len, int start, int end, unsigned char key);

extern QPainter *g_StarsWarhdc;
extern QPainter *pStarsWarMemDC;
extern QPainter *g_WordLinehdc;
extern QPainter *pWordMatchMemDC;
extern QPixmap *pMissilePic;
extern QPixmap *pBarrierPic;
extern QPixmap *pBackGroudPic;
extern QPixmap *pImeBkPic;
extern QPixmap *pImeClkBkPic;
extern NM_TIMER hStarsWar;
extern NM_TIMER hPrompt;
extern NM_BOOL bStarsWarFirstEntry;
extern tagWordList_ *ptHeadWordList;
extern tagWordList_ tDispUnit[5];
extern char acInputWords[258];
extern char acInputPromp[2];
extern unsigned short uiPrompState;
extern NM_LONG iImeCurStation;
extern NM_BOOL bTopStart;
extern NM_BOOL bMidStart;
extern NM_BOOL bBotStart;
extern T_QueueItem *g_ptQueueHeadPtr;
extern T_QueueItem *g_ptQueueTailPtr;
extern T_StarFormation g_tStarFormation;
}

/* ---- inst.cpp ---- */
NM_DWORD NM_GetStudyWordsEnvSize();
NM_DWORD NM_GetBBSEnvSize();
NM_LONG NM_InstStudyWords(unsigned char *para);
NM_LONG NM_InstRichTextBBS(unsigned char *para);
NM_LONG NM_InstHandWriting100(unsigned char *para);
int NM_IsInBBS();
NM_TASK NM_GetGamesTask();
NM_LONG NM_InstQlookWords(unsigned char *para);
NM_LONG NM_InstGalxysWords(unsigned char *para);
NM_LONG NM_InstPokeWords(unsigned char *para);
NM_LONG NM_GameWords(void *arg);
NM_LONG NM_InstListenWords(unsigned char *para);
NM_LONG NM_InstLinkWords(unsigned char *para);
NM_LONG NM_OnMsg_StudyWord(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG NM_OnMsg_BBS(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG NM_InstHandWriting(unsigned char *para);
void NM_InstBBS_Num(unsigned char *para);
void NM_InstBBSTag(unsigned char *para);
void NM_InstBBS_End(unsigned char *para);
void NM_InstBBS_Start(unsigned char *para);

/* ---- bbs.cpp ---- */
void BBSQUIICKFOWORD();
void BBSQUIICKBACK();
void NM_BBSTimerProc(void *arg);
NM_LONG InstBBSEnd();
void BBSNoKeyDown();
void BBSStopKeyDown();
NM_LONG BBSMainProc(QWidget *hwnd, int message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG InstBBSStart(unsigned char *para);
NM_DWORD BBSGetTickCount();
void BBSDrawLine(T_HandWriteStruct *write);
NM_LONG InstHandWriting(unsigned char *para);
NM_LONG InstBBSNum(unsigned char *para);
NM_LONG InstBBSTag(unsigned char *para);

/* ---- listenwords.cpp ---- */
void SWListenWordsplayAnimateLButtonDown(QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam);
void SWListenWordsFreeWordsNodes();
void SWListenWordsNoKeyDown();
void SWListenWordsStopKeyDown();
void SWListenWordsShowFinishPic(QWidget *hwnd);
void SWListenWordsShowRightAnswer();
void SWListenWordsShowAllWords();
void SWListenWordsLeftKeyDown();
void SWListenWordsRightKeyDown();
void SWListenWordsSetWordsList();
void SWListenWordsRightAnwserKeyDown(QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam);
void SWListenWordsShowNext(QWidget *hwnd);
void SWListenWordsOkKeyorSoftKey1Down(QWidget *hwnd);
void SWListenWordsShowSeting(QPainter *dc);
void SWListenWordsSettingSoftKey1KeyDown();
void SWListenWordsSettingDownKeyDown();
void SWListenWordsSettingUpKeyDown();
void SWListenWordsSettingRightKeyDown();
void SWListenWordsSettingLeftKeyDown();
void SWListenWordsSettingLButtonDown(NM_WPARAM wParam, NM_LPARAM lParam);
void SWListenWordsKyeNoDown();
void SWListenWordsAnswerLButtonDown(QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG SWListenWordsMainProc(QWidget *hwnd, int message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG StudyWordListenWords(unsigned char *para);
NM_LONG GameListenWords();

/* ---- pokewords.cpp ---- */
void SWPokeWordsOnPromptTimer(void *arg);
void SWPokeWordsSetWordsNodesState();
void SWPokeWordsInitData();
void SWPokeWordsPlayKeyDown();
void SWPokeWordsPauseKeyDown();
NM_LONG SWPokeWordsShowPrompt(NM_BOOL good);
void SWPokeWordsDrawFinishPic(QWidget *hwnd, unsigned short right, unsigned short total);
void SWPokeWordsShowFinishPic(QWidget *hwnd);
void SWPokeWordsFreeWordsNodes();
void SWPokeWordsNoKeyDown();
void SWPokeWordsStopKeyDown();
void SWPokeWordsShowAllWords(QWidget *hwnd);
void SWPokeWordsOkKeyorSoftKey1Down(QWidget *hwnd);
void SWPokeWordsRightKeyDown(QWidget *hwnd);
void SWPokeWordsLeftKeyDown(QWidget *hwnd);
void SWPokeWordsDownKeyDown(QWidget *hwnd);
void SWPokeWordsUpKeyDown(QWidget *hwnd);
void SWPokeWordJudge(QWidget *hwnd, unsigned short first, unsigned short second);
void SWPokeWordsBrowseTimer(QWidget *hwnd);
void SWPokeWordsBrowseWords(QWidget *hwnd, QPainter *dc);
void SWPokeWordsTimeLoss(QWidget *hwnd);
void SWPokeWordsTimeCount(QWidget *hwnd);
void SWPokeWordsOnAnimateTimer(void *arg);
void SWPokeWordsOnCountTimer(void *arg);
void SWPokeWordsOnBrowserTimer(void *arg);
void SWPokeWordsSetWordsList();
NM_LONG SWPokeWordsDisplayAnimate(QWidget *hwnd);
void SWPokeWordsShowSeting(QPainter *dc);
void SWPokeWordsSettingSoftKey1KeyDown(QWidget *hwnd);
void SWPokeWordsSettingDownKeyDown();
void SWPokeWordsSettingUpKeyDown();
void SWPokeWordsSettingRightKeyDown();
void SWPokeWordsSettingLeftKeyDown();
void SWPokeWordSettingLButtonDown(QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam);
void SWPokeWordsKyeNoDown();
void SWPokeWordsPrompLButtonDown(QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam);
void SWPokeWordsAnswerLButtonDown(QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG SWPokeWordsMainProc(QWidget *hwnd, int message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG StudyWordPokeWords(unsigned char *para);
NM_LONG GamePokeWords();

/* ---- qlookwords.cpp ---- */
void SWQLookWordsplayAnimateLButtonDown(QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam);
void SWQLookWordsInitData();
void SWQLookWordsNoKeyDown();
void SWQLookWordsStopKeyDown();
void SWQLookWordsShowFinishPic(QPainter *dc);
void SWQLookWordsShowAllWords();
void SWQLookWordRightKeyDown();
void SWQLookWordDownKeyDown();
void SWQLookWordUpKeyDown();
void SWQLookWordsGetWordPositon(unsigned short w, unsigned short h, unsigned short top,
    unsigned short *x, unsigned short *y);
void SWQLookWordsRandomShowTestWords(QPainter *dc, unsigned char *word, unsigned short bottom,
    unsigned short top);
void SWQLookWordsShowTestWords(QPainter *dc);
void SWQLookWordsSetWordsList();
void SWQLookWordsShowPromptPic(QPainter *dc);
void SWQLookWordsShowPrompt(QPainter *dc);
void SWQLookWordsOkKeyorSoftKey1Down();
void SWQLookWordsShowSeting(QPainter *dc);
void SWQLookWordsSettingSoftKey1KeyDown();
void SWQLookWordsSettingDownKeyDown();
void SWQLookWordsSettingUpKeyDown();
void SWQLookWordsSettingRightKeyDown();
void SWQLookWordsSettingLeftKeyDown();
void SWQLookWordSettingLButtonDown(NM_WPARAM wParam, NM_LPARAM lParam);
void SWQLookWordsKyeNoDown();
void SWQLookWordAnswerLButtonDown(NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG SWQLookWordsMainProc(QWidget *hwnd, int message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG StudyWordQLookWords(unsigned char *para);
NM_LONG GameQLookWords();

/* ---- games.cpp ---- */
void CSC_Place_On_List(CS_NODE_STRUCT **list, CS_NODE_STRUCT *node);
void SWGetStyle(unsigned short *style);
void SWGetHardLevel(unsigned short *level);
void SWUnloadPicture();
void SWGetDictDataPath(char *dict, char *index, char *grade, char *memory);
void SWInitSelectItem();
void GamesHelpLButtonDown(NM_LPARAM lParam);
void GamesFilterWord(char *word);
NM_LONG DispatchWordContent(tempEntry *to, unsigned char *from);
void GamesShowGameTitle(QPainter *dc);
void NM_JudgeSettingWord(E_WordsStings id, unsigned char *text);
void GamesShowDictSel(QPainter *memDC, QPainter *dc);
void GamesDictSelectDownKeyDown(QPainter *memDC, QPainter *dc);
void GamesDictSelectUpKeyDown(QPainter *memDC, QPainter *dc);
void GamesShowGameTitleCount(QPainter *dc);
void SWPutMessage(QWidget *hwnd, int message, NM_WPARAM wParam, NM_LPARAM lParam);
void SWOnAnimateTimer(void *arg);
NM_U32 NM_InstGameEnter(void *arg);
void GamesGetDictGroupNum(unsigned short dict);
void GamesDictSelectLeftKeyDown(QPainter *memDC, QPainter *dc);
void GamesDictSelectRightKeyDown(QPainter *memDC, QPainter *dc);
NM_LONG FreeAnimateRes(tagAnimateFrame *first);
NM_LONG LoadAnimateRes(QPixmap *pic, char *name);
NM_LONG SWDisplayAnimate(QPainter *memDC, QPainter *dc);
NM_LONG InitBgPicture(QPixmap *pic, unsigned char *name);
void SWInitPicture();
NM_LONG InitAnimate(int kind);
void SWDrawBackGroundPic(QPainter *dc);
void SWDrawFinishPic(QWidget *hwnd, unsigned short right, unsigned short total);
void SWGetRandomArray(unsigned short *order, unsigned short count);
void BBSInitData();
void SWInitData(QPainter *dc);
void SWReleaseWordsList();
NM_LONG GamesQLookGetWordsList(unsigned short dict, unsigned short group);
NM_LONG GamesGetWordsList(unsigned short dict, unsigned short group);
void GamesDictSelectOKDown(QPainter *dc);
void GamesDictSelectLButtonDown(QPainter *memDC, QPainter *dc, NM_LPARAM lParam);
void GamesDictSelectSoftKey1KeyDown(QPainter *memDC, QPainter *dc);
NM_LONG SWGetQLookWordsList(unsigned short id, unsigned short count);
NM_LONG SWGetWordsList(unsigned short id, unsigned short count);
void SWGetWordsID(unsigned char *para, unsigned short *id, unsigned short *count);

/* ---- sound.cpp ---- */
extern "C" {
NM_LONG GameContinueMp3Play();
NM_LONG GamePauseMp3Play();
void StopVoice();
NM_LONG PlayGameHappy3Music();
NM_LONG PlayGameMissileHit();
NM_LONG PlayGameNewProblem();
NM_LONG PlayGameHappyMusic();
NM_LONG PlayGameStartMusic();
NM_LONG PlayGameContinueMusic();
NM_LONG PlayGameFailMusic();
NM_LONG PlayCheerMusic();
NM_LONG PlayGameBgMusic();
NM_LONG PlayGameSmashEgg();
NM_LONG PlayGameMissileMiss();
NM_LONG PlayGameQLookSelect();
NM_LONG PlayGameLineDown();
}


/* ---- starswar.cpp ---- */
extern "C" {
void SWStarsWarNoKeyDown();
void SWStarsWarStopKeyDown();
void SWStarsWarKyeNoDown(QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam);
void SWOnStarsWarTimer(void *arg);
}
void SWStarWarUnlodePic();
void SWStarWarInitPic();
NM_LONG StarsWarGameMainEntry();
NM_LONG StarsWarMainEntry(unsigned char *para);
NM_LONG StarsWarMainProc(QWidget *hwnd, int message, NM_WPARAM wParam, NM_LPARAM lParam);

/* ---- starplay.cpp ---- */
extern "C" {
NM_LONG GameKeyDown(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG DrawGameplayWindow(QWidget *hwnd, QPainter *dc, NM_LPARAM lParam);
void SWOnPromtTime(void *arg);
NM_LONG GM_InitRes(QWidget *hwnd);
NM_LONG GameplayWndProc(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
void GameInitImeangle(NM_RECT *rects);
void GameSettingKeyDown(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
void GameSettingLButtonDown(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
void InputKey(NM_LONG key);
void GamePlayingLButtonDown(QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG NM_SetupWordAndGrp(T_WordAndGroup *group);
NM_LONG NM_GetGlbWordLibID();
NM_LONG NM_GetGlbGroupID();
NM_LONG NM_SetupDifficultyAndBgPic(T_Difficulty *difficulty);
NM_LONG NM_GetGlbDiffculty();
NM_LONG NM_GetGlbBgPicID();
void NM_AdjustStarSkyline(NM_BOOL *top, NM_BOOL *mid, NM_BOOL *bot);
NM_LONG FreeQueueList();
NM_LONG NM_InitGlobalData(QWidget *hwnd, NM_LONG *removed);
NM_LONG InitStarQueueData(NM_LONG *removed);
NM_LONG DisplayAnimate(QWidget *hwnd, QPixmap **pic, NM_LONG kind);
NM_LONG GetNextGroupLemma(NM_LONG start, NM_LONG *rest);
NM_LONG FreeMyWordList(tagWordList_ *list);
NM_LONG GetOneGroupLemma(tagWordList_ **list);
}
void GameSetting(QPainter *dc, QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG NM_GetGlbBeginChar();
NM_LONG CreateWordInfoList(tagWordList_ **list);

/* ---- wordline.cpp ---- */
extern "C" {
void SWWordMatchStopKeyDown();
void WMGameSettingKeyDown(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
void WMGameSettingLButtonDown(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG WMDrawGameplayWindow(QWidget *hwnd, QPainter *dc, NM_LPARAM lParam);
NM_LONG StasticResult(QWidget *hwnd);
NM_LONG WMGameplayProcNavigateKeyDown(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam,
    NM_LPARAM lParam);
NM_LONG WMGameplayProcLButtonDown(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam,
    NM_LPARAM lParam);
void ReleaseScrStruct();
NM_LONG WMGM_InitRes();
}
void SWWordLineNoKeyDown();
NM_LONG GameWordLineMainEntry();
NM_LONG WordLineMainEntry(unsigned char *para);
NM_LONG WordLineMainProc(QWidget *hwnd, int message, NM_WPARAM wParam, NM_LPARAM lParam);
void WMGameSetting(QPainter *dc, QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam);

#endif
