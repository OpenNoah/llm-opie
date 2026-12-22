/* vlmdraw.cpp -- VLMDraw and the Draw_* functions (vendor unit
 * @0x5c2310..0x608d20; static initialiser @0x5f8798, after runOneTime).
 *
 * Written so far: the VLMDraw methods and the three functions that drive
 * a redraw (prepar_obj, drawStaticObj, drawDynamicObj). The Draw_*
 * functions and the measurement code follow; until then vlmpending.cpp
 * holds empty placeholders for the ones a new experiment calls.
 * Functions are in the vendor's order. */

#include "vlmdraw.h"
#include "vlmpainter.h"
#include "vldeps.h"          /* vlmLoadPixmap */
#include "vlmkernel.h"
#include "vlmcanvasview.h"     /* bitmap[] */
#include "vlmrealtimedata.h"
#include <qpixmap.h>
#include <qpointarray.h>
#include <stdlib.h>          /* getenv */
#include <stdio.h>           /* sprintf */
#include <math.h>
#include <string.h>          /* strcpy */
#include <qtextcodec.h>
#include "vlmath.h"


/* The unit's statics: the NK2 picture directory every NK2 unit gets
 * (0x6dea90, unused here), the painter the Draw_* functions use
 * (0x6dea94), the static and dynamic object pixmaps (0x6dea98, 0x6deaa0)
 * and the painter of the frame being run (0x6dea9c). Only the first has a
 * constructor. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";
static VLMPainter* s_painter;
static QPixmap* s_staticPixmap;
static VLMPainter* s_runPainter;
static QPixmap* s_dynamicPixmap;

/* The colour of the selection marks: black on a white background, else
 * white (setGndColor). */
unsigned int gn_FocusColor;

void VLMDraw::initRun()
{
}

/* Sets the alpha of every visible pixel to alpha (clamped to 0..1); the
 * image becomes 32-bit. Used for the objects' "flash" pictures (0.55). */
void makeTransparentImg(QImage* img, double alpha)
{
    if (alpha > 1.0)
        alpha = 1.0;
    else if (alpha < 0.0)
        alpha = 0.0;
    img->setAlphaBuffer(true);
    if (img->depth() < 24)
        *img = img->convertDepth(32);
    uchar* bits = img->bits();
    int h = img->height();
    int w = img->width();
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            if (bits[(y * w + x) * 4 + 3])
                bits[(y * w + x) * 4 + 3] = (uchar)(alpha * 255.0);
        }
    }
}

/* Copies every pixel of src that is not fully transparent onto dst (both
 * 32-bit; over the common size). An NK2 helper, but defined here. */
void NK2Merge2Image(QImage* dst, QImage* src)
{
    if (!dst || !src) {
        qWarning("NK2Merge2Image: image is null");
        return;
    }
    if (dst->depth() != 32 || src->depth() != 32) {
        qWarning("Image depth is not 32");
        return;
    }
    int dw = dst->width();
    int sw = src->width();
    int w = sw < dw ? sw : dw;
    int dh = dst->height();
    int sh = src->height();
    int h = sh < dh ? sh : dh;
    uchar* d = dst->bits();
    uchar* s = src->bits();
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            int so = (y * sw + x) * 4;
            int dof = (y * dw + x) * 4;
            if (s[so + 3]) {
                d[dof] = s[so];
                d[dof + 1] = s[so + 1];
                d[dof + 2] = s[so + 2];
                d[dof + 3] = s[so + 3];
            }
        }
    }
}

QImage* VLMDraw::dynamicObjImg()
{
    m_dynamicImage = s_dynamicPixmap->convertToImage();
    m_dynamicImage.setAlphaBuffer(true);
    return &m_dynamicImage;
}

QImage* VLMDraw::staticObjImg()
{
    m_staticImage = s_staticPixmap->convertToImage();
    m_staticImage.setAlphaBuffer(true);
    return &m_staticImage;
}

/* The static objects with the dynamic ones over them. */
void VLMDraw::mergeImage()
{
    m_image = s_staticPixmap->convertToImage();
    m_image.setAlphaBuffer(true);
    NK2Merge2Image(&m_image, dynamicObjImg());
}

/* A shaded ball of radius r: a disc of colour (c3, c2, c1), then each
 * pixel darkened with its distance from a highlight up and left of the
 * centre, plus 50. The shading writes c3 into the blue byte and c1 into
 * the red one, the reverse of the disc's QColor (vendor). */
QImage DrawBall(int r, int c1, int c2, int c3)
{
    QPixmap pm(2 * r + 2, 2 * r + 2, -1, QPixmap::DefaultOptim);
    VLMPainter p(&pm);
    QPen pen(p.pen());
    QBrush brush(p.brush());
    brush.setColor(QColor(c3, c2, c1));
    pen.setColor(QColor(c3, c2, c1));
    brush.setStyle(Qt::SolidPattern);
    p.setPen(pen);
    p.setBrush(brush);
    p.drawEllipse(1, 1, 2 * r, 2 * r);
    QImage img = pm.convertToImage();
    img.setAlphaBuffer(true);
    int w = img.width();
    int h = img.height();
    uchar* bits = img.bits();
    int c = (r + 1) - r / 5;
    int k = r + r / 5;
    for (int y = -c; y < h - c; y++) {
        for (int x = -c; x < w - c; x++, bits += 4) {
            if (!bits[3])
                continue;
            double d = sqrt(vlpow((double)y, 2) + vlpow((double)x, 2));
            int b = (int)(c3 - d * (c3 / k));
            int g = (int)(c2 - d * (c2 / k));
            int rr = (int)(c1 - d * (c1 / k));
            if (b < 0)
                b = 0;
            if (g < 0)
                g = 0;
            if (rr < 0)
                rr = 0;
            b += 50;
            g += 50;
            rr += 50;
            if (b > 255)
                b = 255;
            bits[0] = b;
            if (g > 255)
                g = 255;
            bits[1] = g;
            if (rr > 255)
                rr = 255;
            bits[2] = rr;
        }
    }
    img.setAlphaBuffer(true);
    return img;
}

/* v printed with `bit` decimals (0..9; 10 otherwise). */
void xiaoshu_bit(double v, int bit, char* buf)
{
    if (bit < 0)
        bit = -bit;
    switch (bit) {
    case 0: sprintf(buf, "%.0f", v); break;
    case 1: sprintf(buf, "%.1f", v); break;
    case 2: sprintf(buf, "%.2f", v); break;
    case 3: sprintf(buf, "%.3f", v); break;
    case 4: sprintf(buf, "%.4f", v); break;
    case 5: sprintf(buf, "%.5f", v); break;
    case 6: sprintf(buf, "%.6f", v); break;
    case 7: sprintf(buf, "%.7f", v); break;
    case 8: sprintf(buf, "%.8f", v); break;
    case 9: sprintf(buf, "%.9f", v); break;
    default: sprintf(buf, "%.10f", v); break;
    }
}

/* Runs pass_p kernel steps of S_movin (= PHY_S) seconds each, drawing
 * the trails of the objects that have them (from the old to the new
 * pixel position) into p, or else into the static layer. Returns 0; 3
 * at a stop time (stop_t, then advanced by STOP_T); 2 when an object
 * leaves the +-30000 pixel range (vendor: returns at once, leaving the
 * pen set and the static layer's painter active). */
int movin(VLMPainter* p)
{
    int ox[50], oy[50];
    int i, j, k;
    int n = pass_p;
    int stop = 0;
    VLMPainter* pt;

    S_movin = PHY_S;
    if (!p) {
        pt = s_painter;
        pt->begin(s_staticPixmap);
    } else
        pt = p;
    QPen pen0(pt->pen());
    QPen pen(pt->pen());
    for (j = 0; j < n; j++) {
        PHY_t += S_movin;
        if (fabs(PHY_t - stop_t) < S_movin && stop_t > 0)
            stop = 1;
        for (i = 0; i < 50; i++) {
            ox[i] = s_obj[i].i348;
            oy[i] = s_obj[i].i352;
        }
        kernel();
        for (k = 0; k < 50; k++) {
            S_OBJ* o = &s_obj[k];
            if (o->i0 == 0)
                break;
            if (fabs(CENTRX + o->d152 / ENLARGE + 0.5) > 30000.0
                || fabs(CENTRY - o->d160 / ENLARGE + 0.5) > 30000.0)
                return 2;
            if (o->i376 && o->i120) {
                double x = ox[k];
                double y = oy[k];
                if (x != o->i348 || y != o->i352) {
                    pen.setColor(QColor(o->i360, 0xffffffff));
                    pen.setWidth(draw_width);
                    pt->setPen(pen);
                    pt->moveTo((int)x, (int)y);
                    pt->lineTo(o->i348, o->i352);
                }
            }
            /* the data window follows the last step, an object's
             * marked time and the stop time */
            if (n - 1 == j) {
                if (DATA_OUT == k)
                    VLMRealTimeData::updateWindow();
            } else if (o->c412 == 1 && fabs(PHY_t - o->d424) < S_movin * 0.001) {
                if (DATA_OUT == k)
                    VLMRealTimeData::updateWindow();
            } else if (fabs(PHY_t - stop_t) < S_movin * 0.001 && stop_t > 0) {
                if (DATA_OUT == k)
                    VLMRealTimeData::updateWindow();
            }
            double vx = (o->d168 - o->d312) / S_movin;
            double vy = (o->d176 - o->d320) / S_movin;
            o->d312 = o->d168;
            o->d320 = o->d176;
            o->d296 = o->d152;
            o->d304 = o->d160;
            o->d328 = vx;
            o->d336 = vy;
        }
        if (stop == 1) {
            stop_t += STOP_T;
            pt->setPen(pen0);
            if (!p)
                pt->end();
            return 3;
        }
    }
    pt->setPen(pen0);
    if (!p)
        pt->end();
    return 0;
}

int VLMDraw::runStep(VLMPainter* p)
{
    return movin(p);
}

/* The moving objects' pictures, at their pixel positions: into the
 * running frame's painter, or else into the dynamic layer. */
void Draw_objs()
{
    VLMPainter* p = s_runPainter;
    if (!p) {
        p = s_painter;
        p->begin(s_dynamicPixmap);
    }
    for (int i = 0; i < 50; i++) {
        S_OBJ* o = &s_obj[i];
        if (o->i0 == 0)
            break;
        if (o->i120)
            p->drawImage(o->i348 + o->i388, o->i352 + o->i392, bitmap[i], 0, 0, -1, -1);
    }
    if (!s_runPainter)
        p->end();
}

/* Fresh 320x214 pixmaps for both object layers. (The vendor's code has the
 * allocation in both arms of each test, hence this shape.) */
void VLMDraw::initCanvas()
{
    if (s_staticPixmap) {
        delete s_staticPixmap;
        s_staticPixmap = 0;
        s_staticPixmap = new QPixmap(320, 214, -1, QPixmap::DefaultOptim);
    } else
        s_staticPixmap = new QPixmap(320, 214, -1, QPixmap::DefaultOptim);
    if (s_dynamicPixmap) {
        delete s_dynamicPixmap;
        s_dynamicPixmap = 0;
        s_dynamicPixmap = new QPixmap(320, 214, -1, QPixmap::DefaultOptim);
    } else
        s_dynamicPixmap = new QPixmap(320, 214, -1, QPixmap::DefaultOptim);
}

VLMDraw::VLMDraw()
{
    s_staticPixmap = 0;
    s_dynamicPixmap = 0;
    s_runPainter = 0;
    s_painter = new VLMPainter();
}

VLMDraw::~VLMDraw()
{
    if (s_staticPixmap) {
        delete s_staticPixmap;
        s_staticPixmap = 0;
    }
    if (s_dynamicPixmap) {
        delete s_dynamicPixmap;
        s_dynamicPixmap = 0;
    }
    if (s_painter) {
        delete s_painter;
        s_painter = 0;
    }
}

/* A w x h board picture, filled with the "board" texture. */
QImage DrawBoard(int w, int h)
{
    if (w < 1 && h < 1)
        return QImage();
    QPixmap tex = vlmLoadPixmap(QString("board"));
    QPixmap pm(w, h, -1, QPixmap::DefaultOptim);
    VLMPainter p(&pm);
    QBrush brush(p.brush());
    brush.setPixmap(tex);
    brush.setStyle(Qt::CustomPattern);
    QPen pen(p.pen());
    pen.setStyle(Qt::NoPen);
    p.setPen(pen);
    p.setBrush(brush);
    p.drawRect(0, 0, w, h);
    QImage img = pm.convertToImage();
    img.setAlphaBuffer(true);
    return img;
}

/* A w x h block tilted by angle degrees (measured from the other side
 * when dir is 1): its bounding box, with the rotated rectangle filled
 * with the "huakuai" texture. */
QImage DrawBlock(double w, double h, double angle, int dir)
{
    double t = angle;
    if (dir == 1)
        t = 90.0 - angle;
    double r = t * 0.017453292519943295;
    double s = sin(r);
    int a = (int)(s * h);
    if (a < 0)
        a = -a;
    double c = cos(r);
    int b = (int)(c * w);
    if (b < 0)
        b = -b;
    int W = b + a;
    if (W != 0) {
        int sw = (int)(s * w);
        if (sw < 0)
            sw = -sw;
        int ch = (int)(h * c);
        if (ch < 0)
            ch = -ch;
        int H = ch + sw;
        if (H != 0) {
            QPixmap tex = vlmLoadPixmap(QString("huakuai"));
            QPixmap pm(W, H, -1, QPixmap::DefaultOptim);
            VLMPainter p(&pm);
            QBrush brush(p.brush());
            brush.setPixmap(tex);
            brush.setStyle(Qt::CustomPattern);
            QPen pen(p.pen());
            pen.setStyle(Qt::NoPen);
            p.setPen(pen);
            p.setBrush(brush);
            QPointArray pa(4);
            pa[0] = QPoint(0, sw);
            pa[1] = QPoint(a, H);
            pa[2] = QPoint(W, ch);
            pa[3] = QPoint(b, 0);
            p.drawPolygon(pa, false, 0, -1);
            QImage img = pm.convertToImage();
            img.setAlphaBuffer(true);
            return img;
        }
    }
    puts(">>>warning:  DrawBlock faild");
    return QImage();
}

/* A w x h right-angled slope, "board" textured; dir picks the corner
 * of the right angle (0 bottom right, 1 bottom left, 2 top left, else
 * the triangle (0,0) (w,h) (0,h)). */
QImage DrawBevel(int w, int h, int dir)
{
    QPixmap tex = vlmLoadPixmap(QString("board"));
    QPixmap pm(w, h, -1, QPixmap::DefaultOptim);
    VLMPainter p(&pm);
    QBrush brush(p.brush());
    brush.setPixmap(tex);
    brush.setStyle(Qt::CustomPattern);
    QPen pen(p.pen());
    pen.setStyle(Qt::NoPen);
    p.setPen(pen);
    p.setBrush(brush);
    QPointArray pa(3);
    if (dir == 0) {
        pa[0] = QPoint(0, h);
        pa[1] = QPoint(w, h);
        pa[2] = QPoint(w, 0);
    } else if (dir == 1) {
        pa[0] = QPoint(0, 0);
        pa[1] = QPoint(0, h);
        pa[2] = QPoint(w, h);
    } else if (dir == 2) {
        pa[0] = QPoint(0, 0);
        pa[1] = QPoint(0, h);
        pa[2] = QPoint(w, 0);
    } else {
        pa[0] = QPoint(0, 0);
        pa[1] = QPoint(w, h);
        pa[2] = QPoint(0, h);
    }
    p.drawPolygon(pa, false, 0, -1);
    QImage img = pm.convertToImage();
    img.setAlphaBuffer(true);
    return img;
}

/* The objects in the dynamic layer, when not running: boards and slopes,
 * then balls, then the blocks, which sit on a board's top or a slope's
 * face (they are clamped onto it here). A picture missing from bitmap[]
 * is redrawn first. The object being adjusted gets its outline and
 * corner marks. */
void Draw_obj()
{
    int i, k;
    double x, y, r;
    S_OBJ* o;
    S_OBJ* p;

    s_painter->begin(s_dynamicPixmap);
    QPen pen0(s_painter->pen());
    QPen pen(s_painter->pen());
    QBrush brush0(s_painter->brush());
    QBrush brush(s_painter->brush());

    /* boards and slopes */
    for (i = 0; i < 50; i++) {
        o = &s_obj[i];
        if (o->i0 == 0)
            break;
        if (o->i120 == 0 || o->i0 == 2 || o->i0 == 1)
            continue;
        o->d152 = o->d232;
        o->d160 = o->d240;
        o->i348 = (int)(CENTRX + o->d232 / ENLARGE + 0.5);
        o->i352 = (int)(CENTRY - o->d240 / ENLARGE + 0.5);
        if (bitmap[i].isNull()) {
            if (o->i0 == 4) {
                if (o->d8 <= 0.0)
                    o->d8 = 26.0;
                if (o->d16 <= 0.0)
                    o->d8 = 15.0;       /* vendor: d8, not d16 */
                bitmap[i] = DrawBevel((int)o->d8, (int)o->d16, o->i76);
            } else {
                if (o->d8 <= 0.0)
                    o->d8 = 40.0;
                if (o->d16 <= 0.0)
                    o->d8 = 2.0;        /* vendor: d8, not d16 */
                bitmap[i] = DrawBoard((int)o->d8, (int)o->d16);
            }
        }
        QPixmap pm;
        pm.convertFromImage(bitmap[i], QPixmap::Auto);
        s_painter->drawPixmap(o->i348 + o->i388, o->i352 + o->i392, pm, 0, 0, -1, -1);
        if (adjust_key == 1 && i == PHY_NO) {
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
            brush.setStyle(Qt::NoBrush);
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
            if (o->i0 == 3) {
                s_painter->Rectangle(o->i348 + o->i388, o->i352 + o->i392,
                                     o->i348 + o->i396, o->i352 + o->i400);
                pen.setColor(QColor(~gn_FocusColor, 0xffffffff));
                brush.setColor(QColor(gn_FocusColor, 0xffffffff));
                brush.setStyle(Qt::SolidPattern);
                s_painter->setPen(pen);
                s_painter->setBrush(brush);
                s_painter->Rectangle(o->i348 + o->i388 - 4, o->i352 + o->i392 - 4,
                                     o->i348 + o->i388 + 4, o->i352 + o->i392 + 4);
                s_painter->Rectangle(o->i348 + o->i396 - 4, o->i352 + o->i392 - 4,
                                     o->i348 + o->i396 + 4, o->i352 + o->i392 + 4);
                s_painter->Rectangle(o->i348 + o->i388 - 4, o->i352 + o->i400 - 4,
                                     o->i348 + o->i388 + 4, o->i352 + o->i400 + 4);
                s_painter->Rectangle(o->i348 + o->i396 - 4, o->i352 + o->i400 - 4,
                                     o->i348 + o->i396 + 4, o->i352 + o->i400 + 4);
            }
            if (o->i0 == 4) {
                QPointArray pa(3);
                pa[0] = QPoint(o->i348 + o->i388, o->i352 + o->i400);
                pa[1] = QPoint(o->i348 + o->i396, o->i352 + o->i400);
                if (o->i76 == 0)
                    pa[2] = QPoint(o->i348 + o->i396, o->i352 + o->i392);
                else if (o->i76 == 1)
                    pa[2] = QPoint(o->i348 + o->i388, o->i352 + o->i392);
                s_painter->drawPolygon(pa, false, 0, 3);
                pen.setColor(QColor(~gn_FocusColor, 0xffffffff));
                brush.setColor(QColor(gn_FocusColor, 0xffffffff));
                brush.setStyle(Qt::SolidPattern);
                s_painter->setPen(pen);
                s_painter->setBrush(brush);
                s_painter->Rectangle(pa[0].x() - 4, pa[0].y() - 4, pa[0].x() + 4, pa[0].y() + 4);
                s_painter->Rectangle(pa[1].x() - 4, pa[1].y() - 4, pa[1].x() + 4, pa[1].y() + 4);
                s_painter->Rectangle(pa[2].x() - 4, pa[2].y() - 4, pa[2].x() + 4, pa[2].y() + 4);
            }
        }
    }

    /* balls */
    for (i = 0; i < 50; i++) {
        o = &s_obj[i];
        if (o->i0 == 0)
            break;
        if (o->i120 == 0 || o->i0 == 2 || o->i0 == 3 || o->i0 == 4)
            continue;
        o->d152 = o->d232;
        o->d160 = o->d240;
        o->i348 = (int)(CENTRX + o->d232 / ENLARGE + 0.5);
        o->i352 = (int)(CENTRY - o->d240 / ENLARGE + 0.5);
        if (bitmap[i].isNull())
            bitmap[i] = DrawBall((int)o->d288, 100, 255, 100);
        QPixmap pm;
        pm.convertFromImage(bitmap[i], QPixmap::Auto);
        s_painter->drawPixmap(o->i348 + o->i388, o->i352 + o->i392, pm, 0, 0, -1, -1);
        if (adjust_key == 1 && i == PHY_NO) {
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
            brush.setStyle(Qt::NoBrush);
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
            S_OBJ* a = &s_obj[PHY_NO];
            s_painter->Ellipse(a->i348 - a->i356, a->i352 - a->i356,
                               a->i348 + a->i356, a->i352 + a->i356);
        }
    }

    /* blocks, on the board or slope s_obj[i72] */
    for (i = 0; i < 50; i++) {
        o = &s_obj[i];
        if (o->i0 == 0)
            break;
        if (o->i120 == 0 || o->i0 != 2)
            continue;
        k = o->i72;
        p = &s_obj[k];
        if (p->i0 == 3) {
            o->d240 = p->d16 * 0.5 + p->d240 + o->d16 * 0.5;
            if (adjust_key == 1 && k == PHY_NO) {
                x = p->d232 + o->d96;
                o->d232 = x;
            } else {
                x = o->d232;
                o->d96 = x - s_obj[k].d232;
            }
            if (x < s_obj[k].d232 + s_obj[k].d8 * -0.5) {
                x = s_obj[k].d8 * -0.5 + s_obj[k].d232 + o->d8 / 50.0;
                o->d232 = x;
            }
            if (s_obj[k].d232 + s_obj[k].d8 * 0.5 < x) {
                x = s_obj[k].d8 * 0.5 + s_obj[k].d232 + o->d8 / -50.0;
                o->d232 = x;
            }
            y = o->d240;
            o->d152 = x;
            o->d160 = y;
            o->i348 = (int)(CENTRX + x / ENLARGE + 0.5);
            o->i352 = (int)(CENTRY - y / ENLARGE + 0.5);
            if (bitmap[i].isNull())
                bitmap[i] = DrawBlock(o->d8, o->d16, 0, 0);
            QPixmap pm;
            pm.convertFromImage(bitmap[i], QPixmap::Auto);
            s_painter->drawPixmap(o->i348 + o->i388, o->i352 + o->i392, pm, 0, 0, -1, -1);
            if (adjust_key == 1 && i == PHY_NO) {
                pen.setColor(QColor(gn_FocusColor, 0xffffffff));
                brush.setStyle(Qt::NoBrush);
                s_painter->setPen(pen);
                s_painter->setBrush(brush);
                s_painter->Rectangle(o->i348 + o->i388, o->i352 + o->i392,
                                     o->i348 + o->i396, o->i352 + o->i400);
            }
        } else if (p->i0 == 4) {
            if (adjust_key == 1 && PHY_NO == k) {
                x = p->d232 + o->d96;
                o->d232 = x;
                o->d240 = p->d240 + o->d104;
            } else {
                x = o->d232;
                o->d96 = x - s_obj[k].d232;
            }
            /* keep the block on the slope's face: x within the face, y
             * on it (the slope's centre is its bounding box's) */
            int a = o->i76;
            if (a == 0) {
                r = o->d56 * 0.017453292519943295;
                if (x + o->d16 * 0.5 * sin(r) < s_obj[k].d232 + (s_obj[k].d8 + s_obj[k].d8) / -3.0) {
                    x = (s_obj[k].d8 + s_obj[k].d8) / -3.0 + s_obj[k].d232 + o->d8 / 100.0
                        + sin(r) * o->d16 * -0.5;
                    o->d232 = x;
                }
                if (s_obj[k].d232 + s_obj[k].d8 / 3.0 < x + o->d16 * 0.5 * sin(r)) {
                    x = s_obj[k].d8 / 3.0 + s_obj[k].d232 + o->d8 / -100.0
                        + sin(r) * o->d16 * -0.5;
                    o->d232 = x;
                }
            } else if (a == 1) {
                r = o->d64 * 0.017453292519943295;
                if (x + o->d16 * -0.5 * sin(r) < s_obj[k].d232 + s_obj[k].d8 / -3.0) {
                    x = s_obj[k].d8 / -3.0 + s_obj[k].d232 + o->d8 / 100.0
                        + sin(r) * o->d16 * 0.5;
                    o->d232 = x;
                }
                if (s_obj[k].d232 + (s_obj[k].d8 + s_obj[k].d8) / 3.0 < x + o->d16 * -0.5 * sin(r)) {
                    x = (s_obj[k].d8 + s_obj[k].d8) / 3.0 + s_obj[k].d232 + o->d8 / -100.0
                        + sin(r) * o->d16 * 0.5;
                    o->d232 = x;
                }
            }
            if (a == 0) {
                r = o->d56 * 0.017453292519943295;
                double b = (s_obj[k].d8 + s_obj[k].d8) / -3.0 + s_obj[k].d232;
                o->d240 = s_obj[k].d16 / -3.0 + s_obj[k].d240 + (x - b) * vltan(r)
                          + o->d16 * 0.5 / cos(r);
            } else if (a == 1) {
                r = o->d64 * 0.017453292519943295;
                double b = (s_obj[k].d8 + s_obj[k].d8) / 3.0 + s_obj[k].d232;
                o->d240 = s_obj[k].d16 / -3.0 + s_obj[k].d240 + (b - x) * vltan(r)
                          + o->d16 * 0.5 / cos(r);
            }
            x = o->d232;
            y = o->d240;
            o->d104 = y - s_obj[o->i72].d240;
            o->i348 = (int)(CENTRX + x / ENLARGE + 0.5);
            o->i352 = (int)(CENTRY - y / ENLARGE + 0.5);
            o->d152 = x;
            o->d160 = y;
            if (bitmap[i].isNull())
                bitmap[i] = DrawBlock(o->d8, o->d16, o->i76 == 0 ? o->d56 : o->d64, 0);
            QPixmap pm;
            pm.convertFromImage(bitmap[i], QPixmap::Auto);
            s_painter->drawPixmap(o->i348 + o->i388, o->i352 + o->i392, pm, 0, 0, -1, -1);
            if (adjust_key == 1 && PHY_NO == i) {
                pen.setColor(QColor(gn_FocusColor, 0xffffffff));
                brush.setStyle(Qt::NoBrush);
                s_painter->setPen(pen);
                s_painter->setBrush(brush);
                QPointArray pa(4);
                S_OBJ* s = &s_obj[PHY_NO];
                if (s_obj[i].i76 == 0) {
                    r = s_obj[i].d56 * 0.017453292519943295;
                    pa[0] = QPoint(s->i348 + s->i388,
                                   (int)(s->i352 + s->d8 / ENLARGE * sin(r) + s->i392));
                    pa[1] = QPoint((int)(s->i348 + s->d8 / ENLARGE * cos(r) + s->i388),
                                   s->i352 + s->i392);
                    pa[2] = QPoint(s->i348 + s->i396,
                                   (int)(s->i352 + s->d16 / ENLARGE * cos(r) + s->i392));
                    pa[3] = QPoint((int)(s->i348 + s->d16 / ENLARGE * sin(r) + s->i388),
                                   s->i352 + s->i400);
                } else if (s->i76 == 1) {
                    r = s_obj[i].d64 * 0.017453292519943295;
                    pa[0] = QPoint(s->i348 + s->i388,
                                   (int)(s->i352 + s->d8 / ENLARGE * cos(r) + s->i392));
                    pa[1] = QPoint((int)(s->i348 + s->d8 / ENLARGE * sin(r) + s->i388),
                                   s->i352 + s->i392);
                    pa[2] = QPoint(s->i348 + s->i396,
                                   (int)(s->i352 + s->d16 / ENLARGE * sin(r) + s->i392));
                    pa[3] = QPoint((int)(s->i348 + s->d16 / ENLARGE * cos(r) + s->i388),
                                   s->i352 + s->i400);
                }
                s_painter->drawPolygon(pa, false, 0, 4);
            }
        }
    }
    s_painter->setPen(pen0);
    s_painter->setBrush(brush0);
    s_painter->end();
}

/* The text boxes (zhu_shi_s; at most 100, to the first unused one), into
 * the static pixmap: each line of the box under the previous one, in the
 * box's colour and size; the box being adjusted (adjust_key 1000) gets a
 * focus frame. (vendor: an unused QString, and the painter's pen, brush
 * and font are not restored.) */
void Draw_zhu_shi_s()
{
    QString unused;
    s_painter->begin(s_staticPixmap);
    QBrush brush(s_painter->brush());
    QPen pen(s_painter->pen());
    QFont font(s_painter->font());
    brush.setStyle(Qt::NoBrush);
    s_painter->setBrush(brush);
    for (int i = 0; i < 100; i++) {
        ZHU_SHI_S* z = &zhu_shi_s[i];
        if (z->i0 == 0)
            break;
        pen.setColor(QColor(z->i24, 0xffffffff));
        font.setPointSize(z->i36);
        s_painter->setPen(pen);
        s_painter->setFont(font);
        int h = s_painter->fontMetrics().height();
        int y = h;
        for (unsigned int k = 0; k < z->l48.count(); k++) {
            s_painter->drawText(z->i4, z->i8 + y, z->l48[k], -1);
            y += h;
        }
        if (adjust_key == 1000 && i == PHY_NO) {
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
            s_painter->setPen(pen);
            s_painter->Rectangle(z->i4 - 2, z->i8 - 2, z->i4 + 2 + z->i12, z->i8 + 2 + z->i16);
        }
    }
    s_painter->end();
}

/* The static objects, back to front. */
void drawStaticObj()
{
    Draw_zhu_shi_s();
    Draw_ding_zi();
    Draw_hua_lun();
    Draw_Z();
    Draw_M();
    Draw_E();
    Draw_EA();
    Draw_BA();
    Draw_TB();
    Draw_CT();
}

/* A text with its {name} variable references replaced by the values, in
 * the GBK bytes (at most 1000): text_out_bit > 0 formats a value with
 * that many significant digits (gcvt), < 0 by xiaoshu_bit, 0 keeps the
 * variable's text. After each replacement the scan starts again from the
 * front. (vendor: a reference to an unknown variable, or {}, returns the
 * original text with no replacement at all; the text_obj_bl call there
 * has its result dropped. The values are looked up by name again for
 * each use, and the text is not NUL-terminated when it reaches 1000
 * bytes.) */
QString str_bl_to_str(QString s)
{
    QString name;
    QCString cs = QTextCodec::codecForName("GBK")->fromUnicode(s);
    char num[50];
    char nm[100];
    char src[1000];
    char out[1002];
    int i, j, k, m;

    strcpy(src, cs.data());
    i = 0;
    for (;;) {
        if (src[i] == 0)
            break;
        if (src[i] != '{') {
            i++;
            if (i >= 1000)
                break;
            continue;
        }
        k = i + 1;
        if (k >= 1000)
            break;
        if (src[k] == 0) {
            i = k;
            continue;
        }
        j = k;
        if (src[k] != '}') {
            for (;;) {
                j++;
                if (j == 1000 || src[j] == 0)
                    break;
                if (src[j] == '}')
                    break;
            }
            if (j == 1000 || src[j] == 0) {
                i = k;
                continue;
            }
        }
        for (m = k; m < j; m++)
            nm[m - i - 1] = src[m];
        nm[m - i - 1] = 0;
        name = QTextCodec::codecForName("GBK")->toUnicode(nm);
        if (myallbl.nametoindex(name) == -1) {
            name = QString::number(text_obj_bl(name), 'g', 6);
            return s;
        }
        QTextCodec* gbk = QTextCodec::codecForName("GBK");
        cs = gbk->fromUnicode(myallbl.b[myallbl.nametoindex(name)].value);
        strcpy(num, cs.data());
        double v = myallbl.b[myallbl.nametoindex(name)].value.toDouble();
        if (text_out_bit > 0)
            gcvt(v, text_out_bit, num);
        if (text_out_bit < 0)
            xiaoshu_bit(v, text_out_bit, num);
        for (m = 0; m < i; m++)
            out[m] = src[m];
        if (m < 1000) {
            if (num[0] != 0) {
                char c = num[0];
                char* q = num;
                do {
                    out[m] = c;
                    m++;
                    if (m >= 1000)
                        goto again;
                    c = *++q;
                } while (c != 0);
            }
            out[m] = src[j + 1];
            if (src[j + 1] != 0) {
                char* q = &src[j + 2];
                char* p = &out[m + 1];
                for (m = m + 1; m < 1000; m++) {
                    char c = *q++;
                    *p = c;
                    if (c == 0)
                        break;
                    p++;
                }
            }
        }
    again:
        strcpy(src, out);
        i = 0;
    }
    name = QTextCodec::codecForName("GBK")->toUnicode(src);
    return name;
}

/* The notes (zhu_shi; at most 100, to the first of kind 0): each
 * non-empty text, with its variables filled in, at its position in its
 * size and colour; kind 2 framed with a shadow. The note being adjusted
 * (adjust_key 62) gets a focus frame. The text width is kept in i8. */
void Draw_zhu_shi(int)
{
    QString t;
    VLMPainter* p = s_runPainter;
    if (!p) {
        p = s_painter;
        p->begin(s_dynamicPixmap);
    }
    QPen pen0(p->pen());
    QPen pen(p->pen());
    QBrush brush0(p->brush());
    QBrush brush(p->brush());
    QFont font0(p->font());
    QFont font(p->font());
    brush.setStyle(Qt::NoBrush);
    for (int i = 0; i < 100; i++) {
        ZHU_SHI* z = &zhu_shi[i];
        if (z->i40 == 0)
            break;
        if (z->s44 == "")
            continue;
        font.setPointSize(z->i32);
        p->setFont(font);
        pen.setColor(QColor(z->i20, 0xffffffff));
        p->setPen(pen);
        p->setBrush(brush);
        t = str_bl_to_str(z->s44);
        int x = z->i0;
        int y = z->i4;
        int w = p->fontMetrics().width(t, -1);
        int h = p->fontMetrics().height();
        z->i8 = w;
        if (z->i40 == 2) {
            p->Rectangle(x - 2, y - 2, x + w + 2, y + h + 2);
            p->moveTo(x + 1, y + h + 3);
            p->lineTo(x + 1, y + h + 5);
            p->lineTo(x + w + 5, y + h + 5);
            p->lineTo(x + w + 5, y + 3);
            p->lineTo(x + w + 3, y + 3);
        }
        p->drawText(x, y + h, t, -1);
        if (adjust_key == 62 && i == PHY_NO) {
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
            p->setPen(pen);
            p->Rectangle(x - 2, y - 2, w + x + 5, y + h + 5);
        }
    }
    p->setFont(font0);
    p->setPen(pen0);
    p->setBrush(brush0);
    if (!s_runPainter)
        p->end();
}

/* The links, fixed points, measurements and labels, then the moving
 * objects (with their trails while running) and their vectors. */
void drawDynamicObj()
{
    Draw_TH(0);
    Draw_E_TH(0);
    Draw_SH(0);
    Draw_E_SH(0);
    Draw_GAN(0);
    Draw_E_GAN(0);
    Draw_gu_ding_dian();
    Draw_gdd_v(0);
    Draw_du_lianxian(0);
    Draw_du_liang(0);
    Draw_zhu_shi(0);
    if (start_key == 1)
        Draw_objs();
    else
        Draw_obj();
    Draw_obj_v(0);
}

/* One frame of the running experiment, drawn with the caller's painter. */
void VLMDraw::runOneTime(VLMPainter* p)
{
    s_runPainter = p;
    drawDynamicObj();
    s_runPainter = 0;
}

/* Brings the model up to date for drawing: the force-field flags from the
 * field names, the objects' positions and speeds, the rope lengths, the
 * measurements, program 0 and the variables; when not running, one kernel
 * step. Then draws both layers. */
void prepar_obj()
{
    int i;
    S_OBJ* s;

    if (ZZ_name[0] != "")
        FORCE_Z = 1;
    else
        FORCE_Z = 0;
    if (MMM_name[0] != "")
        F_NEWTON = 1;
    else
        F_NEWTON = 0;
    if (EE_name[0] != "")
        F_E = 1;
    else
        F_E = 0;
    if (EA_name[0] != "")
        F_EA = 1;
    else
        F_EA = 0;
    if (BA_name[0] != "")
        F_BA = 1;
    else
        F_BA = 0;
    if (TB_name[0] != "")
        TB_FUN = 1;
    else
        TB_FUN = 0;
    if (CT_name[0] != "")
        CT_FUN = 1;
    else
        CT_FUN = 0;
    if (TH_name[0] != "")
        F_TH = 1;
    else
        F_TH = 0;
    if (E_TH_name[0] != "")
        EACH_TH = 1;
    else
        EACH_TH = 0;
    if (SH_name[0] != "")
        F_SH = 1;
    else
        F_SH = 0;
    if (E_SH_name[0] != "")
        EACH_SH = 1;
    else
        EACH_SH = 0;
    if (GAN_name[0] != "")
        F_GAN = 1;
    else
        F_GAN = 0;
    if (E_GAN_name[0] != "")
        EACH_GAN = 1;
    else
        EACH_GAN = 0;

    for (i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        deal_mukuai_positoin(i, 0);
    }
    for (i = 0; i < 50; i++) {
        s = &s_obj[i];
        if (s->i0 == 0)
            break;
        s->d296 = s->d152 = s->d232;
        s->d304 = s->d160 = s->d240;
        s->d216 = s->d264;
        s->d168 = s->d248;
        s->d176 = s->d256;
        deal_mukuai_sudu(i, 0);
        s->d312 = s->d168;
        s->d320 = s->d176;
        s->d184 = 0;
        s->d192 = 0;
        s->d328 = 0;
        s->d336 = 0;
        s->i348 = (int)(CENTRX + s->d232 / ENLARGE + 0.5);
        s->i352 = (int)(CENTRY - s->d240 / ENLARGE + 0.5);
        s->i356 = (int)(s->d288 / ENLARGE + 0.5);
        if (s->i356 < 3)
            s->i356 = 3;
    }
    /* No bound: the list ends at the first unnamed rope. */
    for (i = 0; ; i++) {
        if (SH_name[i] == "")
            break;
        jisuan_sheng_ding_c(i, 0);
    }
    jisuan_du_liang();
    runcx(0);
    write_bl_back();
    if (start_key != 0) {
        drawStaticObj();
        return;
    }

    kernel();
    for (i = 0; i < 50; i++) {
        s = &s_obj[i];
        if (s->i0 == 0)
            break;
        s->d296 = s->d152 = s->d232;
        s->d304 = s->d160 = s->d240;
        s->d216 = s->d264;
        if (start_key == 1) {
            s->d184 = (s->d168 - s->d248) / S_movin;
            s->d192 = (s->d176 - s->d256) / S_movin;
        }
        s->d168 = s->d248;
        s->d176 = s->d256;
        deal_mukuai_sudu(i, 0);
        s->i348 = (int)(CENTRX + s->d232 / ENLARGE + 0.5);
        s->i352 = (int)(CENTRY - s->d240 / ENLARGE + 0.5);
    }
    jisuan_du_liang();
    runcx(0);
    write_bl_back();
    for (i = 0; i < 50; i++) {
        s = &s_obj[i];
        if (s->i0 == 0)
            break;
        s->i348 = (int)(CENTRX + s->d232 / ENLARGE + 0.5);
        s->i352 = (int)(CENTRY - s->d240 / ENLARGE + 0.5);
    }
    drawStaticObj();
    drawDynamicObj();
}

QImage* VLMDraw::preparDraw()
{
    initCanvas();
    prepar_obj();
    mergeImage();
    return &m_image;
}

void VLMDraw::drawFlash(VLMPainter* p)
{
    draw_flash(p);
}
