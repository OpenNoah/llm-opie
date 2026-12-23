/*
 * norctrl.h: libnflash_nor_ctrl, the instructions of a movie that draw, play and
 * record: pictures with their effects, text, background pictures, sound, video,
 * Flash and the vendor's video exercises.
 *
 * An instruction gets its parameters as bytes, numbers of two bytes high byte first
 * (NM_GETWORD: low byte first). A time is one byte: 0 to 127 in units of 100 ms, with
 * bit 7 in ms.
 *
 * Names of functions and of some structures from the library, the others ours.
 */
#ifndef NORCTRL_H
#define NORCTRL_H

#include "../libNeplayerEngine/neplayerengine.h"

/* results */
enum {
    NOR_SUCCESS = 0,
    NOR_FAIL = 1,
    NOR_NO_MEMDC = 11,
    NOR_NO_MEMORY = 20,
    NOR_BAD_DATA = 30,
    NOR_NO_DC = 40
};

#define NOR_BACKUPS 5           /* NM_Backup_Src */
#define NOR_CACHE 16            /* pictures of a carton in memory at once */
#define NOR_CLIPS 15

/* what the user wants of the instruction being executed: NorCtrlData_info_Tag.ctrl */
enum {
    NOR_CTRL_RUN = 0,
    NOR_CTRL_PAUSE = 2,
    NOR_CTRL_REPLAY = 3,        /* this and the following ones end the instruction */
    NOR_CTRL_FORWARD = 4,
    NOR_CTRL_BACKWARD = 5,
    NOR_CTRL_NEXT = 6,
    NOR_CTRL_STOP = 7
};

/* kinds of sound: Sound_Info_Tag.type */
enum {
    NOR_SOUND_MP3 = 1,
    NOR_SOUND_WAV = 2,
    NOR_SOUND_3GP = 3,
    NOR_SOUND_RECORD = 4,
    NOR_SOUND_REPLAY = 5        /* plays what has been recorded */
};

typedef struct Sound_Info_Tag {
    unsigned char type;
    unsigned char repeat;       /* 0: for ever (background) */
    unsigned char played;
    FILE *mp3;
    FILE *fp;
    char file[128];
    NM_LONG offset;
    NM_LONG len;
    NM_LONG playing;
    NM_RECT *rect;              /* of a video */
    NM_LONG reserved;
    NM_DWORD start;
} Sound_Info_Tag;

/* a picture that scrolls in the background */
typedef struct BG_Scroll_Info_Tag {
    unsigned short x;
    unsigned short y;
    unsigned char dir;          /* 0 left, 1 right, 2 up, 3 down */
    unsigned short step;
    unsigned char delay;        /* ms; vendor: too small for the time of an instruction */
    NM_DWORD last;
    NM_DWORD now;
    unsigned char wrap;         /* 0: the picture moves, else it goes round in its place */
    QPixmap bitmap;
    QPainter *dc;
    short curX;                 /* the place, or how far the picture has gone round */
    short curY;
    unsigned short count;
    unsigned short done;
} BG_Scroll_Info_Tag;

/* a picture of a carton; decoded when it is needed */
typedef struct BG_Mem_Tag {
    QPixmap bitmap;
    QPainter *dc;
    NM_LONG empty;
} BG_Mem_Tag;

typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned char alpha;
    NM_DWORD colorKey;
    NM_DWORD delay;             /* ms */
} BG_Frame;

typedef struct {
    unsigned char loop;
    unsigned char count;
    NM_LONG *ids;               /* resources */
    BG_Frame *frames;
    BG_Mem_Tag *mem;            /* cacheCount of them */
    NM_LONG cur;
    NM_LONG reload;             /* the entry of mem to be loaded again, or -1 */
    NM_DWORD last;
    NM_DWORD now;
} BG_Carton_Info;

typedef struct BGBackup_Info_Tag {
    QPainter *dc;
    unsigned short left;
    unsigned short top;
    unsigned short right;
    unsigned short bottom;
} BGBackup_Info_Tag;

typedef struct {
    NM_RECT rc;
    NM_LONG on;
} NOR_AREA;

/* The library's state; the engine allocates it (NM_GetNorNflashControlEnvSize) */
typedef struct NorCtrlData_info_Tag {
    Sound_Info_Tag *sound;
    Sound_Info_Tag *bgSound;
    NM_LONG recording;
    NM_LONG ctrl;
    QPainter *dc;               /* the window */
    BG_Scroll_Info_Tag *scroll;
    BG_Carton_Info *carton;
    NM_LONG cacheCount;
    QPixmap *bgImage;           /* the picture of the carton now shown */
    QRgb clearColor;
    QPainter *memDC;            /* what the instructions draw on */
    QRgb bkColor;
    QPainter *paintDC;          /* memDC and the moving picture */
    NM_DWORD alpha;
    NM_DWORD colorKey;
    NM_LONG bgType;             /* 0 none, 1 scroll, 2 carton */
    NM_LONG bgType2;
    unsigned char clipCount;
    NM_RECT clips[NOR_CLIPS];   /* drawn since the background has begun: lies before it */
    QFont *font16;
    QFont *font20;
    BGBackup_Info_Tag *backup;
    NM_LONG busy;
    NM_LONG paintAlways;
    NOR_AREA draw;              /* what has changed in memDC */
    NOR_AREA bg;                /* where the moving picture is */
    NM_RECT paint;              /* what must go to the window */
} NorCtrlData_info_Tag;

#define NM_MIN(a, b) ((a) < (b) ? (a) : (b))
#define NM_MAX(a, b) ((a) > (b) ? (a) : (b))

#define NM_SAFE_FREE(p) \
    if (p) { \
        NM_Free(p); \
        p = 0; \
    }

#define NM_NOR_ENV() ((NorCtrlData_info_Tag *)NM_GetSubNorCtrlEnvPtr())

/* the time of an instruction in ms */
#define NM_TIME_MS(b) (((b) & 0x7f) * (!((b) & 0x80) ? 100 : 1))

/* The user's wishes while an instruction runs. stop: a statement that ends it. */
#define NM_CTRL_PROCESS(env, stop) \
    if (env->ctrl) { \
        if (env->ctrl == NOR_CTRL_BACKWARD) { \
            PrivateQuickBackword(env->sound); \
            env->ctrl = NOR_CTRL_RUN; \
        } else if (env->ctrl == NOR_CTRL_FORWARD) { \
            PrivateQuickForword(env->sound); \
            env->ctrl = NOR_CTRL_RUN; \
        } else if (env->ctrl >= NOR_CTRL_REPLAY) { \
            PrivateStopSound(env->sound); \
            env->ctrl = NOR_CTRL_RUN; \
            stop; \
        } else if (env->ctrl == NOR_CTRL_PAUSE) { \
            char end = 0; \
            PrivatePauseSound(env->sound); \
            while (1) { \
                if (env->ctrl == NOR_CTRL_STOP) { \
                    end = 1; \
                    PrivateStopSound(env->sound); \
                    break; \
                } else if (env->ctrl == NOR_CTRL_RUN) { \
                    PrivateContinueSound(env->sound); \
                    break; \
                } \
                NM_NeplayerProcess(); \
            } \
            if (end) \
                stop; \
        } \
    }

/* paint = the draw and bg areas that are on */
#define NM_UNION_AREAS(env) \
    if (env->draw.on && env->bg.on) { \
        env->paint.top = env->draw.rc.top < env->bg.rc.top ? env->draw.rc.top : env->bg.rc.top; \
        env->paint.left = env->draw.rc.left < env->bg.rc.left ? env->draw.rc.left : env->bg.rc.left; \
        env->paint.bottom = env->draw.rc.bottom > env->bg.rc.bottom ? env->draw.rc.bottom : env->bg.rc.bottom; \
        env->paint.right = env->draw.rc.right > env->bg.rc.right ? env->draw.rc.right : env->bg.rc.right; \
    } else if (env->draw.on) { \
        NM_CopyRect(&env->paint, &env->draw.rc); \
    } else if (env->bg.on) { \
        NM_CopyRect(&env->paint, &env->bg.rc); \
    }

/* The changed part of memDC and the moving picture go to paintDC ... */
#define NM_COMPOSE(env) \
    if (env->bg.on) { \
        NM_FillBoxWithBitmap(env->paintDC, env->bg.rc.left, env->bg.rc.top, 0, 0, env->bgImage); \
        for (int c = 0; c < env->clipCount; c++) \
            NM_BitBlt(env->memDC, env->clips[c].left, env->clips[c].top, \
                      env->clips[c].right - env->clips[c].left, env->clips[c].bottom - env->clips[c].top, \
                      env->paintDC, env->clips[c].left, env->clips[c].top, 0); \
    } \
    if (env->draw.on) { \
        if (env->bgType == 2 || env->bgType == 1) { \
            NM_CopyRect(&env->clips[env->clipCount], &env->draw.rc); \
            env->clipCount += env->clipCount < NOR_CLIPS - 1 ? 1 : 0; \
        } \
        NM_BitBlt(env->memDC, env->draw.rc.left, env->draw.rc.top, env->draw.rc.right - env->draw.rc.left, \
                  env->draw.rc.bottom - env->draw.rc.top, env->paintDC, env->draw.rc.left, \
                  env->draw.rc.top, 0); \
    }

/* ... and from there to the window. */
#define NM_PAINT(env) \
    NM_UNION_AREAS(env) \
    NM_BitBlt(env->paintDC, env->paint.left, env->paint.top, env->paint.right - env->paint.left, \
              env->paint.bottom - env->paint.top, env->dc, env->paint.left, env->paint.top, 0);

/* a colour as the DC has it */
#define NM_RGB(dc, c) NM_RGB2Pixel(dc, qRed(c), qGreen(c), qBlue(c))

/* ---- norctrl.cpp: the state ---- */
extern "C" {
NM_LONG NM_OnMsg_GDICtrl(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG NM_IsBgSoundIdle();
NM_LONG ConstructNorCtrl();
NM_LONG DestructNorCtrl();
NM_DWORD NM_GetNorNflashControlEnvSize();
}
void DeleteBGScrollInfo(NorCtrlData_info_Tag *env);
void DeleteBGCartonInfo(NorCtrlData_info_Tag *env);
NM_DWORD NM_time(NM_DWORD *);                                   /* ms; the argument is not used */

/* ---- draw.cpp: instructions that draw ---- */
void NM_PDrawText(unsigned char *para);
NM_LONG NM_PDrawTextEX(unsigned char *para);
NM_LONG NM_Scroll_Text(unsigned char *para);
char *getstr_fromid(NM_LONG id);                                /* to be freed with NM_Free() */
NM_LONG NM_PBitBlt(unsigned char *para);
NM_LONG NM_Track_DIB(unsigned char *para);
NM_LONG NM_BG_Scroll(unsigned char *para);
NM_LONG NM_DrawDIB(unsigned char *para);
NM_LONG NM_DrawDIBEx(unsigned char *para);
NM_LONG NM_Move_DIB(unsigned char *para);
NM_LONG NM_BG_Carton(unsigned char *para);
void NM_ClearScr();
void NM_ClearScrExt(unsigned char *para);
void NM_BlinkBlink(unsigned char *para);
void NM_Reverse(unsigned char *para);
void NM_LineDraw(unsigned char *para);
void NM_SqureDraw(unsigned char *para);
void NM_CircleDraw(unsigned char *para);
NM_LONG NM_WaitBgFinish(unsigned char what);                    /* 0 sound, 1 picture, 2 both */
NM_LONG NM_Restore_Src(unsigned char *para);
NM_LONG NM_Restore_SrcEx(unsigned char *para);
NM_LONG PrivateRestoreSrc(BGBackup_Info_Tag *backup, NM_LONG x, NM_LONG y, NM_LONG w, NM_LONG h);
NM_LONG NM_Backup_Src(unsigned char *para);
void NM_Break_BG_DIB(unsigned char *para);
void NM_Stop_BG_DIB(unsigned char *para);
NM_LONG IsBgSoundIdle(NorCtrlData_info_Tag *env);
NM_LONG IsBgDIBIdle(NorCtrlData_info_Tag *env);
NM_LONG NM_SoftGray_DIB(unsigned char *para);                   /* does nothing */

/* ---- paint.cpp: pictures and clearing with effects ---- */
NM_LONG DecodeDIB(NM_DWORD id, QPainter **dc, QPixmap *bitmap);
/* nx by ny copies of the picture at x, y; delay in ms */
NM_LONG BIT_BLIT_ALL(QPainter **dc, QPixmap *bitmap, unsigned short x, unsigned short y, unsigned short nx,
                     unsigned short ny, unsigned short delay);
#define NOR_BLIT(name) \
    NM_LONG name(QPainter **dc, QPixmap *bitmap, unsigned short x, unsigned short y, unsigned short nx, \
                 unsigned short ny, unsigned short delay, unsigned short mode)
NOR_BLIT(BIT_BLIT_GROUP1);
NOR_BLIT(BIT_BLIT_GROUP2);
NOR_BLIT(BIT_BLIT_GROUP3);
NOR_BLIT(BIT_BLIT_GROUP4);
NOR_BLIT(BIT_BLIT_GROUP5);
NOR_BLIT(BIT_BLIT_GROUP6);
NOR_BLIT(BIT_BLIT_GROUP7);
NM_LONG BIT_BLIT_BRANDOM(QPainter **dc, QPixmap *bitmap, unsigned short x, unsigned short y,
                         unsigned short nx, unsigned short ny, unsigned short delay);
NOR_BLIT(BIT_BLIT_GROUP8);
NM_LONG BIT_BLIT_RECT_IN(QPainter **dc, QPixmap *bitmap, unsigned short x, unsigned short y,
                         unsigned short nx, unsigned short ny, unsigned short delay);
NM_LONG BIT_BLIT_RECT_OUT(QPainter **dc, QPixmap *bitmap, unsigned short x, unsigned short y,
                          unsigned short nx, unsigned short ny, unsigned short delay);
NOR_BLIT(BIT_BLIT_GROUP9);
NOR_BLIT(BIT_BLIT_GROUP10);
/* Shows w by h of the picture from sx, sy on; 0: all. to 0: it is the background's */
void MyPaintFromMemDC(QPainter **dc, QPixmap *bitmap, NorCtrlData_info_Tag *env, QPainter **to, NM_DWORD x,
                      NM_DWORD y, NM_DWORD w, NM_DWORD h, NM_DWORD sx, NM_DWORD sy, NM_DWORD sw, NM_DWORD sh,
                      NM_DWORD alpha, NM_DWORD colorKey);
void CLR_LCD_ALL(NM_DWORD left, NM_DWORD top, NM_DWORD right, NM_DWORD bottom, NM_DWORD step, NM_DWORD delay,
                 NM_DWORD color);
#define NOR_CLEAR(name) \
    void name(NM_DWORD left, NM_DWORD top, NM_DWORD right, NM_DWORD bottom, NM_DWORD step, NM_DWORD delay, \
              NM_DWORD color, NM_DWORD mode)
NOR_CLEAR(CLR_LCD_GROUP1);
NOR_CLEAR(CLR_LCD_GROUP2);
NOR_CLEAR(CLR_LCD_GROUP3);
NOR_CLEAR(CLR_LCD_GROUP4);
NOR_CLEAR(CLR_LCD_GROUP5);
NOR_CLEAR(CLR_LCD_GROUP6);
void PrivateClearScr(NorCtrlData_info_Tag *env, NM_DWORD left, NM_DWORD top, NM_DWORD right,
                     NM_DWORD bottom, NM_DWORD color, NM_DWORD oldColor);
void RealizePaint(NorCtrlData_info_Tag *env);
void PrivateClearHDC(NorCtrlData_info_Tag *env, QPainter *dc, NM_DWORD left, NM_DWORD top, NM_DWORD right,
                     NM_DWORD bottom, NM_DWORD color, NM_DWORD oldColor);

/* ---- sound.cpp ---- */
NM_LONG NM_PlaySound(unsigned char *para);
NM_LONG NM_RecordSound(unsigned char *para);
NM_LONG NM_ReplayRecord(unsigned char *para);
NM_LONG NM_PlayMedia(unsigned char *para);
NM_LONG PrivatePlaySound(Sound_Info_Tag *s);
extern "C" NM_LONG NM_OnMsg_SoundCtrl(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG PrivateQuickForword(Sound_Info_Tag *s);
NM_LONG PrivateQuickBackword(Sound_Info_Tag *s);
NM_LONG NM_StopBgSound();
NM_LONG PrivateStopSound(Sound_Info_Tag *s);
NM_LONG PrivatePauseSound(Sound_Info_Tag *s);
NM_LONG PrivateContinueSound(Sound_Info_Tag *s);
NM_DWORD PrivateIsSoundOver(Sound_Info_Tag *s);
NM_LONG NM_PlayMIDI(unsigned char *para);                       /* does nothing */

/* ---- drawtext.cpp ---- */
#define NOR_TEXT(name) \
    NM_LONG name(unsigned short x, unsigned short y, unsigned short right, unsigned short bottom, \
                 unsigned char *text, unsigned char align)
NOR_TEXT(DRAW_TEXT_Area1);
NOR_TEXT(DRAW_TEXT_Area2);
NOR_TEXT(DRAW_TEXT_Area3);
NOR_TEXT(DRAW_TEXT_Area4);
/* right, bottom: in the space, out what has been used. align: 1 centre, 2 right */
void MyDrawText(unsigned short x, unsigned short y, unsigned short *right, unsigned short *bottom,
                unsigned char *text, unsigned char align);
NM_LONG DRAW_TEXT_GROUP1(unsigned short x, unsigned short y, unsigned short right, unsigned short bottom,
                         unsigned char *text, unsigned char align, unsigned char mode);
NOR_TEXT(DRAW_TEXT_Line1);
NM_LONG DRAW_TEXT_GROUP2(unsigned short x, unsigned short y, unsigned short right, unsigned short bottom,
                         unsigned char *text, unsigned char align, unsigned char mode);
/* The bytes of text that fit in width, their width, and the widths of the characters:
   *count of them, added to widths. *symbols: inside phonetic symbols (07). */
NM_LONG TX_TypeSet(QPainter *dc, NM_LONG width, unsigned char *text, NM_LONG len, NM_LONG *fit,
                   NM_LONG *used, NM_LONG *count, NM_LONG *widths, unsigned char *symbols);

/* ---- richtext.cpp, videobbs.cpp ---- */
unsigned char NM_RichText(unsigned char *para);
NM_LONG NM_VedioBBS(unsigned char *para);

/* ---- flash.cpp, casdms.cpp ---- */
unsigned char NM_Stop_CasDms(unsigned char *para);
NM_LONG NM_PlayCas(unsigned char *para);
NM_LONG NM_PlayDms(unsigned char *para);
NM_LONG playFlash(NM_DWORD type, NM_DWORD id, NM_DWORD repeat, NM_DWORD left, NM_DWORD top, NM_DWORD right,
                  NM_DWORD bottom, NM_DWORD reserved, NM_DWORD large, NM_DWORD color, NM_DWORD bkColor);
NM_LONG NM_OnMsg_Flash(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);
NM_LONG NM_OnMsg_CasDms(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);

/* functions of the mathematics program, loaded when they are first needed */
typedef QWidget *(*NOR_NEW_MATH)(QWidget *, int);
typedef void (*NOR_DELETE_MATH)(QWidget *);
typedef int (*NOR_MATH_READ)(FILE *, unsigned char *, int);
typedef void (*NOR_MATH_PLAY)(QWidget *, int, int, int, int, int, const char *, NM_DWORD, NM_DWORD, NOR_MATH_READ);
extern void *libImportCasDms;
extern NOR_NEW_MATH m_newDMS;
extern NOR_MATH_PLAY m_dmsPlay;
extern NOR_NEW_MATH m_newCas;
extern NOR_MATH_PLAY m_casPlay;
extern NOR_DELETE_MATH m_deleteMath;

/* ---- the program's: WAV ---- */
extern "C" {
int IsPlayWAVOnIdle();
int ContinuePlayWAV();
int ContinueRecordWAV();
int PausePlayWAV();
int PauseRecordWAV();
int StopPlayWAV();
int DestroyPlayWAV();
int DestroyRecordWAV();
int InitPlayWAV();
int InitRecordWAV();
int RecordWAVFile(char *file);
#ifdef NOAH_HOST_PORT
int PlayWAVFile(const char *file, int loop = 0);        /* as librecorder has it */
#else
int PlayWAVFile(char *file);
#endif
}

#endif
