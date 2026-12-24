/* vlmdraw.cpp -- VLMDraw and the Draw_* functions (vendor unit
 * @0x5c2310..0x608d20; static initialiser @0x5f8798, after runOneTime).
 *
 * VLMDraw and the functions that drive a redraw, the measurement code (the
 * variables an experiment's texts and programs use: jisuan_du_liang,
 * write_bl_back, text_obj_bl), the drawing of every kind of apparatus, the
 * vectors and the strobe images.
 * Functions are in the vendor's order. */

#include "vlmdraw.h"
#include "vlmpainter.h"
#include "vldeps.h"          /* vlmLoadPixmap */
#include "vlmkernel.h"
#include "vlmcanvasview.h"     /* bitmap[] */
#include "vlmrealtimedata.h"
#include <qpixmap.h>
#include <qpointarray.h>
#include <qwidget.h>
#include <stdlib.h>          /* getenv */
#include <stdio.h>           /* sprintf */
#include <math.h>
#include <string.h>          /* strcpy */
#include <time.h>
#include <qtextcodec.h>
#include <qregexp.h>
#include <qstringlist.h>
#include "vlmath.h"
#include "vlmpositionsetwnd.h"


/* The unit's statics: the NK2 picture directory every NK2 unit gets
 * (0x6dea90, unused here), the painter the Draw_* functions use
 * (0x6dea94), the static and dynamic object pixmaps (0x6dea98, 0x6deaa0)
 * and the painter of the frame being run (0x6dea9c). Only the first has a
 * constructor. */
static VLMPainter* s_painter;
static QPixmap* s_staticPixmap;
static VLMPainter* s_runPainter;
static QPixmap* s_dynamicPixmap;
#ifdef NOAH_HOST_RESIZE
int vlmSceneW = 320, vlmSceneH = 214;   /* the canvas's: VLMCanvasView::resizeEvent */
#define SCENE_SIZE vlmSceneW, vlmSceneH
#else
#define SCENE_SIZE 320, 214
#endif

/* The colour of the selection marks: black on a white background, else
 * white (setGndColor). */
unsigned int gn_FocusColor = 0xffffff;

void VLMDraw::initRun()
{
}

void VLMDraw::unused1()
{
}

void VLMDraw::unused2()
{
}

void VLMDraw::unused3()
{
}

void VLMDraw::unused4()
{
}

void VLMDraw::unused5()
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
    VLMPainter pt(&pm);
    QPen pen(pt.pen());
    QBrush brush(pt.brush());
    brush.setColor(QColor(c3, c2, c1));
    pen.setColor(QColor(c3, c2, c1));
    brush.setStyle(Qt::SolidPattern);
    pt.setPen(pen);
    pt.setBrush(brush);
    pt.drawEllipse(1, 1, 2 * r, 2 * r);
    QImage img = pm.convertToImage();
    img.setAlphaBuffer(true);
    int w = img.width();
    int h = img.height();
    uchar* bits = img.bits();
    int c = (r + 1) - r / 5;
    int k = r + r / 5;
    int k3 = c3 / k;
    int k2 = c2 / k;
    int k1 = c1 / k;
    for (int y = -c; y < h - c; y++, bits += w * 4) {
        uchar* p = bits;
        for (int x = -c; x < w - c; x++, p += 4) {
            if (!p[3])
                continue;
            double d = sqrt(vlpow((double)y, 2) + vlpow((double)x, 2));
            int b = (int)(c3 - d * k3);
            int g = (int)(c2 - d * k2);
            int rr = (int)(c1 - d * k1);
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
            p[0] = b;
            if (g > 255)
                g = 255;
            p[1] = g;
            if (rr > 255)
                rr = 255;
            p[2] = rr;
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
    int j, i, k;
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
        PHY_t = S_movin + PHY_t;
        if (fabs(PHY_t - stop_t) < S_movin && 0 < stop_t)
            stop = 1;
        for (i = 0; i < 50; i++) {
            ox[i] = s_obj[i].i348;
            oy[i] = s_obj[i].i352;
        }
        kernel();
        for (k = 0; k < 50; k++) {
            if (s_obj[k].i0 == 0)
                break;
            double x = ox[k];
            double y = oy[k];
            if (30000.0 < fabs(CENTRX + s_obj[k].d152 / ENLARGE + 0.5)
                || 30000.0 < fabs(CENTRY - s_obj[k].d160 / ENLARGE + 0.5))
                return 2;
            if (s_obj[k].i376 && s_obj[k].i120) {
                if (x != s_obj[k].i348 || s_obj[k].i352 != y) {
                    pen.setColor(QColor(s_obj[k].i360, 0xffffffff));
                    pen.setWidth(draw_width);
                    pt->setPen(pen);
                    pt->moveTo((int)x, (int)y);
                    pt->lineTo(s_obj[k].i348, s_obj[k].i352);
                }
            }
            /* the data window follows the last step, an object's
             * marked time and the stop time */
            if (j == n - 1) {
                if (DATA_OUT == k)
                    VLMRealTimeData::updateWindow();
            } else if (1 == s_obj[k].c412 && S_movin * 0.001 > fabs(PHY_t - s_obj[k].d424)) {
                if (k == DATA_OUT)
                    VLMRealTimeData::updateWindow();
            } else if (0.001 * S_movin > fabs(PHY_t - stop_t) && 0 < stop_t) {
                if (k == DATA_OUT)
                    VLMRealTimeData::updateWindow();
            }
            double vx = (s_obj[k].d168 - s_obj[k].d312) / S_movin;
            double vy = (s_obj[k].d176 - s_obj[k].d320) / S_movin;
            s_obj[k].d312 = s_obj[k].d168;
            s_obj[k].d320 = s_obj[k].d176;
            s_obj[k].d296 = s_obj[k].d152;
            s_obj[k].d304 = s_obj[k].d160;
            s_obj[k].d328 = vx;
            s_obj[k].d336 = vy;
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

int VLMDraw::runStep()
{
    return movin(0);
}

/* A model coordinate on the canvas, unrounded. */
#define SX(v) (CENTRX + (v) / ENLARGE)
#define SY(v) (CENTRY - (v) / ENLARGE)

/* The direction of (vx, vy) in radians, -pi/2..3pi/2; 0 for no vector. */
static inline double direction(double vx, double vy)
{
    double a;
    if (vx == 0.0) {
        if (vy > 0.0)
            a = 1.5707963267948966;
        else if (vy < 0.0)
            a = 4.71238898038469;
        else
            a = 0.0;
    } else {
        a = atan(vy / vx);
        if (vx < 0.0)
            a += 3.141592653589793;
    }
    return a;
}

/* An arrow of len pixels from (x, y) in the direction ang, and its x and
 * y components alone. The vendor writes these out for every vector, in
 * Draw_obj_v and in draw_flash. */
#define VECTOR_ARROW(ang) \
    p->moveTo(x, y); \
    p->lineTo((int)(x + len * cs + 0.5), (int)(y - len * sn + 0.5)); \
    p->moveTo((int)(x + len * cs), (int)(y - len * sn)); \
    p->lineTo((int)(x + len * cs - 14.0 * cos(ang + 0.27) + 0.5), \
              (int)(y - len * sn + 14.0 * sin(ang + 0.27) + 0.5)); \
    p->moveTo((int)(x + len * cs), (int)(y - len * sn)); \
    p->lineTo((int)(x + len * cs - 14.0 * cos(ang - 0.27) + 0.5), \
              (int)(y - len * sn + 14.0 * sin(ang - 0.27) + 0.5))
#define FORCE_ARROW { \
    double sn = sin(ang); \
    double cs = cos(ang); \
    VECTOR_ARROW(ang); \
}
#define VECTOR_X \
    p->moveTo(x, y); \
    p->lineTo((int)(x + len * cs + 0.5), y); \
    p->moveTo((int)(x + len * cs), y); \
    if (len * cs > 1e-10) \
        p->lineTo((int)(x + len * cs - 14.0), y - 4); \
    else if (len * cs < -1e-10) \
        p->lineTo((int)(x + len * cs + 14.0), y - 4); \
    p->moveTo((int)(x + len * cs), y); \
    if (len * cs > 1e-10) \
        p->lineTo((int)(x + len * cs - 14.0), y + 4); \
    else if (len * cs < -1e-10) \
        p->lineTo((int)(x + len * cs + 14.0), y + 4)
#define VECTOR_Y \
    p->moveTo(x, y); \
    p->lineTo(x, (int)(y - len * sn)); \
    p->moveTo(x, (int)(y - len * sn)); \
    if (len * sn > 1e-10) \
        p->lineTo(x - 4, (int)(y - len * sn + 14.0)); \
    else if (len * sn < -1e-10) \
        p->lineTo(x - 4, (int)(y - len * sn - 14.0)); \
    p->moveTo(x, (int)(y - len * sn)); \
    if (len * sn > 1e-10) \
        p->lineTo(x + 4, (int)(y - len * sn + 14.0)); \
    else if (len * sn < -1e-10) \
        p->lineTo(x + 4, (int)(y - len * sn - 14.0))

/* The forces on object i. VECTOR_PEN sets the colour, VECTOR_LEN the
 * length (20 pixels for vector_f_bili, at most 1200). */
#define VECTOR_PEN(color) \
    pen.setColor(QColor(color, 0xffffffff)); \
    pen.setWidth(draw_width); \
    p->setPen(pen)
#define VECTOR_LEN(f, unit, limit) \
    len = f / unit * 20.0; \
    if (len > limit) \
        len = limit
#define FORCE_LIST(cx, cy) \
    for (j = 0; j < 20; j++) { \
        fx = s_obj_force[i].cx[j]; \
        fy = s_obj_force[i].cy[j]; \
        f = sqrt(vlpow(fx, 2) + vlpow(fy, 2)); \
        if (f < 1e-10) \
            continue; \
        len = f / vector_f_bili * 20.0; \
        ang = direction(fx, fy); \
        if (len > 1200.0) \
            len = 1200.0; \
        FORCE_ARROW \
    }
#define FORCE_IF(ex, ey) \
    fx = ex; \
    fy = ey; \
    f = sqrt(vlpow(fx, 2) + vlpow(fy, 2)); \
    if (f > 1e-20) { \
        len = f / vector_f_bili * 20.0; \
        ang = direction(fx, fy); \
        if (len > 1200.0) \
            len = 1200.0; \
        FORCE_ARROW \
    }
#define FORCE_IF_LATE(ex, ey) \
    fx = ex; \
    fy = ey; \
    f = sqrt(vlpow(fx, 2) + vlpow(fy, 2)); \
    len = f / vector_f_bili * 20.0; \
    ang = direction(fx, fy); \
    if (len > 1200.0) \
        len = 1200.0; \
    if (f > 1e-20) \
        FORCE_ARROW
#define FORCE_IF_LONG(ex, ey) \
    fx = ex; \
    fy = ey; \
    f = sqrt(vlpow(fx, 2) + vlpow(fy, 2)); \
    len = f / vector_f_bili * 20.0; \
    ang = direction(fx, fy); \
    if (len > 1200.0) \
        len = 1200.0; \
    if (len > 1.0) \
        FORCE_ARROW

/* The chosen forces of object i: gravity, the applied force, the electric
 * and the magnetic force, tensions, supports, friction, pressures. */
#define DRAW_FORCES(g, f0, kulun, luolunzi, tanli, zhichili, mocali, layali) \
    if (s_obj[i].g == 1) { \
        VECTOR_PEN(vectot_g_color); \
        FORCE_IF_LATE(0.0, EARTH_G ? -PHY_GG * s_obj[i].d216 : 0.0) \
    } \
    if (s_obj[i].f0 == 1) { \
        VECTOR_PEN(vectot_f0_color); \
        FORCE_IF_LATE(s_obj[i].d272, s_obj[i].d280) \
    } \
    if (s_obj[i].kulun == 1) { \
        VECTOR_PEN(vectot_kulun_color); \
        FORCE_IF(s_obj_force[i].d656, s_obj_force[i].d664) \
    } \
    if (s_obj[i].luolunzi == 1) { \
        VECTOR_PEN(vectot_luolunzi_color); \
        FORCE_IF(s_obj_force[i].d672, s_obj_force[i].d680) \
    } \
    if (s_obj[i].tanli == 1) { \
        VECTOR_PEN(vectot_tanli_color); \
        FORCE_LIST(d16, d176) \
        FORCE_LIST(d336, d496) \
    } \
    if (s_obj[i].zhichili == 1) { \
        VECTOR_PEN(vectot_zhichili_color); \
        FORCE_LIST(d688, d848) \
        FORCE_LIST(d1008, d1168) \
        FORCE_LIST(d1328, d1488) \
        FORCE_LIST(d1648, d1808) \
    } \
    if (s_obj[i].mocali == 1) { \
        VECTOR_PEN(vectot_mocali_color); \
        if (s_obj_force[i].i1992 != 0) { \
            FORCE_IF_LATE(s_obj_force[i].d1968, s_obj_force[i].d1976) \
        } \
    } \
    if (s_obj[i].layali == 1) { \
        VECTOR_PEN(vectot_layali_color); \
        if (s_obj_force[i].i2024 != 0) { \
            FORCE_IF_LONG(s_obj_force[i].d2000, s_obj_force[i].d2008) \
        } \
        if (s_obj_force[i].i2056 != 0) { \
            FORCE_IF_LONG(s_obj_force[i].d2032, s_obj_force[i].d2040) \
        } \
    } \
    s_obj_force[i].d0 += s_obj_force[i].d1968; \
    s_obj_force[i].d8 += s_obj_force[i].d1976

/* The vectors of the moving objects that ask for them (c460..c476): the
 * velocity and the acceleration, whole or by components, the forces, and
 * last their sum (c467). */
void Draw_obj_v(int)
{
    VLMPainter* p = s_runPainter;
    if (!p) {
        p = s_painter;
        p->begin(s_dynamicPixmap);
    }
    QPen pen0(p->pen());
    QPen pen(p->pen());
    QBrush brush0(p->brush());
    QBrush brush(p->brush());
    int i, j, x = 0, y = 0;
    double vx, vy, ax, ay;
    double fx = 0.0, fy = 0.0;
    double f, ang, len;
    double sn, cs;
    for (i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if (s_obj[i].i116 == 0 || s_obj[i].i120 == 0)
            continue;
        vx = s_obj[i].d168;
        vy = s_obj[i].d176;
        ax = s_obj[i].d184;
        ay = s_obj[i].d192;
        if (start_key == 0) {
            x = (int)(SX(s_obj[i].d232) + 0.5);
            y = (int)(SY(s_obj[i].d240) + 0.5);
        } else if (start_key == 1) {
            x = (int)(SX(s_obj[i].d152) + 0.5);
            y = (int)(SY(s_obj[i].d160) + 0.5);
        }
        ang = direction(vx, vy);
        if (s_obj[i].c460 == 1 || s_obj[i].c461 == 1 || s_obj[i].c462 == 1) {
            VECTOR_PEN(vector_v_color);
            f = sqrt(vlpow(vx, 2) + vlpow(vy, 2));
            VECTOR_LEN(f, vector_v_bili, 1200.0);
            if (f > 1e-10) {
                sn = sin(ang);
                cs = cos(ang);
                if (s_obj[i].c460 == 1) {
                    VECTOR_ARROW(ang);
                }
                if (s_obj[i].c461 == 1) {
                    VECTOR_X;
                }
                if (s_obj[i].c462 == 1) {
                    VECTOR_Y;
                }
            }
        }
        ang = direction(ax, ay);
        if (s_obj[i].c463 == 1 || s_obj[i].c464 == 1 || s_obj[i].c465 == 1) {
            VECTOR_PEN(vector_a_color);
            f = sqrt(vlpow(ax, 2) + vlpow(ay, 2));
            VECTOR_LEN(f, vector_a_bili, 1200.0);
            if (f > 1e-08) {
                sn = sin(ang);
                cs = cos(ang);
                if (s_obj[i].c463 == 1) {
                    VECTOR_ARROW(ang);
                }
                if (s_obj[i].c464 == 1) {
                    VECTOR_X;
                }
                if (s_obj[i].c465 == 1) {
                    VECTOR_Y;
                }
            }
        }
        if (s_obj[i].i0 == 3 || s_obj[i].i0 == 4)
            continue;
        DRAW_FORCES(c468, c466, c469, c471, c473, c474, c475, c476);
        if (s_obj[i].c467 == 1) {
            VECTOR_PEN(vectot_fh_color);
            if (start_key == 0) {
                fx = s_obj_force[i].d0;
                fy = s_obj_force[i].d8;
                if (s_obj_force[i].i2024 == 1) {
                    fx += s_obj_force[i].d2000;
                    fy += s_obj_force[i].d2008;
                }
                if (s_obj_force[i].i2056 == 1) {
                    fx += s_obj_force[i].d2032;
                    fy += s_obj_force[i].d2040;
                }
            } else if (start_key == 1) {
                fx = ax * s_obj[i].d216;
                fy = ay * s_obj[i].d216;
            }
            f = sqrt(vlpow(fx, 2) + vlpow(fy, 2));
            len = f / vector_f_bili * 20.0;
            ang = direction(fx, fy);
            if (len > 1200.0)
                len = 1200.0;
            if (len > 1.0)
                FORCE_ARROW
        }
    }
    p->setPen(pen0);
    p->setBrush(brush0);
    if (!s_runPainter)
        p->end();
}

/* Ball n was put down: if it touches the side of a wedge it is moved
 * onto it; if it is within 1.5 radii of a straight track (the first one)
 * or a circular one the user chooses (VLMPositionSetWnd) between the
 * surface and the middle.
 * A side is the line x + m*y + c = 0, a track A*x + B*y + C = 0; (xe, ye)
 * is the foot of the perpendicular on it. The vendor takes the distance
 * anew for every use. */
void s_obj_TB_CT_position(int n)
{
    int i;
    double x0 = s_obj[n].d232;
    double y0 = s_obj[n].d240;
    double x1, y1, x2, y2;
    if (s_obj[n].i0 != 1)
        return;
    for (i = 0; i < 20; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if (s_obj[i].i0 != 3 && s_obj[i].i0 != 4)
            continue;
        if (s_obj[i].i0 == 3) {
            x1 = s_obj[i].d152 - s_obj[i].d8 / 2;
            y1 = s_obj[i].d160 + s_obj[i].d16 / 2;
            x2 = s_obj[i].d152 + s_obj[i].d8 / 2;
            y2 = s_obj[i].d160 + s_obj[i].d16 / 2;
        } else if (s_obj[i].i0 == 4) {
            if (s_obj[i].i76 == 0) {
                x1 = s_obj[i].d152 - 2 * (s_obj[i].d8 / 3);
                y1 = s_obj[i].d160 - s_obj[i].d16 / 3;
                x2 = s_obj[i].d152 + s_obj[i].d8 / 3;
                y2 = s_obj[i].d160 + 2 * (s_obj[i].d16 / 3);
            } else if (s_obj[i].i76 == 1) {
                x1 = s_obj[i].d152 - s_obj[i].d8 / 3;
                y1 = s_obj[i].d160 + 2 * (s_obj[i].d16 / 3);
                x2 = s_obj[i].d152 + 2 * (s_obj[i].d8 / 3);
                y2 = s_obj[i].d160 - s_obj[i].d16 / 3;
            }
        }
        double dx = x1 - x2;
        double dy = y1 - y2;
        if (fabs(dx) < 1e-70)
            dx = 1e-70;
        double m = -dx / (fabs(dy) < 1e-70 ? 1e-70 : dy);
        double ang = atan(-1.0 / m);
        double len = sqrt(m * m + 1.0);   /* (vendor: unused) */
        if (((x1 < s_obj[n].d152 && x2 < s_obj[n].d152)
             || (s_obj[n].d152 < x1 && s_obj[n].d152 < x2))
            && ((y1 < s_obj[n].d160 && y2 < s_obj[n].d160)
                || (s_obj[n].d160 < y1 && s_obj[n].d160 < y2)))
            continue;
        if (y2 < y1
            && (y1 < s_obj[n].d160 - s_obj[n].d288 || s_obj[n].d160 + s_obj[n].d288 < y2))
            continue;
        if (y1 < y2
            && (y2 < s_obj[n].d160 - s_obj[n].d288 || s_obj[n].d160 + s_obj[n].d288 < y1))
            continue;
        if (x2 < x1
            && (x1 < s_obj[n].d152 - s_obj[n].d288 || s_obj[n].d152 + s_obj[n].d288 < x2))
            continue;
        if (x1 < x2
            && (x2 < s_obj[n].d152 - s_obj[n].d288 || s_obj[n].d152 + s_obj[n].d288 < x1))
            continue;
        double c = m * (dy / dx * x1 - y1);
        if (!(fabs(s_obj[n].d232 + m * s_obj[n].d240 + c) / sqrt(m * m + 1.0)
              < s_obj[n].d288 * 1.5))
            continue;
        if (fabs(ang) < 1e-20 || fabs(ang - 3.141592653589793) < 1e-20) {
            if (y1 <= s_obj[n].d240)
                s_obj[n].d240 = y1 + s_obj[n].d288;
            else
                s_obj[n].d240 = y1 - s_obj[n].d288;
        } else if (fabs(fabs(ang) - 1.5707963267948966) < 1e-20
                   || fabs(fabs(ang) - 4.71238898038469) < 1e-20) {
            if (x1 <= s_obj[n].d232)
                s_obj[n].d232 = x1 + s_obj[n].d288;
            else
                s_obj[n].d232 = x1 - s_obj[n].d288;
        } else {
            double xe = (m * m * s_obj[n].d232 - m * s_obj[n].d240 - c) / (m * m + 1.0);
            double ye = s_obj[n].d240 + m * (xe - s_obj[n].d232);
            if (sqrt((x0 - xe) * (x0 - xe) + (y0 - ye) * (y0 - ye)) > 1e-12) {
                s_obj[n].d232 = xe + (x0 - xe) * (s_obj[n].d288 * 1.0000001)
                                / sqrt((x0 - xe) * (x0 - xe) + (y0 - ye) * (y0 - ye));
                s_obj[n].d240 = ye + (y0 - ye) * (s_obj[n].d288 * 1.0000001)
                                / sqrt((x0 - xe) * (x0 - xe) + (y0 - ye) * (y0 - ye));
            } else {
                s_obj[n].d232 = xe + s_obj[n].d288 * 1.0000001 * cos(ang + 1.5707963267948966);
                s_obj[n].d240 = ye + s_obj[n].d288 * 1.0000001 * sin(ang + 1.5707963267948966);
            }
        }
    }
    for (i = 0; i < 20; i++) {
        if (TB[i][0] == 0.0 && TB[i][1] == 0.0)
            break;
        if (((TB[i][5] < s_obj[n].d152 && TB[i][7] < s_obj[n].d152)
             || (s_obj[n].d152 < TB[i][5] && s_obj[n].d152 < TB[i][7]))
            && ((TB[i][6] < s_obj[n].d160 && TB[i][8] < s_obj[n].d160)
                || (s_obj[n].d160 < TB[i][6] && s_obj[n].d160 < TB[i][8])))
            continue;
        if (TB[i][8] < TB[i][6]
            && (TB[i][6] < s_obj[n].d160 - s_obj[n].d288
                || s_obj[n].d160 + s_obj[n].d288 < TB[i][8]))
            continue;
        if (TB[i][6] < TB[i][8]
            && (TB[i][8] < s_obj[n].d160 - s_obj[n].d288
                || s_obj[n].d160 + s_obj[n].d288 < TB[i][6]))
            continue;
        if (TB[i][7] < TB[i][5]
            && (TB[i][5] < s_obj[n].d152 - s_obj[n].d288
                || s_obj[n].d152 + s_obj[n].d288 < TB[i][7]))
            continue;
        if (TB[i][5] < TB[i][7]
            && (TB[i][7] < s_obj[n].d152 - s_obj[n].d288
                || s_obj[n].d152 + s_obj[n].d288 < TB[i][5]))
            continue;
        if (!(fabs(TB[i][0] * s_obj[n].d232 + TB[i][1] * s_obj[n].d240 + TB[i][2])
              / sqrt(TB[i][0] * TB[i][0] + TB[i][1] * TB[i][1]) < s_obj[n].d288 * 1.5))
            continue;
        int pos = VLMPositionSetWnd::set(0);
        if (pos == 1) {
            if (fabs(TB[i][4]) < 1e-20 || fabs(TB[i][4] - 3.141592653589793) < 1e-20) {
                if (TB[i][6] <= s_obj[n].d240)
                    s_obj[n].d240 = TB[i][6] + s_obj[n].d288;
                else
                    s_obj[n].d240 = TB[i][6] - s_obj[n].d288;
            } else if (fabs(fabs(TB[i][4]) - 1.5707963267948966) < 1e-20
                       || fabs(fabs(TB[i][4]) - 4.71238898038469) < 1e-20) {
                if (TB[i][5] <= s_obj[n].d232)
                    s_obj[n].d232 = TB[i][5] + s_obj[n].d288;
                else
                    s_obj[n].d232 = TB[i][5] - s_obj[n].d288;
            } else {
                double xe = (TB[i][1] * TB[i][1] / TB[i][0] * s_obj[n].d232
                             - TB[i][1] * s_obj[n].d240 - TB[i][2])
                            / (TB[i][0] + TB[i][1] * TB[i][1] / TB[i][0]);
                double ye = s_obj[n].d240 + TB[i][1] / TB[i][0] * (xe - s_obj[n].d232);
                if (sqrt((x0 - xe) * (x0 - xe) + (y0 - ye) * (y0 - ye)) > 1e-12) {
                    s_obj[n].d232 = xe + (x0 - xe) * (s_obj[n].d288 * 1.0000001)
                                    / sqrt((x0 - xe) * (x0 - xe) + (y0 - ye) * (y0 - ye));
                    s_obj[n].d240 = ye + (y0 - ye) * (s_obj[n].d288 * 1.0000001)
                                    / sqrt((x0 - xe) * (x0 - xe) + (y0 - ye) * (y0 - ye));
                } else {
                    s_obj[n].d232 = xe + s_obj[n].d288 * 1.0000001
                                         * cos(TB[i][4] + 1.5707963267948966);
                    s_obj[n].d240 = ye + s_obj[n].d288 * 1.0000001
                                         * sin(TB[i][4] + 1.5707963267948966);
                }
            }
        } else if (pos == 2) {
            if (fabs(TB[i][4]) < 1e-20 || fabs(TB[i][4] - 3.141592653589793) < 1e-20) {
                s_obj[n].d240 = TB[i][6];
            } else if (fabs(fabs(TB[i][4]) - 1.5707963267948966) < 1e-20
                       || fabs(fabs(TB[i][4]) - 4.71238898038469) < 1e-20) {
                s_obj[n].d232 = TB[i][5];
            } else {
                double xe = (TB[i][1] * TB[i][1] / TB[i][0] * s_obj[n].d232
                             - TB[i][1] * s_obj[n].d240 - TB[i][2])
                            / (TB[i][0] + TB[i][1] * TB[i][1] / TB[i][0]);
                double ye = s_obj[n].d240 + TB[i][1] / TB[i][0] * (xe - s_obj[n].d232);
                s_obj[n].d232 = xe;
                s_obj[n].d240 = ye;
            }
        }
        return;
    }
    for (i = 0; i < 20; i++) {
        if (CT[i][4] == 0.0)
            break;
        double d = sqrt((x0 - CT[i][0]) * (x0 - CT[i][0]) + (y0 - CT[i][1]) * (y0 - CT[i][1]));
        if (!(fabs(d - CT[i][4]) < s_obj[n].d288 * 1.5))
            continue;
        double rad = xy_to_rad(x0 - CT[i][0], y0 - CT[i][1]);
        if (rad < CT[i][2] || rad > CT[i][3])
            continue;
        int pos = VLMPositionSetWnd::set(0);
        if (pos == 1) {
            if (fabs(d - CT[i][4]) < 1e-12) {
                s_obj[n].d232 = CT[i][0] + (CT[i][4] - s_obj[n].d288) * cos(rad);
                s_obj[n].d240 = CT[i][1] + (CT[i][4] - s_obj[n].d288) * sin(rad);
            } else if (d < CT[i][4]) {
                s_obj[n].d232 = CT[i][0] + (CT[i][4] - s_obj[n].d288) * cos(rad) * 0.999999999;
                s_obj[n].d240 = CT[i][1] + (CT[i][4] - s_obj[n].d288) * sin(rad) * 0.999999999;
            } else if (d > CT[i][4]) {
                s_obj[n].d232 = CT[i][0] + (CT[i][4] + s_obj[n].d288) * cos(rad);
                s_obj[n].d240 = CT[i][1] + (CT[i][4] + s_obj[n].d288) * sin(rad);
            }
        } else if (pos == 2) {
            s_obj[n].d232 = CT[i][0] + CT[i][4] * cos(rad);
            s_obj[n].d240 = CT[i][1] + CT[i][4] * sin(rad);
        }
    }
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
        s_staticPixmap = new QPixmap(SCENE_SIZE, -1, QPixmap::DefaultOptim);
    } else
        s_staticPixmap = new QPixmap(SCENE_SIZE, -1, QPixmap::DefaultOptim);
    if (s_dynamicPixmap) {
        delete s_dynamicPixmap;
        s_dynamicPixmap = 0;
        s_dynamicPixmap = new QPixmap(SCENE_SIZE, -1, QPixmap::DefaultOptim);
    } else
        s_dynamicPixmap = new QPixmap(SCENE_SIZE, -1, QPixmap::DefaultOptim);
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

/* The two forms in which a record's line style (0 none, 1 thin, 2 thick,
 * 3 dotted) is put into a pen. The vendor repeats them in every Draw_*. */
static inline void setLineStyle(QPen& pen, int style)
{
    if (style == 0) {
        pen.setStyle(Qt::NoPen);
        pen.setWidth(1);
    } else if (style == 1) {
        pen.setStyle(Qt::SolidLine);
        pen.setWidth(1);
    } else if (style == 2) {
        pen.setStyle(Qt::SolidLine);
        pen.setWidth(2);
    } else if (style == 3) {
        pen.setStyle(Qt::DotLine);
        pen.setWidth(1);
    }
}

static inline void setFieldLineStyle(QPen& pen, const int& style)
{
    if (style == 1) {
        pen.setWidth(1);
        pen.setStyle(Qt::SolidLine);
    }
    if (style == 2) {
        pen.setWidth(2);
        pen.setStyle(Qt::SolidLine);
    }
    if (style == 3) {
        pen.setWidth(1);
        pen.setStyle(Qt::DotLine);
    }
}

/* An arrow head at (x, y) with sides in the directions a and b: kind 0
 * none, 1 filled, 2 two lines. */
void d_line(int x, int y, double a, double b, int color, int kind)
{
    if (kind == 0)
        return;
    QPen pen(s_painter->pen());
    pen.setColor(QColor(color, 0xffffffff));
    pen.setWidth(1);
    pen.setStyle(Qt::SolidLine);
    s_painter->setPen(pen);
    if (kind == 2) {
        s_painter->moveTo((int)(x - 8.0 * cos(a)), (int)(y + 8.0 * sin(a)));
        s_painter->lineTo(x, y);
        s_painter->moveTo((int)(x - 8.0 * cos(b)), (int)(y + 8.0 * sin(b)));
        s_painter->lineTo(x, y);
    } else if (kind == 1) {
        QBrush brush(s_painter->brush());
        brush.setColor(QColor(color, 0xffffffff));
        brush.setStyle(Qt::SolidPattern);
        s_painter->setBrush(brush);
        QPointArray pa(3);
        pa[0] = QPoint(x, y);
        pa[1] = QPoint((int)(x - 8.0 * cos(a)), (int)(y + 8.0 * sin(a)));
        pa[2] = QPoint((int)(x - 8.0 * cos(b)), (int)(y + 8.0 * sin(b)));
        s_painter->drawPolygon(pa, false, 0, 3);
    }
}

/* A rectangle filled with parallel field lines in the direction a
 * (radians), each with an arrow head at the end it leaves by. The frame
 * has the colour frameColor and the style frame, the lines color and
 * style; dens gives their distance. A line is one of three cases, by the
 * two sides it crosses; the counters run on from one loop to the next.
 * (vendor: the 9th argument, a colour, is unused; the distance is 0 for
 * dens -3, and the loops then do not end.) */
void _z_line(int x1, int y1, int x2, int y2, double a, int frameColor, int color,
             int arrowColor, int, int frame, int style, int arrow, int dens)
{
    QPen pen(s_painter->pen());
    QBrush brush(s_painter->brush());
    int i, x, y, dx, dy, nx, ny;

    if (frame) {
        brush.setStyle(Qt::NoBrush);
        pen.setColor(QColor(frameColor, 0xffffffff));
        setFieldLineStyle(pen, frame);
        s_painter->setPen(pen);
        s_painter->setBrush(brush);
        s_painter->Rectangle(x1, y1, x2, y2);
    }

/* The pen and brush for one line; the vendor has this in every loop. */
#define FIELD_LINE_PEN \
    pen.setColor(QColor(color, 0xffffffff)); \
    brush.setStyle(Qt::NoBrush); \
    setFieldLineStyle(pen, style); \
    s_painter->setPen(pen); \
    s_painter->setBrush(brush)
#define ARROW(px, py) d_line(px, py, a1, a2, arrowColor, arrow)

    double a1 = a + 0.1745;
    double a2 = a - 0.1745;
    if (a == 0.0 || fabs(a - 3.141592653589793) < 0.001) {
        dy = (int)((dens + 3) * 2.5);
        for (y = y1 + dy; y < y2; y += dy) {
            if (style) {
                FIELD_LINE_PEN;
                s_painter->moveTo(x2, y);
                s_painter->lineTo(x1, y);
                if (a == 0.0)
                    ARROW(x2, y);
                else
                    ARROW(x1, y);
            }
        }
    } else if (fabs(a - 1.5707963267948966) < 0.001 || fabs(a - 4.71238898038469) < 0.001) {
        dx = (int)((dens + 3) * 2.5);
        for (x = x1 + dx; x < x2; x += dx) {
            if (style) {
                FIELD_LINE_PEN;
                s_painter->moveTo(x, y2);
                s_painter->lineTo(x, y1);
                if (a - 1.5707963267948966 < 0.001)
                    ARROW(x, y1);
                else
                    ARROW(x, y2);
            }
        }
    } else {
        int w = x2 - x1;
        int h = y2 - y1;
        double sn = sin(a);
        double cs = cos(a);
        double tg = sn / cs;
        double ctg = cs / sn;
        if (sn * cs > 0.0) {
            /* up to the right */
            if (sn * sn > 0.5) {
                dx = (int)((dens + 3) * 2.5);
                dy = (int)((dens + 3) * 2.5 * fabs(tg));
            } else {
                dx = (int)((dens + 3) * 2.5 / fabs(tg));
                dy = (int)((dens + 3) * 2.5);
            }
            nx = w / dx;
            ny = h / dy;
            if (ny < nx) {
                x = x1 + dx;
                y = y1 + dy;
                for (i = 1; i <= ny; i++) {
                    if (style) {
                        FIELD_LINE_PEN;
                        s_painter->moveTo(x1, y);
                        s_painter->lineTo(x, y1);
                        if (sn > 0.0)
                            ARROW(x, y1);
                        else
                            ARROW(x1, y);
                    }
                    x += dx;
                    y += dy;
                }
                for (; i <= nx; i++) {
                    if (style) {
                        FIELD_LINE_PEN;
                        s_painter->moveTo((int)(x - ctg * h), y2);
                        s_painter->lineTo(x, y1);
                        if (sn > 0.0)
                            ARROW(x, y1);
                        else
                            ARROW((int)(x - ctg * h), y2);
                    }
                    x += dx;
                }
                y = (int)(y2 - tg * (x2 - x) - h);
                for (; i < nx + ny; i++) {
                    if (style) {
                        FIELD_LINE_PEN;
                        s_painter->moveTo((int)(x - ctg * h), y2);
                        s_painter->lineTo(x2, y);
                        if (sn > 0.0)
                            ARROW(x2, y);
                        else
                            ARROW((int)(x - ctg * h), y2);
                    }
                    x += dx;
                    y += dy;
                }
            } else {
                x = x1 + dx;
                y = y1 + dy;
                for (i = 1; i <= nx; i++) {
                    if (style) {
                        FIELD_LINE_PEN;
                        s_painter->moveTo(x1, y);
                        s_painter->lineTo(x, y1);
                        if (sn > 0.0)
                            ARROW(x, y1);
                        else
                            ARROW(x1, y);
                    }
                    x += dx;
                    y += dy;
                }
                for (; i <= ny; i++) {
                    if (style) {
                        FIELD_LINE_PEN;
                        s_painter->moveTo(x2, (int)(y - tg * w));
                        s_painter->lineTo(x1, y);
                        if (sn < 0.0)
                            ARROW(x1, y);
                        else
                            ARROW(x2, (int)(y - tg * w));
                    }
                    y += dy;
                }
                x = (int)(x2 - ctg * (y2 - y) - w);
                int d = 0;
                for (; i < nx + ny; i++) {
                    if (style) {
                        FIELD_LINE_PEN;
                        s_painter->moveTo(x2, (int)(y - tg * w + d));
                        s_painter->lineTo(x, y2);
                        if (sn < 0.0)
                            ARROW(x, y2);
                        else
                            ARROW(x2, (int)(y - tg * w + d));
                    }
                    x += dx;
                    d += dy;
                }
            }
        } else {
            /* down to the right */
            if (sn * sn > 0.5) {
                dx = (int)((dens + 3) * 2.5);
                dy = (int)((dens + 3) * 2.5 * fabs(tg));
            } else {
                dx = (int)((dens + 3) * 2.5 / fabs(tg));
                dy = (int)((dens + 3) * 2.5);
            }
            nx = w / dx;
            ny = h / dy;
            if (ny < nx) {
                x = x2 - dx;
                y = y1 + dy;
                for (i = 1; i <= ny; i++) {
                    if (style) {
                        FIELD_LINE_PEN;
                        s_painter->moveTo(x2, y);
                        s_painter->lineTo(x, y1);
                        if (sn > 0.0)
                            ARROW(x, y1);
                        else
                            ARROW(x2, y);
                    }
                    x -= dx;
                    y += dy;
                }
                for (; i <= nx; i++) {
                    if (style) {
                        FIELD_LINE_PEN;
                        s_painter->moveTo((int)(x - ctg * h), y2);
                        s_painter->lineTo(x, y1);
                        if (sn > 0.0)
                            ARROW(x, y1);
                        else
                            ARROW((int)(x - ctg * h), y2);
                    }
                    x -= dx;
                }
                x = (int)(x - ctg * h);
                y = (int)(y2 + tg * (x - x1));
                for (; i < nx + ny; i++) {
                    if (style) {
                        FIELD_LINE_PEN;
                        s_painter->moveTo(x, y2);
                        s_painter->lineTo(x1, y);
                        if (sn > 0.0)
                            ARROW(x1, y);
                        else
                            ARROW(x, y2);
                    }
                    y += dy;
                    x -= dx;
                }
            } else {
                x = x2 - dx;
                y = y1 + dy;
                for (i = 1; i <= nx; i++) {
                    if (style) {
                        FIELD_LINE_PEN;
                        s_painter->moveTo(x2, y);
                        s_painter->lineTo(x, y1);
                        if (sn > 0.0)
                            ARROW(x, y1);
                        else
                            ARROW(x2, y);
                    }
                    x -= dx;
                    y += dy;
                }
                for (; i <= ny; i++) {
                    if (style) {
                        FIELD_LINE_PEN;
                        s_painter->moveTo(x1, (int)(y + tg * w));
                        s_painter->lineTo(x2, y);
                        if (sn > 0.0)
                            ARROW(x1, (int)(y + tg * w));
                        else
                            ARROW(x2, y);
                    }
                    y += dy;
                }
                y = (int)(y + tg * w);
                x = (int)(x1 - ctg * (y2 - y));
                for (; i < nx + ny; i++) {
                    if (style) {
                        FIELD_LINE_PEN;
                        s_painter->moveTo(x1, y);
                        s_painter->lineTo(x, y2);
                        if (sn > 0.0)
                            ARROW(x1, y);
                        else
                            ARROW(x, y2);
                    }
                    y += dy;
                    x -= dx;
                }
            }
        }
    }
#undef FIELD_LINE_PEN
#undef ARROW
}

/* The part of a "<object>.<property>" name before (which 0) or after the
 * first dot; "" when there is none. */
QString front_dot_end(int which, QString& s)
{
    int k = s.find('.');
    QString r("");
    if (k == -1)
        return "";
    if (which == 0)
        r = s.left(k);
    else
        r = s.right(s.length() - k - 1);
    return r;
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
    int i;
    double r, y;

    s_painter->begin(s_dynamicPixmap);
    QPen pen0(s_painter->pen());
    QPen pen(s_painter->pen());
    QBrush brush0(s_painter->brush());
    QBrush brush(s_painter->brush());

    /* boards and slopes */
    for (i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if (s_obj[i].i120 == 0 || s_obj[i].i0 == 2 || s_obj[i].i0 == 1)
            continue;
        s_obj[i].d152 = s_obj[i].d232;
        s_obj[i].d160 = s_obj[i].d240;
        s_obj[i].i348 = (int)(CENTRX + s_obj[i].d232 / ENLARGE + 0.5);
        s_obj[i].i352 = (int)(CENTRY - s_obj[i].d240 / ENLARGE + 0.5);
        if (bitmap[i].isNull()) {
            if (s_obj[i].i0 == 4) {
                if (s_obj[i].d8 <= 0.0)
                    s_obj[i].d8 = 26.0;
                if (s_obj[i].d16 <= 0.0)
#ifdef NOAH_HOST_PORT
                    s_obj[i].d16 = 15.0;
#else
                    s_obj[i].d8 = 15.0;       /* vendor: d8, not d16 */
#endif
                bitmap[i] = DrawBevel((int)s_obj[i].d8, (int)s_obj[i].d16, s_obj[i].i76);
            } else {
                if (s_obj[i].d8 <= 0.0)
                    s_obj[i].d8 = 40.0;
                if (s_obj[i].d16 <= 0.0)
#ifdef NOAH_HOST_PORT
                    s_obj[i].d16 = 2.0;
#else
                    s_obj[i].d8 = 2.0;        /* vendor: d8, not d16 */
#endif
                bitmap[i] = DrawBoard((int)s_obj[i].d8, (int)s_obj[i].d16);
            }
        }
        QPixmap pm;
        pm.convertFromImage(bitmap[i], QPixmap::Auto);
        s_painter->drawPixmap(s_obj[i].i348 + s_obj[i].i388, s_obj[i].i352 + s_obj[i].i392, pm, 0, 0, -1, -1);
        if (adjust_key == 1 && i == PHY_NO) {
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
            brush.setStyle(Qt::NoBrush);
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
            if (s_obj[i].i0 == 3) {
                s_painter->Rectangle(s_obj[i].i348 + s_obj[i].i388, s_obj[i].i352 + s_obj[i].i392,
                                     s_obj[i].i348 + s_obj[i].i396, s_obj[i].i352 + s_obj[i].i400);
                pen.setColor(QColor(~gn_FocusColor, 0xffffffff));
                brush.setColor(QColor(gn_FocusColor, 0xffffffff));
                brush.setStyle(Qt::SolidPattern);
                s_painter->setPen(pen);
                s_painter->setBrush(brush);
                s_painter->Rectangle(s_obj[i].i348 + s_obj[i].i388 - 4, s_obj[i].i352 + s_obj[i].i392 - 4,
                                     s_obj[i].i348 + s_obj[i].i388 + 4, s_obj[i].i352 + s_obj[i].i392 + 4);
                s_painter->Rectangle(s_obj[i].i348 + s_obj[i].i396 - 4, s_obj[i].i352 + s_obj[i].i392 - 4,
                                     s_obj[i].i348 + s_obj[i].i396 + 4, s_obj[i].i352 + s_obj[i].i392 + 4);
                s_painter->Rectangle(s_obj[i].i348 + s_obj[i].i388 - 4, s_obj[i].i352 + s_obj[i].i400 - 4,
                                     s_obj[i].i348 + s_obj[i].i388 + 4, s_obj[i].i352 + s_obj[i].i400 + 4);
                s_painter->Rectangle(s_obj[i].i348 + s_obj[i].i396 - 4, s_obj[i].i352 + s_obj[i].i400 - 4,
                                     s_obj[i].i348 + s_obj[i].i396 + 4, s_obj[i].i352 + s_obj[i].i400 + 4);
            }
            if (s_obj[i].i0 == 4) {
                QPointArray pa(3);
                pa[0] = QPoint(s_obj[i].i348 + s_obj[i].i388, s_obj[i].i352 + s_obj[i].i400);
                pa[1] = QPoint(s_obj[i].i348 + s_obj[i].i396, s_obj[i].i352 + s_obj[i].i400);
                if (s_obj[i].i76 == 0)
                    pa[2] = QPoint(s_obj[i].i348 + s_obj[i].i396, s_obj[i].i352 + s_obj[i].i392);
                else if (s_obj[i].i76 == 1)
                    pa[2] = QPoint(s_obj[i].i348 + s_obj[i].i388, s_obj[i].i352 + s_obj[i].i392);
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
        if (s_obj[i].i0 == 0)
            break;
        if (s_obj[i].i120 == 0)
            continue;
        if (s_obj[i].i0 == 2)
            continue;
        if (s_obj[i].i0 == 3 || s_obj[i].i0 == 4)
            continue;
        s_obj[i].d152 = s_obj[i].d232;
        s_obj[i].d160 = s_obj[i].d240;
        s_obj[i].i348 = (int)(CENTRX + s_obj[i].d232 / ENLARGE + 0.5);
        s_obj[i].i352 = (int)(CENTRY - s_obj[i].d240 / ENLARGE + 0.5);
        if (bitmap[i].isNull())
            bitmap[i] = DrawBall((int)s_obj[i].d288, 100, 255, 100);
        QPixmap pm;
        pm.convertFromImage(bitmap[i], QPixmap::Auto);
        s_painter->drawPixmap(s_obj[i].i348 + s_obj[i].i388, s_obj[i].i352 + s_obj[i].i392, pm, 0, 0, -1, -1);
        if (adjust_key == 1 && i == PHY_NO) {
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
            brush.setStyle(Qt::NoBrush);
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
            s_painter->Ellipse(s_obj[PHY_NO].i348 - s_obj[PHY_NO].i356, s_obj[PHY_NO].i352 - s_obj[PHY_NO].i356,
                               s_obj[PHY_NO].i348 + s_obj[PHY_NO].i356, s_obj[PHY_NO].i352 + s_obj[PHY_NO].i356);
        }
    }

    /* blocks, on the board or slope s_obj[i72] */
    for (i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if (s_obj[i].i120 == 0 || s_obj[i].i0 == 1 || s_obj[i].i0 == 3 || s_obj[i].i0 == 4)
            continue;
        if (s_obj[i].i0 == 2 && s_obj[s_obj[i].i72].i0 == 3) {
            s_obj[i].d240 = s_obj[s_obj[i].i72].d16 / 2 + s_obj[s_obj[i].i72].d240 + s_obj[i].d16 / 2;
            if (adjust_key == 1 && s_obj[i].i72 == PHY_NO)
                s_obj[i].d232 = s_obj[s_obj[i].i72].d232 + s_obj[i].d96;
            else
                s_obj[i].d96 = s_obj[i].d232 - s_obj[s_obj[i].i72].d232;
            if (s_obj[i].d232 < s_obj[s_obj[i].i72].d232 + -s_obj[s_obj[i].i72].d8 / 2)
                s_obj[i].d232 = -s_obj[s_obj[i].i72].d8 / 2 + (s_obj[s_obj[i].i72].d232 + s_obj[i].d8 / 50);
            if (s_obj[i].d232 > s_obj[s_obj[i].i72].d232 + s_obj[s_obj[i].i72].d8 / 2)
                s_obj[i].d232 = s_obj[s_obj[i].i72].d8 / 2 + (s_obj[s_obj[i].i72].d232 + -s_obj[i].d8 / 50);
            s_obj[i].d152 = s_obj[i].d232;
            s_obj[i].d160 = s_obj[i].d240;
            s_obj[i].i348 = (int)(CENTRX + s_obj[i].d232 / ENLARGE + 0.5);
            s_obj[i].i352 = (int)(CENTRY - s_obj[i].d240 / ENLARGE + 0.5);
            if (bitmap[i].isNull())
                bitmap[i] = DrawBlock(s_obj[i].d8, s_obj[i].d16, 0, 0);
            QPixmap pm;
            pm.convertFromImage(bitmap[i], QPixmap::Auto);
            s_painter->drawPixmap(s_obj[i].i348 + s_obj[i].i388, s_obj[i].i352 + s_obj[i].i392,
                                  pm, 0, 0, -1, -1);
            if (adjust_key == 1 && i == PHY_NO) {
                pen.setColor(QColor(gn_FocusColor, 0xffffffff));
                brush.setStyle(Qt::NoBrush);
                s_painter->setPen(pen);
                s_painter->setBrush(brush);
                s_painter->Rectangle(s_obj[i].i348 + s_obj[i].i388, s_obj[i].i352 + s_obj[i].i392,
                                     s_obj[i].i348 + s_obj[i].i396, s_obj[i].i352 + s_obj[i].i400);
            }
        } else if (s_obj[i].i0 == 2 && s_obj[s_obj[i].i72].i0 == 4) {
            if (adjust_key == 1 && PHY_NO == s_obj[i].i72) {
                s_obj[i].d232 = s_obj[s_obj[i].i72].d232 + s_obj[i].d96;
                s_obj[i].d240 = s_obj[s_obj[i].i72].d240 + s_obj[i].d104;
            } else {
                s_obj[i].d96 = s_obj[i].d232 - s_obj[s_obj[i].i72].d232;
            }
            /* keep the block on the slope's face: x within the face, y
             * on it (the slope's centre is its bounding box's) */
            if (s_obj[i].i76 == 0) {
                r = s_obj[i].d56 * (M_PI / 180);
                if (s_obj[i].d232 + s_obj[i].d16 / 2 * sin(r)
                    < s_obj[s_obj[i].i72].d232 + 2 * s_obj[s_obj[i].i72].d8 / -3)
                    s_obj[i].d232 = 2 * s_obj[s_obj[i].i72].d8 / -3
                        + (s_obj[s_obj[i].i72].d232 + (s_obj[i].d8 / 100
                                     + -s_obj[i].d16 / 2 * sin(r)));
                if (s_obj[i].d232 + s_obj[i].d16 / 2 * sin(r)
                    > s_obj[s_obj[i].i72].d232 + s_obj[s_obj[i].i72].d8 / 3)
                    s_obj[i].d232 = s_obj[s_obj[i].i72].d8 / 3
                        + (s_obj[s_obj[i].i72].d232 + (-s_obj[i].d8 / 100
                                     + -s_obj[i].d16 / 2 * sin(r)));
            } else if (s_obj[i].i76 == 1) {
                r = s_obj[i].d64 * (M_PI / 180);
                if (s_obj[i].d232 + -s_obj[i].d16 / 2 * sin(r)
                    < s_obj[s_obj[i].i72].d232 + -s_obj[s_obj[i].i72].d8 / 3)
                    s_obj[i].d232 = -s_obj[s_obj[i].i72].d8 / 3
                        + (s_obj[s_obj[i].i72].d232 + (s_obj[i].d8 / 100
                                     + s_obj[i].d16 / 2 * sin(r)));
                if (s_obj[i].d232 + -s_obj[i].d16 / 2 * sin(r)
                    > s_obj[s_obj[i].i72].d232 + 2 * s_obj[s_obj[i].i72].d8 / 3)
                    s_obj[i].d232 = 2 * s_obj[s_obj[i].i72].d8 / 3
                        + (s_obj[s_obj[i].i72].d232 + (-s_obj[i].d8 / 100
                                     + s_obj[i].d16 / 2 * sin(r)));
            }
            y = -s_obj[s_obj[i].i72].d16 / 3 + s_obj[s_obj[i].i72].d240;
            if (s_obj[i].i76 == 0) {
                r = s_obj[i].d56 * (M_PI / 180);
                s_obj[i].d240 = y
                    + (s_obj[i].d232 - (2 * s_obj[s_obj[i].i72].d8 / -3 + s_obj[s_obj[i].i72].d232)) * vltan(r)
                    + s_obj[i].d16 / 2 / cos(r);
            } else if (s_obj[i].i76 == 1) {
                r = s_obj[i].d64 * (M_PI / 180);
                s_obj[i].d240 = y
                    + (2 * s_obj[s_obj[i].i72].d8 / 3 + s_obj[s_obj[i].i72].d232 - s_obj[i].d232) * vltan(r)
                    + s_obj[i].d16 / 2 / cos(r);
            }
            s_obj[i].d104 = s_obj[i].d240 - s_obj[s_obj[i].i72].d240;
            s_obj[i].i348 = (int)(CENTRX + s_obj[i].d232 / ENLARGE + 0.5);
            s_obj[i].i352 = (int)(CENTRY - s_obj[i].d240 / ENLARGE + 0.5);
            s_obj[i].d152 = s_obj[i].d232;
            s_obj[i].d160 = s_obj[i].d240;
            if (bitmap[i].isNull())
                bitmap[i] = DrawBlock(s_obj[i].d8, s_obj[i].d16,
                                      s_obj[i].i76 == 0 ? s_obj[i].d56 : s_obj[i].d64, 0);
            QPixmap pm;
            pm.convertFromImage(bitmap[i], QPixmap::Auto);
            s_painter->drawPixmap(s_obj[i].i348 + s_obj[i].i388, s_obj[i].i352 + s_obj[i].i392,
                                  pm, 0, 0, -1, -1);
            if (adjust_key == 1 && PHY_NO == i) {
                pen.setColor(QColor(gn_FocusColor, 0xffffffff));
                brush.setStyle(Qt::NoBrush);
                s_painter->setPen(pen);
                s_painter->setBrush(brush);
                QPointArray pa(4);
                if (s_obj[i].i76 == 0) {
                    r = s_obj[i].d56 * (M_PI / 180);
                    pa[0] = QPoint(s_obj[i].i348 + s_obj[i].i388,
                                   (int)(s_obj[i].i352 + s_obj[i].d8 / ENLARGE * sin(r) + s_obj[i].i392));
                    pa[1] = QPoint((int)(s_obj[i].i348 + s_obj[i].d8 / ENLARGE * cos(r) + s_obj[i].i388),
                                   s_obj[i].i352 + s_obj[i].i392);
                    pa[2] = QPoint(s_obj[i].i348 + s_obj[i].i396,
                                   (int)(s_obj[i].i352 + s_obj[i].d16 / ENLARGE * cos(r) + s_obj[i].i392));
                    pa[3] = QPoint((int)(s_obj[i].i348 + s_obj[i].d16 / ENLARGE * sin(r) + s_obj[i].i388),
                                   s_obj[i].i352 + s_obj[i].i400);
                } else if (s_obj[PHY_NO].i76 == 1) {
                    r = s_obj[i].d64 * (M_PI / 180);
                    pa[0] = QPoint(s_obj[i].i348 + s_obj[i].i388,
                                   (int)(s_obj[i].i352 + s_obj[i].d8 / ENLARGE * cos(r) + s_obj[i].i392));
                    pa[1] = QPoint((int)(s_obj[i].i348 + s_obj[i].d8 / ENLARGE * sin(r) + s_obj[i].i388),
                                   s_obj[i].i352 + s_obj[i].i392);
                    pa[2] = QPoint(s_obj[i].i348 + s_obj[i].i396,
                                   (int)(s_obj[i].i352 + s_obj[i].d16 / ENLARGE * sin(r) + s_obj[i].i392));
                    pa[3] = QPoint((int)(s_obj[i].i348 + s_obj[i].d16 / ENLARGE * cos(r) + s_obj[i].i388),
                                   s_obj[i].i352 + s_obj[i].i400);
                }
                s_painter->drawPolygon(pa, false, 0, 4);
            }
        }
    }
    s_painter->setPen(pen0);
    s_painter->setBrush(brush0);
    s_painter->end();
}

/* One electric field line of the point charges through (x, y), drawn a
 * pixel at a time in both directions until it leaves the device, reaches
 * a charge's disc, or has moved less than 5 pixels in 50 steps. The first
 * step is a fiftieth of a pixel. (vendor: the second half starts with the
 * first half's marks; more than 20 charges overrun the index array only
 * by the loop's own test order, which reads one name too many.) */
void Draw_dianlixian(VLMPainter* p, int x, int y)
{
    int w, h;
    int idx[20];
    int i, k, n;
    double x1, y1, px, py, ex, ey, r, e, dx, dy, a, nx, ny;
    double lastx = 0.0, lasty = 0.0;

    QPaintDevice* dev = p->device();
    if (dev->devType() == QInternal::Pixmap) {
        w = ((QPixmap*)dev)->width();
        h = ((QPixmap*)dev)->height();
    } else if (dev->devType() == QInternal::Widget) {
        w = ((QWidget*)dev)->width();
        h = ((QWidget*)dev)->height();
    } else {
        return;
    }

    for (i = 0; EE_name[i] != "" && i != 20; i++)
        idx[i] = sub_struct_name_to_index(EE_name[i]);

    x1 = (x - (double)CENTRX) * ENLARGE;
    y1 = ENLARGE * ((double)CENTRY - y);

    /* forwards */
    ex = 0.0;
    ey = 0.0;
    for (i = 0; EE_name[i] != "" && i != 20; i++) {
        if (sub_struct[idx[i]]->i4 == 0 || EE[i][2] == 0.0)
            continue;
        dx = EE[i][0] - x1;
        dy = EE[i][1] - y1;
        r = sqrt(vlpow(dx, 2) + vlpow(dy, 2));
        if (r < 1e-20)
            continue;
        e = EE[i][2] * E_K / vlpow(r, 2) / CEEC;
        ey += e * (dy / r);
        ex += e * (dx / r);
    }
    a = xy_to_rad(ex, ey);
    px = x1 + ENLARGE * 2.0 / 100.0 * cos(a);
    py = y1 + ENLARGE * 2.0 / 100.0 * sin(a);
    p->moveTo((int)(SX(x1) + 0.5), (int)(SY(y1) + 0.5));
    n = 0;
    for (;;) {
        ex = 0.0;
        ey = 0.0;
        for (i = 0; EE_name[i] != "" && i != 20; i++) {
            if (sub_struct[idx[i]]->i4 == 0 || EE[i][2] == 0.0)
                continue;
            dx = EE[i][0] - px;
            dy = EE[i][1] - py;
            r = sqrt(vlpow(dx, 2) + vlpow(dy, 2));
            if (r < 1e-20)
                continue;
            k = sub_struct_name_to_index(EE_name[i]);
            if (r / ENLARGE < sub_struct[k]->i24 + 1)
                goto backwards;
            e = EE[i][2] * E_K / vlpow(r, 2) / CEEC;
            ey += e * (-dy / r);
            ex += e * (-dx / r);
        }
        a = xy_to_rad(ex, ey);
        nx = px + ENLARGE * cos(a);
        ny = py + ENLARGE * sin(a);
        p->lineTo((int)(SX(nx) + 0.5), (int)(SY(ny) + 0.5));
        if (SX(nx) + 0.5 < 0.0 || w < SX(nx) + 0.5 || SY(ny) + 0.5 < 0.0 || h < SY(ny) + 0.5)
            break;
        if (n == 0) {
            lastx = SX(nx);
            lasty = SY(ny);
            n = 1;
        } else if (n == 50) {
            if (fabs(SX(nx) - lastx) < 5.0 && fabs(SY(ny) - lasty) < 5.0)
                break;
            n = 0;
        } else {
            n++;
        }
        px = nx;
        py = ny;
    }

backwards:
    x1 = (x - (double)CENTRX) * ENLARGE;
    y1 = ENLARGE * ((double)CENTRY - y);
    ex = 0.0;
    ey = 0.0;
    for (i = 0; EE_name[i] != "" && i != 20; i++) {
        if (sub_struct[idx[i]]->i4 == 0 || EE[i][2] == 0.0)
            continue;
        dx = EE[i][0] - x1;
        dy = EE[i][1] - y1;
        r = sqrt(vlpow(dx, 2) + vlpow(dy, 2));
        if (r < 1e-20)
            continue;
        e = EE[i][2] * E_K / vlpow(r, 2) / CEEC;
        ey += e * (dy / r);
        ex += e * (dx / r);
    }
    a = xy_to_rad(ex, ey);
    px = x1 + ENLARGE * -2.0 / 100.0 * cos(a);
    py = y1 + ENLARGE * -2.0 / 100.0 * sin(a);
    p->moveTo((int)(SX(x1) + 0.5), (int)(SY(y1) + 0.5));
    n = 0;
    for (;;) {
        ex = 0.0;
        ey = 0.0;
        for (i = 0; EE_name[i] != "" && i != 20; i++) {
            if (sub_struct[idx[i]]->i4 == 0 || EE[i][2] == 0.0)
                continue;
            dx = EE[i][0] - px;
            dy = EE[i][1] - py;
            r = sqrt(vlpow(dx, 2) + vlpow(dy, 2));
            if (r < 1e-20)
                continue;
            k = sub_struct_name_to_index(EE_name[i]);
            if (r / ENLARGE < sub_struct[k]->i24 + 1)
                return;
            e = EE[i][2] * E_K / vlpow(r, 2) / CEEC;
            ey += e * (-dy / r);
            ex += e * (-dx / r);
        }
        a = xy_to_rad(ex, ey);
        nx = px + -ENLARGE * cos(a);
        ny = py + -ENLARGE * sin(a);
        p->lineTo((int)(SX(nx) + 0.5), (int)(SY(ny) + 0.5));
        if (SX(nx) + 0.5 < 0.0 || w < SX(nx) + 0.5 || SY(ny) + 0.5 < 0.0 || h < SY(ny) + 0.5)
            break;
        if (n == 0) {
            lastx = SX(nx);
            lasty = SY(ny);
            n = 1;
        } else if (n == 50) {
            if (fabs(SX(nx) - lastx) < 5.0 && fabs(SY(ny) - lasty) < 5.0)
                break;
            n = 0;
        } else {
            n++;
        }
        px = nx;
        py = ny;
    }
}

/* n field lines from every active charge, evenly spread round it, in the
 * colour and width dian_li_xian sets. */
void Auto_Draw_dianlixian(VLMPainter* p, int n)
{
    qDebug("[%s:%d]%s", "vlmdraw.cpp", 8705, "Auto_Draw_dianlixian");
    QPen pen(p->pen());
    pen.setWidth(dian_li_xian[3] + 1);
    pen.setColor(QColor(dian_li_xian[1], 0xffffffff));
    p->setPen(pen);
    for (int i = 0; EE_name[i] != "" && i != 20; i++) {
        for (int j = 0; j < n; j++) {
            int k = sub_struct_name_to_index(EE_name[i]);
            if (sub_struct[k]->i4 == 0 || EE[i][2] == 0.0)
                continue;
            double a = j * (6.283185307179586 / n) + 6.283185307179586 / n;
            Draw_dianlixian(p,
                (int)(CENTRX + ((sub_struct[k]->i24 + 3.0) * ENLARGE * cos(a) + EE[i][0]) / ENLARGE),
                (int)(CENTRY - ((sub_struct[k]->i24 + 3.0) * ENLARGE * sin(a) + EE[i][1]) / ENLARGE));
        }
    }
    creat_key = 0;
}

void VLMDraw::drawElectricPowerLine(VLMPainter* p)
{
    Auto_Draw_dianlixian(p, dian_li_xian[2]);
}

QImage VLMDraw::drawElectricPowerLine()
{
    QPixmap pm(SCENE_SIZE);
    VLMPainter p(&pm);
    drawElectricPowerLine(&p);
    p.end();
    return pm.convertToImage();
}

/* The potential of the point charges at (px, py), as Draw_deng_shi_mian
 * sums it: a charge nearer than 1e-5 resets the sum to 0. */
#define ADD_POTENTIAL(v, px, py) \
    if (sub_struct[idx[i]]->i4 == 0 || EE[i][2] == 0.0) \
        continue; \
    double dx = (px) - EE[i][0]; \
    double dy = (py) - EE[i][1]; \
    r = sqrt(vlpow(dx, 2) + vlpow(dy, 2)); \
    if (r > 1e-05) \
        v -= EE[i][2] * E_K / r; \
    else \
        v = 0.0

/* The equipotential faces of the point charges: every second pixel of
 * every second line gets the colour deng_shi_mian[1], in bands where the
 * potential, in 128ths of its mean at the four corners, is near a
 * multiple of 255; [2] is the bands' width, [3] the opacity in 20ths. No
 * bands within 20 pixels of a charge. (vendor: the charge loops have no
 * bound of 20.) */
void Draw_deng_shi_mian(QImage* img)
{
    int idx[20];
    int i;
    double r;
    qDebug("[%s:%d]%s", "vlmdraw.cpp", 8506, "Draw_deng_shi_mian");
    if (EE_name[0] == "")
        return;
    for (i = 0; EE_name[i] != "" && i != 20; i++)
        idx[i] = sub_struct_name_to_index(EE_name[i]);
    int w = img->width();
    int h = img->height();
    uchar* bits = img->bits();
    int cr = deng_shi_mian[1] >> 16;
    int cg = (deng_shi_mian[1] & 0xff00) >> 8;
    int cb = deng_shi_mian[1] & 0xff;
    double alpha = deng_shi_mian[3] / 20.0;
    double ax, ay;

    ax = (-1.0 - CENTRX) * ENLARGE;
    ay = CENTRY * ENLARGE + ENLARGE;
    double v1 = 0.0;
    for (i = 0; !(EE_name[i] == ""); i++) {
        ADD_POTENTIAL(v1, ax, ay);
    }
    ax = ((double)(w + 1) - CENTRX) * ENLARGE;
    ay = CENTRY * ENLARGE + ENLARGE;
    double v2 = 0.0;
    for (i = 0; !(EE_name[i] == ""); i++) {
        ADD_POTENTIAL(v2, ax, ay);
    }
    ax = (-1.0 - CENTRX) * ENLARGE;
    ay = ENLARGE * (CENTRY - (double)(h + 1));
    double v3 = 0.0;
    for (i = 0; !(EE_name[i] == ""); i++) {
        ADD_POTENTIAL(v3, ax, ay);
    }
    ax = ((double)(w + 1) - CENTRX) * ENLARGE;
    ay = ENLARGE * (CENTRY - (double)(h + 1));
    double v4 = 0.0;
    for (i = 0; !(EE_name[i] == ""); i++) {
        ADD_POTENTIAL(v4, ax, ay);
    }
    double unit = (fabs(v1) + fabs(v2) + fabs(v3) + fabs(v4)) / 4.0 / 128.0;

    for (int y = 0; y < h; y += 2) {
        uchar* px = bits;
        for (int x = 0; x < w; x += 2, px += 8) {
            ax = (x - (double)CENTRX) * ENLARGE;
            ay = ENLARGE * ((double)CENTRY - y);
            double v = 0.0;
            int near_charge = 0;
            for (i = 0; !(EE_name[i] == ""); i++) {
                ADD_POTENTIAL(v, ax, ay);
                if (r / ENLARGE < 20.0)
                    near_charge = 1;
            }
            if (near_charge != 1) {
                int n = (int)(v / unit);
                if (n < 0)
                    n = -n;
                n %= 255;
                if (250 - 12 * deng_shi_mian[2] < n) {
                    uchar c = n;
                    px[3] = (uchar)(int)(alpha * 255.0);
                    px[2] = cr * c / 255;
                    px[0] = cb * c / 255;
                    px[1] = cg * c / 255;
                }
            }
        }
        bits += w * 8;
    }
    img->setAlphaBuffer(true);
}
#undef ADD_POTENTIAL

QImage VLMDraw::drawEqualForceFace()
{
    QImage img(SCENE_SIZE, 32);
    Draw_deng_shi_mian(&img);
    return img;
}

void VLMDraw::drawEqualForceFace(QPainter* p)
{
    p->drawImage(0, 0, drawEqualForceFace());
}

/* The arcs (圆弧, CT: centre, start and end angle, radius), into the
 * static pixmap. adjust_key 15 marks the selected one. */
void Draw_CT()
{
    s_painter->begin(s_staticPixmap);
    QPen pen0(s_painter->pen());
    QPen pen(s_painter->pen());
    QBrush brush0(s_painter->brush());
    QBrush brush(s_painter->brush());
    for (int i = 0; CT_name[i] != "" && i != 20; i++) {
        int k = sub_struct_name_to_index(CT_name[i]);
        if (sub_struct[k]->i8 == 0)
            continue;
        if (sub_struct[k]->i12 != 0) {
            setLineStyle(pen, sub_struct[k]->i12);
            pen.setColor(QColor(sub_struct[k]->i28, 0xffffffff));
            brush.setStyle(Qt::NoBrush);
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
            s_painter->drawArc(QRect(QPoint((int)(SX(CT[i][0]) - CT[i][4] / ENLARGE),
                           (int)(SY(CT[i][1]) - CT[i][4] / ENLARGE)),
                    QPoint((int)(CENTRX + 2 + CT[i][0] / ENLARGE + CT[i][4] / ENLARGE),
                           (int)(CENTRY + 2 - CT[i][1] / ENLARGE + CT[i][4] / ENLARGE))), (int)(CT[i][2] * 57.29577951308232 * 16.0),
                               (int)((CT[i][3] - CT[i][2]) * 57.29577951308232 * 16.0));
        }
        if (adjust_key == 15 && i == PHY_NO) {
            pen.setWidth(2);
            pen.setStyle(Qt::SolidLine);
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
            s_painter->setPen(pen);
            s_painter->drawArc(QRect(QPoint((int)(SX(CT[i][0]) - CT[i][4] / ENLARGE),
                           (int)(SY(CT[i][1]) - CT[i][4] / ENLARGE)),
                    QPoint((int)(CENTRX + 2 + CT[i][0] / ENLARGE + CT[i][4] / ENLARGE),
                           (int)(CENTRY + 2 - CT[i][1] / ENLARGE + CT[i][4] / ENLARGE))), (int)(CT[i][2] * 57.29577951308232 * 16.0),
                               (int)((CT[i][3] - CT[i][2]) * 57.29577951308232 * 16.0));
        }
    }
    s_painter->setPen(pen0);
    s_painter->setBrush(brush0);
    s_painter->end();
}

/* The straight tracks (TB: [5],[6] to [7],[8]). adjust_key 14. */
void Draw_TB()
{
    s_painter->begin(s_staticPixmap);
    QPen pen0(s_painter->pen());
    QPen pen(s_painter->pen());
    QBrush brush0(s_painter->brush());
    QBrush brush(s_painter->brush());
    for (int i = 0; TB_name[i] != ""; i++) {
        int k = sub_struct_name_to_index(TB_name[i]);
        if (sub_struct[k]->i8 == 0)
            continue;
        if (sub_struct[k]->i12 != 0) {
            setLineStyle(pen, sub_struct[k]->i12);
            pen.setColor(QColor(sub_struct[k]->i28, 0xffffffff));
            brush.setStyle(Qt::NoBrush);
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
            s_painter->moveTo((int)SX(TB[i][5]), (int)SY(TB[i][6]));
            s_painter->lineTo((int)SX(TB[i][7]), (int)SY(TB[i][8]));
        }
        if (adjust_key == 14 && i == PHY_NO) {
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
            s_painter->setPen(pen);
            s_painter->moveTo((int)SX(TB[i][5]), (int)SY(TB[i][6]));
            s_painter->lineTo((int)SX(TB[i][7]), (int)SY(TB[i][8]));
            pen.setColor(QColor(~gn_FocusColor, 0xffffffff));
            brush.setColor(QColor(gn_FocusColor, 0xffffffff));
            brush.setStyle(Qt::SolidPattern);
            pen.setWidth(1);
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
            s_painter->Rectangle((int)(SX(TB[i][5]) - 4.0), (int)(SY(TB[i][6]) - 4.0),
                                 (int)(SX(TB[i][5]) + 4.0), (int)(SY(TB[i][6]) + 4.0));
            s_painter->Rectangle((int)(SX(TB[i][7]) - 4.0), (int)(SY(TB[i][8]) - 4.0),
                                 (int)(SX(TB[i][7]) + 4.0), (int)(SY(TB[i][8]) + 4.0));
        }
    }
    s_painter->setPen(pen0);
    s_painter->setBrush(brush0);
    s_painter->end();
}

/* The connections between objects, fixed points, nails and pulleys. They
 * move, so they go into the frame being run (s_runPainter), or into the
 * dynamic pixmap when nothing runs. The argument is unused. */

/* The rods between two objects (E_GAN: [0], [1] are their numbers).
 * adjust_key 19. */
void Draw_E_GAN(int)
{
    VLMPainter* p;
    if (s_runPainter) {
        p = s_runPainter;
    } else {
        p = s_painter;
        p->begin(s_dynamicPixmap);
    }
    QPen pen0(p->pen());
    QPen pen(p->pen());
    QBrush brush0(p->brush());
    QBrush brush(p->brush());
    for (int i = 0; i < 20; i++) {
        if (!(E_GAN_name[i] != ""))
            break;
        int k = sub_struct_name_to_index(E_GAN_name[i]);
        if (sub_struct[k]->i8 == 0 || sub_struct[k]->i16 == 0)
            continue;
        setLineStyle(pen, sub_struct[k]->i16);
        if (adjust_key == 19 && i == PHY_NO)
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
        else
            pen.setColor(QColor(sub_struct[k]->i32, 0xffffffff));
        brush.setStyle(Qt::NoBrush);
        int a = (int)E_GAN[i][0];
        int b = (int)E_GAN[i][1];
        p->setPen(pen);
        p->setBrush(brush);
        p->moveTo(s_obj[a].i348, s_obj[a].i352);
        p->lineTo(s_obj[b].i348, s_obj[b].i352);
    }
    p->setPen(pen0);
    p->setBrush(brush0);
    if (s_runPainter == 0)
        p->end();
}

/* The mark at a rod's, string's or spring's fixed end (style 1 a dot, 2 a
 * circle, 3 a square, 4 a cross). */
#define FIXED_END_MARK(style, x, y) \
    if ((style) == 0) \
        continue; \
    if ((style) == 1) { \
        p->Ellipse((int)(SX(x) - 2.0), (int)(SY(y) - 2.0), \
                   (int)(SX(x) + 2.0), (int)(SY(y) + 2.0)); \
    } else if ((style) == 2) { \
        p->Ellipse((int)(SX(x) - 6.0), (int)(SY(y) - 6.0), \
                   (int)(SX(x) + 6.0), (int)(SY(y) + 6.0)); \
    } else if ((style) == 3) { \
        p->Rectangle((int)(SX(x) - 6.0), (int)(SY(y) - 6.0), \
                     (int)(SX(x) + 6.0), (int)(SY(y) + 6.0)); \
    } else if ((style) == 4) { \
        p->moveTo((int)(SX(x) - 4.0), (int)(SY(y) - 4.0)); \
        p->lineTo((int)(SX(x) + 5.0), (int)(SY(y) + 5.0)); \
        p->moveTo((int)(SX(x) + 4.0), (int)(SY(y) - 4.0)); \
        p->lineTo((int)(SX(x) - 5.0), (int)(SY(y) + 5.0)); \
    }

/* The rods from a fixed point ([0], [1]) to an object ([5]).
 * adjust_key 18. */
void Draw_GAN(int)
{
    VLMPainter* p;
    if (s_runPainter) {
        p = s_runPainter;
    } else {
        p = s_painter;
        p->begin(s_dynamicPixmap);
    }
    QPen pen0(p->pen());
    QPen pen(p->pen());
    QBrush brush0(p->brush());
    QBrush brush(p->brush());
    for (int i = 0; i < 20; i++) {
        if (!(GAN_name[i] != ""))
            break;
        int k = sub_struct_name_to_index(GAN_name[i]);
        if (sub_struct[k]->i8 == 0)
            continue;
        if (sub_struct[k]->i16 != 0) {
            setLineStyle(pen, sub_struct[k]->i16);
            if (adjust_key == 18 && i == PHY_NO)
                pen.setColor(QColor(gn_FocusColor, 0xffffffff));
            else
                pen.setColor(QColor(sub_struct[k]->i32, 0xffffffff));
            brush.setStyle(Qt::NoBrush);
            p->setPen(pen);
            p->setBrush(brush);
            int b = (int)GAN[i][5];
            p->moveTo(s_obj[b].i348, s_obj[b].i352);
            p->lineTo((int)SX(GAN[i][0]), (int)SY(GAN[i][1]));
        }
        pen.setStyle(Qt::SolidLine);
        if (adjust_key == 18 && i == PHY_NO)
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
        else
            pen.setColor(QColor(sub_struct[k]->i28, 0xffffffff));
        if (adjust_key == 18 && i == PHY_NO)
            brush.setColor(QColor(gn_FocusColor, 0xffffffff));
        else
            brush.setColor(QColor(sub_struct[k]->i28, 0xffffffff));
        brush.setStyle(Qt::SolidPattern);
        p->setPen(pen);
        p->setBrush(brush);
        FIXED_END_MARK(sub_struct[k]->i12, GAN[i][0], GAN[i][1])
    }
    p->setPen(pen0);
    p->setBrush(brush0);
    if (s_runPainter == 0)
        p->end();
}

/* The strings between two objects, over the pulleys e_sh_hua_lun names.
 * adjust_key 17. */
void Draw_E_SH(int)
{
    VLMPainter* p;
    if (s_runPainter) {
        p = s_runPainter;
    } else {
        p = s_painter;
        p->begin(s_dynamicPixmap);
    }
    QPen pen0(p->pen());
    QPen pen(p->pen());
    QBrush brush0(p->brush());
    QBrush brush(p->brush());
    for (int i = 0; i < 20; i++) {
        if (!(E_SH_name[i] != ""))
            break;
        int k = sub_struct_name_to_index(E_SH_name[i]);
        if (sub_struct[k]->i8 == 0 || sub_struct[k]->i16 == 0)
            continue;
        setLineStyle(pen, sub_struct[k]->i16);
        if (adjust_key == 17 && i == PHY_NO)
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
        else
            pen.setColor(QColor(sub_struct[k]->i32, 0xffffffff));
        brush.setStyle(Qt::NoBrush);
        p->setPen(pen);
        p->setBrush(brush);
        int a = (int)E_SH[i][0];
        int b = (int)E_SH[i][1];
        p->moveTo(s_obj[a].i348, s_obj[a].i352);
        for (int j = 0; j < e_sh_hua_lun[i].i80; j++)
            p->lineTo((int)(SX(hua_lun[e_sh_hua_lun[i].i0[j]].d8) + 0.5),
                      (int)(SY(hua_lun[e_sh_hua_lun[i].i0[j]].d16) + 0.5));
        p->lineTo(s_obj[b].i348, s_obj[b].i352);
    }
    p->setPen(pen0);
    p->setBrush(brush0);
    if (s_runPainter == 0)
        p->end();
}

/* The strings from a fixed point to an object, past the nails sh_ding
 * says they touch. adjust_key 16. */
void Draw_SH(int)
{
    VLMPainter* p;
    if (s_runPainter) {
        p = s_runPainter;
    } else {
        p = s_painter;
        p->begin(s_dynamicPixmap);
    }
    QPen pen0(p->pen());
    QPen pen(p->pen());
    QBrush brush0(p->brush());
    QBrush brush(p->brush());
    for (int i = 0; i < 20; i++) {
        if (!(SH_name[i] != ""))
            break;
        int k = sub_struct_name_to_index(SH_name[i]);
        if (sub_struct[k]->i8 == 0)
            continue;
        if (sub_struct[k]->i16 != 0) {
            setLineStyle(pen, sub_struct[k]->i16);
            if (adjust_key == 16 && i == PHY_NO)
                pen.setColor(QColor(gn_FocusColor, 0xffffffff));
            else
                pen.setColor(QColor(sub_struct[k]->i32, 0xffffffff));
            brush.setStyle(Qt::NoBrush);
            int b = (int)SH[i][5];
            p->setPen(pen);
            p->setBrush(brush);
            if (sh_ding[i].i400 == 0) {
                p->moveTo(s_obj[b].i348, s_obj[b].i352);
                p->lineTo((int)SX(SH[i][0]), (int)SY(SH[i][1]));
            } else {
                p->moveTo((int)SX(SH[i][0]), (int)SY(SH[i][1]));
                for (int j = 0; j < sh_ding[i].i400; j++)
                    p->lineTo((int)SX(ding_zi[sh_ding[i].i0[j]].d8),
                              (int)SY(ding_zi[sh_ding[i].i0[j]].d16));
                p->lineTo(s_obj[b].i348, s_obj[b].i352);
            }
        }
        pen.setStyle(Qt::SolidLine);
        if (adjust_key == 16 && i == PHY_NO)
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
        else
            pen.setColor(QColor(sub_struct[k]->i28, 0xffffffff));
        if (adjust_key == 16 && i == PHY_NO)
            brush.setColor(QColor(gn_FocusColor, 0xffffffff));
        else
            brush.setColor(QColor(sub_struct[k]->i28, 0xffffffff));
        brush.setStyle(Qt::SolidPattern);
        p->setPen(pen);
        p->setBrush(brush);
        FIXED_END_MARK(sub_struct[k]->i12, SH[i][0], SH[i][1])
    }
    p->setPen(pen0);
    p->setBrush(brush0);
    if (s_runPainter == 0)
        p->end();
}

/* The springs between two objects. A spring is a zigzag of 4n+4 points
 * (n = i20), a pair at right angles to the axis at each of 2n+2 steps,
 * i24+1 to either side. adjust_key 13. (vendor: more than 99 coils
 * overrun the point arrays.) */
struct VlmPoint {
    int x, y;
};

void Draw_E_TH(int)
{
    VLMPainter* p;
    if (s_runPainter) {
        p = s_runPainter;
    } else {
        p = s_painter;
        p->begin(s_dynamicPixmap);
    }
    QPen pen0(p->pen());
    QPen pen(p->pen());
    QBrush brush0(p->brush());
    QBrush brush(p->brush());
    VlmPoint axis[200];
    VlmPoint zig[400];
    int j, m;
    for (int i = 0; i < 20; i++) {
        if (!(E_TH_name[i] != ""))
            break;
        int k = sub_struct_name_to_index(E_TH_name[i]);
#ifdef NOAH_HOST_PORT
        if (sub_struct[k]->i20 > 98)    /* the room in axis and zig */
            sub_struct[k]->i20 = 98;
#endif
        if (sub_struct[k]->i8 == 0 || sub_struct[k]->i16 == 0)
            continue;
        setLineStyle(pen, sub_struct[k]->i16);
        if (adjust_key == 13 && i == PHY_NO)
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
        else
            pen.setColor(QColor(sub_struct[k]->i32, 0xffffffff));
        brush.setStyle(Qt::NoBrush);
        int a = (int)E_TH[i][0];
        int b = (int)E_TH[i][1];
        double x1 = s_obj[a].i348;
        double y1 = s_obj[a].i352;
        double x2 = s_obj[b].i348;
        double y2 = s_obj[b].i352;
        double dx = x2 - x1;
        double dy = y2 - y1;
        double len = sqrt(vlpow(dx, 2) + vlpow(dy, 2));
        double ang;
        for (j = 0; j < 2 * sub_struct[k]->i20 + 2; j++) {
            axis[j].x = (int)(x2 - dx / (2 * sub_struct[k]->i20 + 2) * (j + 1));
            axis[j].y = (int)(y2 - dy / (2 * sub_struct[k]->i20 + 2) * (j + 1));
        }
        if (fabs(dy) < 1e-08) {
            if (dx >= 0.0)
                ang = 1.5707963267948966;
            else
                ang = 4.71238898038469;
        } else {
            ang = vlasin(dy / len);
            if (dx < 0.0)
                ang = 3.141592653589793 - ang + 1.5707963267948966;
            else
                ang += 1.5707963267948966;
        }
        double sn = sin(ang);
        double cs = cos(ang);
        for (j = 0, m = 0; j < 4 * sub_struct[k]->i20 + 4; j += 2, m++) {
            zig[j].x = (int)(axis[m].x + cs * (sub_struct[k]->i24 + 1));
            zig[j].y = (int)(axis[m].y + sn * (sub_struct[k]->i24 + 1));
            zig[j + 1].x = (int)(axis[m].x - cs * (sub_struct[k]->i24 + 1));
            zig[j + 1].y = (int)(axis[m].y - sn * (sub_struct[k]->i24 + 1));
        }
        p->setPen(pen);
        p->setBrush(brush);
        p->moveTo(zig[0].x, zig[0].y);
        for (j = 0; j < 4 * sub_struct[k]->i20 + 3; j++)
            p->lineTo(zig[j].x, zig[j].y);
        p->lineTo((int)x1, (int)y1);
        p->moveTo(zig[0].x, zig[0].y);
        p->lineTo((int)x2, (int)y2);
    }
    p->setPen(pen0);
    p->setBrush(brush0);
    if (s_runPainter == 0)
        p->end();
}

/* The springs from a fixed point to an object. adjust_key 12. */
void Draw_TH(int)
{
    VLMPainter* p;
    if (s_runPainter) {
        p = s_runPainter;
    } else {
        p = s_painter;
        p->begin(s_dynamicPixmap);
    }
    QPen pen0(p->pen());
    QPen pen(p->pen());
    QBrush brush0(p->brush());
    QBrush brush(p->brush());
    VlmPoint axis[200];
    VlmPoint zig[400];
    int j, m;
    for (int i = 0; i < 20; i++) {
        if (!(TH_name[i] != ""))
            break;
        int k = sub_struct_name_to_index(TH_name[i]);
#ifdef NOAH_HOST_PORT
        if (sub_struct[k]->i20 > 98)    /* the room in axis and zig */
            sub_struct[k]->i20 = 98;
#endif
        if (sub_struct[k]->i8 == 0)
            continue;
        if (sub_struct[k]->i16 != 0) {
            setLineStyle(pen, sub_struct[k]->i16);
            if (adjust_key == 12 && i == PHY_NO)
                pen.setColor(QColor(gn_FocusColor, 0xffffffff));
            else
                pen.setColor(QColor(sub_struct[k]->i32, 0xffffffff));
            brush.setStyle(Qt::NoBrush);
            int b = (int)TH[i][5];
            double x1 = s_obj[b].i348;
            double y1 = s_obj[b].i352;
            double x2 = SX(TH[i][0]);
            double y2 = SY(TH[i][1]);
            double dx = x2 - x1;
            double dy = y2 - y1;
            double len = sqrt(vlpow(dx, 2) + vlpow(dy, 2));
            double ang;
            for (j = 0; j < 2 * sub_struct[k]->i20 + 2; j++) {
                axis[j].x = (int)(x2 - dx / (2 * sub_struct[k]->i20 + 2) * (j + 1));
                axis[j].y = (int)(y2 - dy / (2 * sub_struct[k]->i20 + 2) * (j + 1));
            }
            if (fabs(dy) < 1e-08) {
                if (dx >= 0.0)
                    ang = 1.5707963267948966;
                else
                    ang = 4.71238898038469;
            } else {
                ang = vlasin(dy / len);
                if (dx < 0.0)
                    ang = 3.141592653589793 - ang + 1.5707963267948966;
                else
                    ang += 1.5707963267948966;
            }
            double sn = sin(ang);
            double cs = cos(ang);
            for (j = 0, m = 0; j < 4 * sub_struct[k]->i20 + 4; j += 2, m++) {
                zig[j].x = (int)(axis[m].x + cs * (sub_struct[k]->i24 + 1));
                zig[j].y = (int)(axis[m].y + sn * (sub_struct[k]->i24 + 1));
                zig[j + 1].x = (int)(axis[m].x - cs * (sub_struct[k]->i24 + 1));
                zig[j + 1].y = (int)(axis[m].y - sn * (sub_struct[k]->i24 + 1));
            }
            p->setPen(pen);
            p->setBrush(brush);
            p->moveTo(zig[0].x, zig[0].y);
            for (j = 0; j < 4 * sub_struct[k]->i20 + 3; j++)
                p->lineTo(zig[j].x, zig[j].y);
            p->moveTo(zig[0].x, zig[0].y);
            p->lineTo((int)SX(TH[i][0]), (int)SY(TH[i][1]));
        }
        pen.setStyle(Qt::SolidLine);
        if (adjust_key == 12 && i == PHY_NO)
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
        else
            pen.setColor(QColor(sub_struct[k]->i28, 0xffffffff));
        if (adjust_key == 12 && i == PHY_NO)
            brush.setColor(QColor(gn_FocusColor, 0xffffffff));
        else
            brush.setColor(QColor(sub_struct[k]->i28, 0xffffffff));
        brush.setStyle(Qt::SolidPattern);
        p->setPen(pen);
        p->setBrush(brush);
        FIXED_END_MARK(sub_struct[k]->i12, TH[i][0], TH[i][1])
    }
    p->setPen(pen0);
    p->setBrush(brush0);
    if (s_runPainter == 0)
        p->end();
}
#undef FIXED_END_MARK

/* The four corner handles of the selected box, table[PHY_NO]. */
#define CORNER_MARKS(t) \
    s_painter->Rectangle((int)(SX(t[PHY_NO][0]) - 4.0), (int)(SY(t[PHY_NO][3]) - 4.0), \
                         (int)(SX(t[PHY_NO][0]) + 4.0), (int)(SY(t[PHY_NO][3]) + 4.0)); \
    s_painter->Rectangle((int)(SX(t[PHY_NO][2]) - 4.0), (int)(SY(t[PHY_NO][3]) - 4.0), \
                         (int)(SX(t[PHY_NO][2]) + 4.0), (int)(SY(t[PHY_NO][3]) + 4.0)); \
    s_painter->Rectangle((int)(SX(t[PHY_NO][0]) - 4.0), (int)(SY(t[PHY_NO][1]) - 4.0), \
                         (int)(SX(t[PHY_NO][0]) + 4.0), (int)(SY(t[PHY_NO][1]) + 4.0)); \
    s_painter->Rectangle((int)(SX(t[PHY_NO][2]) - 4.0), (int)(SY(t[PHY_NO][1]) - 4.0), \
                         (int)(SX(t[PHY_NO][2]) + 4.0), (int)(SY(t[PHY_NO][1]) + 4.0));

/* The magnetic fields (BA: a rectangle or, for |[4]| >= 5, a circle in
 * the box [0],[1] to [2],[3]), filled with crosses (into the screen) or
 * dots by the sign of [4] * [5]. adjust_key 5. */
void Draw_BA()
{
    double x, y;
    s_painter->begin(s_staticPixmap);
    QPen pen0(s_painter->pen());
    QPen pen(s_painter->pen());
    QBrush brush0(s_painter->brush());
    QBrush brush(s_painter->brush());
    for (int i = 0; BA_name[i] != ""; i++) {
        int k = sub_struct_name_to_index(BA_name[i]);
        if (sub_struct[k]->i8 == 0)
            continue;
        setLineStyle(pen, sub_struct[k]->i12);
        pen.setColor(QColor(sub_struct[k]->i28, 0xffffffff));
        brush.setStyle(Qt::NoBrush);
        if (fabs(BA[i][4]) < 5.0) {
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
            s_painter->Rectangle((int)SX(BA[i][0]), (int)SY(BA[i][3]),
                                 (int)SX(BA[i][2]), (int)SY(BA[i][1]));
            if (sub_struct[k]->i16 != 0) {
                pen.setColor(QColor(sub_struct[k]->i32, 0xffffffff));
                if (sub_struct[k]->i16 == 1) {
                    pen.setStyle(Qt::SolidLine);
                    pen.setWidth(1);
                }
                if (sub_struct[k]->i16 == 2) {
                    pen.setStyle(Qt::SolidLine);
                    pen.setWidth(2);
                }
                s_painter->setPen(pen);
#ifdef __mips__
                for (x = SX(BA[i][0]) + 5.0; x < SX(BA[i][2]) - 10.0; x += 2 * sub_struct[k]->i24) {
#else
                for (x = SX(BA[i][0]) + 5.0; x < SX(BA[i][2]) - 10.0; x += 2 * (sub_struct[k]->i24 > 0 ? sub_struct[k]->i24 : 1)) {
#endif
#ifdef __mips__
                    for (y = SY(BA[i][3]) + 10.0; y < SY(BA[i][1]) - 10.0; y += 2 * sub_struct[k]->i24) {
#else
                    for (y = SY(BA[i][3]) + 10.0; y < SY(BA[i][1]) - 10.0; y += 2 * (sub_struct[k]->i24 > 0 ? sub_struct[k]->i24 : 1)) {
#endif
                        if (BA[i][4] * BA[i][5] < 0.0) {
                            s_painter->moveTo((int)x, (int)y);
                            s_painter->lineTo((int)(x + sub_struct[k]->i24 * 0.7 + 0.5),
                                              (int)(y - sub_struct[k]->i24 * 0.7 + 0.5));
                            s_painter->moveTo((int)x, (int)(y - sub_struct[k]->i24 * 0.6 + 0.5));
                            s_painter->lineTo((int)(x + sub_struct[k]->i24 * 0.7 + 0.5),
                                              (int)(y + sub_struct[k]->i24 * 0.1 + 0.5));
                        } else {
                            if (sub_struct[k]->i16 == 1)
                                s_painter->Ellipse((int)(x - 1.0), (int)(y + 1.0),
                                                   (int)(x + 1.0), (int)(y - 1.0));
                            if (sub_struct[k]->i16 == 2) {
                                pen.setStyle(Qt::SolidLine);
                                pen.setWidth(1);
                                brush.setColor(QColor(sub_struct[k]->i32, 0xffffffff));
                                brush.setStyle(Qt::SolidPattern);
                                s_painter->setPen(pen);
                                s_painter->setBrush(brush);
                                s_painter->Ellipse((int)(x - 2.0), (int)(y + 2.0),
                                                   (int)(x + 2.0), (int)(y - 2.0));
                            }
                        }
                    }
                }
            }
            if (adjust_key == 5 && i == PHY_NO) {
                pen.setColor(QColor(gn_FocusColor, 0xffffffff));
                pen.setStyle(Qt::SolidLine);
                pen.setWidth(1);
                brush.setStyle(Qt::NoBrush);
                s_painter->setPen(pen);
                s_painter->setBrush(brush);
                s_painter->Rectangle((int)SX(BA[PHY_NO][0]), (int)SY(BA[PHY_NO][3]),
                                     (int)SX(BA[PHY_NO][2]), (int)SY(BA[PHY_NO][1]));
                brush.setColor(QColor(gn_FocusColor, 0xffffffff));
                pen.setColor(QColor(~gn_FocusColor, 0xffffffff));
                brush.setStyle(Qt::SolidPattern);
                s_painter->setPen(pen);
                s_painter->setBrush(brush);
                CORNER_MARKS(BA)
            }
        } else {
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
            s_painter->Ellipse((int)SX(BA[i][0]), (int)SY(BA[i][3]),
                               (int)SX(BA[i][2]), (int)SY(BA[i][1]));
            if (sub_struct[k]->i16 != 0) {
                pen.setColor(QColor(sub_struct[k]->i32, 0xffffffff));
                if (sub_struct[k]->i16 == 1) {
                    pen.setStyle(Qt::SolidLine);
                    pen.setWidth(1);
                }
                if (sub_struct[k]->i16 == 2) {
                    pen.setStyle(Qt::SolidLine);
                    pen.setWidth(2);
                }
                s_painter->setPen(pen);
#ifdef __mips__
                for (x = SX(BA[i][0]); x < SX(BA[i][2]); x += 2 * sub_struct[k]->i24) {
#else
                for (x = SX(BA[i][0]); x < SX(BA[i][2]); x += 2 * (sub_struct[k]->i24 > 0 ? sub_struct[k]->i24 : 1)) {
#endif
#ifdef __mips__
                    for (y = SY(BA[i][3]); y < SY(BA[i][1]); y += 2 * sub_struct[k]->i24) {
#else
                    for (y = SY(BA[i][3]); y < SY(BA[i][1]); y += 2 * (sub_struct[k]->i24 > 0 ? sub_struct[k]->i24 : 1)) {
#endif
                        if (sqrt(vlpow(x - (CENTRX + SX(BA[i][0]) + BA[i][2] / ENLARGE) / 2.0, 2)
                                 + vlpow(y - (CENTRY + SY(BA[i][1]) - BA[i][3] / ENLARGE) / 2.0, 2))
                            < (BA[i][2] - BA[i][0]) / 2.0 / ENLARGE - 5.0) {
                            if (BA[i][4] * BA[i][5] < 0.0) {
                                s_painter->moveTo((int)x, (int)y);
                                s_painter->lineTo((int)(x + sub_struct[k]->i24 * 0.7 + 0.5),
                                                  (int)(y - sub_struct[k]->i24 * 0.7 + 0.5));
                                s_painter->moveTo((int)x, (int)(y - sub_struct[k]->i24 * 0.6 + 0.5));
                                s_painter->lineTo((int)(x + sub_struct[k]->i24 * 0.7 + 0.5),
                                                  (int)(y + sub_struct[k]->i24 * 0.1 + 0.5));
                            } else {
                                if (sub_struct[k]->i16 == 1)
                                    s_painter->Ellipse((int)(x - 1.0), (int)(y + 1.0),
                                                       (int)(x + 1.0), (int)(y - 1.0));
                                if (sub_struct[k]->i16 == 2) {
                                    pen.setStyle(Qt::SolidLine);
                                    pen.setWidth(1);
                                    brush.setColor(QColor(sub_struct[k]->i32, 0xffffffff));
                                    brush.setStyle(Qt::SolidPattern);
                                    s_painter->setPen(pen);
                                    s_painter->setBrush(brush);
                                    s_painter->Ellipse((int)(x - 2.0), (int)(y + 2.0),
                                                       (int)(x + 2.0), (int)(y - 2.0));
                                }
                            }
                        }
                    }
                }
            }
            if (adjust_key == 5 && i == PHY_NO) {
                pen.setColor(QColor(gn_FocusColor, 0xffffffff));
                pen.setStyle(Qt::SolidLine);
                pen.setWidth(1);
                brush.setStyle(Qt::NoBrush);
                s_painter->setPen(pen);
                s_painter->setBrush(brush);
                s_painter->Ellipse((int)SX(BA[i][0]), (int)SY(BA[i][3]),
                                   (int)SX(BA[i][2]), (int)SY(BA[i][1]));
                brush.setColor(QColor(gn_FocusColor, 0xffffffff));
                pen.setColor(QColor(~gn_FocusColor, 0xffffffff));
                brush.setStyle(Qt::SolidPattern);
                s_painter->setPen(pen);
                s_painter->setBrush(brush);
                CORNER_MARKS(BA)
            }
        }
    }
    s_painter->setPen(pen0);
    s_painter->setBrush(brush0);
    s_painter->end();
}

/* The uniform electric fields (EA: the box [0],[1] to [2],[3], the
 * direction [4] and the strength [5]); a negative strength turns the
 * lines round, a zero one leaves the frame. adjust_key 3. (vendor: that
 * frame is drawn at EA[PHY_NO], not at the field's own place.) */
void Draw_EA()
{
    s_painter->begin(s_staticPixmap);
    QPen pen0(s_painter->pen());
    QPen pen(s_painter->pen());
    QBrush brush0(s_painter->brush());
    QBrush brush(s_painter->brush());
    for (int i = 0; EA_name[i] != ""; i++) {
        int k = sub_struct_name_to_index(EA_name[i]);
        if (sub_struct[k]->i8 == 0)
            continue;
        if (EA[i][5] > 1e-100) {
            _z_line((int)SX(EA[i][0]), (int)SY(EA[i][3]), (int)SX(EA[i][2]), (int)SY(EA[i][1]),
                    EA[i][4], sub_struct[k]->i28, sub_struct[k]->i32, sub_struct[k]->i36,
                    sub_struct[k]->i40, sub_struct[k]->i12, sub_struct[k]->i16,
                    sub_struct[k]->i20, sub_struct[k]->i24);
        } else if (EA[i][5] < -1e-100) {
            if (EA[i][4] >= 0.0)
                _z_line((int)SX(EA[i][0]), (int)SY(EA[i][3]), (int)SX(EA[i][2]), (int)SY(EA[i][1]),
                        EA[i][4] - 3.141592653589793, sub_struct[k]->i28, sub_struct[k]->i32, sub_struct[k]->i36,
                        sub_struct[k]->i40, sub_struct[k]->i12, sub_struct[k]->i16,
                        sub_struct[k]->i20, sub_struct[k]->i24);
            else
                _z_line((int)SX(EA[i][0]), (int)SY(EA[i][3]), (int)SX(EA[i][2]), (int)SY(EA[i][1]),
                        EA[i][4] + 3.141592653589793, sub_struct[k]->i28, sub_struct[k]->i32, sub_struct[k]->i36,
                        sub_struct[k]->i40, sub_struct[k]->i12, sub_struct[k]->i16,
                        sub_struct[k]->i20, sub_struct[k]->i24);
        } else if (sub_struct[k]->i12 != 0) {
            brush.setStyle(Qt::NoBrush);
            pen.setColor(QColor(sub_struct[k]->i28, 0xffffffff));
            setFieldLineStyle(pen, sub_struct[k]->i12);
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
#ifdef NOAH_HOST_PORT
            s_painter->Rectangle((int)SX(EA[i][0]), (int)SY(EA[i][3]),
                                 (int)SX(EA[i][2]), (int)SY(EA[i][1]));
#else
            s_painter->Rectangle((int)SX(EA[PHY_NO][0]), (int)SY(EA[PHY_NO][3]),
                                 (int)SX(EA[PHY_NO][2]), (int)SY(EA[PHY_NO][1]));
#endif
        }
        if (adjust_key == 3 && i == PHY_NO) {
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
            pen.setStyle(Qt::SolidLine);
            brush.setStyle(Qt::NoBrush);
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
            s_painter->Rectangle((int)SX(EA[PHY_NO][0]), (int)SY(EA[PHY_NO][3]),
                                 (int)SX(EA[PHY_NO][2]), (int)SY(EA[PHY_NO][1]));
            pen.setColor(QColor(~gn_FocusColor, 0xffffffff));
            brush.setColor(QColor(gn_FocusColor, 0xffffffff));
            brush.setStyle(Qt::SolidPattern);
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
            CORNER_MARKS(EA)
        }
    }
    s_painter->setPen(pen0);
    s_painter->setBrush(brush0);
    s_painter->end();
}

/* The point charges (EE: position and charge): a disc with a plus or a
 * minus sign. adjust_key 2. */
void Draw_E()
{
    s_painter->begin(s_staticPixmap);
    QPen pen0(s_painter->pen());
    QPen pen(s_painter->pen());
    QBrush brush0(s_painter->brush());
    QBrush brush(s_painter->brush());
    for (int i = 0; EE_name[i] != ""; i++) {
        int x = (int)SX(EE[i][0]);
        int y = (int)SY(EE[i][1]);
        int k = sub_struct_name_to_index(EE_name[i]);
        if (sub_struct[k]->i8 == 0)
            continue;
        setLineStyle(pen, sub_struct[k]->i12);
        pen.setColor(QColor(sub_struct[k]->i28, 0xffffffff));
        brush.setColor(QColor(sub_struct[k]->i32, 0xffffffff));
        if (sub_struct[k]->i16 == 0)
            brush.setStyle(Qt::NoBrush);
        else if (sub_struct[k]->i16 == 1)
            brush.setStyle(Qt::SolidPattern);
        s_painter->setPen(pen);
        s_painter->setBrush(brush);
        s_painter->Ellipse(x - sub_struct[k]->i24, y - sub_struct[k]->i24,
                           x + sub_struct[k]->i24, y + sub_struct[k]->i24);
        pen.setColor(QColor(sub_struct[k]->i36, 0xffffffff));
        pen.setStyle(Qt::SolidLine);
        pen.setWidth(1);
        brush.setColor(QColor(sub_struct[k]->i36, 0xffffffff));
        brush.setStyle(Qt::SolidPattern);
        s_painter->setPen(pen);
        s_painter->setBrush(brush);
        if (EE[i][2] >= 0.0) {
            s_painter->Rectangle((int)(x - sub_struct[k]->i24 * 0.6 + 0.5),
                                 (int)(y - sub_struct[k]->i24 * 0.1 + 0.5),
                                 (int)(x + sub_struct[k]->i24 * 0.6 + 0.5),
                                 (int)(y + sub_struct[k]->i24 * 0.1 + 0.5));
            s_painter->Rectangle((int)(x - sub_struct[k]->i24 * 0.1 + 0.5),
                                 (int)(y - sub_struct[k]->i24 * 0.6 + 0.5),
                                 (int)(x + sub_struct[k]->i24 * 0.1 + 0.5),
                                 (int)(y + sub_struct[k]->i24 * 0.6 + 0.5));
        } else {
            s_painter->Rectangle((int)(x - sub_struct[k]->i24 * 0.6 + 0.5),
                                 (int)(y - sub_struct[k]->i24 * 0.1 + 0.5),
                                 (int)(x + sub_struct[k]->i24 * 0.6 + 0.5),
                                 (int)(y + sub_struct[k]->i24 * 0.1 + 0.5));
        }
        if (adjust_key == 2 && i == PHY_NO) {
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
            pen.setStyle(Qt::SolidLine);
            pen.setWidth(1);
            brush.setStyle(Qt::NoBrush);
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
            s_painter->Ellipse(x - sub_struct[k]->i24, y - sub_struct[k]->i24,
                               x + sub_struct[k]->i24, y + sub_struct[k]->i24);
        }
    }
    s_painter->setPen(pen0);
    s_painter->setBrush(brush0);
    s_painter->end();
}

/* The attracting masses (MMM), labelled M or m (i20 1 or 2).
 * adjust_key 6. (vendor: the label's width is computed and not used.) */
void Draw_M()
{
    s_painter->begin(s_staticPixmap);
    QPen pen0(s_painter->pen());
    QPen pen(s_painter->pen());
    QBrush brush0(s_painter->brush());
    QBrush brush(s_painter->brush());
    for (int i = 0; i < 20; i++) {
        if (MMM_name[i] == "")
            break;
        int x = (int)SX(MMM[i][0]);
        int y = (int)SY(MMM[i][1]);
        int k = sub_struct_name_to_index(MMM_name[i]);
        if (sub_struct[k]->i8 == 0)
            continue;
        setLineStyle(pen, sub_struct[k]->i12);
        pen.setColor(QColor(sub_struct[k]->i28, 0xffffffff));
        brush.setColor(QColor(sub_struct[k]->i32, 0xffffffff));
        if (sub_struct[k]->i16 == 0)
            brush.setStyle(Qt::NoBrush);
        else if (sub_struct[k]->i16 == 1)
            brush.setStyle(Qt::SolidPattern);
        s_painter->setPen(pen);
        s_painter->setBrush(brush);
        s_painter->Ellipse(x - sub_struct[k]->i24, y - sub_struct[k]->i24,
                           x + sub_struct[k]->i24, y + sub_struct[k]->i24);
        pen.setColor(QColor(sub_struct[k]->i36, 0xffffffff));
        brush.setStyle(Qt::NoBrush);
        s_painter->setPen(pen);
        s_painter->setBrush(brush);
        QFont font0(s_painter->font());
        QFont font(s_painter->font());
        if (sub_struct[k]->i24 < 6) {
            font.setPointSize(12);
            s_painter->setFont(font);
        }
        if (sub_struct[k]->i20 == 0) {
        } else if (sub_struct[k]->i20 == 1) {
            s_painter->fontMetrics().width("M", -1);
            s_painter->drawText(QRect(QPoint(x - sub_struct[k]->i24, y - sub_struct[k]->i24),
                                      QPoint(x + sub_struct[k]->i24, y + sub_struct[k]->i24)),
                                Qt::AlignCenter, "M");
        } else if (sub_struct[k]->i20 == 2) {
            s_painter->fontMetrics().width("m", -1);
            s_painter->drawText(QRect(QPoint(x - sub_struct[k]->i24, y - sub_struct[k]->i24),
                                      QPoint(x + sub_struct[k]->i24, y + sub_struct[k]->i24)),
                                Qt::AlignCenter, "m");
        }
        if (sub_struct[k]->i24 < 6)
            s_painter->setFont(font0);
        if (adjust_key == 6 && PHY_NO == i) {
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
            pen.setStyle(Qt::SolidLine);
            pen.setWidth(1);
            brush.setStyle(Qt::NoBrush);
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
            s_painter->Ellipse(x - sub_struct[k]->i24, y - sub_struct[k]->i24,
                               x + sub_struct[k]->i24, y + sub_struct[k]->i24);
        }
    }
    s_painter->setPen(pen0);
    s_painter->setBrush(brush0);
    s_painter->end();
}

/* The resisting media (ZZ: the box [0],[1] to [2],[3]), optionally
 * sprinkled with dots at random places. adjust_key 7. (vendor: with
 * dots, a box less than 1 pixel wide or from 1 to 2 high divides by zero.) */
void Draw_Z()
{
    s_painter->begin(s_staticPixmap);
    QPen pen0(s_painter->pen());
    QPen pen(s_painter->pen());
    QBrush brush0(s_painter->brush());
    QBrush brush(s_painter->brush());
    for (int i = 0; ZZ_name[i] != ""; i++) {
        int k = sub_struct_name_to_index(ZZ_name[i]);
        if (sub_struct[k]->i8 == 0)
            continue;
        setLineStyle(pen, sub_struct[k]->i12);
        pen.setColor(QColor(sub_struct[k]->i28, 0xffffffff));
        brush.setColor(QColor(sub_struct[k]->i32, 0xffffffff));
        if (sub_struct[k]->i16 == 0)
            brush.setStyle(Qt::NoBrush);
        if (sub_struct[k]->i16 == 1)
            brush.setStyle(Qt::SolidPattern);
        s_painter->setPen(pen);
        s_painter->setBrush(brush);
        s_painter->Rectangle((int)SX(ZZ[i][0]), (int)SY(ZZ[i][3]),
                             (int)SX(ZZ[i][2]), (int)SY(ZZ[i][1]));
        if (sub_struct[k]->i20 == 1) {
            pen.setStyle(Qt::SolidLine);
            pen.setWidth(1);
            pen.setColor(QColor(sub_struct[k]->i36, 0xffffffff));
            brush.setColor(QColor(sub_struct[k]->i36, 0xffffffff));
            brush.setStyle(Qt::SolidPattern);
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
            int n = (int)(fabs((ZZ[i][0] / ENLARGE - ZZ[i][2] / ENLARGE)
                               * (ZZ[i][1] / ENLARGE - ZZ[i][3] / ENLARGE))
                          / 1000.0 / 20.0 * sub_struct[k]->i24 * 2.0);
            srand(time(0));
            for (int j = 0; j < n; j++) {
#ifdef __mips__
                int rx = rand() % abs((int)(ZZ[i][0] / ENLARGE - ZZ[i][2] / ENLARGE));
                int ry = rand() % (abs((int)(ZZ[i][1] / ENLARGE - ZZ[i][3] / ENLARGE)) - 1);
#else
                int rx = abs((int)(ZZ[i][0] / ENLARGE - ZZ[i][2] / ENLARGE));
                int ry = abs((int)(ZZ[i][1] / ENLARGE - ZZ[i][3] / ENLARGE)) - 1;
                rx = rand() % (rx > 0 ? rx : 1);
                ry = rand() % (ry > 0 ? ry : 1);
#endif
                s_painter->Rectangle((int)(SX(ZZ[i][0]) + rx), (int)(SY(ZZ[i][3]) + ry),
                                     (int)(SX(ZZ[i][0]) + rx + 1.0 + rand() % 2),
                                     (int)(SY(ZZ[i][3]) + ry + 1.0 + rand() % 2));
            }
        }
        if (adjust_key == 7 && i == PHY_NO) {
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
            pen.setStyle(Qt::SolidLine);
            pen.setWidth(1);
            brush.setStyle(Qt::NoBrush);
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
            s_painter->Rectangle((int)SX(ZZ[PHY_NO][0]), (int)SY(ZZ[PHY_NO][3]),
                                 (int)SX(ZZ[PHY_NO][2]), (int)SY(ZZ[PHY_NO][1]));
            pen.setColor(QColor(~gn_FocusColor, 0xffffffff));
            brush.setStyle(Qt::SolidPattern);
            brush.setColor(QColor(gn_FocusColor, 0xffffffff));
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
            CORNER_MARKS(ZZ)
        }
    }
    s_painter->setPen(pen0);
    s_painter->setBrush(brush0);
    s_painter->end();
}
#undef CORNER_MARKS

/* The pulleys (hua_lun): the wheel (i12) and its half-size axle (i16); in
 * a filled wheel, a hollow axle is filled with the background colour.
 * adjust_key 21. */
void Draw_hua_lun()
{
    s_painter->begin(s_staticPixmap);
    QPen pen0(s_painter->pen());
    QPen pen(s_painter->pen());
    QBrush brush0(s_painter->brush());
    QBrush brush(s_painter->brush());
    for (int i = 0; i < 20; i++) {
        if (hua_lun[i].i0 == 0)
            break;
        int x = (int)SX(hua_lun[i].d8);
        int y = (int)SY(hua_lun[i].d16);
        int k = sub_struct_name_to_index(hua_lun[i].s28);
        if (sub_struct[k]->i12 != 0) {
            pen.setStyle(Qt::SolidLine);
            pen.setWidth(1);
            pen.setColor(QColor(sub_struct[k]->i28, 0xffffffff));
            brush.setColor(QColor(sub_struct[k]->i28, 0xffffffff));
            if (sub_struct[k]->i12 == 1)
                brush.setStyle(Qt::NoBrush);
            if (sub_struct[k]->i12 == 2)
                brush.setStyle(Qt::SolidPattern);
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
            s_painter->Ellipse(x - sub_struct[k]->i24, y - sub_struct[k]->i24,
                               x + sub_struct[k]->i24, y + sub_struct[k]->i24);
        }
        if (sub_struct[k]->i16 != 0) {
            pen.setStyle(Qt::SolidLine);
            pen.setWidth(1);
            pen.setColor(QColor(sub_struct[k]->i32, 0xffffffff));
            brush.setColor(QColor(sub_struct[k]->i32, 0xffffffff));
            if (sub_struct[k]->i16 == 1) {
                if (sub_struct[k]->i12 == 2) {
                    brush.setColor(QColor(gndcolor, 0xffffffff));
                    brush.setStyle(Qt::SolidPattern);
                } else {
                    brush.setStyle(Qt::NoBrush);
                }
            }
            if (sub_struct[k]->i16 == 2)
                brush.setStyle(Qt::SolidPattern);
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
            s_painter->Ellipse((int)(x - sub_struct[k]->i24 * 0.5), (int)(y - sub_struct[k]->i24 * 0.5),
                               (int)(x + sub_struct[k]->i24 * 0.5), (int)(y + sub_struct[k]->i24 * 0.5));
        }
        if (adjust_key == 21 && PHY_NO == i) {
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
            pen.setStyle(Qt::SolidLine);
            brush.setStyle(Qt::NoBrush);
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
            s_painter->Ellipse(x - sub_struct[k]->i24, y - sub_struct[k]->i24,
                               x + sub_struct[k]->i24, y + sub_struct[k]->i24);
        }
    }
    s_painter->setPen(pen0);
    s_painter->setBrush(brush0);
    s_painter->end();
}

/* The nails (ding_zi), with a dot (i20 1) or a cross (2) in the middle.
 * adjust_key 20. (vendor: a nail without a sub_struct prints "error" and
 * goes on with index -1.) */
void Draw_ding_zi()
{
    s_painter->begin(s_staticPixmap);
    QPen pen0(s_painter->pen());
    QPen pen(s_painter->pen());
    QBrush brush0(s_painter->brush());
    QBrush brush(s_painter->brush());
    for (int i = 0; i < 20; i++) {
        if (ding_zi[i].i0 == 0)
            break;
        int x = (int)SX(ding_zi[i].d8);
        int y = (int)SY(ding_zi[i].d16);
        int k = sub_struct_name_to_index(ding_zi[i].s24);
        if (k == -1)
            printf("error\n");
        setLineStyle(pen, sub_struct[k]->i12);
        pen.setColor(QColor(sub_struct[k]->i28, 0xffffffff));
        brush.setColor(QColor(sub_struct[k]->i32, 0xffffffff));
        if (sub_struct[k]->i16 == 0)
            brush.setStyle(Qt::NoBrush);
        else if (sub_struct[k]->i16 == 1)
            brush.setStyle(Qt::SolidPattern);
        s_painter->setPen(pen);
        s_painter->setBrush(brush);
        s_painter->Ellipse((int)(x - sub_struct[k]->i24 * 0.5), (int)(y - sub_struct[k]->i24 * 0.5),
                           (int)(x + sub_struct[k]->i24 * 0.5), (int)(y + sub_struct[k]->i24 * 0.5));
        if (sub_struct[k]->i20 != 0) {
            pen.setColor(QColor(sub_struct[k]->i36, 0xffffffff));
            pen.setWidth(1);
            pen.setStyle(Qt::SolidLine);
            brush.setStyle(Qt::SolidPattern);
            brush.setColor(QColor(sub_struct[k]->i36, 0xffffffff));
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
            if (sub_struct[k]->i20 == 1)
                s_painter->Ellipse(x - 1, y - 1, x + 1, y + 1);
            if (sub_struct[k]->i20 == 2) {
                s_painter->moveTo((int)(x - sub_struct[k]->i24 * 0.5 * 0.5),
                                  (int)(y - sub_struct[k]->i24 * 0.5 * 0.5));
                s_painter->lineTo((int)(x + sub_struct[k]->i24 * 0.5 * 0.5 + 0.5),
                                  (int)(y + sub_struct[k]->i24 * 0.5 * 0.5 + 0.5));
                s_painter->moveTo((int)(x + sub_struct[k]->i24 * 0.5 * 0.5 + 0.5),
                                  (int)(y - sub_struct[k]->i24 * 0.5 * 0.5));
                s_painter->lineTo((int)(x - sub_struct[k]->i24 * 0.5 * 0.5),
                                  (int)(y + sub_struct[k]->i24 * 0.5 * 0.5 + 0.5));
            }
        }
        if (adjust_key == 20 && PHY_NO == i) {
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
            pen.setStyle(Qt::SolidLine);
            brush.setStyle(Qt::NoBrush);
            s_painter->setPen(pen);
            s_painter->setBrush(brush);
            s_painter->Ellipse((int)(x - sub_struct[k]->i24 * 0.5), (int)(y - sub_struct[k]->i24 * 0.5),
                               (int)(x + sub_struct[k]->i24 * 0.5), (int)(y + sub_struct[k]->i24 * 0.5));
        }
    }
    s_painter->setPen(pen0);
    s_painter->setBrush(brush0);
    s_painter->end();
}

/* A program variable's value as a number, 0 when there is none of that
 * name (inline in the vendor's code, which looks the name up twice). */
static inline double bl_value(const QString& name)
{
    if (myallbl.nametoindex(name) == -1)
        return 0.0;
    return myallbl.b[myallbl.nametoindex(name)].value.toDouble();
}

/* The fixed points' arrows (i48): s92 and s96 name the variables with the
 * components, or (i44) with the length and the direction; d32 is the
 * length of 20 pixels. */
void Draw_gdd_v(int)
{
    VLMPainter* p = s_runPainter;
    if (!p) {
        p = s_painter;
        p->begin(s_dynamicPixmap);
    }
    QPen pen0(p->pen());
    QPen pen(p->pen());
    QBrush brush0(p->brush());
    QBrush brush(p->brush());
    double vx, vy, v, a, len;
    for (int i = 0; i < 100; i++) {
        if (gu_ding_dian[i].i0 == 0)
            break;
        if (gu_ding_dian[i].i48 == 0)
            continue;
        int x = (int)(SX(gu_ding_dian[i].d8) + 0.5);
        int y = (int)(SY(gu_ding_dian[i].d16) + 0.5);
        pen.setColor(QColor(gu_ding_dian[i].i40, 0xffffffff));
        if (gu_ding_dian[i].i44 == 0) {
            vx = bl_value(gu_ding_dian[i].s92);
            vy = bl_value(gu_ding_dian[i].s96);
            if (vx == 0.0) {
                if (vy > 0.0)
                    a = 1.5707963267948966;
                else if (vy < 0.0)
                    a = 4.71238898038469;
                else
                    a = 0.0;
            } else {
                a = atan(vy / vx);
                if (vx < 0.0)
                    a += 3.141592653589793;
            }
            v = sqrt(vlpow(vx, 2) + vlpow(vy, 2));
        } else {
            v = bl_value(gu_ding_dian[i].s92);
            a = bl_value(gu_ding_dian[i].s96);
        }
        len = v / gu_ding_dian[i].d32 * 20.0;
        if (len > 1200.0)
            len = 1200.0;
        p->setPen(pen);
        p->setBrush(brush);
        if (v > 1e-08) {
            p->moveTo(x, y);
            double ex = x + len * cos(a);
            double ey = y - len * sin(a);
            p->lineTo((int)(ex + 0.5), (int)(ey + 0.5));
            p->moveTo((int)ex, (int)ey);
            p->lineTo((int)(ex - 14.0 * cos(a + 0.22)), (int)(ey + 14.0 * sin(a + 0.22)));
            p->moveTo((int)ex, (int)ey);
            p->lineTo((int)(ex - 14.0 * cos(a - 0.22)), (int)(ey + 14.0 * sin(a - 0.22)));
        }
    }
    p->setPen(pen0);
    p->setBrush(brush0);
    if (!s_runPainter)
        p->end();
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
        if (zhu_shi_s[i].i0 == 0)
            break;
        pen.setColor(QColor(zhu_shi_s[i].i24, 0xffffffff));
        font.setPointSize(zhu_shi_s[i].i36);
        s_painter->setPen(pen);
        s_painter->setFont(font);
        int h = s_painter->fontMetrics().height();
        for (unsigned int k = 0; k < zhu_shi_s[i].l48.count(); k++) {
            s_painter->drawText(zhu_shi_s[i].i4, zhu_shi_s[i].i8 + (k + 1) * h, zhu_shi_s[i].l48[k], -1);
        }
        if (adjust_key == 1000 && i == PHY_NO) {
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
            s_painter->setPen(pen);
            s_painter->Rectangle(zhu_shi_s[i].i4 - 2, zhu_shi_s[i].i8 - 2, zhu_shi_s[i].i4 + 2 + zhu_shi_s[i].i12, zhu_shi_s[i].i8 + 2 + zhu_shi_s[i].i16);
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

/* The dotted lines of the measurements that show them (i4): between the
 * two objects of a distance (kind 2), along the two sides of an angle
 * (kind 3). Each end is a moving object (1) or a fixed point (2).
 * (vendor: a line is only solid again for the pen, not on the canvas; an
 * end of neither kind keeps the last measurement's place.) */
void Draw_du_lianxian(int)
{
    VLMPainter* p = s_runPainter;
    if (!p) {
        p = s_painter;
        p->begin(s_dynamicPixmap);
    }
    QPen pen0(p->pen());
    QPen pen(p->pen());
    pen.setWidth(1);
    double x1 = 0.0, y1 = 0.0, x2 = 0.0, y2 = 0.0, x3 = 0.0, y3 = 0.0;
    for (int i = 0; i < 100; i++) {
        if (du_liang[i].i0 == 0)
            break;
        if (du_liang[i].i4 == 0)
            continue;
        switch (du_liang[i].i0) {
        case 2:
            if (du_liang[i].i40 == 1) {
                x1 = s_obj[obj_name_to_index(1, du_liang[i].s76)].d152;
                y1 = s_obj[obj_name_to_index(1, du_liang[i].s76)].d160;
            } else if (du_liang[i].i40 == 2) {
                x1 = gu_ding_dian[obj_name_to_index(2, du_liang[i].s76)].d8;
                y1 = gu_ding_dian[obj_name_to_index(2, du_liang[i].s76)].d16;
            }
            if (du_liang[i].i48 == 1) {
                x2 = s_obj[obj_name_to_index(1, du_liang[i].s80)].d152;
                y2 = s_obj[obj_name_to_index(1, du_liang[i].s80)].d160;
            } else if (du_liang[i].i48 == 2) {
                x2 = gu_ding_dian[obj_name_to_index(2, du_liang[i].s80)].d8;
                y2 = gu_ding_dian[obj_name_to_index(2, du_liang[i].s80)].d16;
            }
            pen.setColor(QColor(du_liang[i].i16, 0xffffffff));
            pen.setStyle(Qt::DotLine);
            p->setPen(pen);
            p->moveTo((int)(SX(x1) + 0.5), (int)(SY(y1) + 0.5));
            p->lineTo((int)(SX(x2) + 0.5), (int)(SY(y2) + 0.5));
            pen.setStyle(Qt::SolidLine);
            break;
        case 3:
            if (du_liang[i].i40 == 1) {
                x1 = s_obj[obj_name_to_index(1, du_liang[i].s76)].d152;
                y1 = s_obj[obj_name_to_index(1, du_liang[i].s76)].d160;
            } else if (du_liang[i].i40 == 2) {
                x1 = gu_ding_dian[obj_name_to_index(2, du_liang[i].s76)].d8;
                y1 = gu_ding_dian[obj_name_to_index(2, du_liang[i].s76)].d16;
            }
            if (du_liang[i].i48 == 1) {
                x2 = s_obj[obj_name_to_index(1, du_liang[i].s80)].d152;
                y2 = s_obj[obj_name_to_index(1, du_liang[i].s80)].d160;
            } else if (du_liang[i].i48 == 2) {
                x2 = gu_ding_dian[obj_name_to_index(2, du_liang[i].s80)].d8;
                y2 = gu_ding_dian[obj_name_to_index(2, du_liang[i].s80)].d16;
            }
            if (du_liang[i].i56 == 1) {
                x3 = s_obj[obj_name_to_index(1, du_liang[i].s84)].d152;
                y3 = s_obj[obj_name_to_index(1, du_liang[i].s84)].d160;
            } else if (du_liang[i].i56 == 2) {
                x3 = gu_ding_dian[obj_name_to_index(2, du_liang[i].s84)].d8;
                y3 = gu_ding_dian[obj_name_to_index(2, du_liang[i].s84)].d16;
            }
            pen.setColor(QColor(du_liang[i].i16, 0xffffffff));
            pen.setStyle(Qt::DotLine);
            p->setPen(pen);
            p->moveTo((int)(SX(x1) + 0.5), (int)(SY(y1) + 0.5));
            p->lineTo((int)(SX(x2) + 0.5), (int)(SY(y2) + 0.5));
            p->moveTo((int)(SX(x2) + 0.5), (int)(SY(y2) + 0.5));
            p->lineTo((int)(SX(x3) + 0.5), (int)(SY(y3) + 0.5));
            pen.setStyle(Qt::SolidLine);
            break;
        }
    }
    p->setPen(pen0);
    if (!s_runPainter)
        p->end();
}

/* @0x5e6450 (44012 B): bring the program variables and the measurements up
 * to date with the model.
 *
 * Variable 0 is the time. A variable with i4 == 3 is an object property,
 * named "<object>.<property>"; i16 is the object's kind (1 a moving
 * object, 2 EE, 3 EA, 5 BA, 6 MMM, 7 ZZ, 12 TH, 13 E_TH, 14 TB, 15 CT,
 * 16 SH, 17 E_SH, 18 GAN, 19 E_GAN, 20 a nail, 21 a pulley). The values
 * are text with 6 significant digits; write_bl_back reads them back.
 * A BA field is a rectangle (|[4]| near 1) or a circle (near 10).
 *
 * Then each measurement (du_liang) is computed: kind 1 (or -1) a quantity
 * of one object (i44: 100 x, y, distance and direction from the origin,
 * 104 the same of the velocity, 108 of the acceleration, 112 of the
 * force), 2 the distance of two objects, 3 the angle at the second of
 * three, in degrees. One with a variable name (s64) sets that variable.
 * tmp_du_liang gets a copy of the table, for write_bl_back to compare.
 *
 * (vendor: the name tables are read one entry past their end when all 20
 * are used; a missing sub_struct prints "error" for some kinds only, and
 * is then used as index -1.) */
void jisuan_du_liang()
{
    QString front, end;
    int i, k, n;
    double x1 = 0, y1 = 0, x2 = 0, y2 = 0, x3 = 0, y3 = 0;
    
    myallbl.b[0].value = QString::number(PHY_t);
    for (i = 0; i < myallbl.num; i++) {
        if (myallbl.b[i].i4 != 3)
            continue;
        front = front_dot_end(0, myallbl.b[i].name);
        end = front_dot_end(1, myallbl.b[i].name);
        switch (myallbl.b[i].i16) {
        case 1:
            for (k = 0; k < 50; k++) {
                if (s_obj[k].i0 == 0)
                    break;
                if (front == s_obj[k].s480) {
                    if (end == "m")
                        myallbl.b[i].value = QString::number(s_obj[k].d264);
                    else if (end == "q")
                        myallbl.b[i].value = QString::number(s_obj[k].d224);
                    else if (end == "k")
                        myallbl.b[i].value = QString::number(s_obj[k].d128);
                    else if (end == "x")
                        myallbl.b[i].value = QString::number(s_obj[k].d152);
                    else if (end == "y")
                        myallbl.b[i].value = QString::number(s_obj[k].d160);
                    else if (end == "vx")
                        myallbl.b[i].value = QString::number(s_obj[k].d168);
                    else if (end == "vy")
                        myallbl.b[i].value = QString::number(s_obj[k].d176);
                    else if (end == "ax")
                        myallbl.b[i].value = QString::number(s_obj[k].d184);
                    else if (end == "ay")
                        myallbl.b[i].value = QString::number(s_obj[k].d192);
                    else if (end == "fx")
                        myallbl.b[i].value = QString::number(s_obj[k].d272);
                    else if (end == "fy")
                        myallbl.b[i].value = QString::number(s_obj[k].d280);
                    else if (end == "enable")
                        myallbl.b[i].value = QString::number(s_obj[k].i116);
                    else if (end == "visible")
                        myallbl.b[i].value = QString::number(s_obj[k].i120);
                }
            }
            break;
        case 2:
            for (k = 0; EE_name[k] != "" && k != 20; k++)
                if (front == EE_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (end == "x")
                        myallbl.b[i].value = QString::number(EE[k][0]);
                    else if (end == "y")
                        myallbl.b[i].value = QString::number(EE[k][1]);
                    else if (end == "q")
                        myallbl.b[i].value = QString::number(EE[k][2]);
                    else if (end == "enable")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i4);
                    else if (end == "visible")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i8);
                }
            break;
        case 3:
            for (k = 0; EA_name[k] != "" && k != 20; k++)
                if (front == EA_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (end == "top")
                        myallbl.b[i].value = QString::number(EA[k][1]);
                    else if (end == "bottom")
                        myallbl.b[i].value = QString::number(EA[k][3]);
                    else if (end == "left")
                        myallbl.b[i].value = QString::number(EA[k][0]);
                    else if (end == "right")
                        myallbl.b[i].value = QString::number(EA[k][2]);
                    else if (end == "e")
                        myallbl.b[i].value = QString::number(EA[k][5]);
                    else if (end == "deg")
                        myallbl.b[i].value = QString::number(EA[k][4] * 57.29577951308232);
                    else if (end == "enable")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i4);
                    else if (end == "visible")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i8);
                }
            break;
        case 5:
            for (k = 0; BA_name[k] != "" && k != 20; k++)
                if (front == BA_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (fabs(fabs(BA[k][4]) - 1) < 0.5) {
                        if (end == "top")
                            myallbl.b[i].value = QString::number(BA[k][1]);
                        else if (end == "bottom")
                            myallbl.b[i].value = QString::number(BA[k][3]);
                        else if (end == "left")
                            myallbl.b[i].value = QString::number(BA[k][0]);
                        else if (end == "right")
                            myallbl.b[i].value = QString::number(BA[k][2]);
                        else if (end == "b")
                            myallbl.b[i].value = QString::number(BA[k][5]);
                        else if (end == "deg")
                            myallbl.b[i].value = QString::number(BA[k][4]);
                        else if (end == "enable")
                            myallbl.b[i].value = QString::number(sub_struct[n]->i4);
                        else if (end == "visible")
                            myallbl.b[i].value = QString::number(sub_struct[n]->i8);
                    } else if (fabs(fabs(BA[k][4]) - 10) < 0.5) {
                        if (end == "x")
                            myallbl.b[i].value = QString::number((BA[k][0] + BA[k][2]) * 0.5);
                        else if (end == "y")
                            myallbl.b[i].value = QString::number((BA[k][1] + BA[k][3]) * 0.5);
                        else if (end == "r")
                            myallbl.b[i].value = QString::number(fabs(BA[k][0] - BA[k][2]) * 0.5);
                        else if (end == "b")
                            myallbl.b[i].value = QString::number(BA[k][5]);
                        else if (end == "deg")
                            myallbl.b[i].value = QString::number(BA[k][4]);
                        else if (end == "enable")
                            myallbl.b[i].value = QString::number(sub_struct[n]->i4);
                        else if (end == "visible")
                            myallbl.b[i].value = QString::number(sub_struct[n]->i8);
                    }
                }
            break;
        case 6:
            for (k = 0; MMM_name[k] != "" && k != 20; k++)
                if (front == MMM_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (end == "x")
                        myallbl.b[i].value = QString::number(MMM[k][0]);
                    else if (end == "y")
                        myallbl.b[i].value = QString::number(MMM[k][1]);
                    else if (end == "m")
                        myallbl.b[i].value = QString::number(MMM[k][2]);
                    else if (end == "enable")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i4);
                    else if (end == "visible")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i8);
                }
            break;
        case 7:
            for (k = 0; ZZ_name[k] != "" && k != 20; k++)
                if (front == ZZ_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (end == "top")
                        myallbl.b[i].value = QString::number(ZZ[k][1]);
                    else if (end == "bottom")
                        myallbl.b[i].value = QString::number(ZZ[k][3]);
                    else if (end == "left")
                        myallbl.b[i].value = QString::number(ZZ[k][0]);
                    else if (end == "right")
                        myallbl.b[i].value = QString::number(ZZ[k][2]);
                    else if (end == "type")
                        myallbl.b[i].value = QString::number(ZZ[k][6]);
                    else if (end == "n")
                        myallbl.b[i].value = QString::number(ZZ[k][4]);
                    else if (end == "k")
                        myallbl.b[i].value = QString::number(ZZ[k][5]);
                    else if (end == "enable")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i4);
                    else if (end == "visible")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i8);
                }
            break;
        case 12:
            for (k = 0; TH_name[k] != "" && k != 20; k++)
                if (front == TH_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (end == "x")
                        myallbl.b[i].value = QString::number(TH[k][0]);
                    else if (end == "y")
                        myallbl.b[i].value = QString::number(TH[k][1]);
                    else if (end == "k")
                        myallbl.b[i].value = QString::number(TH[k][3]);
                    else if (end == "l")
                        myallbl.b[i].value = QString::number(TH[k][2]);
                    else if (end == "type")
                        myallbl.b[i].value = QString::number(TH[k][4]);
                    else if (end == "enable")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i4);
                    else if (end == "visible")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i8);
                }
            break;
        case 13:
            for (k = 0; E_TH_name[k] != "" && k != 20; k++)
                if (front == E_TH_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (end == "k")
                        myallbl.b[i].value = QString::number(E_TH[k][3]);
                    else if (end == "l")
                        myallbl.b[i].value = QString::number(E_TH[k][2]);
                    else if (end == "type")
                        myallbl.b[i].value = QString::number(E_TH[k][4]);
                    else if (end == "enable")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i4);
                    else if (end == "visible")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i8);
                }
            break;
        case 14:
            for (k = 0; TB_name[k] != "" && k != 20; k++)
                if (front == TB_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (end == "x1")
                        myallbl.b[i].value = QString::number(TB[k][5]);
                    else if (end == "y1")
                        myallbl.b[i].value = QString::number(TB[k][6]);
                    else if (end == "x2")
                        myallbl.b[i].value = QString::number(TB[k][7]);
                    else if (end == "y2")
                        myallbl.b[i].value = QString::number(TB[k][8]);
                    else if (end == "u")
                        myallbl.b[i].value = QString::number(TB[k][9]);
                    else if (end == "u0")
                        myallbl.b[i].value = QString::number(TB[k][10]);
                    else if (end == "enable")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i4);
                    else if (end == "visible")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i8);
                }
            break;
        case 15:
            for (k = 0; CT_name[k] != "" && k != 20; k++)
                if (front == CT_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (n == -1)
                        printf("error\n");
                    if (end == "x")
                        myallbl.b[i].value = QString::number(CT[k][0]);
                    else if (end == "y")
                        myallbl.b[i].value = QString::number(CT[k][1]);
                    else if (end == "r")
                        myallbl.b[i].value = QString::number(CT[k][4]);
                    else if (end == "s_deg")
                        myallbl.b[i].value = QString::number(CT[k][2]);
                    else if (end == "e_deg")
                        myallbl.b[i].value = QString::number(CT[k][3]);
                    else if (end == "enable")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i4);
                    else if (end == "visible")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i8);
                }
            break;
        case 16:
            for (k = 0; SH_name[k] != "" && k != 20; k++)
                if (front == SH_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (n == -1)
                        printf("error\n");
                    if (end == "x")
                        myallbl.b[i].value = QString::number(SH[k][0]);
                    else if (end == "y")
                        myallbl.b[i].value = QString::number(SH[k][1]);
                    else if (end == "l")
                        myallbl.b[i].value = QString::number(SH[k][2]);
                    else if (end == "enable")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i4);
                    else if (end == "visible")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i8);
                }
            break;
        case 17:
            for (k = 0; E_SH_name[k] != "" && k != 20; k++)
                if (front == E_SH_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (n == -1)
                        printf("error\n");
                    if (end == "enable")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i4);
                    else if (end == "visible")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i8);
                }
            break;
        case 18:
            for (k = 0; GAN_name[k] != "" && k != 20; k++)
                if (front == GAN_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (end == "x")
                        myallbl.b[i].value = QString::number(GAN[k][0]);
                    else if (end == "y")
                        myallbl.b[i].value = QString::number(GAN[k][1]);
                    else if (end == "l")
                        myallbl.b[i].value = QString::number(GAN[k][2]);
                    else if (end == "enable")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i4);
                    else if (end == "visible")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i8);
                }
            break;
        case 19:
            for (k = 0; E_GAN_name[k] != "" && k != 20; k++)
                if (front == E_GAN_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (end == "enable")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i4);
                    else if (end == "visible")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i8);
                }
            break;
        case 20:
            for (k = 0; ding_zi[k].i0 != 0 && k != 20; k++)
                if (front == ding_zi[k].s24) {
                    n = sub_struct_name_to_index(front);
                    if (n == -1)
                        printf("error\n");
                    if (end == "x")
                        myallbl.b[i].value = QString::number(ding_zi[k].d8);
                    else if (end == "y")
                        myallbl.b[i].value = QString::number(ding_zi[k].d16);
                    else if (end == "enable")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i4);
                    else if (end == "visible")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i8);
                }
            break;
        case 21:
            for (k = 0; hua_lun[k].i0 != 0 && k != 20; k++)
                if (front == hua_lun[k].s28) {
                    n = sub_struct_name_to_index(front);
                    if (n == -1)
                        printf("error\n");
                    if (end == "x")
                        myallbl.b[i].value = QString::number(hua_lun[k].d8);
                    else if (end == "y")
                        myallbl.b[i].value = QString::number(hua_lun[k].d16);
                    else if (end == "enable")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i4);
                    else if (end == "visible")
                        myallbl.b[i].value = QString::number(sub_struct[n]->i8);
                }
            break;
        }
    }
    for (i = 0; i < 100; i++) {
        if (du_liang[i].i0 == 0)
            break;
        switch (du_liang[i].i0) {
        case -1:
        case 1:
            if (du_liang[i].i40 == 1) {
                n = obj_name_to_index(1, du_liang[i].s76);
                switch (du_liang[i].i44) {
                case 100:
                    du_liang[i].s72 = QString::number(s_obj[n].d152);
                    du_liang[i].d32 = s_obj[n].d152;
                    break;
                case 101:
                    du_liang[i].s72 = QString::number(s_obj[n].d160);
                    du_liang[i].d32 = s_obj[n].d160;
                    break;
                case 102:
                    du_liang[i].d32 = sqrt(vlpow(s_obj[n].d152, 2) + vlpow(s_obj[n].d160, 2));
                    du_liang[i].s72 = QString::number(du_liang[i].d32);
                    break;
                case 103:
                    du_liang[i].d32 = xy_to_rad(s_obj[n].d152, s_obj[n].d160) * 57.29577951308232;
                    du_liang[i].s72 = QString::number(du_liang[i].d32);
                    break;
                case 104:
                    du_liang[i].s72 = QString::number(s_obj[n].d168);
                    du_liang[i].d32 = s_obj[n].d168;
                    break;
                case 105:
                    du_liang[i].s72 = QString::number(s_obj[n].d176);
                    du_liang[i].d32 = s_obj[n].d176;
                    break;
                case 106:
                    du_liang[i].d32 = sqrt(vlpow(s_obj[n].d168, 2) + vlpow(s_obj[n].d176, 2));
                    du_liang[i].s72 = QString::number(du_liang[i].d32);
                    break;
                case 107:
                    du_liang[i].d32 = xy_to_rad(s_obj[n].d168, s_obj[n].d176) * 57.29577951308232;
                    du_liang[i].s72 = QString::number(du_liang[i].d32);
                    break;
                case 108:
                    du_liang[i].s72 = QString::number(s_obj[n].d184);
                    du_liang[i].d32 = s_obj[n].d184;
                    break;
                case 109:
                    du_liang[i].s72 = QString::number(s_obj[n].d192);
                    du_liang[i].d32 = s_obj[n].d192;
                    break;
                case 110:
                    du_liang[i].d32 = sqrt(vlpow(s_obj[n].d184, 2) + vlpow(s_obj[n].d192, 2));
                    du_liang[i].s72 = QString::number(du_liang[i].d32);
                    break;
                case 111:
                    du_liang[i].d32 = xy_to_rad(s_obj[n].d184, s_obj[n].d192) * 57.29577951308232;
                    du_liang[i].s72 = QString::number(du_liang[i].d32);
                    break;
                case 112:
                    du_liang[i].s72 = QString::number(s_obj[n].d272);
                    du_liang[i].d32 = s_obj[n].d272;
                    break;
                case 113:
                    du_liang[i].s72 = QString::number(s_obj[n].d280);
                    du_liang[i].d32 = s_obj[n].d280;
                    break;
                case 114:
                    du_liang[i].d32 = sqrt(vlpow(s_obj[n].d272, 2) + vlpow(s_obj[n].d280, 2));
                    du_liang[i].s72 = QString::number(du_liang[i].d32);
                    break;
                case 115:
                    du_liang[i].d32 = xy_to_rad(s_obj[n].d272, s_obj[n].d280) * 57.29577951308232;
                    du_liang[i].s72 = QString::number(du_liang[i].d32);
                    break;
                }
            } else if (du_liang[i].i40 == 2) {
                n = obj_name_to_index(2, du_liang[i].s76);
                switch (du_liang[i].i44) {
                case 100:
                    du_liang[i].s72 = QString::number(gu_ding_dian[n].d8);
                    du_liang[i].d32 = gu_ding_dian[n].d8;
                    break;
                case 101:
                    du_liang[i].s72 = QString::number(gu_ding_dian[n].d16);
                    du_liang[i].d32 = gu_ding_dian[n].d16;
                    break;
                }
            }
            break;
        case 2:
            if (du_liang[i].i40 == 1) {
                n = obj_name_to_index(1, du_liang[i].s76);
                x1 = s_obj[n].d152;
                y1 = s_obj[n].d160;
            } else if (du_liang[i].i40 == 2) {
                n = obj_name_to_index(2, du_liang[i].s76);
                x1 = gu_ding_dian[n].d8;
                y1 = gu_ding_dian[n].d16;
            }
            if (du_liang[i].i48 == 1) {
                n = obj_name_to_index(1, du_liang[i].s80);
                x2 = s_obj[n].d152;
                y2 = s_obj[n].d160;
            } else if (du_liang[i].i48 == 2) {
                n = obj_name_to_index(2, du_liang[i].s80);
                x2 = gu_ding_dian[n].d8;
                y2 = gu_ding_dian[n].d16;
            }
            du_liang[i].d32 = sqrt(vlpow(x2 - x1, 2) + vlpow(y2 - y1, 2));
            du_liang[i].s72 = QString::number(du_liang[i].d32);
            break;
        case 3: {
            if (du_liang[i].i40 == 1) {
                n = obj_name_to_index(1, du_liang[i].s76);
                x1 = s_obj[n].d152;
                y1 = s_obj[n].d160;
            } else if (du_liang[i].i40 == 2) {
                n = obj_name_to_index(2, du_liang[i].s76);
                x1 = gu_ding_dian[n].d8;
                y1 = gu_ding_dian[n].d16;
            }
            if (du_liang[i].i48 == 1) {
                n = obj_name_to_index(1, du_liang[i].s80);
                x2 = s_obj[n].d152;
                y2 = s_obj[n].d160;
            } else if (du_liang[i].i48 == 2) {
                n = obj_name_to_index(2, du_liang[i].s80);
                x2 = gu_ding_dian[n].d8;
                y2 = gu_ding_dian[n].d16;
            }
            if (du_liang[i].i56 == 1) {
                n = obj_name_to_index(1, du_liang[i].s84);
                x3 = s_obj[n].d152;
                y3 = s_obj[n].d160;
            } else if (du_liang[i].i56 == 2) {
                n = obj_name_to_index(2, du_liang[i].s84);
                x3 = gu_ding_dian[n].d8;
                y3 = gu_ding_dian[n].d16;
            }
            double a = xy_to_rad(x2 - x1, y2 - y1);
            double b = xy_to_rad(x2 - x3, y2 - y3);
            double c;
            if (fabs(a - b) <= 3.141592653589793)
                c = fabs(a - b);
            else if (a < b)
                c = fabs(a - b + 6.283185307179586);
            else
                c = fabs(b - a + 6.283185307179586);
            c = c * 57.29577951308232;
            du_liang[i].d32 = c;
            du_liang[i].s72 = QString::number(c);
            break;
        }
        }
        if (du_liang[i].s64 != "") {
            k = myallbl.nametoindex(du_liang[i].s64);
            if (k != -1) {
                myallbl.b[k].value = du_liang[i].s72;
                if (du_liang[i].i0 == 1)
                    myallbl.b[k].i4 = 1;
                else if (du_liang[i].i0 == 2 || du_liang[i].i0 == 3)
                    myallbl.b[k].i4 = 2;
                myallbl.b[k].i8 = 0;
                if (du_liang[i].i0 == 1)
                    myallbl.b[k].i12 = 0;
                else if (du_liang[i].i0 == 2)
                    myallbl.b[k].i12 = 3;
                else if (du_liang[i].i0 == 3)
                    myallbl.b[k].i12 = 1;
            }
        }
    }
    for (i = 0; i < 100; i++)
        tmp_du_liang[i] = du_liang[i];
}

/* A property of an object (or a fixed point) set from a variable or a
 * number: "<kind>,<name>,<property>,<variable>", as in text_obj_bl.
 * Before the first step the start value is set too. -1: not possible.
 * Nobody calls it. */
int write_obj_bl(QString s)
{
    qDebug("[%s:%d]%s", "vlmdraw.cpp", 631, "write_obj_bl");
    QString kind, name, prop, var;
    QCString cs = QTextCodec::codecForName("GBK")->fromUnicode(s);
    char a[100];
    char b[100];
    char c[100];
    char d[100];
    char src[400];
    unsigned int i;
    int j, k, n;
    double v;

    strcpy(src, cs.data());
    i = 0;
    n = 0;
    for (j = 0; i < s.length(); i++, j++) {
        if (src[i] == ',') {
            n++;
            i++;
            a[j] = 0;
            break;
        }
        if (src[i] == '\xa3' && src[i + 1] == '\xac') {
            n++;
            i += 2;
            a[j] = 0;
            break;
        }
        a[j] = src[i];
    }
    for (j = 0; i < s.length(); i++, j++) {
        if (src[i] == ',') {
            n++;
            i++;
            b[j] = 0;
            break;
        }
        if (src[i] == '\xa3' && src[i + 1] == '\xac') {
            n++;
            i += 2;
            b[j] = 0;
            break;
        }
        b[j] = src[i];
    }
    for (j = 0; i < s.length(); i++, j++) {
        if (src[i] == ',') {
            n++;
            i++;
            c[j] = 0;
            break;
        }
        if (src[i] == '\xa3' && src[i + 1] == '\xac') {
            n++;
            i += 2;
            c[j] = 0;
            break;
        }
        c[j] = src[i];
    }
    for (j = 0; i < s.length(); i++, j++)
        d[j] = src[i];
    d[j] = 0;
    if (n != 3)
        return -1;
    kind = a;
    name = b;
    prop = c;
    var = d;
    if (myallbl.nametoindex(var) != -1) {
        try {
            v = myallbl.b[myallbl.nametoindex(var)].value.toDouble();
        } catch (...) {
            return -1;
        }
    } else {
        try {
            v = var.toDouble();
        } catch (...) {
            return -1;
        }
    }
    if (kind == "\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3") {           /* 运动对象 */
        k = obj_name_to_index(1, name);
        if (k == -1)
            return -1;
        if (prop == "x") {
            s_obj[k].d152 = v;
            if (PHY_t == 0 && start_key == 0)
                s_obj[k].d232 = v;
        } else if (prop == "y") {
            s_obj[k].d160 = v;
            if (PHY_t == 0 && start_key == 0)
                s_obj[k].d240 = v;
        } else if (prop == "r") {
            double rad = xy_to_rad(s_obj[k].d152, s_obj[k].d160);
            double y = sin(rad);
            double x = cos(rad);
            s_obj[k].d152 = v * x;
            s_obj[k].d160 = v * y;
            if (PHY_t == 0 && start_key == 0) {
                s_obj[k].d232 = v * x;
                s_obj[k].d240 = v * y;
            }
        } else if (prop == "deg") {
            double r = sqrt(vlpow(s_obj[k].d152, 2) + vlpow(s_obj[k].d160, 2));
            v = v * 0.017453292519943295;
            s_obj[k].d152 = r * cos(v);
            s_obj[k].d160 = r * sin(v);
            if (PHY_t == 0 && start_key == 0) {
                s_obj[k].d232 = s_obj[k].d152;
                s_obj[k].d240 = s_obj[k].d160;
            }
        } else if (prop == "vx") {
            s_obj[k].d168 = v;
            if (PHY_t == 0 && start_key == 0)
                s_obj[k].d248 = v;
        } else if (prop == "vy") {
            s_obj[k].d176 = v;
            if (PHY_t == 0 && start_key == 0)
                s_obj[k].d256 = v;
        } else if (prop == "|v|") {
            double rad = xy_to_rad(s_obj[k].d168, s_obj[k].d176);
            double y = sin(rad);
            double x = cos(rad);
            s_obj[k].d168 = v * x;
            s_obj[k].d176 = v * y;
            if (PHY_t == 0 && start_key == 0) {
                s_obj[k].d248 = v * x;
                s_obj[k].d256 = v * y;
            }
        } else if (prop == "v_deg") {
            double r = sqrt(vlpow(s_obj[k].d168, 2) + vlpow(s_obj[k].d176, 2));
            v = v * 0.017453292519943295;
            s_obj[k].d168 = r * cos(v);
            s_obj[k].d176 = r * sin(v);
            if (PHY_t == 0 && start_key == 0) {
                s_obj[k].d248 = s_obj[k].d168;
                s_obj[k].d256 = s_obj[k].d176;
            }
        } else if (prop == "fx")
            s_obj[k].d272 = v;
        else if (prop == "fy")
            s_obj[k].d280 = v;
        else if (prop == "|f|") {
            double rad = xy_to_rad(s_obj[k].d272, s_obj[k].d280);
            s_obj[k].d272 = v * cos(rad);
            s_obj[k].d280 = v * sin(rad);
        } else if (prop == "f_deg") {
            double r = sqrt(vlpow(s_obj[k].d272, 2) + vlpow(s_obj[k].d280, 2));
            v = v * 0.017453292519943295;
            s_obj[k].d272 = r * cos(v);
            s_obj[k].d280 = r * sin(v);
        }
    } else if (kind == "\xb8\xa8\xd6\xfa\xb5\xe3") {              /* 辅助点 */
        k = obj_name_to_index(2, name);
        if (k == -1)
            return -1;
        if (prop == "x")
            gu_ding_dian[k].d8 = v;
        else if (prop == "y")
            gu_ding_dian[k].d16 = v;
    }
    return 0;
}

/* The other way: the property into the variable (6 digits). Nobody calls
 * it. */
int read_obj_bl(QString s)
{
    qDebug("[%s:%d]%s", "vlmdraw.cpp", 869, "read_obj_bl");
    QString kind, name, prop, var;
    QCString cs = QTextCodec::codecForName("GBK")->fromUnicode(s);
    char a[100];
    char b[100];
    char c[100];
    char d[100];
    char src[400];
    unsigned int i;
    int j, k, n;
    int m;
    double v;

    strcpy(src, cs.data());
    i = 0;
    n = 0;
    for (j = 0; i < s.length(); i++, j++) {
        if (src[i] == ',') {
            n++;
            i++;
            a[j] = 0;
            break;
        }
        if (src[i] == '\xa3' && src[i + 1] == '\xac') {
            n++;
            i += 2;
            a[j] = 0;
            break;
        }
        a[j] = src[i];
    }
    for (j = 0; i < s.length(); i++, j++) {
        if (src[i] == ',') {
            n++;
            i++;
            b[j] = 0;
            break;
        }
        if (src[i] == '\xa3' && src[i + 1] == '\xac') {
            n++;
            i += 2;
            b[j] = 0;
            break;
        }
        b[j] = src[i];
    }
    for (j = 0; i < s.length(); i++, j++) {
        if (src[i] == ',') {
            n++;
            i++;
            c[j] = 0;
            break;
        }
        if (src[i] == '\xa3' && src[i + 1] == '\xac') {
            n++;
            i += 2;
            c[j] = 0;
            break;
        }
        c[j] = src[i];
    }
    for (j = 0; i < s.length(); i++, j++)
        d[j] = src[i];
    d[j] = 0;
    if (n != 3)
        return -1;
    kind = a;
    name = b;
    prop = c;
    var = d;
    m = myallbl.nametoindex(var);
    if (m == -1)
        return -1;
    if (kind == "\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3") {           /* 运动对象 */
        k = obj_name_to_index(1, name);
        if (k == -1)
            return -1;
        if (prop == "x") {
            myallbl.b[m].value = QString::number(s_obj[k].d152, 'g', 6);
            if (PHY_t == 0 && start_key == 0)
                myallbl.b[m].value = QString::number(s_obj[k].d232, 'g', 6);
        } else if (prop == "y") {
            myallbl.b[m].value = QString::number(s_obj[k].d160, 'g', 6);
            if (PHY_t == 0 && start_key == 0)
                myallbl.b[m].value = QString::number(s_obj[k].d240, 'g', 6);
        } else if (prop == "r") {
            v = sqrt(vlpow(s_obj[k].d152, 2) + vlpow(s_obj[k].d160, 2));
            if (PHY_t == 0 && start_key == 0)
                v = sqrt(vlpow(s_obj[k].d232, 2) + vlpow(s_obj[k].d240, 2));
            myallbl.b[m].value = QString::number(v, 'g', 6);
        } else if (prop == "deg") {
            v = xy_to_rad(s_obj[k].d152, s_obj[k].d160);
            if (PHY_t == 0 && start_key == 0)
                v = xy_to_rad(s_obj[k].d232, s_obj[k].d240);
            myallbl.b[m].value = QString::number(v * 57.29577951308232, 'g', 6);
        } else if (prop == "vx") {
            myallbl.b[m].value = QString::number(s_obj[k].d168, 'g', 6);
            if (PHY_t == 0 && start_key == 0)
                myallbl.b[m].value = QString::number(s_obj[k].d248, 'g', 6);
        } else if (prop == "vy") {
            myallbl.b[m].value = QString::number(s_obj[k].d176, 'g', 6);
            if (PHY_t == 0 && start_key == 0)
                myallbl.b[m].value = QString::number(s_obj[k].d256, 'g', 6);
        } else if (prop == "|v|") {
            v = sqrt(vlpow(s_obj[k].d168, 2) + vlpow(s_obj[k].d176, 2));
            if (PHY_t == 0 && start_key == 0)
                v = sqrt(vlpow(s_obj[k].d248, 2) + vlpow(s_obj[k].d256, 2));
            myallbl.b[m].value = QString::number(v, 'g', 6);
        } else if (prop == "v_deg") {
            v = xy_to_rad(s_obj[k].d168, s_obj[k].d176);
            if (PHY_t == 0 && start_key == 0)
                v = xy_to_rad(s_obj[k].d248, s_obj[k].d256);
            myallbl.b[m].value = QString::number(v * 57.29577951308232, 'g', 6);
        } else if (prop == "ax")
            myallbl.b[m].value = QString::number(s_obj[k].d184, 'g', 6);
        else if (prop == "ay")
            myallbl.b[m].value = QString::number(s_obj[k].d192, 'g', 6);
        else if (prop == "|a|") {
            v = sqrt(vlpow(s_obj[k].d184, 2) + vlpow(s_obj[k].d192, 2));
            myallbl.b[m].value = QString::number(v, 'g', 6);
        } else if (prop == "a_deg") {
            v = xy_to_rad(s_obj[k].d184, s_obj[k].d192);
            myallbl.b[m].value = QString::number(v * 57.29577951308232, 'g', 6);
        } else if (prop == "fx")
            myallbl.b[m].value = QString::number(s_obj[k].d272, 'g', 6);
        else if (prop == "fy")
            myallbl.b[m].value = QString::number(s_obj[k].d280, 'g', 6);
        else if (prop == "|f|") {
            v = sqrt(vlpow(s_obj[k].d272, 2) + vlpow(s_obj[k].d280, 2));
            myallbl.b[m].value = QString::number(v, 'g', 6);
        } else if (prop == "f_deg") {
            v = xy_to_rad(s_obj[k].d272, s_obj[k].d280);
            myallbl.b[m].value = QString::number(v * 57.29577951308232, 'g', 6);
        }
    } else if (kind == "\xb8\xa8\xd6\xfa\xb5\xe3") {              /* 辅助点 */
        k = obj_name_to_index(2, name);
        if (k == -1)
            return -1;
        if (prop == "x")
            myallbl.b[m].value = QString::number(gu_ding_dian[k].d8, 'g', 6);
        else if (prop == "y")
            myallbl.b[m].value = QString::number(gu_ding_dian[k].d16, 'g', 6);
    }
    return 0;
}

/* @0x5f475c (4684 B): the value of an object property named by a text
 * "<kind>,<name>,<property>" (',' or the full-width '，'): kind 运动对象
 * or 辅助点. Before the first step the start position and velocity are
 * used. The value is rounded to text_out_bit digits; anything unknown is
 * 0. (vendor: the text is cut in its GBK bytes, but the length compared
 * with is the QString's, so the tail of a Chinese name is lost.) */
#ifdef NOAH_HOST_PORT
/* The Chinese kinds are compared as Unicode: a QString made of the GBK bytes
 * equals neither the name of an object nor, for libqte, the bytes. */
#define GBK_KIND(s) QTextCodec::codecForName("GBK")->toUnicode(s)
static bool s_textObj;          /* did the last text name an object's property? */
#else
#define GBK_KIND(s) s
#endif

double text_obj_bl(QString s)
{
#ifdef NOAH_HOST_PORT
    s_textObj = false;
    s.replace(QRegExp(QString(QChar(0xff0c))), ",");
    QStringList parts = QStringList::split(QChar(','), s, true);
    if (parts.count() != 3)
        return 0;
    QString kind = parts[0].stripWhiteSpace();
    QString name = parts[1].stripWhiteSpace();
    QString prop = parts[2].stripWhiteSpace();
    int k;
    double v;
#else
    QString kind, name, prop;
    QCString cs = QTextCodec::codecForName("GBK")->fromUnicode(s);
    char num[50];
    char a[100];
    char b[100];
    char c[100];
    char src[400];
    unsigned int i;
    int j, k, n;
    double v;

    strcpy(src, cs.data());
    i = 0;
    n = 0;
    for (j = 0; i < s.length(); i++, j++) {
        if (src[i] == ',') {
            i++;
            n++;
            a[j] = 0;
            break;
        }
        if (src[i] == '\xa3' && src[i + 1] == '\xac') {
            i += 2;
            n++;
            a[j] = 0;
            break;
        }
        a[j] = src[i];
    }
    for (j = 0; i < s.length(); i++, j++) {
        if (src[i] == ',') {
            i++;
            n++;
            b[j] = 0;
            break;
        }
        if (src[i] == '\xa3' && src[i + 1] == '\xac') {
            i += 2;
            n++;
            b[j] = 0;
            break;
        }
        b[j] = src[i];
    }
    for (j = 0; i < s.length(); i++, j++) {
        c[j] = src[i];
    }
    c[j] = 0;
    if (n != 2)
        return 0;
    kind = a;
    name = b;
    prop = c;
#endif
    v = 0;
    if (kind == GBK_KIND("\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3")) {           /* 运动对象 */
        k = obj_name_to_index(1, name);
        if (k == -1)
            return 0;
        if (prop == "x") {
            v = s_obj[k].d152;
            if (PHY_t == 0 && start_key == 0)
                v = s_obj[k].d232;
        } else if (prop == "y") {
            v = s_obj[k].d160;
            if (PHY_t == 0 && start_key == 0)
                v = s_obj[k].d240;
        } else if (prop == "r") {
            v = sqrt(vlpow(s_obj[k].d152, 2) + vlpow(s_obj[k].d160, 2));
            if (PHY_t == 0 && start_key == 0)
                v = sqrt(vlpow(s_obj[k].d232, 2) + vlpow(s_obj[k].d240, 2));
        } else if (prop == "deg") {
            v = xy_to_rad(s_obj[k].d152, s_obj[k].d160);
            if (PHY_t == 0 && start_key == 0)
                v = xy_to_rad(s_obj[k].d232, s_obj[k].d240);
            v = v * 57.29577951308232;
        } else if (prop == "vx") {
            v = s_obj[k].d168;
            if (PHY_t == 0 && start_key == 0)
                v = s_obj[k].d248;
        } else if (prop == "vy") {
            v = s_obj[k].d176;
            if (PHY_t == 0 && start_key == 0)
                v = s_obj[k].d256;
        } else if (prop == "|v|") {
            v = sqrt(vlpow(s_obj[k].d168, 2) + vlpow(s_obj[k].d176, 2));
            if (PHY_t == 0 && start_key == 0)
                v = sqrt(vlpow(s_obj[k].d248, 2) + vlpow(s_obj[k].d256, 2));
        } else if (prop == "v_deg") {
            v = xy_to_rad(s_obj[k].d168, s_obj[k].d176);
            if (PHY_t == 0 && start_key == 0)
                v = xy_to_rad(s_obj[k].d248, s_obj[k].d256);
            v = v * 57.29577951308232;
        } else if (prop == "ax")
            v = s_obj[k].d184;
        else if (prop == "ay")
            v = s_obj[k].d192;
        else if (prop == "|a|")
            v = sqrt(vlpow(s_obj[k].d184, 2) + vlpow(s_obj[k].d192, 2));
        else if (prop == "a_deg")
            v = xy_to_rad(s_obj[k].d184, s_obj[k].d192) * 57.29577951308232;
        else if (prop == "fx")
            v = s_obj[k].d272;
        else if (prop == "fy")
            v = s_obj[k].d280;
        else if (prop == "|f|")
            v = sqrt(vlpow(s_obj[k].d272, 2) + vlpow(s_obj[k].d280, 2));
        else if (prop == "f_deg")
            v = xy_to_rad(s_obj[k].d272, s_obj[k].d280) * 57.29577951308232;
        else
            return 0;
    } else if (kind == GBK_KIND("\xb8\xa8\xd6\xfa\xb5\xe3")) {              /* 辅助点 */
        k = obj_name_to_index(2, name);
        if (k == -1)
            return 0;
        if (prop == "x")
            v = gu_ding_dian[k].d8;
        else if (prop == "y")
            v = gu_ding_dian[k].d16;
        else
            return 0;
    }
#ifdef NOAH_HOST_PORT
    s_textObj = true;
    return v;
#else
    QString t;
    gcvt(v, abs(text_out_bit), num);
    t = num;
    return t.toDouble();
#endif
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
#ifdef NOAH_HOST_PORT
/* The host's: references with an unknown name stay as they are and do not keep
 * the others from being replaced; {运动对象,name,property} works; any length. */
QString str_bl_to_str(QString s)
{
    QString r;
    int from = 0;
    for (;;) {
        int a = s.find('{', from);
        int b = a < 0 ? -1 : s.find('}', a);
        if (b < 0)
            return r + s.mid(from);
        QString name = s.mid(a + 1, b - a - 1);
        int k = myallbl.nametoindex(name);
        r += s.mid(from, a - from);
        from = b + 1;
        bool known = k != -1;
        double v;
        if (known) {
            v = myallbl.b[k].value.toDouble();
        } else {
            v = text_obj_bl(name);
            known = s_textObj;
        }
        if (!known) {
            r += "{" + name + "}";
        } else if (text_out_bit == 0) {
            r += k != -1 ? myallbl.b[k].value : QString::number(v, 'g', 6);
        } else {
            char num[400];
            if (text_out_bit > 0)
                gcvt(v, text_out_bit, num);
            else
                xiaoshu_bit(v, text_out_bit, num);
            r += num;
        }
    }
}
#else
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
    for (; i < 1000 && src[i] != 0; i++) {
        if (src[i] != '{')
            continue;
        for (j = i + 1; j < 1000 && src[j] != 0; j++) {
            if (src[j] == '}') {
                for (m = i + 1; m < j; m++)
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
                for (k = 0; m < 1000 && num[k] != 0; k++, m++)
                    out[m] = num[k];
                for (k = j + 1; m < 1000; k++, m++) {
                    out[m] = src[k];
                    if (src[k] == 0)
                        break;
                }
                strcpy(src, out);
                i = -1;
                break;
            }
        }
    }
    name = QTextCodec::codecForName("GBK")->toUnicode(src);
    return name;
}
#endif

/* The fixed points: a small disc each, the line from its last place while
 * the experiment runs (i52), and its text (s100, with the variables in it
 * replaced). adjust_key 51. (vendor: the text is also copied to a
 * 1000-byte GBK buffer that nothing reads, unchecked.) */
void Draw_gu_ding_dian()
{
    QString t;
    QString unused;
    char buf[1000];
    VLMPainter* p = s_runPainter;
    if (!p) {
        p = s_painter;
        p->begin(s_dynamicPixmap);
    }
    QPen pen0(p->pen());
    QPen pen(p->pen());
    QBrush brush0(p->brush());
    QBrush brush(p->brush());
    for (int i = 0; i < 100; i++) {
        if (gu_ding_dian[i].i0 == 0)
            break;
        int y = (int)(SY(gu_ding_dian[i].d16) + 0.5);
        int x = (int)(SX(gu_ding_dian[i].d8) + 0.5);
        int oldx = gu_ding_dian[i].i24;
        int oldy = gu_ding_dian[i].i28;
        gu_ding_dian[i].i24 = x;
        gu_ding_dian[i].i28 = y;
        pen.setColor(QColor(0x969696, 0xffffffff));
        brush.setColor(QColor(gu_ding_dian[i].i40, 0xffffffff));
        brush.setStyle(Qt::SolidPattern);
        p->setPen(pen);
        p->setBrush(brush);
        p->Ellipse(x - 4, y - 4, x + 4, y + 4);
        brush.setStyle(Qt::NoBrush);
        if (gu_ding_dian[i].i52 == 1 && start_key == 1) {
            pen.setWidth(draw_width);
            pen.setColor(QColor(gu_ding_dian[i].i40, 0xffffffff));
            p->setPen(pen);
            p->setBrush(brush);
            p->moveTo(oldx, oldy);
            p->lineTo(x, y);
        }
        if (adjust_key == 51 && i == PHY_NO) {
            pen.setColor(QColor(gn_FocusColor, 0xffffffff));
            p->setPen(pen);
            p->setBrush(brush);
            p->Ellipse(x - 4, y - 4, x + 4, y + 4);
        }
        if (gu_ding_dian[i].s100 == "")
            continue;
        pen.setColor(QColor(gu_ding_dian[i].i64, 0xffffffff));
        QFont font0(p->font());
        QFont font(p->font());
        font.setPointSize(gu_ding_dian[i].i76);
        p->setFont(font);
        QCString s = QTextCodec::codecForName("GBK")->fromUnicode(gu_ding_dian[i].s100);
#ifndef NOAH_HOST_PORT
        strcpy(buf, s);
#endif
        t = str_bl_to_str(gu_ding_dian[i].s100);
        if (t != "") {
            int w = p->fontMetrics().width(t, -1);
            gu_ding_dian[i].i56 = w;
            p->setPen(pen);
            p->setBrush(brush);
            p->drawText(x + 4, y + 4, t, -1);
        }
        p->setFont(font0);
    }
    p->setPen(pen0);
    p->setBrush(brush0);
    if (!s_runPainter)
        p->end();
}

/* The notes (zhu_shi; at most 100, to the first of kind 0): each
 * non-empty text, with its variables filled in, at its position in its
 * size and colour; kind 2 framed with a shadow. The note being adjusted
 * (adjust_key 62) gets a focus frame. The text width is kept in i8. */
void Draw_zhu_shi(int)
{
    QString t;
    QString unused;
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
        if (zhu_shi[i].i40 == 0)
            break;
        if (zhu_shi[i].s44 == "")
            continue;
        font.setPointSize(zhu_shi[i].i32);
        p->setFont(font);
        pen.setColor(QColor(zhu_shi[i].i20, 0xffffffff));
        p->setPen(pen);
        p->setBrush(brush);
        t = str_bl_to_str(zhu_shi[i].s44);
        int x = zhu_shi[i].i0;
        int y = zhu_shi[i].i4;
        int w = p->fontMetrics().width(t, -1);
        int h = p->fontMetrics().height();
        zhu_shi[i].i8 = w;
        if (zhu_shi[i].i40 == 2) {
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

/* @0x5f8a8c (21392 B): the other direction: write the program variables
 * back into the model after a program ran. Every object property variable
 * (see jisuan_du_liang) is stored, changed or not, so each step also
 * rounds the objects' state to the 6 digits of the text. While the
 * experiment is not running, a position or velocity also becomes the
 * start value. A mass is kept away from 0. Moving a conveyor (TB)
 * recomputes its line.
 *
 * Then each measurement of kind 1 with a variable takes the variable's
 * value; when that changed (compared as text with tmp_du_liang) the
 * measured quantity is set: a distance keeps the direction and a
 * direction the length. Accelerations are not written.
 *
 * (vendor: a circular BA's x, y and r look the other property up by
 * name; when it has no such variable, index -1 is read.) */
void write_bl_back()
{
    QString s1, s2;
    QString front, end;
    char buf[50];
    int i, k, n;
    double v;
    
    for (i = 0; i < myallbl.num; i++) {
        if (myallbl.b[i].i4 != 3)
            continue;
        front = front_dot_end(0, myallbl.b[i].name);
        end = front_dot_end(1, myallbl.b[i].name);
        switch (myallbl.b[i].i16) {
        case 1:
            for (k = 0; k < 50; k++) {
                if (s_obj[k].i0 == 0)
                    break;
                if (front == s_obj[k].s480) {
                    if (end == "m") {
                        v = myallbl.b[i].value.toDouble();
                        s_obj[k].d264 = v;
                        if (fabs(v) < 1e-08) {
                            if (v > 0)
                                s_obj[k].d264 = 1e-08;
                            else if (v < 0)
                                s_obj[k].d264 = -1e-08;
                        }
                    }
                    else if (end == "q")
                        s_obj[k].d224 = myallbl.b[i].value.toDouble();
                    else if (end == "k")
                        s_obj[k].d128 = myallbl.b[i].value.toDouble();
                    else if (end == "x") {
                        v = myallbl.b[i].value.toDouble();
                        s_obj[k].d152 = v;
                        if (start_key == 0)
                            s_obj[k].d232 = v;
                    }
                    else if (end == "y") {
                        v = myallbl.b[i].value.toDouble();
                        s_obj[k].d160 = v;
                        if (start_key == 0)
                            s_obj[k].d240 = v;
                    }
                    else if (end == "vx") {
                        v = myallbl.b[i].value.toDouble();
                        s_obj[k].d168 = v;
                        if (start_key == 0)
                            s_obj[k].d248 = v;
                    }
                    else if (end == "vy") {
                        v = myallbl.b[i].value.toDouble();
                        s_obj[k].d176 = v;
                        if (start_key == 0)
                            s_obj[k].d256 = v;
                    }
                    else if (end == "ax")
                        s_obj[k].d184 = myallbl.b[i].value.toDouble();
                    else if (end == "ay")
                        s_obj[k].d192 = myallbl.b[i].value.toDouble();
                    else if (end == "fx")
                        s_obj[k].d272 = myallbl.b[i].value.toDouble();
                    else if (end == "fy")
                        s_obj[k].d280 = myallbl.b[i].value.toDouble();
                    else if (end == "enable")
                        s_obj[k].i116 = myallbl.b[i].value.toInt();
                    else if (end == "visible")
                        s_obj[k].i120 = myallbl.b[i].value.toInt();
                }
            }
            break;
        case 2:
            for (k = 0; EE_name[k] != "" && k != 20; k++)
                if (front == EE_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (end == "x")
                        EE[k][0] = myallbl.b[i].value.toDouble();
                    else if (end == "y")
                        EE[k][1] = myallbl.b[i].value.toDouble();
                    else if (end == "q")
                        EE[k][2] = myallbl.b[i].value.toDouble();
                    else if (end == "enable")
                        sub_struct[n]->i4 = myallbl.b[i].value.toInt();
                    else if (end == "visible")
                        sub_struct[n]->i8 = myallbl.b[i].value.toInt();
                }
            break;
        case 3:
            for (k = 0; EA_name[k] != "" && k != 20; k++)
                if (front == EA_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (end == "top")
                        EA[k][1] = myallbl.b[i].value.toDouble();
                    else if (end == "bottom")
                        EA[k][3] = myallbl.b[i].value.toDouble();
                    else if (end == "left")
                        EA[k][0] = myallbl.b[i].value.toDouble();
                    else if (end == "right")
                        EA[k][2] = myallbl.b[i].value.toDouble();
                    else if (end == "e")
                        EA[k][5] = myallbl.b[i].value.toDouble();
                    else if (end == "deg")
                        EA[k][4] = myallbl.b[i].value.toDouble() * 0.017453292519943295;
                    else if (end == "enable")
                        sub_struct[n]->i4 = myallbl.b[i].value.toInt();
                    else if (end == "visible")
                        sub_struct[n]->i8 = myallbl.b[i].value.toInt();
                }
            break;
        case 5:
            for (k = 0; BA_name[k] != "" && k != 20; k++)
                if (front == BA_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (fabs(fabs(BA[k][4]) - 1) < 0.5) {
                        if (end == "top")
                            BA[k][1] = myallbl.b[i].value.toDouble();
                        else if (end == "bottom")
                            BA[k][3] = myallbl.b[i].value.toDouble();
                        else if (end == "left")
                            BA[k][0] = myallbl.b[i].value.toDouble();
                        else if (end == "right")
                            BA[k][2] = myallbl.b[i].value.toDouble();
                        else if (end == "b")
                            BA[k][5] = myallbl.b[i].value.toDouble();
                        else if (end == "deg")
                            BA[k][4] = myallbl.b[i].value.toDouble();
                        else if (end == "enable")
                            sub_struct[n]->i4 = myallbl.b[i].value.toInt();
                        else if (end == "visible")
                            sub_struct[n]->i8 = myallbl.b[i].value.toInt();
                    } else if (fabs(fabs(BA[k][4]) - 10) < 0.5) {
                        if (end == "x") {
                            BA[k][0] = myallbl.b[i].value.toDouble()
                                       - myallbl.b[myallbl.nametoindex(front + ".r")].value.toDouble();
                            BA[k][2] = myallbl.b[i].value.toDouble()
                                       + myallbl.b[myallbl.nametoindex(front + ".r")].value.toDouble();
                        }
                        else if (end == "y") {
                            BA[k][1] = myallbl.b[i].value.toDouble()
                                       - myallbl.b[myallbl.nametoindex(front + ".r")].value.toDouble();
                            BA[k][3] = myallbl.b[i].value.toDouble()
                                       + myallbl.b[myallbl.nametoindex(front + ".r")].value.toDouble();
                        }
                        else if (end == "r") {
                            BA[k][0] = myallbl.b[myallbl.nametoindex(front + ".x")].value.toDouble()
                                       - myallbl.b[i].value.toDouble();
                            BA[k][2] = myallbl.b[myallbl.nametoindex(front + ".x")].value.toDouble()
                                       + myallbl.b[i].value.toDouble();
                            BA[k][1] = myallbl.b[myallbl.nametoindex(front + ".y")].value.toDouble()
                                       - myallbl.b[i].value.toDouble();
                            BA[k][3] = myallbl.b[myallbl.nametoindex(front + ".y")].value.toDouble()
                                       + myallbl.b[i].value.toDouble();
                        }
                        else if (end == "b")
                            BA[k][5] = myallbl.b[i].value.toDouble();
                        else if (end == "deg")
                            BA[k][4] = myallbl.b[i].value.toDouble();
                        else if (end == "enable")
                            sub_struct[n]->i4 = myallbl.b[i].value.toInt();
                        else if (end == "visible")
                            sub_struct[n]->i8 = myallbl.b[i].value.toInt();
                    }
                }
            break;
        case 6:
            for (k = 0; MMM_name[k] != "" && k != 20; k++)
                if (front == MMM_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (end == "x")
                        MMM[k][0] = myallbl.b[i].value.toDouble();
                    else if (end == "y")
                        MMM[k][1] = myallbl.b[i].value.toDouble();
                    else if (end == "m")
                        MMM[k][2] = myallbl.b[i].value.toDouble();
                    else if (end == "enable")
                        sub_struct[n]->i4 = myallbl.b[i].value.toInt();
                    else if (end == "visible")
                        sub_struct[n]->i8 = myallbl.b[i].value.toInt();
                }
            break;
        case 7:
            for (k = 0; ZZ_name[k] != "" && k != 20; k++)
                if (front == ZZ_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (end == "top")
                        ZZ[k][1] = myallbl.b[i].value.toDouble();
                    else if (end == "bottom")
                        ZZ[k][3] = myallbl.b[i].value.toDouble();
                    else if (end == "left")
                        ZZ[k][0] = myallbl.b[i].value.toDouble();
                    else if (end == "right")
                        ZZ[k][2] = myallbl.b[i].value.toDouble();
                    else if (end == "type")
                        ZZ[k][6] = myallbl.b[i].value.toInt();
                    else if (end == "n")
                        ZZ[k][4] = myallbl.b[i].value.toDouble();
                    else if (end == "k")
                        ZZ[k][5] = myallbl.b[i].value.toDouble();
                    else if (end == "enable")
                        sub_struct[n]->i4 = myallbl.b[i].value.toInt();
                    else if (end == "visible")
                        sub_struct[n]->i8 = myallbl.b[i].value.toInt();
                }
            break;
        case 12:
            for (k = 0; TH_name[k] != "" && k != 20; k++)
                if (front == TH_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (end == "x")
                        TH[k][0] = myallbl.b[i].value.toDouble();
                    else if (end == "y")
                        TH[k][1] = myallbl.b[i].value.toDouble();
                    else if (end == "k")
                        TH[k][3] = myallbl.b[i].value.toDouble();
                    else if (end == "l")
                        TH[k][2] = myallbl.b[i].value.toDouble();
                    else if (end == "type")
                        TH[k][4] = myallbl.b[i].value.toInt();
                    else if (end == "enable")
                        sub_struct[n]->i4 = myallbl.b[i].value.toInt();
                    else if (end == "visible")
                        sub_struct[n]->i8 = myallbl.b[i].value.toInt();
                }
            break;
        case 13:
            for (k = 0; E_TH_name[k] != "" && k != 20; k++)
                if (front == E_TH_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (end == "k")
                        E_TH[k][3] = myallbl.b[i].value.toDouble();
                    else if (end == "l")
                        E_TH[k][2] = myallbl.b[i].value.toDouble();
                    else if (end == "type")
                        E_TH[k][4] = myallbl.b[i].value.toInt();
                    else if (end == "enable")
                        sub_struct[n]->i4 = myallbl.b[i].value.toInt();
                    else if (end == "visible")
                        sub_struct[n]->i8 = myallbl.b[i].value.toInt();
                }
            break;
        case 14:
            for (k = 0; TB_name[k] != "" && k != 20; k++)
                if (front == TB_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (end == "x1") {
                        TB[k][5] = myallbl.b[i].value.toDouble();
                        ji_suan_abc(k);
                    }
                    else if (end == "y1") {
                        TB[k][6] = myallbl.b[i].value.toDouble();
                        ji_suan_abc(k);
                    }
                    else if (end == "x2") {
                        TB[k][7] = myallbl.b[i].value.toDouble();
                        ji_suan_abc(k);
                    }
                    else if (end == "y2") {
                        TB[k][8] = myallbl.b[i].value.toDouble();
                        ji_suan_abc(k);
                    }
                    else if (end == "u")
                        TB[k][9] = myallbl.b[i].value.toDouble();
                    else if (end == "u0")
                        TB[k][10] = myallbl.b[i].value.toDouble();
                    else if (end == "enable")
                        sub_struct[n]->i4 = myallbl.b[i].value.toInt();
                    else if (end == "visible")
                        sub_struct[n]->i8 = myallbl.b[i].value.toInt();
                }
            break;
        case 15:
            for (k = 0; CT_name[k] != "" && k != 20; k++)
                if (front == CT_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (end == "x")
                        CT[k][0] = myallbl.b[i].value.toDouble();
                    else if (end == "y")
                        CT[k][1] = myallbl.b[i].value.toDouble();
                    else if (end == "r")
                        CT[k][4] = myallbl.b[i].value.toDouble();
                    else if (end == "s_deg")
                        CT[k][2] = myallbl.b[i].value.toDouble();
                    else if (end == "e_deg")
                        CT[k][3] = myallbl.b[i].value.toDouble();
                    else if (end == "enable")
                        sub_struct[n]->i4 = myallbl.b[i].value.toInt();
                    else if (end == "visible")
                        sub_struct[n]->i8 = myallbl.b[i].value.toInt();
                }
            break;
        case 16:
            for (k = 0; SH_name[k] != "" && k != 20; k++)
                if (front == SH_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (end == "x")
                        SH[k][0] = myallbl.b[i].value.toDouble();
                    else if (end == "y")
                        SH[k][1] = myallbl.b[i].value.toDouble();
                    else if (end == "l")
                        SH[k][2] = myallbl.b[i].value.toDouble();
                    else if (end == "enable")
                        sub_struct[n]->i4 = myallbl.b[i].value.toInt();
                    else if (end == "visible")
                        sub_struct[n]->i8 = myallbl.b[i].value.toInt();
                }
            break;
        case 17:
            for (k = 0; E_SH_name[k] != "" && k != 20; k++)
                if (front == E_SH_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (end == "enable")
                        sub_struct[n]->i4 = myallbl.b[i].value.toInt();
                    else if (end == "visible")
                        sub_struct[n]->i8 = myallbl.b[i].value.toInt();
                }
            break;
        case 18:
            for (k = 0; GAN_name[k] != "" && k != 20; k++)
                if (front == GAN_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (end == "x")
                        GAN[k][0] = myallbl.b[i].value.toDouble();
                    else if (end == "y")
                        GAN[k][1] = myallbl.b[i].value.toDouble();
                    else if (end == "l")
                        GAN[k][2] = myallbl.b[i].value.toDouble();
                    else if (end == "enable")
                        sub_struct[n]->i4 = myallbl.b[i].value.toInt();
                    else if (end == "visible")
                        sub_struct[n]->i8 = myallbl.b[i].value.toInt();
                }
            break;
        case 19:
            for (k = 0; E_GAN_name[k] != "" && k != 20; k++)
                if (front == E_GAN_name[k]) {
                    n = sub_struct_name_to_index(front);
                    if (end == "enable")
                        sub_struct[n]->i4 = myallbl.b[i].value.toInt();
                    else if (end == "visible")
                        sub_struct[n]->i8 = myallbl.b[i].value.toInt();
                }
            break;
        case 20:
            for (k = 0; ding_zi[k].i0 != 0 && k != 20; k++)
                if (front == ding_zi[k].s24) {
                    n = sub_struct_name_to_index(front);
                    if (n == -1)
                        printf("error\n");
                    if (end == "x")
                        ding_zi[k].d8 = myallbl.b[i].value.toDouble();
                    else if (end == "y")
                        ding_zi[k].d16 = myallbl.b[i].value.toDouble();
                    else if (end == "enable")
                        sub_struct[n]->i4 = myallbl.b[i].value.toInt();
                    else if (end == "visible")
                        sub_struct[n]->i8 = myallbl.b[i].value.toInt();
                }
            break;
        case 21:
            for (k = 0; hua_lun[k].i0 != 0 && k != 20; k++)
                if (front == hua_lun[k].s28) {
                    n = sub_struct_name_to_index(front);
                    if (n == -1)
                        printf("error\n");
                    if (end == "x")
                        hua_lun[k].d8 = myallbl.b[i].value.toDouble();
                    else if (end == "y")
                        hua_lun[k].d16 = myallbl.b[i].value.toDouble();
                    else if (end == "enable")
                        sub_struct[n]->i4 = myallbl.b[i].value.toInt();
                    else if (end == "visible")
                        sub_struct[n]->i8 = myallbl.b[i].value.toInt();
                }
            break;
        }
    }
    for (i = 0; i < 100; i++) {
        if (du_liang[i].i0 == 0)
            break;
        if (fabs((double)du_liang[i].i0) != 1)
            continue;
        if (du_liang[i].s64 != "") {
            k = myallbl.nametoindex(du_liang[i].s64);
            n = obj_name_to_index(du_liang[i].i40, du_liang[i].s76);
            if (k != -1) {
                du_liang[i].s72 = myallbl.b[k].value;
                du_liang[i].d32 = du_liang[i].s72.toDouble();
            }
            gcvt(du_liang[i].d32, abs(text_out_bit), buf);
            s1 = buf;
            gcvt(tmp_du_liang[i].d32, abs(text_out_bit), buf);
            s2 = buf;
            if (k != -1 && n != -1 && s1 != s2) {
                double r, c, s;
                if (du_liang[i].i40 == 1) {
                    switch (du_liang[i].i44) {
                    case 100:
                        s_obj[n].d152 = du_liang[i].d32;
                        if (PHY_t == 0 && start_key == 0)
                            s_obj[n].d232 = du_liang[i].d32;
                        break;
                    case 101:
                        s_obj[n].d160 = du_liang[i].d32;
                        if (PHY_t == 0 && start_key == 0)
                            s_obj[n].d240 = du_liang[i].d32;
                        break;
                    case 102:
                        r = xy_to_rad(s_obj[n].d152, s_obj[n].d160);
                        c = du_liang[i].d32 * cos(r);
                        s_obj[n].d152 = c;
                        s = du_liang[i].d32 * sin(r);
                        s_obj[n].d160 = s;
                        if (PHY_t == 0 && start_key == 0) {
                            s_obj[n].d232 = c;
                            s_obj[n].d240 = s;
                        }
                        break;
                    case 103:
                        r = sqrt(vlpow(s_obj[n].d152, 2) + vlpow(s_obj[n].d160, 2));
                        c = cos(du_liang[i].d32 * 0.017453292519943295) * r;
                        s_obj[n].d152 = c;
                        s = sin(du_liang[i].d32 * 0.017453292519943295) * r;
                        s_obj[n].d160 = s;
                        if (PHY_t == 0 && start_key == 0) {
                            s_obj[n].d232 = c;
                            s_obj[n].d240 = s;
                        }
                        break;
                    case 104:
                        s_obj[n].d168 = du_liang[i].d32;
                        if (PHY_t == 0 && start_key == 0)
                            s_obj[n].d248 = du_liang[i].d32;
                        break;
                    case 105:
                        s_obj[n].d176 = du_liang[i].d32;
                        if (PHY_t == 0 && start_key == 0)
                            s_obj[n].d256 = du_liang[i].d32;
                        break;
                    case 106:
                        r = xy_to_rad(s_obj[n].d168, s_obj[n].d176);
                        c = du_liang[i].d32 * cos(r);
                        s_obj[n].d168 = c;
                        s = du_liang[i].d32 * sin(r);
                        s_obj[n].d176 = s;
                        if (PHY_t == 0 && start_key == 0) {
                            s_obj[n].d248 = c;
                            s_obj[n].d256 = s;
                        }
                        break;
                    case 107:
                        r = sqrt(vlpow(s_obj[n].d168, 2) + vlpow(s_obj[n].d176, 2));
                        c = cos(du_liang[i].d32 * 0.017453292519943295) * r;
                        s_obj[n].d168 = c;
                        s = sin(du_liang[i].d32 * 0.017453292519943295) * r;
                        s_obj[n].d176 = s;
                        if (PHY_t == 0 && start_key == 0) {
                            s_obj[n].d248 = c;
                            s_obj[n].d256 = s;
                        }
                        break;
                    case 112:
                        s_obj[n].d272 = du_liang[i].d32;
                        break;
                    case 113:
                        s_obj[n].d280 = du_liang[i].d32;
                        break;
                    case 114:
                        r = xy_to_rad(s_obj[n].d272, s_obj[n].d280);
                        c = du_liang[i].d32 * cos(r);
                        s_obj[n].d272 = c;
                        s = du_liang[i].d32 * sin(r);
                        s_obj[n].d280 = s;
                        break;
                    case 115:
                        r = sqrt(vlpow(s_obj[n].d272, 2) + vlpow(s_obj[n].d280, 2));
                        c = cos(du_liang[i].d32 * 0.017453292519943295) * r;
                        s_obj[n].d272 = c;
                        s = sin(du_liang[i].d32 * 0.017453292519943295) * r;
                        s_obj[n].d280 = s;
                        break;
                    }
                } else if (du_liang[i].i40 == 2) {
                    if (du_liang[i].i44 == 100)
                        gu_ding_dian[n].d8 = du_liang[i].d32;
                    else if (du_liang[i].i44 == 101)
                        gu_ding_dian[n].d16 = du_liang[i].d32;
                }
            }
        }
    }
}

/* The measurements' values, after their labels (s68); the text's size is
 * kept in i20 and i24. */
void Draw_du_liang(int)
{
    QString t;
    char buf[30];
    VLMPainter* p = s_runPainter;
    if (!p) {
        p = s_painter;
        p->begin(s_dynamicPixmap);
    }
    QPen pen0(p->pen());
    QPen pen(p->pen());
    QBrush brush0(p->brush());
    QBrush brush(p->brush());
    brush.setStyle(Qt::NoBrush);
    QFont font(p->font());
    font.setPointSize(12);
    p->setFont(font);
    for (int i = 0; i < 100; i++) {
        if (du_liang[i].i0 == 0)
            break;
        if (du_liang[i].i0 == -1)
            continue;
        pen.setColor(QColor(du_liang[i].i16, 0xffffffff));
        gcvt(du_liang[i].d32, abs(text_out_bit), buf);
        t = buf;
        int w = p->fontMetrics().width(du_liang[i].s68 + t, -1);
        int h = p->fontMetrics().height();
        du_liang[i].i20 = w;
        du_liang[i].i24 = h;
        p->setPen(pen);
        p->setBrush(brush);
        p->drawText(du_liang[i].i8, du_liang[i].i12 + du_liang[i].i24, du_liang[i].s68 + t, -1);
    }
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

QImage* VLMDraw::redrawDynamic()
{
    if (s_dynamicPixmap) {
        delete s_dynamicPixmap;
        s_dynamicPixmap = 0;
    }
    s_dynamicPixmap = new QPixmap(320, 214, -1, QPixmap::DefaultOptim);
    drawDynamicObj();
    return dynamicObjImg();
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

/* A redraw while something is being dragged: as Draw_obj, put the blocks
 * back on their board or slope; let the kernel do one step from the
 * start values (its accelerations are taken over only when an experiment
 * runs); then draw what changed and all the moving objects.
 * (vendor: adjust_key -1 redraws every static kind but the text boxes.) */
void justing_draw()
{
    int i;
    double r, y;

    for (i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if (s_obj[i].i0 == 2)
            continue;
        s_obj[i].d152 = s_obj[i].d232;
        s_obj[i].d160 = s_obj[i].d240;
        s_obj[i].i348 = (int)(SX(s_obj[i].d232) + 0.5);
        s_obj[i].i352 = (int)(SY(s_obj[i].d240) + 0.5);
    }
    for (i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if (s_obj[i].i0 != 2)
            continue;
        if (s_obj[s_obj[i].i72].i0 == 3) {
            s_obj[i].d240 = s_obj[s_obj[i].i72].d240 + s_obj[s_obj[i].i72].d16 / 2 + s_obj[i].d16 / 2;
            if (adjust_key == 1 && s_obj[i].i72 == PHY_NO) {
                s_obj[i].d232 = s_obj[s_obj[i].i72].d232 + s_obj[i].d96;
            } else {
                s_obj[i].d96 = s_obj[i].d232 - s_obj[s_obj[i].i72].d232;
            }
            if (s_obj[i].d232 < s_obj[s_obj[i].i72].d232 - s_obj[s_obj[i].i72].d8 / 2) {
                s_obj[i].d232 = s_obj[s_obj[i].i72].d232 + s_obj[i].d8 / 50 - s_obj[s_obj[i].i72].d8 / 2;
            }
            if (s_obj[i].d232 > s_obj[s_obj[i].i72].d232 + s_obj[s_obj[i].i72].d8 / 2) {
                s_obj[i].d232 = s_obj[s_obj[i].i72].d232 - s_obj[i].d8 / 50 + s_obj[s_obj[i].i72].d8 / 2;
            }
            s_obj[i].d152 = s_obj[i].d232;
            s_obj[i].d160 = s_obj[i].d240;
            s_obj[i].i348 = (int)(SX(s_obj[i].d232) + 0.5);
            s_obj[i].i352 = (int)(SY(s_obj[i].d240) + 0.5);
        } else if (s_obj[s_obj[i].i72].i0 == 4) {
            if (adjust_key == 1 && PHY_NO == s_obj[i].i72) {
                s_obj[i].d232 = s_obj[s_obj[i].i72].d232 + s_obj[i].d96;
                s_obj[i].d240 = s_obj[s_obj[i].i72].d240 + s_obj[i].d104;
            } else {
                s_obj[i].d96 = s_obj[i].d232 - s_obj[s_obj[i].i72].d232;
            }
            if (s_obj[i].i76 == 0) {
                r = sin(s_obj[i].d56 * 0.017453292519943295);
                if (r * (s_obj[i].d16 * 0.5) + s_obj[i].d232 < s_obj[s_obj[i].i72].d232 + (s_obj[s_obj[i].i72].d8 + s_obj[s_obj[i].i72].d8) / -3.0) {
                    s_obj[i].d232 = (s_obj[s_obj[i].i72].d8 + s_obj[s_obj[i].i72].d8) / -3.0 + (s_obj[s_obj[i].i72].d232 + (s_obj[i].d8 / 100.0 + r * (s_obj[i].d16 * -0.5)));
                }
                if (s_obj[s_obj[i].i72].d232 + s_obj[s_obj[i].i72].d8 / 3.0 < r * (s_obj[i].d16 * 0.5) + s_obj[i].d232) {
                    s_obj[i].d232 = s_obj[s_obj[i].i72].d8 / 3.0 + (s_obj[s_obj[i].i72].d232 + (s_obj[i].d8 / -100.0 + r * (s_obj[i].d16 * -0.5)));
                }
            } else if (s_obj[i].i76 == 1) {
                r = sin(s_obj[i].d64 * 0.017453292519943295);
                if (r * (s_obj[i].d16 * -0.5) + s_obj[i].d232 < s_obj[s_obj[i].i72].d232 + s_obj[s_obj[i].i72].d8 / -3.0) {
                    s_obj[i].d232 = s_obj[s_obj[i].i72].d8 / -3.0 + (s_obj[s_obj[i].i72].d232 + (s_obj[i].d8 / 100.0 + r * (s_obj[i].d16 * 0.5)));
                }
                if (s_obj[s_obj[i].i72].d232 + (s_obj[s_obj[i].i72].d8 + s_obj[s_obj[i].i72].d8) / 3.0 < r * (s_obj[i].d16 * -0.5) + s_obj[i].d232) {
                    s_obj[i].d232 = (s_obj[s_obj[i].i72].d8 + s_obj[s_obj[i].i72].d8) / 3.0 + (s_obj[s_obj[i].i72].d232 + (s_obj[i].d8 / -100.0 + r * (s_obj[i].d16 * 0.5)));
                }
            }
            y = s_obj[s_obj[i].i72].d240 - s_obj[s_obj[i].i72].d16 / 3;
            if (s_obj[i].i76 == 0) {
                r = s_obj[i].d56 * 0.017453292519943295;
                s_obj[i].d240 = y + (s_obj[i].d232 - (s_obj[s_obj[i].i72].d232 - s_obj[s_obj[i].i72].d8 * 2 / 3)) * vltan(r) + s_obj[i].d16 / 2 / cos(r);
            } else if (s_obj[i].i76 == 1) {
                r = s_obj[i].d64 * 0.017453292519943295;
                s_obj[i].d240 = y + (s_obj[s_obj[i].i72].d232 + s_obj[s_obj[i].i72].d8 * 2 / 3 - s_obj[i].d232) * vltan(r) + s_obj[i].d16 / 2 / cos(r);
            }
            s_obj[i].d152 = s_obj[i].d232;
            s_obj[i].d104 = s_obj[i].d240 - s_obj[s_obj[i].i72].d240;
            s_obj[i].d160 = s_obj[i].d240;
            s_obj[i].i348 = (int)(SX(s_obj[i].d232) + 0.5);
            s_obj[i].i352 = (int)(SY(s_obj[i].d240) + 0.5);
        }
    }

    for (i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        s_obj[i].d216 = s_obj[i].d264;
        s_obj[i].d152 = s_obj[i].d232;
        s_obj[i].d160 = s_obj[i].d240;
        s_obj[i].d296 = s_obj[i].d232;
        s_obj[i].d304 = s_obj[i].d240;
        if (s_obj[i].i0 == 2 && s_obj[s_obj[i].i72].i0 == 4) {
            if (s_obj[s_obj[i].i72].i76 == 0) {
                s_obj[i].d176 = s_obj[i].d248 * vltan(s_obj[s_obj[i].i72].d56 * 0.017453292519943295);
                s_obj[i].d168 = s_obj[s_obj[i].i72].d248 + s_obj[i].d248;
            } else if (s_obj[s_obj[i].i72].i76 == 1) {
                s_obj[i].d176 = -s_obj[i].d248 * vltan(s_obj[s_obj[i].i72].d64 * 0.017453292519943295);
                s_obj[i].d168 = s_obj[s_obj[i].i72].d248 + s_obj[i].d248;
            }
        } else {
            s_obj[i].d168 = s_obj[i].d248;
            s_obj[i].d176 = s_obj[i].d256;
        }
        s_obj[i].d312 = s_obj[i].d168;
        s_obj[i].d320 = s_obj[i].d176;
        s_obj[i].d184 = 0.0;
        s_obj[i].d192 = 0.0;
        s_obj[i].d328 = 0.0;
        s_obj[i].d336 = 0.0;
        s_obj[i].i348 = (int)(SX(s_obj[i].d232) + 0.5);
        s_obj[i].i352 = (int)(SY(s_obj[i].d240) + 0.5);
        s_obj[i].i356 = (int)(s_obj[i].d288 / ENLARGE + 0.5);
        if (s_obj[i].i356 < 3)
            s_obj[i].i356 = 3;
    }
    set_sh_e_sh();
    kernel();
    for (i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        s_obj[i].d216 = s_obj[i].d264;
        s_obj[i].d152 = s_obj[i].d232;
        s_obj[i].d160 = s_obj[i].d240;
        s_obj[i].d296 = s_obj[i].d232;
        s_obj[i].d304 = s_obj[i].d240;
        if (start_key == 1) {
            s_obj[i].d184 = (s_obj[i].d168 - s_obj[i].d248) / S_movin;
            s_obj[i].d192 = (s_obj[i].d176 - s_obj[i].d256) / S_movin;
        }
        s_obj[i].d168 = s_obj[i].d248;
        s_obj[i].d176 = s_obj[i].d256;
        s_obj[i].i348 = (int)(SX(s_obj[i].d232) + 0.5);
        s_obj[i].i352 = (int)(SY(s_obj[i].d240) + 0.5);
    }
    jisuan_du_liang();
    runcx(0);
    write_bl_back();
    for (i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        s_obj[i].i348 = (int)(SX(s_obj[i].d232) + 0.5);
        s_obj[i].i352 = (int)(SY(s_obj[i].d240) + 0.5);
    }

    if (adjust_key == 1000)
        Draw_zhu_shi_s();
    if (adjust_key == 20 || adjust_key == -1)
        Draw_ding_zi();
    if (adjust_key == 21 || adjust_key == -1)
        Draw_hua_lun();
    if (adjust_key == 7 || adjust_key == -1)
        Draw_Z();
    if (adjust_key == 6 || adjust_key == -1)
        Draw_M();
    if (adjust_key == 2 || adjust_key == -1)
        Draw_E();
    if (adjust_key == 3 || adjust_key == -1)
        Draw_EA();
    if (adjust_key == 5 || adjust_key == -1)
        Draw_BA();
    if (adjust_key == 14 || adjust_key == -1)
        Draw_TB();
    if (adjust_key == 15 || adjust_key == -1)
        Draw_CT();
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
    Draw_obj();
    Draw_obj_v(0);
}

QImage* VLMDraw::redrawAll()
{
    initCanvas();
    justing_draw();
    mergeImage();
    return &m_image;
}

/* The strobe images: an object with c412 leaves its picture, as it is
 * now, on the static pixmap (or on the painter pd) every d416 seconds;
 * d424 is the next time. With it go the vectors and the texts the object
 * asks for (c432..c459), and its state is added to the data list
 * (g_strFlashData), whether it asks for that or not.
 * (vendor: in the data list only the first number of a line has its
 * digits' sign removed; two ordinates of the arrows use i352, not y.) */
void draw_flash(VLMPainter* pd)
{
    QString t, s;
    char buf[50];
    VLMPainter* p;
    int j, x = 0, y = 0;
    double fx, fy, f, ang, len;
    if (pd == 0) {
        p = s_painter;
        p->begin(s_staticPixmap);
    } else {
        p = pd;
    }
    QPen pen0(p->pen());
    QPen pen(p->pen());
    QBrush brush0(p->brush());
    QBrush brush(p->brush());
    for (int i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if (s_obj[i].c412 != 1)
            continue;
        if (!(PHY_t == 0.0
              || fabs(PHY_t - s_obj[i].d424) < pass_p * S_movin - S_movin * 0.001))
            continue;
        if (PHY_t != 0.0)
            s_obj[i].d424 = PHY_t + s_obj[i].d416;
        if (start_key == 0) {
            x = (int)(SX(s_obj[i].d232) + 0.5);
            y = (int)(SY(s_obj[i].d240) + 0.5);
        } else if (start_key == 1) {
            x = (int)(SX(s_obj[i].d152) + 0.5);
            y = (int)(SY(s_obj[i].d160) + 0.5);
        }
        double vx = s_obj[i].d168;
        double vy = s_obj[i].d176;
        double ax = s_obj[i].d184;
        double ay = s_obj[i].d192;
        double v = sqrt(vlpow(vx, 2) + vlpow(vy, 2));
        double a = sqrt(vlpow(ax, 2) + vlpow(ay, 2));
        double vang = direction(vx, vy);
        double aang = direction(ax, ay);
        if (x > -200 && x < 2000 && y > -200 && y < 2000)
            p->drawImage(x - bitmap_flash[i].width() / 2, y - bitmap_flash[i].height() / 2,
                         bitmap_flash[i], 0, 0, -1, -1);
        if (s_obj[i].c443 == 1 || s_obj[i].c444 == 1 || s_obj[i].c445 == 1) {
            pen.setColor(QColor(vector_v_color, 0xffffffff));
            p->setPen(pen);
            VECTOR_LEN(v, vector_v_bili, 1600.0);
            if (v > 1e-80 && (x > -10 && x < 1600) && (y > -10 && y < 1200)) {
                double sn = sin(vang);
                double cs = cos(vang);
                if (s_obj[i].c443 == 1) {
                    p->moveTo(x, y);
                    p->lineTo((int)(x + len * cs + 0.5), (int)(y - len * sn + 0.5));
                    p->moveTo((int)(x + len * cs), (int)(y - len * sn));
                    p->lineTo((int)(x + len * cs - 14.0 * cos(vang + 0.22)),
                              (int)(y - len * sn + 14.0 * sin(vang + 0.22)));
#ifdef NOAH_HOST_PORT
                    p->moveTo((int)(x + len * cs), (int)(y - len * sn));
#else
                    p->moveTo((int)(x + len * cs), (int)(s_obj[i].i352 - len * sn));
#endif
                    p->lineTo((int)(x + len * cs - 14.0 * cos(vang - 0.22)),
                              (int)(y - len * sn + 14.0 * sin(vang - 0.22)));
                }
                if (s_obj[i].c444 == 1) {
                    VECTOR_X;
                }
                if (s_obj[i].c445 == 1) {
                    VECTOR_Y;
                }
            }
        }
        if (s_obj[i].c446 == 1 || s_obj[i].c447 == 1 || s_obj[i].c448 == 1) {
            pen.setColor(QColor(vector_a_color, 0xffffffff));
            p->setPen(pen);
            VECTOR_LEN(a, vector_a_bili, 1600.0);
            if (a > 1e-80 && (x > -10 && x < 1600) && (y > -10 && y < 1200)) {
                double sn = sin(aang);
                double cs = cos(aang);
                if (s_obj[i].c446 == 1) {
                    p->moveTo(x, y);
#ifdef NOAH_HOST_PORT
                    p->lineTo((int)(x + len * cs + 0.5), (int)(y - len * sn + 0.5));
#else
                    p->lineTo((int)(x + len * cs + 0.5), (int)(s_obj[i].i352 - len * sn + 0.5));
#endif
                    p->moveTo((int)(x + len * cs), (int)(y - len * sn));
                    p->lineTo((int)(x + len * cs - 14.0 * cos(aang + 0.22)),
                              (int)(y - len * sn + 14.0 * sin(aang + 0.22)));
                    p->moveTo((int)(x + len * cs), (int)(y - len * sn));
                    p->lineTo((int)(x + len * cs - 14.0 * cos(aang - 0.22)),
                              (int)(y - len * sn + 14.0 * sin(aang - 0.22)));
                }
                if (s_obj[i].c447 == 1) {
                    VECTOR_X;
                }
                if (s_obj[i].c448 == 1) {
                    VECTOR_Y;
                }
            }
        }

        g_strFlashData += s_obj[i].s480;
        g_strFlashData += '\n';
        gcvt(PHY_t, abs(text_out_bit), buf);
        t = buf;
        s = "T = " + t;
        g_strFlashData += s;
        g_strFlashData += '\n';
        gcvt(s_obj[i].d152, abs(text_out_bit), buf);
        t = buf;
        s = "x = " + t;
#ifdef NOAH_HOST_PORT
        gcvt(s_obj[i].d160, abs(text_out_bit), buf);
#else
        gcvt(s_obj[i].d160, text_out_bit, buf);
#endif
        t = buf;
        s = s + "   y = " + t;
        g_strFlashData += s;
        g_strFlashData += '\n';
        gcvt(vx, abs(text_out_bit), buf);
        t = buf;
        s = "vx = " + t;
#ifdef NOAH_HOST_PORT
        gcvt(vy, abs(text_out_bit), buf);
#else
        gcvt(vy, text_out_bit, buf);
#endif
        t = buf;
        s = s + "   vy = " + t;
        g_strFlashData += s;
        g_strFlashData += '\n';
        gcvt(ax, abs(text_out_bit), buf);
        t = buf;
        s = "ax = " + t;
#ifdef NOAH_HOST_PORT
        gcvt(ay, abs(text_out_bit), buf);
#else
        gcvt(ay, text_out_bit, buf);
#endif
        t = buf;
        s = s + "   ay = " + t;
        g_strFlashData += s;
        g_strFlashData += "\n\n";

        QFont font(p->font());
        font.setPointSize(12);
        pen.setColor(QColor(s_obj[i].i360, 0xffffffff));
        brush.setStyle(Qt::NoBrush);
        p->setPen(pen);
        p->setBrush(brush);
        p->setFont(font);
        int dy = -10;
        if (s_obj[i].c432 == 1) {
            gcvt(PHY_t, abs(text_out_bit), buf);
            t = buf;
            s = "T = " + t;
            p->drawText(x + 15, y + 10, s, -1);
            dy = 5;
        }
        if (s_obj[i].c433 == 1 || s_obj[i].c434 == 1) {
            t = "";
            s = "";
            if (s_obj[i].c433 == 1) {
                gcvt(s_obj[i].d152, abs(text_out_bit), buf);
                t = buf;
                s = "x = " + t;
            }
            if (s_obj[i].c434 == 1) {
                gcvt(s_obj[i].d160, abs(text_out_bit), buf);
                t = buf;
                s = s + "   y = " + t;
            }
            p->drawText(x + 15, y - dy, s, -1);
            dy += 15;
        }
        if (s_obj[i].c436 == 1 || s_obj[i].c437 == 1) {
            t = "";
            s = "";
            if (s_obj[i].c436 == 1) {
                gcvt(vx, abs(text_out_bit), buf);
                t = buf;
                s = "vx = " + t;
            }
            if (s_obj[i].c437 == 1) {
                gcvt(vy, abs(text_out_bit), buf);
                t = buf;
                s = s + "   vy = " + t;
            }
            p->drawText(x + 15, y - dy, s, -1);
            dy += 15;
        }
        if (s_obj[i].c435 == 1 || s_obj[i].c438 == 1) {
            t = "";
            s = "";
            if (s_obj[i].c435 == 1) {
                gcvt(v, abs(text_out_bit), buf);
                t = buf;
                s = "|v| = " + t;
            }
            if (s_obj[i].c438 == 1) {
#ifdef NOAH_HOST_PORT
                gcvt(vang * 57.29577951308232, abs(text_out_bit), buf);
#else
                gcvt(vang * 57.29577951308232, text_out_bit, buf);
#endif
                t = buf;
                s = s + QTextCodec::codecForName("GBK")->toUnicode("   v_\xa6\xc8 = ") + t
                    + QTextCodec::codecForName("GBK")->toUnicode("\xa1\xe3");
            }
            p->drawText(x + 15, y - dy, s, -1);
            dy += 15;
        }
        if (s_obj[i].c440 == 1 || s_obj[i].c441 == 1) {
            t = "";
            s = "";
            if (s_obj[i].c440 == 1) {
                gcvt(ax, abs(text_out_bit), buf);
                t = buf;
                s = "ax = " + t;
            }
            if (s_obj[i].c441 == 1) {
#ifdef NOAH_HOST_PORT
                gcvt(ay, abs(text_out_bit), buf);
#else
                gcvt(ay, text_out_bit, buf);
#endif
                t = buf;
                s = s + "   ay = " + t;
            }
            p->drawText(x + 15, y - dy, s, -1);
            dy += 15;
        }
        if (s_obj[i].c439 == 1 || s_obj[i].c442 == 1) {
            t = "";
            s = "";
            if (s_obj[i].c439 == 1) {
                gcvt(a, abs(text_out_bit), buf);
                t = buf;
                s = "|a| = " + t;
            }
            if (s_obj[i].c442 == 1) {
#ifdef NOAH_HOST_PORT
                gcvt(aang * 57.29577951308232, abs(text_out_bit), buf);
#else
                gcvt(aang * 57.29577951308232, text_out_bit, buf);
#endif
                t = buf;
                s = s + QTextCodec::codecForName("GBK")->toUnicode("   a_\xa6\xc8 = ") + t
                    + QTextCodec::codecForName("GBK")->toUnicode("\xa1\xe3");
            }
            p->drawText(x + 15, y - dy, s, -1);
            dy += 15;
        }
        if (s_obj[i].i0 == 3 || s_obj[i].i0 == 4)
            continue;
        DRAW_FORCES(c451, c449, c452, c454, c456, c457, c458, c459);
        if (s_obj[i].c450 == 1) {
            VECTOR_PEN(vectot_fh_color);
            FORCE_IF_LONG(ax * s_obj[i].d216, ay * s_obj[i].d216)
        }
    }
    p->setPen(pen0);
    p->setBrush(brush0);
    if (pd == 0)
        p->end();
}

void VLMDraw::drawFlash(VLMPainter* p)
{
    draw_flash(p);
}
