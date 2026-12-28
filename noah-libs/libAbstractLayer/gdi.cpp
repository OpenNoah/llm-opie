/*
 * gdi.cpp: drawing and window functions of libAbstractLayer (see nmal.h).
 */
#include <qlist.h>
#include <qapplication.h>
#include <qpainter.h>
#include <qbitmap.h>
#include <qcursor.h>
#include <qfontmetrics.h>
#include <qimage.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qmultilineedit.h>
#include <qtextcodec.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#include "nmal.h"

#ifdef NOAH_HOST_PORT
#include <qsocketnotifier.h>
#include "../libOSAL/noahgui.h"

/* Runs in the main thread what the movie's thread asks it to (noahgui.h). */
class NoahServe : public QSocketNotifier
{
public:
    NoahServe() : QSocketNotifier(noahGuiFd(), QSocketNotifier::Read) {}
protected:
    bool event(QEvent *e)
    {
        if (e->type() == QEvent::SockAct)
            noahGuiServe();
        return TRUE;
    }
};
static NoahServe *noahServe;
static int noahWaiting;
void qt_install_preselect_handler(void (*)());
void qt_install_postselect_handler(void (*)());
void qt_remove_preselect_handler(void (*)());
void qt_remove_postselect_handler(void (*)());
static void noahBeforeWait()
{
    noahWaiting = noahGuiRelease();
}
static void noahAfterWait()
{
    noahGuiRestore(noahWaiting);
}

struct NoahSend {
    QWidget *w;
    QEvent *e;
    int ret;
};
static void noahSend(void *arg)
{
    NoahSend *s = (NoahSend *)arg;
    s->ret = QApplication::sendEvent(s->w, s->e);
}
#endif

/* never used */
struct {
    int unused;
} g_tALGdi;

int NM_AL_Adapter_Init()
{
#ifdef NOAH_HOST_PORT
    if (!noahServe) {
        noahServe = new NoahServe;
        qt_install_preselect_handler(noahBeforeWait);
        qt_install_postselect_handler(noahAfterWait);
    }
#endif
    return 0;
}

int NM_AL_Adapter_Terminate()
{
#ifdef NOAH_HOST_PORT
    if (noahServe) {
        qt_remove_preselect_handler(noahBeforeWait);
        qt_remove_postselect_handler(noahAfterWait);
        delete noahServe;
        noahServe = 0;
    }
#endif
    return 0;
}

void NM_SetRect(NM_RECT *r, int left, int top, int right, int bottom)
{
    if (r) {
        r->left = left;
        r->top = top;
        r->right = right;
        r->bottom = bottom;
    }
}

void NM_OffsetRect(NM_RECT *r, int dx, int dy)
{
    if (r) {
        r->left += dx;
        r->top += dy;
        r->right += dx;
        r->bottom += dy;
    }
}

int NM_PtInRect(const NM_RECT *r, int x, int y)
{
    if (!r)
        return FALSE;
    if (x >= r->left && x < r->right && y >= r->top && y < r->bottom)
        return TRUE;
    return FALSE;
}

QPainter *NM_CreatePrivateDC(QWidget *w)
{
    return 0;
}

int NM_GetBkMode(QPainter *dc)
{
    if (!dc)
        return 1;
    return dc->backgroundMode();
}

QRgb NM_GetBkColor(QPainter *dc)
{
    if (!dc)
        return 0;
    return dc->backgroundColor().rgb();
}

QRgb NM_GetPenColor(QPainter *dc)
{
    if (!dc)
        return 0;
    return dc->pen().color().rgb();
}

int NM_GetPenWidth(QPainter *dc)
{
    if (!dc)
        return 0;
    return dc->pen().width();
}

QRgb NM_GetBrushColor(QPainter *dc)
{
    if (!dc)
        return 0;
    return dc->brush().color().rgb();
}

QRgb NM_GetTextColor(QPainter *dc)
{
    return NM_GetPenColor(dc);
}

int NM_ShowCaret(QWidget *w)
{
    return TRUE;
}

int NM_SetCaretPos(QWidget *w, int x, int y)
{
    return TRUE;
}

int NM_HideCaret(QWidget *w)
{
    return TRUE;
}

int NM_DestroyCaret(QWidget *w)
{
    w->unsetCursor();
    return TRUE;
}

void NM_UnloadBitmap(QPixmap *bitmap)
{
    if (bitmap)
        bitmap->detach();       /* vendor: frees nothing */
}

/* Length of the first character: 2 for a GBK lead byte. */
unsigned char NM_GetTextFirstUnitLen(const unsigned char *text, int len, int *unit)
{
    *unit = *text >= 0x81 && *text != 0xff ? 2 : 1;
    return 0;
}

int NM_DestroyWindow(QWidget *w)
{
    delete w;
    return TRUE;
}

int NM_SetFocusChild(QWidget *w)
{
    w->setFocus();
    return 0;
}

void NM_SetCurIMEModel(unsigned short model)
{
}

QPainter *NM_GetDC(QWidget *w)
{
    QPainter *dc;
    if (!w)
        return 0;
    dc = new QPainter(w);
    QFont font = dc->font();
    dc->setBackgroundColor(QColor(0xffffff));
    font.setCharSet(QFont::AnyCharSet);
    dc->setFont(font);
    return dc;
}

QPainter *NM_CreateCompatibleDCEx(QPainter *dc, int w, int h)
{
    QPixmap *pixmap;
    QPainter *mem;
    if (!dc)
        return 0;
    if (w <= 0 || h <= 0) {
        w = ((QWidget *)dc->device())->width();
        h = ((QWidget *)dc->device())->height();
    }
    pixmap = new QPixmap(w, h);
    if (!pixmap)
        return 0;
    mem = new QPainter(pixmap);
    if (!mem) {
        delete pixmap;
        return 0;
    }
    mem->setBackgroundColor(QColor(0xffffff));
    return mem;
}

QPainter *NM_CreateMemDCFromBitmap(QPainter *dc, QPixmap *bitmap)
{
    QPainter *mem;
    if (!dc || !bitmap)
        return 0;
    mem = new QPainter(bitmap);
    mem->setRasterOp(Qt::CopyROP);
    return mem;
}

/*
 * Makes `color` transparent in a picture of the size of the screen (320x240).
 * vendor: copies with bitBlt() into a QImage, which is no paint device; the cast hides it.
 */
int NM_SetMemDCColorKey(QPainter *dc, unsigned int flags, QRgb color)
{
    if (!dc)
        return FALSE;
    QPixmap *pixmap = (QPixmap *)dc->device();
    QImage image(pixmap->width(), pixmap->height(), 16);
    NM_SetPixel(dc, 0, 0, color);
    NM_SetPixel(dc, 0, 239, color);
    NM_SetPixel(dc, 319, 0, color);
    NM_SetPixel(dc, 319, 239, color);
    bitBlt((QPaintDevice *)&image, 0, 0, dc->device(), 0, 0, pixmap->width(), pixmap->height(), Qt::CopyROP, TRUE);
    QBitmap mask;
    if (image.hasAlphaBuffer())
        mask = image.createAlphaMask();
    else
        mask = image.createHeuristicMask();
    pixmap->setMask(mask);
    return TRUE;
}

int NM_SetMemDCAlpha(QPainter *dc, unsigned int flags, unsigned char alpha)
{
    if (!dc)
        return FALSE;
    QPixmap *pixmap = (QPixmap *)dc->device();
    QImage image = pixmap->convertToImage();
    if (alpha == 255)
        image.setAlphaBuffer(FALSE);
    else
        image.setAlphaBuffer(TRUE);
    pixmap->convertFromImage(image, Qt::ColorOnly | Qt::OrderedAlphaDither | Qt::OrderedDither);
    return TRUE;
}

int NM_SetRasterOperation(QPainter *dc, int rop)
{
    int old = 0;
    if (!dc)
        return 0;
    old = dc->rasterOp();
    dc->setRasterOp((Qt::RasterOp)rop);
    return old;
}

void NM_ReleaseDC(QPainter *dc)
{
    delete dc;
}

void NM_DeleteMemDC(QPainter *dc)
{
    NM_DeleteCompatibleDC(dc);
}

void NM_DeleteCompatibleDC(QPainter *dc)
{
    if (!dc)
        return;
#ifdef NOAH_HOST_PORT
    QPaintDevice *device = dc->device();
    delete dc;
    delete device;
#else
    delete dc->device();    /* before the painter that is active on it */
    delete dc;
#endif
}

void NM_DeletePrivateDC(QPainter *dc)
{
    delete dc;
}

int NM_SetBkMode(QPainter *dc, int mode)
{
    int old = Qt::OpaqueMode;
    if (!dc)
        return Qt::OpaqueMode;
    old = dc->backgroundMode();
    dc->setBackgroundMode((Qt::BGMode)mode);
    return old;
}

QRgb NM_SetBkColor(QPainter *dc, QRgb color)
{
    QRgb old = 0;
    if (!dc)
        return 0;
    old = dc->backgroundColor().rgb();
    dc->setBackgroundColor(QColor(color));
    return old;
}

QRgb NM_SetTextColor(QPainter *dc, QRgb color)
{
    return NM_SetPenColor(dc, color);
}

QRgb NM_SetPenColor(QPainter *dc, QRgb color)
{
    QRgb old;
    if (!dc)
        return 0;
    old = dc->pen().color().rgb();
    QPen pen = dc->pen();
    pen.setColor(QColor(color));
    dc->setPen(pen);
    return old;
}

int NM_SetPenWidth(QPainter *dc, unsigned int width)
{
    int old = 0;
    if (!dc)
        return 0;
    old = dc->pen().width();
    QPen pen = dc->pen();
    pen.setWidth(width);
    dc->setPen(pen);
    return old;
}

QRgb NM_SetBrushColor(QPainter *dc, QRgb color)
{
    QRgb old = 0;
    if (!dc)
        return 0;
    QColor c(color);
    old = NM_GetBrushColor(dc);
    dc->setBrush(c);
    return old;
}

QRgb NM_RGB2Pixel(QPainter *dc, unsigned char r, unsigned char g, unsigned char b)
{
    QRgb pixel;
    if (!dc)
        return 0;
    pixel = NM_GetPixel(dc, 0, 0);
    return qRgba(r, g, b, qAlpha(pixel));
}

QRgb NM_GetPixel(QPainter *dc, int x, int y)
{
    if (!dc)
        return 0;
    QPixmap pixmap(1, 1);
    bitBlt(&pixmap, 0, 0, dc->device(), x, y, 1, 1, Qt::CopyROP, TRUE);
    QImage image = pixmap.convertToImage();
    return image.pixel(0, 0);
}

void NM_SetPixel(QPainter *dc, int x, int y, QRgb color)
{
    QRgb old;
    if (!dc)
        return;
    old = dc->pen().color().rgb();
    dc->setPen(QColor(color));
    dc->drawPoint(x, y);
    dc->setPen(QColor(old));
}

int NM_GetFontHeight(QPainter *dc)
{
    if (!dc)
        return 0;
    return dc->fontMetrics().height() - 3;
}

void NM_LineEx(QPainter *dc, int x1, int y1, int x2, int y2)
{
    if (!dc)
        return;
    dc->drawLine(x1, y1, x2, y2);
}

void NM_ArcEx(QPainter *dc, int x, int y, int w, int h, int from, int to)
{
    if (!dc)
        return;
    dc->drawArc(x, y, w, h, from / 4, (to - from) / 4);
}

void NM_FillArcEx(QPainter *dc, int x, int y, int w, int h, int from, int to)
{
    if (!dc)
        return;
    dc->drawPie(x, y, w, h, from / 4, (to - from) / 4);     /* 1/64 to 1/16 degree */
}

void NM_Draw3DUpFrame(QPainter *dc, int left, int top, int right, int bottom, QRgb fill)
{
    if (!dc)
        return;
    right--;
    bottom--;
    dc->drawRect(left, top, right - left, bottom - top);
    dc->drawRect(left, top, right - left - 1, bottom - top - 1);
    dc->moveTo(left, bottom);
    dc->lineTo(right, bottom);
    dc->lineTo(right, top);
    dc->moveTo(left + 1, bottom - 1);
    dc->lineTo(left + 1, top + 1);
    dc->lineTo(right - 1, top + 1);
    if (fill != 0) {
        QColor color(fill);
        QBrush brush(color);
        dc->fillRect(left + 2, top + 2, right - left - 3, bottom - top - 3, brush);
    }
}

void NM_FillBox(QPainter *dc, int x, int y, int w, int h)
{
    if (!dc)
        return;
    dc->fillRect(x, y, w, h, dc->brush());
}

void NM_LineTo(QPainter *dc, int x, int y)
{
    if (!dc)
        return;
    dc->lineTo(x, y);
}

void NM_Rectangle(QPainter *dc, int left, int top, int right, int bottom)
{
    if (!dc)
        return;
    dc->moveTo(left, top);
    dc->lineTo(right, top);
    dc->lineTo(right, bottom);
    dc->lineTo(left, bottom);
    dc->lineTo(left, top);
}

void NM_MoveTo(QPainter *dc, int x, int y)
{
    if (!dc)
        return;
    dc->moveTo(x, y);
}

int NM_DrawText(QPainter *dc, const char *text, int len, const NM_RECT *r, unsigned int flags)
{
    if (!dc || !text || !r)
        return FALSE;
    QString s;
    QRect rect(r->left, r->top - 1, r->right - r->left, r->bottom - r->top + 2);
    QTextCodec *codec = QTextCodec::codecForName("gbk");
    if (len == -1)
        len = strlen(text);
    s = codec->toUnicode(text, len);
    dc->drawText(rect, flags, s, s.length());
    return TRUE;
}

int NM_TextOut(QPainter *dc, int x, int y, const char *text)
{
    return NM_TextOutLen(dc, x, y, text, strlen(text));
}

int NM_TextOutLen(QPainter *dc, int x, int y, const char *text, NM_LONG len)
{
    QTextCodec *codec;
    if (!dc || !text)
        return FALSE;
    codec = QTextCodec::codecForName("gbk");
    QString s = codec->toUnicode(text, len <= strlen(text) ? len : strlen(text));
    dc->drawText(x, y + dc->fontMetrics().ascent() - 2, s);
    return TRUE;
}

int NM_CreateCaret(QWidget *w, QPixmap *bitmap, int hotX, int hotY)
{
    if (!w)
        return FALSE;
    if (!bitmap)
        return TRUE;
    QCursor cursor(*bitmap, hotX, hotY);
    w->setCursor(cursor);
    return TRUE;
}

/* `pitch` and `bits` are not used */
int NM_InitBitmap(QPainter *dc, unsigned int w, unsigned int h, int pitch, const unsigned char *bits, QPixmap *bitmap)
{
    if (!dc)
        return FALSE;
    bitmap->resize(w, h);
    return TRUE;
}

int NM_LoadBitmap(QPainter *dc, QPixmap *bitmap, const char *file)
{
    bool ok = false;
    if (!bitmap)
        return 1;
    ok = bitmap->load(file);
    return ok ? 0 : 1;
}

int NM_LoadBitmapFromMem(QPainter *dc, QPixmap *bitmap, const void *data, int len, const char *type)
{
    bool ok = false;
    if (!bitmap)
        return 1;
    ok = bitmap->loadFromData((const uchar *)data, len, 0, Qt::ColorOnly);
    return ok ? 0 : 1;
}

/* Drawing on a window goes to the player's off-screen copy as well. */
void NM_BitBlt(QPainter *src, int x, int y, int w, int h, QPainter *dst, int dx, int dy, unsigned int rop)
{
    if (!src || !dst)
        return;
    if (w <= 0 || h <= 0) {
        w = ((QPixmap *)src->device())->width() - x;
        h = ((QPixmap *)src->device())->height() - y;
    }
    if (dst->device()->devType() == QInternal::Widget && NM_GetNeplayerMemDC())
        bitBlt(NM_GetNeplayerMemDC()->device(), dx, dy, src->device(), x, y, w, h, (Qt::RasterOp)rop);
    bitBlt(dst->device(), dx, dy, src->device(), x, y, w, h, (Qt::RasterOp)rop);
}

void NM_StretchBlt(QPainter *src, int x, int y, int w, int h, QPainter *dst, int dx, int dy, int dw, int dh,
                   int rop)
{
    if (!src || !dst)
        return;
    QPixmap *pixmap = (QPixmap *)src->device();
    if (w <= 0)
        w = pixmap->width() - x;
    if (h <= 0)
        h = pixmap->height() - y;
    if (dw <= 0)
        dw = w;
    if (dh <= 0)
        dh = h;
    if (w == dw && h == dh) {
        dst->drawPixmap(dx, dy, *pixmap, x, y, w, h);
    } else {
        QPixmap part(w, h);
        bitBlt(&part, 0, 0, pixmap, x, y, w, h);
        QImage image = part.convertToImage();
        dst->drawImage(dx, dy, image.smoothScale(dw, dh));
    }
}

int NM_FillBoxWithBitmap(QPainter *dc, int x, int y, int w, int h, const QPixmap *bitmap)
{
    if (!dc)
        return FALSE;
    if (w <= 0 || h <= 0) {
        dc->drawPixmap(x, y, *bitmap);
    } else {
        dc->drawImage(x, y, bitmap->convertToImage().smoothScale(w, h));
    }
    return TRUE;
}

int NM_FillBoxWithBitmapPart(QPainter *dc, int x, int y, int w, int h, const QPixmap *bitmap,
                                 int sx, int sy, int sw, int sh)
{
    if (!dc)
        return FALSE;
    if (w <= 0 || h <= 0) {
        if (sw == 0)
            sw = -1;
        if (sh == 0)
            sh = -1;
        dc->drawPixmap(x, y, *bitmap, sx, sy, sw, sh);
    } else {        /* the whole bitmap, not the part */
        QImage image = bitmap->convertToImage();
        dc->drawImage(x, y, image.smoothScale(w, h));
    }
    return TRUE;
}

int NM_GetFontCharset(QFont *font, char *name)
{
    strcpy(name, QFont::encodingName(font->charSet()).ascii());
    return 0;
}

/*
 * Measures `text`: how many characters fit into maxWidth (0 = no limit), for each one its
 * offset (index) and position (pos). Returns the bytes used. ASCII widths come from a table
 * for font sizes 24, 20, 12 and all others (16); entry 128 is the height of the line.
 */
int NM_GetTextExtentPoint(QPainter *dc, const char *text, int len, int maxWidth, int *fit,
                          int *index, int *pos, NM_SIZE *size)
{
    QFontMetrics fm(dc->font());
    static QTextCodec *codec = QTextCodec::codecForName("gbk");
    int unit;
    int w;
    int left = len;
    int n = 0;
    const unsigned char *widths = 0;
    switch (dc->font().pointSize()) {
    case 24:
        widths = (const unsigned char *)
        "\x16\x1c\x1c\x1c\x1c\x1c\x1c\x1c\x1c\x0a\x0a\x0a\x0a\x0a\x1c\x1c"
        "\x1c\x1c\x1c\x1c\x1c\x1c\x1c\x1c\x1c\x1c\x1c\x1c\x1c\x1c\x1c\x1c"
        "\x0a\x04\x08\x0f\x0d\x14\x0f\x04\x07\x07\x0a\x0e\x06\x09\x05\x09"
        "\x0d\x08\x0d\x0d\x0d\x0d\x0d\x0d\x0d\x0d\x05\x06\x0c\x0c\x0c\x0d"
        "\x17\x11\x0e\x11\x10\x0e\x0d\x12\x0f\x06\x0b\x10\x0c\x11\x0f\x12"
        "\x0e\x12\x10\x0f\x0e\x0f\x11\x18\x11\x10\x0f\x06\x09\x06\x0c\x0f"
        "\x06\x0d\x0c\x0c\x0c\x0d\x09\x0c\x0c\x04\x05\x0c\x04\x12\x0c\x0d"
        "\x0c\x0c\x09\x0c\x08\x0c\x0d\x11\x0d\x0d\x0c\x08\x04\x08\x0d\x1c"
        "\x18";
        break;
    case 20:
        widths = (const unsigned char *)
        "\x14\x17\x17\x17\x17\x17\x17\x17\x17\x05\x05\x05\x05\x05\x17\x17"
        "\x17\x17\x17\x17\x17\x17\x17\x17\x17\x17\x17\x17\x17\x17\x17\x17"
        "\x05\x05\x06\x0c\x09\x10\x0b\x03\x06\x06\x09\x0c\x05\x05\x05\x06"
        "\x09\x09\x09\x09\x09\x09\x09\x09\x09\x09\x05\x05\x0c\x0c\x0c\x07"
        "\x0f\x0a\x09\x0a\x0b\x09\x08\x0b\x0b\x06\x07\x09\x08\x0c\x0b\x0b"
        "\x09\x0b\x0a\x09\x09\x0a\x09\x0f\x09\x09\x09\x06\x06\x06\x0c\x09"
        "\x09\x08\x09\x07\x09\x08\x05\x09\x09\x03\x04\x08\x04\x0d\x09\x09"
        "\x09\x09\x06\x07\x05\x09\x08\x0c\x08\x08\x07\x08\x06\x08\x0c\x0a"
        "\x12";
        break;
    case 12:
        widths = (const unsigned char *)
        "\x0c\x0e\x0e\x0e\x0e\x0e\x0e\x0e\x0e\x06\x06\x06\x06\x06\x0e\x0e"
        "\x0e\x0e\x0e\x0e\x0e\x0e\x0e\x0e\x0e\x0e\x0e\x0e\x0e\x0e\x0e\x0e"
        "\x06\x03\x05\x07\x07\x0b\x08\x03\x05\x05\x05\x07\x04\x05\x04\x05"
        "\x07\x05\x07\x07\x07\x07\x07\x07\x07\x07\x04\x04\x07\x07\x07\x07"
        "\x0c\x09\x08\x08\x08\x07\x07\x09\x08\x05\x06\x08\x07\x09\x08\x09"
        "\x07\x09\x08\x08\x07\x08\x09\x0c\x08\x09\x08\x04\x05\x04\x07\x08"
        "\x04\x07\x07\x07\x07\x07\x05\x07\x07\x03\x04\x06\x03\x09\x07\x07"
        "\x07\x07\x05\x07\x05\x07\x07\x0b\x07\x07\x07\x05\x03\x05\x07\x0e"
        "\x0c";
        break;
    default:
        widths = (const unsigned char *)
        "\x0f\x09\x09\x09\x09\x09\x09\x09\x09\x08\x08\x09\x09\x08\x09\x09"
        "\x09\x09\x09\x09\x09\x09\x09\x09\x09\x09\x09\x09\x13\x13\x13\x13"
        "\x08\x03\x05\x0a\x09\x0d\x0b\x03\x05\x05\x0a\x09\x04\x06\x04\x06"
        "\x08\x05\x08\x08\x09\x08\x08\x08\x08\x08\x04\x04\x09\x09\x09\x08"
        "\x10\x0b\x0a\x0b\x0b\x0a\x09\x0b\x0a\x05\x08\x0b\x09\x0b\x0a\x0c"
        "\x0a\x0c\x0b\x0a\x0b\x0a\x0b\x10\x0b\x0b\x0a\x05\x06\x05\x07\x0a"
        "\x04\x08\x08\x08\x08\x08\x06\x08\x08\x03\x04\x08\x03\x0d\x08\x08"
        "\x08\x08\x06\x08\x06\x08\x09\x0d\x09\x09\x08\x07\x03\x07\x0a\x13"
        "\x10";
        break;
    }
    size->cy = widths[128];
    size->cx = 0;
    while (left > 0) {
        if (index && pos) {
            index[n] = len - left;
            pos[n] = size->cx;
        }
        NM_GetTextFirstUnitLen((const unsigned char *)text, len, &unit);
        if (unit == 1)
            #ifdef NOAH_HOST_PORT
            w = widths[*text & 0x7f];
#else
            w = widths[*text];     /* vendor: 0x80 and 0xff give a negative index */
#endif
        else
            w = fm.width(codec->toUnicode(text, unit));
        if (maxWidth > 0 && size->cx + w > maxWidth)
            break;
        n++;
        size->cx += w;
        left -= unit;
        text += unit;
    }
    if (fit)
        *fit = n;
    return len - left;
}

int NM_SetPenType(QPainter *dc, int style)
{
    int old = Qt::SolidLine;
    if (!dc)
        return Qt::SolidLine;
    old = dc->pen().style();
    QPen pen = dc->pen();
    pen.setStyle((Qt::PenStyle)style);
    dc->setPen(pen);
    return old;
}

void NM_SetPenDashes(QPainter *dc, int offset, const unsigned char *dashes, int n)
{
    QPen pen = dc->pen();
    if (strcmp((const char *)dashes, "\x01\x01") == 0)
        pen.setStyle(Qt::DotLine);
    else if (strcmp((const char *)dashes, "\x06\x01") == 0)
        pen.setStyle(Qt::DashLine);
    else if (strcmp((const char *)dashes, "\x06\x01\x01\x01") == 0)
        pen.setStyle(Qt::DashDotDotLine);
    dc->setPen(pen);
}

QFont NM_SelectFont(QPainter *dc, QFont *font)
{
    QFont old = dc->font();
    dc->setFont(*font);
    return old;
}

/* The names of the parameters follow MiniGUI's CreateLogFont, whose letters are used here. */
QFont *NM_CreateLogFont(QPainter *dc, const char *family, int charset, char weight, char italic,
                        unsigned char type1, unsigned char type2, char underline, char strikeOut, int size,
                        int rotation)
{
    QFont *font;
    if (!family || !charset)
        return 0;
    font = new QFont(family, size);
    font->setWeight(weight);
    switch (weight) {
    case 'c':
        font->setWeight(QFont::Black);
        break;
    case 'b':
        font->setWeight(QFont::Bold);
        break;
    case 'd':
        font->setWeight(QFont::DemiBold);
        break;
    case 'l':
        font->setWeight(QFont::Light);
        break;
    default:
        font->setWeight(QFont::Normal);
        break;
    }
    if (underline != 'n')
        font->setUnderline(TRUE);
    if (strikeOut != 'n')
        font->setStrikeOut(TRUE);
    if (italic == 'i')
        font->setItalic(TRUE);
    return font;
}

QFont NM_GetCurFont(QPainter *dc)
{
    return dc->font();
}

QFont *NM_CreateLogFontIndirect(QFont *font)
{
    return new QFont(*font);
}

void NM_SetFontSize(QFont *font, int size)
{
    font->setPointSize(size);
}

int NM_FontSize(QFont *font)
{
    return font->pointSize();
}

void NM_SetFontWeight(QFont *font, int weight)
{
    font->setWeight(weight);
}

void NM_DestroyLogFont(QFont *font)
{
    delete font;
}

unsigned int NM_GetTickCount()
{
    struct timeval tv;
    gettimeofday(&tv, 0);
    return (tv.tv_sec * 1000000 + tv.tv_usec) / 10000;  /* vendor: 32-bit overflow, jumps every 71 minutes */
}

QWidget *NM_GetDlgItem(QWidget *w, int id)
{
    char name[16];
    if (!w)
        return 0;
    sprintf(name, "%d", id);
    return (QWidget *)w->child(name);
}

int NM_InvalidateRect(QWidget *w, const NM_RECT *r, int erase)
{
    QRegion region(r->left, r->top, r->right - r->left, r->bottom - r->top);
    w->repaint(region, erase);
    return TRUE;
}

/* A message box without a title, 0 at once: show(), not exec(). The box is a local
 * object, so it is gone again when the function returns. `time` is not used. */
int NM_NotifyDialogBox(QWidget *parent, const char *text, unsigned int type, unsigned short time)
{
    QString title;
    QString s(text);
    int icon;
    int button0 = 0;
    int button1 = 0;
    int button2 = 0;
    switch (type & NM_MB_ICONMASK) {
    case NM_MB_ICONINFORMATION:
        icon = QMessageBox::Information;
        break;
    case NM_MB_ICONWARNING:
        icon = QMessageBox::Warning;
        break;
    case NM_MB_ICONSTOP:
        icon = QMessageBox::Critical;
        break;
    default:
        icon = QMessageBox::NoIcon;
        break;
    }
    switch (type & NM_MB_BUTTONMASK) {
    case NM_MB_YESNOCANCEL:
        button0 = QMessageBox::Yes;
        button1 = QMessageBox::No;
        button2 = QMessageBox::Cancel;
        break;
    case NM_MB_OKABORT:
        button1 = QMessageBox::Ok;
        button2 = QMessageBox::Abort;
        break;
    case NM_MB_OK:
        button1 = QMessageBox::Ok;
        break;
    case NM_MB_CANCEL:
        button1 = QMessageBox::Cancel;
        break;
    case NM_MB_NOBUTTON:
        button1 = QMessageBox::Escape;
        break;
    }
    QMessageBox box(title, s, (QMessageBox::Icon)icon, button0, button1, button2, parent, 0, TRUE, Qt::WStyle_DialogBorder);
    box.show();
    return 0;
}

int NM_SendMessage(QWidget *w, int msg, NM_WPARAM wParam, NM_LPARAM lParam)
{
    NM_MSGDATA data = { 0 };
    data.wParam = wParam;
    data.lParam = lParam;
    QCustomEvent e((QEvent::Type)msg, &data);
    switch (msg) {
    case NM_EM_LIMITTEXT:
        if (strcmp("QLineEdit", w->className()) == 0)
            ((QLineEdit *)w)->setMaxLength(wParam);
        else
            ((QMultiLineEdit *)w)->setMaxLength(wParam);
        break;
    }
#ifdef NOAH_HOST_PORT
    if (!noahGuiIsMain()) {
        NoahSend s = { w, &e, 0 };
        noahGuiCall(noahSend, &s);
        return s.ret;
    }
#endif
    return QApplication::sendEvent(w, &e);
}

int NM_PostMessage(QWidget *w, int msg, NM_WPARAM wParam, NM_LPARAM lParam)
{
    NM_MSGDATA *data = (NM_MSGDATA *)malloc(sizeof(NM_MSGDATA));
    data->wParam = wParam;
    data->lParam = lParam;
    QCustomEvent *e = new QCustomEvent((QEvent::Type)msg, data);
    QApplication::postEvent(w, e);
    return 0;
}

/* No size of `gbk` is known here, and no end of string is written. */
int NM_utf82gbk(const unsigned char *utf8, char *gbk)
{
    unsigned int n;
    const char *p;
    QString u;
    u = QString::fromUtf8((const char *)utf8);
    n = 0;
    QCString s;
    s = QTextCodec::codecForName("gbk")->fromUnicode(u);
    p = 0;
    p = s;
    n = qstrlen(p);
    if (gbk)
        memmove(gbk, p, n);
    return n;
}

/* Only the class "iacmedit" exists, an input field. */
QWidget *NM_CreateWindowEx(const char *cls, const char *title, unsigned int exStyle,
                           unsigned int style, int id, int x, int y, int w, int h, QWidget *parent, void *)
{
    char name[16];
    QString s(title);
    QWidget *widget = 0;
    sprintf(name, "%d", id);
    if (strcmp(cls, "iacmedit") == 0) {
        if (style & NM_ES_MULTILINE) {
            widget = new QMultiLineEdit(parent, name);
        } else {
            widget = new QLineEdit(s, parent, name);
            ((QLineEdit *)widget)->setDefInputMethods(21, 1);
        }
    }
    if (widget) {
        widget->setGeometry(x, y, w, h);
        widget->setFocus();
        if (strcmp("QMultiLineEdit", widget->className()) == 0) {
            QMultiLineEdit *edit = (QMultiLineEdit *)widget;
            edit->setText(s);
            edit->setWordWrap(QMultiLineEdit::WidgetWidth);
            edit->setWrapPolicy(QMultiLineEdit::AtWhiteSpace);
        } else if (strcmp("QLineEdit", widget->className()) == 0) {
            QLineEdit *edit = (QLineEdit *)widget;
            edit->setText(s);
            if (exStyle & NM_EDIT_NOFRAME)
                edit->setFrame(FALSE);
        }
        if (exStyle & NM_WINDOW_SHOW)
            widget->show();
    }
    return widget;
}

int NM_gb2312_conv_to_utf8(const unsigned char *from, unsigned char *to)
{
    if (to)
        memcpy((char *)to, (const char *)from, strlen((const char *)from) + 1);
    return strlen((const char *)from);
}

/* vendor: writes the end of the string at buf[size] when the text is longer */
unsigned int NM_GetWindowText(QWidget *w, char *buf, unsigned int size)
{
    QString s;
    QTextCodec *codec = QTextCodec::codecForName("gbk");
    QCString gbk;
    int n;
    if (!buf)
        return 0;
    if (strcmp("QLineEdit", w->className()) == 0)
        s = ((QLineEdit *)w)->text();
    else if (strcmp("QMultiLineEdit", w->className()) == 0)
        s = ((QMultiLineEdit *)w)->text();
    else
        s = w->caption();
    gbk = codec->fromUnicode(s);
    n = size < gbk.length() ? size : gbk.length();
    memcpy(buf, (const char *)gbk, n);
    buf[n] = 0;
    return n;
}

void NM_CopyRect(NM_RECT *to, const NM_RECT *from)
{
    if (!to || !from)
        return;
    memcpy(to, from, sizeof(NM_RECT));
}

int NM_SetWindowText(QWidget *w, const char *text)
{
    QString s(text);
    if (strcmp("QLineEdit", w->className()) == 0)
        ((QLineEdit *)w)->setText(s);
    else if (strcmp("QMultiLineEdit", w->className()) == 0)
        ((QMultiLineEdit *)w)->setText(s);
    else
        w->setCaption(s);
    return TRUE;
}

unsigned int NM_GetWindowTextLength(QWidget *w)
{
    if (strcmp("QLineEdit", w->className()) == 0)
        return ((QLineEdit *)w)->text().length();
    if (strcmp("QMultiLineEdit", w->className()) == 0)
        return ((QMultiLineEdit *)w)->text().length();
    return w->caption().length();
}
