/*
 * nmal.h: libAbstractLayer, the "abstraction layer" of the vendor's animation
 * player (neplayer): a small part of the Win32 file, GDI and window calls on top of
 * stdio and Qt/Embedded, and the media functions of libmplayer and libmadplayer,
 * which are loaded when they are first needed.
 *
 * A "DC" is a QPainter, a "window" a QWidget, a "bitmap" a QPixmap, a "log font" a QFont.
 * Colours are QRgb. Text is GBK unless said otherwise.
 */
#ifndef NMAL_H
#define NMAL_H

#include <qfont.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qwidget.h>
#include <stdio.h>

/* The vendor compiled the libraries of the player except this one without -DQWS, so with
 * the declarations of Qt/X11: their QPixmap has other fields and 20 bytes, and width() reads
 * the wrong one. It worked only because the inline functions of this library come first in
 * the program. Our Makefiles do the same for the sake of the comparison; anything else has to
 * be built with -DQWS. */
#if !defined(_WS_QWS_) && !defined(NM_VENDOR_X11_QT)
#error "Qt/Embedded's declarations are needed: -DQWS"
#endif

/* The functions of this library that return 0 or 1 return int. */
typedef enum { NM_FALSE = 0, NM_TRUE = 1 } NM_BOOL;
/* 32 bits on every host; the vendor's types are long and unsigned long */
#if defined(__LP64__) || defined(_WIN64)
typedef int NM_LONG;
typedef unsigned int NM_DWORD;
#else
typedef long NM_LONG;
typedef unsigned long NM_DWORD;
#endif
#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

/* fields of the vendor's types are long: 32 bits, also on a 64-bit host */
typedef struct _RECT {
    int left;
    int top;
    int right;
    int bottom;
} NM_RECT;

typedef struct {
    int cx;
    int cy;
} NM_SIZE;

/* message parameters: as wide as a pointer */
#ifdef _WIN64
typedef unsigned long long NM_WPARAM;
typedef unsigned long long NM_LPARAM;
#else
typedef unsigned long NM_WPARAM;
typedef unsigned long NM_LPARAM;
#endif

/* data() of the QCustomEvent that NM_PostMessage and NM_SendMessage make; its type() is
 * the message. A posted one is allocated with malloc(), the receiver frees it. */
typedef struct {
    NM_WPARAM wParam;
    NM_LPARAM lParam;
} NM_MSGDATA;

/* messages and styles this library knows */
#define NM_EM_LIMITTEXT 0xF0C5
#define NM_ES_MULTILINE 0x4
#define NM_EDIT_NOFRAME 0x400000
#define NM_WINDOW_SHOW 0x8000000

/* type of NM_NotifyDialogBox: one icon, one set of buttons */
#define NM_MB_ICONINFORMATION 0x1000
#define NM_MB_ICONWARNING 0x3000
#define NM_MB_ICONSTOP 0x2000
#define NM_MB_ICONMASK 0xf000
#define NM_MB_YESNOCANCEL 0x100000
#define NM_MB_OKABORT 0x200000
#define NM_MB_OK 0x300000
#define NM_MB_CANCEL 0x400000
#define NM_MB_NOBUTTON 0x600000
#define NM_MB_BUTTONMASK 0xf00000

/* implemented by libNeplayerEngine: the off-screen copy of the player's window */
extern "C" QPainter *NM_GetNeplayerMemDC();

extern "C" {

/* ---- files (file.cpp) ---- */
int NM_FileEof(FILE *fp);
int NM_RenameFile(const char *from, const char *to);
int NM_DeleteFile(const char *name);
int NM_FileFlush(FILE *fp);
int NM_FileTell(FILE *fp);
int NM_FileSeek(FILE *fp, int offset, int whence);
int NM_GetFileLen(FILE *fp);                /* moves to the end of the file; -1 on error */
unsigned int NM_FileWrite(const void *buf, unsigned int size, unsigned int n, FILE *fp);
unsigned int NM_FileReadSimple(void *buf, unsigned int size, unsigned int n, FILE *fp);
int NM_FileGetChar(FILE *fp);               /* 0 at the end of the file */
int NM_FileClose(FILE *fp);
FILE *NM_FileOpen(const char *name, const char *mode);

/* ---- drawing and windows (gdi.cpp) ---- */
int NM_AL_Adapter_Init();
int NM_AL_Adapter_Terminate();

void NM_SetRect(NM_RECT *r, int left, int top, int right, int bottom);
void NM_OffsetRect(NM_RECT *r, int dx, int dy);
int NM_PtInRect(const NM_RECT *r, int x, int y);
void NM_CopyRect(NM_RECT *to, const NM_RECT *from);

QPainter *NM_CreatePrivateDC(QWidget *w);   /* does nothing */
int NM_GetBkMode(QPainter *dc);
QRgb NM_GetBkColor(QPainter *dc);
QRgb NM_GetPenColor(QPainter *dc);
int NM_GetPenWidth(QPainter *dc);
QRgb NM_GetBrushColor(QPainter *dc);
QRgb NM_GetTextColor(QPainter *dc);

int NM_ShowCaret(QWidget *w);
int NM_SetCaretPos(QWidget *w, int x, int y);
int NM_HideCaret(QWidget *w);
int NM_DestroyCaret(QWidget *w);
int NM_CreateCaret(QWidget *w, QPixmap *bitmap, int hotX, int hotY);

void NM_UnloadBitmap(QPixmap *bitmap);
unsigned char NM_GetTextFirstUnitLen(const unsigned char *text, int len, int *unit);
int NM_DestroyWindow(QWidget *w);
int NM_SetFocusChild(QWidget *w);
void NM_SetCurIMEModel(unsigned short model);        /* does nothing */
unsigned int NM_GetWindowTextLength(QWidget *w);
int NM_SetWindowText(QWidget *w, const char *text);     /* Latin-1, not GBK */
unsigned int NM_GetWindowText(QWidget *w, char *buf, unsigned int size);
int NM_gb2312_conv_to_utf8(const unsigned char *from, unsigned char *to);     /* copies only */
QWidget *NM_CreateWindowEx(const char *cls, const char *title, unsigned int exStyle,
                           unsigned int style, int id, int x, int y, int w, int h, QWidget *parent,
                           void *param);        /* not used */
int NM_PostMessage(QWidget *w, int msg, NM_WPARAM wParam, NM_LPARAM lParam);
int NM_SendMessage(QWidget *w, int msg, NM_WPARAM wParam, NM_LPARAM lParam);
int NM_NotifyDialogBox(QWidget *parent, const char *text, unsigned int type, unsigned short time);
int NM_InvalidateRect(QWidget *w, const NM_RECT *r, int erase);
QWidget *NM_GetDlgItem(QWidget *w, int id);
unsigned int NM_GetTickCount();             /* units of 10 ms */

void NM_DestroyLogFont(QFont *font);
void NM_SetFontWeight(QFont *font, int weight);
int NM_FontSize(QFont *font);
void NM_SetFontSize(QFont *font, int size);
QFont *NM_CreateLogFontIndirect(QFont *font);
QFont NM_GetCurFont(QPainter *dc);
/* charset is a QFont::CharSet: with 0 (ISO 8859-1) nothing is made. rotation is not used. */
QFont *NM_CreateLogFont(QPainter *dc, const char *family, int charset, char weight, char italic,
                        unsigned char type1, unsigned char type2, char underline, char strikeOut, int size,
                        int rotation);
QFont NM_SelectFont(QPainter *dc, QFont *font);
void NM_SetPenDashes(QPainter *dc, int offset, const unsigned char *dashes, int n);
int NM_SetPenType(QPainter *dc, int style);
int NM_GetTextExtentPoint(QPainter *dc, const char *text, int len, int maxWidth, int *fit,
                          int *index, int *pos, NM_SIZE *size);

int NM_FillBoxWithBitmapPart(QPainter *dc, int x, int y, int w, int h, const QPixmap *bitmap,
                                 int sx, int sy, int sw, int sh);
int NM_FillBoxWithBitmap(QPainter *dc, int x, int y, int w, int h, const QPixmap *bitmap);
/* rop is not used */
void NM_StretchBlt(QPainter *src, int x, int y, int w, int h, QPainter *dst, int dx, int dy, int dw, int dh,
                   int rop);
void NM_BitBlt(QPainter *src, int x, int y, int w, int h, QPainter *dst, int dx, int dy, unsigned int rop);
/* 0 = loaded, 1 = not; type ("jpg", ...) is not used, Qt looks at the data */
int NM_LoadBitmapFromMem(QPainter *dc, QPixmap *bitmap, const void *data, int len, const char *type);
int NM_LoadBitmap(QPainter *dc, QPixmap *bitmap, const char *file);
int NM_InitBitmap(QPainter *dc, unsigned int w, unsigned int h, int pitch, const unsigned char *bits, QPixmap *bitmap);

int NM_TextOutLen(QPainter *dc, int x, int y, const char *text, NM_LONG len);
int NM_TextOut(QPainter *dc, int x, int y, const char *text);
int NM_DrawText(QPainter *dc, const char *text, int len, const NM_RECT *r, unsigned int flags);
void NM_MoveTo(QPainter *dc, int x, int y);
void NM_Rectangle(QPainter *dc, int left, int top, int right, int bottom);
void NM_LineTo(QPainter *dc, int x, int y);
void NM_FillBox(QPainter *dc, int x, int y, int w, int h);
void NM_Draw3DUpFrame(QPainter *dc, int left, int top, int right, int bottom, QRgb fill);
/* angles in 1/64 degree */
void NM_FillArcEx(QPainter *dc, int x, int y, int w, int h, int from, int to);
void NM_ArcEx(QPainter *dc, int x, int y, int w, int h, int from, int to);
void NM_LineEx(QPainter *dc, int x1, int y1, int x2, int y2);
int NM_GetFontHeight(QPainter *dc);
void NM_SetPixel(QPainter *dc, int x, int y, QRgb color);
QRgb NM_GetPixel(QPainter *dc, int x, int y);
QRgb NM_RGB2Pixel(QPainter *dc, unsigned char r, unsigned char g, unsigned char b);
QRgb NM_SetBrushColor(QPainter *dc, QRgb color);
int NM_SetPenWidth(QPainter *dc, unsigned int width);
QRgb NM_SetPenColor(QPainter *dc, QRgb color);
QRgb NM_SetTextColor(QPainter *dc, QRgb color);
QRgb NM_SetBkColor(QPainter *dc, QRgb color);
int NM_SetBkMode(QPainter *dc, int mode);
void NM_DeletePrivateDC(QPainter *dc);
void NM_DeleteCompatibleDC(QPainter *dc);
void NM_DeleteMemDC(QPainter *dc);
void NM_ReleaseDC(QPainter *dc);
int NM_SetRasterOperation(QPainter *dc, int rop);
int NM_SetMemDCAlpha(QPainter *dc, unsigned int flags, unsigned char alpha);
int NM_SetMemDCColorKey(QPainter *dc, unsigned int flags, QRgb color);
QPainter *NM_CreateMemDCFromBitmap(QPainter *dc, QPixmap *bitmap);
QPainter *NM_CreateCompatibleDCEx(QPainter *dc, int w, int h);
QPainter *NM_GetDC(QWidget *w);

/* ---- media (media.cpp) ---- */
int Change3GPValidRect(NM_RECT *r);
int Set3GPPos(int pos);
void QuickBackword3GP();
void QuickForword3GP();
int Get3GPTimeLen();
int Get3GPPosition();
int Set3GPVolume(int volume);
int Is3GPOnIdle();
int Continue3GPMediaPlay();
int Pause3GPMedia();
int Stop3GPMedia();
int Play3GPMediaFile(const char *file, unsigned int start, unsigned int end, NM_RECT *r, unsigned char key);
int Init3GPMedia(void (*callback)(int, int, char *));
int Destroy3GPMedia();

int playmp3(char *file);
int getTotalTime();
void register_callback(void (*callback)(void *), void *arg);
int getCurTime();
int PlayMp3File(const char *file, unsigned int start, unsigned int end, unsigned char key);
int PlayMP3_File(const char *file, NM_DWORD offset, NM_LONG len, NM_DWORD start, NM_DWORD end, unsigned char key);
int playABmp3(char *file, int start, int end);
int PlayMP3_Buf(unsigned char *data, unsigned int len, int start, int end, unsigned char key);
int IsMp3OnIdle();
int ContinueMp3Play();
int PauseMp3Play();
int StopMp3();
int InitMp3();
int DestroyMp3();
int mp3_set_volume(int volume);             /* returns the configured volume, sets nothing */

#ifdef NOAH_HOST_PORT
/* host builds */
void noahRepaint3GP();                      /* the picture of the video again */
void noahRemoveTmp(const char *names);      /* "rm /tmp/<names>" */
void noahUnsupported();                     /* the popup, from any thread */
#endif

}

int NM_utf82gbk(const unsigned char *utf8, char *gbk);
int NM_GetFontCharset(QFont *font, char *name);

#endif
