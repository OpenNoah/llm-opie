/* vledraw.cpp: draws the experiment: components as pictures or circuit
 * symbols, wires, meters, notes and curves. */
#include "vledraw.h"
#include <qcolor.h>
#include <qbrush.h>
#include <qimage.h>
#include "vlcanvasdata.h"
#include "vlfact.h"
#include <qpen.h>            /* the meters' sign-view QPen */
#include <math.h>            /* fabs, the meters' needle */
#include <stdlib.h>          /* gcvt, the meters' readouts */
#include <time.h>            /* clock, Draw_qiege_and_jinshugan's rod */
#include <string.h>          /* drawZhuShi's strcpy/strlen */
#include <qtextcodec.h>      /* Draw_baoxiansi's GBK sound path */
#include <qpointarray.h>      /* drawDianXian's curves */
#include "nk2mp3.h"          /* NK2Mp3::playMp3 (static) */

/* fact_two_obj (@0x7677C8, defined in vlecanvasview.cpp): declared as
 * the record array FtoObj[200] (vlcanvasdata.h, VL_FTO_AS_RECORD), as
 * the vendor's code generation implies; FTO_I is the int view. */

/* AUDIT 2026-12-18: the pen colour slots are loader-bound imports, NOT
 * dead NULL slots — [gp-22480] (0x646F10) = Qt::black, [gp-20928]
 * (0x647520) = Qt::red (global .got entries → dynsym[2480]/[2868]; see
 * vlecanvasview.cpp). The former g_color_ptr/g_color_ptr2 null mirrors
 * are gone, and the drawing family is live. */


VLEDraw::VLEDraw()
{
}

VLEDraw::~VLEDraw()
{
}

void VLEDraw::redraw(QPixmap& pm)
{
    if (pm.isNull())
        return;
    m_painter.begin(&pm);
    m_painter.setFontSize(12);
    m_painter.setPenWidth(1);
    Draw_pic();
    for (int i = 0; i < 200; i++) {           /* LOOP 1 */
        if (fact_two_obj[i].flag == 0)                /* +8 */
            break;
        int type = fact_two_obj[i].type;              /* +4 */
        if (type == 92)
            Draw_qiege_and_jinshugan(i);
        else if (type == 91)
            Draw_xianquan_and_citie(i);
    }
    Draw_two_obj();
    Draw_ddszkg();
    Draw_dcjdq();
    Draw_hdbzq();
    Draw_3_15vbiao();
    Draw_06_3abiao();
    for (int i = 0; i < 200; i++) {           /* LOOP 2 */
        if (fact_two_obj[i].flag == 0)                /* +8 */
            break;
        int type = fact_two_obj[i].type;              /* +4 */
        if (type == 93)
            Draw_JLFDJ(i);
        else if (type == 94)
            Draw_ZLDDJ(i);
        else if (type == 95)
            Draw_ZLFDJ(i);
    }
    Draw_zhu_shi_s();
    drawDianXian();
    Draw_heihezi();
    m_painter.end();
}

void VLEDraw::redrawFunGraph(QPixmap& pm)
{
    if (pm.isNull())
        return;
    m_painter.begin(&pm);
    m_painter.setFontSize(12);
    m_painter.setPenWidth(1);
    Draw_zhu_shi_s();
    m_painter.end();
}

/* The canvas's drawing state and pictures (0x6484C0..0x648934). The
 * vendor defines them here: this unit's static initializer (0x56FF44)
 * constructs the images. vlfact.h declares them for the other files.
 * VLECanvasView::loadOriginalImage fills the images. */
int draw_direct;           /* 1: drawDianXian draws the current arrows */
int adjust_dianxian_key;   /* 1: a wire is selected ... */
int adjust_dianxian_no;    /* ... this one */
int need_redo;             /* 1: the experiment must be solved again */
QImage objmap;             /* the blank picture makeFactImageTurn2 copies */
QImage bmp_dianzu;
QImage bmp_hdbzq;
QImage bmp_hk;
QImage bmp_dianzusi;
QImage bmp_bianzuxiang;
QImage bmp_gandianchi;
QImage bmp_xudianchi;
QImage bmp_gandianchizu;
QImage bmp_xudianchizu;
QImage bmp_9vdianchi;
QImage bmp_dianyuan;
QImage bmp_3_15ya;
QImage bmp_3_15ya2;
QImage bmp_06_3liu;
QImage bmp_06_3liu2;
QImage bmp_dianliuji;
QImage bmp_dianliuji2;
QImage bmp_dianyabiao;
QImage bmp_dianyabiao2;
QImage bmp_dianliubiao;
QImage bmp_dianliubiao2;
QImage bmp_oumubiao;
QImage bmp_wanyongbiao;
QImage bmp_haoanbiao;
QImage bmp_haoanbiao2;
QImage bmp_ddkg0;
QImage bmp_ddkg1;
QImage bmp_shdkg0;
QImage bmp_shdkg1;
QImage bmp_shdkg2;
QImage bmp_diandeng;
QImage bmp_xinhaodeng;
QImage bmp_xinhaodeng_hong;
QImage bmp_xinhaodeng_cheng;
QImage bmp_xinhaodeng_huang;
QImage bmp_xinhaodeng_lan;
QImage bmp_xinhaodeng_lv;
QImage bmp_xinhaodeng_qing;
QImage bmp_xinhaodeng_zi;
QImage bmp_dianling;
QImage bmp_dianling1;
QImage bmp_baoxiansi0;
QImage bmp_baoxiansi1;
QImage bmp_erjiguan;
QImage bmp_dcjdq0;
QImage bmp_dcjdq1;
QImage bmp_yinchuxian;
QImage bmp_shuiweiji;
QImage bmp_swjyemian;
QImage bmp_wenduji;
QImage bmp_xianquan0;
QImage bmp_xianquan1;
QImage bmp_citie0;
QImage bmp_citie1;
QImage bmp_qiege0;
QImage bmp_qiege1;
QImage bmp_jinshugan;
QImage bmp_djctn;
QImage bmp_djcts;
QImage* bmp_fact_two_obj[200];   /* one picture per fact_two_obj record */
QImage* fun_graph_map[10];       /* one per curve */
QImage bmp_deng[11];             /* the bulb: 0..9 brightness, 10 burnt out */
PicObj pic[200];

/* The VLEDraw TU's file statics, built by the vendor's static initializer
 * (0x56FF44): the nk2public picture directory (every NK2 TU has its own
 * copy; unused here) and the motors' brush-lead colours. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/"; /* 0x6495B4 */
static QColor s_lightRed(250, 100, 100);    /* 0x6495B8 */
static QColor s_lightBlue(120, 120, 250);   /* 0x6495C0 */
static clock_t s_qiegeTime[200];         /* 0x6495C8 — Draw_qiege_and_jinshugan's
                                          * last rod step per object (clock()) */

void VLEDraw::Draw_yinchuxian(int i)
{
    int k = fact_two_obj[i].flag - 1;
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                        *bmp_fact_two_obj[i]);
    if (adjust_key == 1 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
    if (adjust_key == 83 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}

void VLEDraw::Draw_erjiguan(int i)
{
    if (fact_two_obj[i].d304 < 0.0) {
        if (fact_two_obj[i].w16 == 0) {
            fact_two_obj[i].w16 = 1;
            emit doing();
        }
    } else if (fact_two_obj[i].w16 == 1) {
        need_redo = 1;
        fact_two_obj[i].w16 = 0;
        emit doing();
    }
    int k = fact_two_obj[i].flag - 1;
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] + 1,
                        *bmp_fact_two_obj[i]);
    if (adjust_key == 82 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}

void VLEDraw::Draw_wenduji(int i)
{
    QBrush old = m_painter.brush();
    QRect r(fact_two_obj[i].x - 10, (int)(fact_two_obj[i].y + fact_two_obj[i].d264 + 1), 7,
            (int)(46 - fact_two_obj[i].d264));
    m_painter.setBrush(QBrush(Qt::black, Qt::SolidPattern));
    m_painter.setPen(Qt::black);
    m_painter.drawRect(r);
    m_painter.setBrush(old);
    int k;
    k = fact_two_obj[i].flag - 1;
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] + 1,
                        *bmp_fact_two_obj[i]);
    if (adjust_key == 85 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}

void VLEDraw::Draw_baoxiansi_sign(int i, long blown)
{
    QPixmap pm(bmp_baoxiansi1.size(), -1, QPixmap::DefaultOptim);
    VLPainter p(&pm);
    p.setPen(Qt::black);
    p.setBrush(Qt::NoBrush);
    p.Rectangle(fact_two_obj[i].pt3[1][0] - 11, fact_two_obj[i].pt3[1][1] - 3,
                fact_two_obj[i].pt3[1][0] + 11, fact_two_obj[i].pt3[1][1] + 3);
    p.moveTo(fact_two_obj[i].pt3[1][0] - 11, fact_two_obj[i].pt3[1][1]);
    p.lineTo(fact_two_obj[i].pt3[1][0] - 16, fact_two_obj[i].pt3[1][1]);
    p.moveTo(fact_two_obj[i].pt3[1][0] + 11, fact_two_obj[i].pt3[1][1]);
    p.lineTo(fact_two_obj[i].pt3[1][0] + 16, fact_two_obj[i].pt3[1][1]);
    p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[0][0], fact_two_obj[i].pt3[1][1] - 2);
    p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[0][0], fact_two_obj[i].pt3[1][1] + 2);
    p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[0][0], fact_two_obj[i].pt3[1][1] - 2);
    p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[0][0], fact_two_obj[i].pt3[1][1] + 2);
    p.moveTo(fact_two_obj[i].pt3[1][0] - 11, fact_two_obj[i].pt3[1][1]);
    if (blown) {
        p.lineTo(fact_two_obj[i].pt3[1][0] - 3, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] + 3, fact_two_obj[i].pt3[1][1]);
    }
    p.lineTo(fact_two_obj[i].pt3[1][0] + 11, fact_two_obj[i].pt3[1][1]);
    p.end();
    *bmp_fact_two_obj[i] = pm;
    bmp_fact_two_obj[i]->setAlphaBuffer(TRUE);
}

void VLEDraw::Draw_dddzkg_sign(int i, bool raised)
{
    QPixmap pm(bmp_fact_two_obj[i]->size(), -1, QPixmap::DefaultOptim);
    VLPainter p(&pm);
    p.setPen(Qt::black);
    p.setBrush(Qt::NoBrush);
    p.moveTo(fact_two_obj[i].pt3[1][0] - 9, fact_two_obj[i].pt3[1][1] + 4);
    if (raised)
        p.lineTo(fact_two_obj[i].pt3[1][0] + 8, fact_two_obj[i].pt3[1][1] - 7);
    else
        p.lineTo(fact_two_obj[i].pt3[1][0] + 8, fact_two_obj[i].pt3[1][1] + 4);
    int cy = fact_two_obj[i].pt3[1][1] + 4;
    p.drawEllipse(fact_two_obj[i].pt3[1][0] - 11, cy, 4, 4);
    p.drawEllipse(fact_two_obj[i].pt3[1][0] + 7, cy, 4, 4);
    p.moveTo(fact_two_obj[i].pt3[1][0] + 11, fact_two_obj[i].pt3[1][1] + 7);
    p.lineTo(fact_two_obj[i].pt3[1][0] + 20, fact_two_obj[i].pt3[1][1] + 7);
    p.moveTo(fact_two_obj[i].pt3[1][0] - 11, fact_two_obj[i].pt3[1][1] + 7);
    p.lineTo(fact_two_obj[i].pt3[1][0] - 20, fact_two_obj[i].pt3[1][1] + 7);
    p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[0][0], fact_two_obj[i].pt3[1][1] + 5);
    p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[0][0], fact_two_obj[i].pt3[1][1] + 9);
    p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[0][0], fact_two_obj[i].pt3[1][1] + 5);
    p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[0][0], fact_two_obj[i].pt3[1][1] + 9);
    p.end();
    *bmp_fact_two_obj[i] = pm;
    bmp_fact_two_obj[i]->setAlphaBuffer(TRUE);
}

void makeFactImageTurn2(int i, bool b);   /* vlecanvasview.cpp */
void VLEDraw::Draw_dddzkg(int i)
{
    if (fact_two_obj[i].w16 == 1)
        *bmp_fact_two_obj[i] = bmp_ddkg0.copy();
    else
        *bmp_fact_two_obj[i] = bmp_ddkg1.copy();
    if (show_sign == 1)
        Draw_dddzkg_sign(i, fact_two_obj[i].w16 == 1);
    makeFactImageTurn2(i, 0);
    int k;
    k = fact_two_obj[i].flag - 1;
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] + 1,
                        *bmp_fact_two_obj[i]);
    if (adjust_key == 7 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}

void VLEDraw::Draw_wanyongbiao(int i)
{
    int k = fact_two_obj[i].flag - 1;
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                        *bmp_fact_two_obj[i]);
    m_painter.setPen(QPen(QColor(100, 0, 0), 1, Qt::SolidLine));
    double a = fact_two_obj[i].d256 * 2 * 3.141592653589793 / 8;
    int x1 = (int)(fact_two_obj[i].x + (cos(a + 1.5707963267948966 + 3.141592653589793) * 36 - 14) * 156 / 311);
    int y1 = (int)(fact_two_obj[i].y + (sin(a + 1.5707963267948966 + 3.141592653589793) * 36 + 70) * 160 / 320);
    int x2 = (int)(fact_two_obj[i].x + (cos(a + 0.2 + 1.5707963267948966) * 36 - 14) * 156 / 311);
    int y2 = (int)(fact_two_obj[i].y + (sin(a + 0.2 + 1.5707963267948966) * 36 + 70) * 160 / 320);
    int x3 = (int)(fact_two_obj[i].x + (cos(a - 0.2 + 1.5707963267948966) * 36 - 14) * 156 / 311);
    int y3 = (int)(fact_two_obj[i].y + (sin(a - 0.2 + 1.5707963267948966) * 36 + 70) * 160 / 320);
    m_painter.moveTo(x1, y1);
    m_painter.lineTo(x2, y2);
    m_painter.moveTo(x1, y1);
    m_painter.lineTo(x3, y3);
    m_painter.moveTo(x2, y2);
    m_painter.lineTo(x3, y3);
    float v;     /* vendor: left unset for range 6 and out-of-range knobs */
    switch ((int)(fact_two_obj[i].d256 + 0.5)) {
    case 0: v = fact_two_obj[i].d304 * 148.0 * 90.0; break;
    case 1: v = fact_two_obj[i].d304 * 14.8 * 90.0; break;
    case 2: v = fact_two_obj[i].d304 / 0.1 * 90.0; break;
    case 3: v = (fact_two_obj[i].d288 - fact_two_obj[i].d296) / 10.0 * 90.0; break;
    case 4: v = (fact_two_obj[i].d288 - fact_two_obj[i].d296) / 50.0 * 90.0; break;
    case 5: v = (fact_two_obj[i].d288 - fact_two_obj[i].d296) / 250.0 * 90.0; break;
    case 7: v = fact_two_obj[i].d304 * 1480.0 * 90.0; break;
    }
    m_painter.setPenWidth(1);
    float ang = 135 - v;
    double rad;
    if (ang > 140)
        rad = 2.443460952792061;        /* 140 degrees */
    else if (ang < 40)
        rad = 0.6981317007977318;       /* 40 degrees */
    else
        rad = ang * 3.141592653589793 / 180.0;
    int dx = (int)(cos(rad) * 180 * 156 / 311);
    int dy = (int)(sin(rad) * 180 * 160 / 320);
    m_painter.setPen(Qt::red);
    m_painter.moveTo((int)(fact_two_obj[i].x + (60 / tan(rad) - 12) * 156 / 311), fact_two_obj[i].y - 14);
    m_painter.lineTo(dx + fact_two_obj[i].x - 6, fact_two_obj[i].y - dy + 16);
    if (adjust_key == 54 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}

/* The motors draw each coil's first segment through this helper (the
 * vendor evaluates both points as doubles before the moveTo call, and
 * converts the second one after it). */
static inline void line2(VLPainter& p, double x1, double y1, double x2, double y2)
{
    p.moveTo((int)x1, (int)y1);
    p.lineTo((int)x2, (int)y2);
}

void VLEDraw::Draw_JLFDJ(int i)
{
    fact_two_obj[i].d256 += fact_two_obj[i].d272 / 20;
    if (fact_two_obj[i].d256 >= 6.283185307179586)
        fact_two_obj[i].d256 = 0;
    float c1 = cos(fact_two_obj[i].d256);
    float s1 = sin(fact_two_obj[i].d256);
    float c2 = cos(fact_two_obj[i].d256 - 3.141592653589793);
    float s2 = sin(fact_two_obj[i].d256 - 3.141592653589793);
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1], bmp_djctn);
    m_painter.setPen(QPen(Qt::black, 1, Qt::DashDotLine));
    m_painter.setBrush(Qt::white);
    m_painter.moveTo(fact_two_obj[i].x - 44, fact_two_obj[i].y + 54);
    m_painter.lineTo((int)(fact_two_obj[i].x + 16.5), (int)(fact_two_obj[i].y - 20.25));
    /* the brushes' leads: light red to the front ring, light blue to the back one */
    m_painter.setPen(QPen(s_lightRed, 2, Qt::SolidLine));
    m_painter.moveTo((int)(fact_two_obj[i].x - 21.200000000000003), (int)(fact_two_obj[i].y + 29.700000000000003));
    m_painter.lineTo((int)(fact_two_obj[i].x - 17.200000000000003), (int)(fact_two_obj[i].y + 33.7));
    m_painter.lineTo((int)(fact_two_obj[i].x + 3.799999999999997), (int)(fact_two_obj[i].y + 33.7));
    m_painter.setPen(QPen(s_lightBlue, 2, Qt::SolidLine));
    m_painter.moveTo((int)(fact_two_obj[i].x - 30.700000000000003), (int)(fact_two_obj[i].y + 43.2));
    m_painter.lineTo((int)(fact_two_obj[i].x - 26.700000000000003), (int)(fact_two_obj[i].y + 47.2));
    m_painter.lineTo((int)(fact_two_obj[i].x - 5.700000000000003), (int)(fact_two_obj[i].y + 47.2));
    if (show_sign == 0) {
        QPen pen = m_painter.pen();
        QBrush brush = m_painter.brush();
        m_painter.setPen(Qt::black);
        m_painter.setBrush(Qt::yellow);
        m_painter.setPenWidth(1);
        m_painter.Ellipse(fact_two_obj[i].x + fact_two_obj[i].pt1[fact_two_obj[i].flag - 1][0] - 3, fact_two_obj[i].y + fact_two_obj[i].pt1[fact_two_obj[i].flag - 1][1] - 3,
                          fact_two_obj[i].x + fact_two_obj[i].pt1[fact_two_obj[i].flag - 1][0] + 3, fact_two_obj[i].y + fact_two_obj[i].pt1[fact_two_obj[i].flag - 1][1] + 3);
        m_painter.Ellipse(fact_two_obj[i].x + fact_two_obj[i].pt2[fact_two_obj[i].flag - 1][0] - 3, fact_two_obj[i].y + fact_two_obj[i].pt2[fact_two_obj[i].flag - 1][1] - 3,
                          fact_two_obj[i].x + fact_two_obj[i].pt2[fact_two_obj[i].flag - 1][0] + 3, fact_two_obj[i].y + fact_two_obj[i].pt2[fact_two_obj[i].flag - 1][1] + 3);
        m_painter.setPen(pen);
        m_painter.setBrush(brush);
    }
    /* the coil's front half, red, with the EMF arrow when shown */
    m_painter.setPen(QPen(QColor(200, 50, 50), 3, Qt::SolidLine));
    line2(m_painter, fact_two_obj[i].x + (c1 * 6 - 48.400000000000006) * 0.5, fact_two_obj[i].y + (s1 * 6 + 59.400000000000006) * 0.5,
          fact_two_obj[i].x + (c1 * 6 - 17.6) * 0.5, fact_two_obj[i].y + (s1 * 6 + 21.6) * 0.5);
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 - 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 + 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 + 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 - 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + 8.8), (int)(fact_two_obj[i].y - 10.8));
    m_painter.setPen(QColor(250, 150, 150));
    m_painter.setPenWidth(1);
    line2(m_painter, fact_two_obj[i].x + (c1 * 6 - 48.400000000000006) * 0.5, fact_two_obj[i].y + (s1 * 6 + 59.400000000000006) * 0.5,
          fact_two_obj[i].x + (c1 * 6 - 17.6) * 0.5, fact_two_obj[i].y + (s1 * 6 + 21.6) * 0.5);
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 - 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 + 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 + 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 - 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + 8.8), (int)(fact_two_obj[i].y - 10.8));
    if (fact_two_obj[i].show == 1) {
        m_painter.setPen(Qt::black);
        m_painter.setPenWidth(2);
        double w = fabs(fact_two_obj[i].d264 * fact_two_obj[i].d272 / 10);
        float m = w;
        if (m < 1e-08)
            m = 1e-08;
        float t = fact_two_obj[i].d240 / m;
        if (fact_two_obj[i].d240 > 1e-08) {
            m_painter.moveTo((int)(fact_two_obj[i].x + (c1 * 40 - 16.5) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 + 20.25) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 - 16.5 + t * 31.9) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 + 20.25 + t * -39.15) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 - 16.5 + t * 31.9 - 10) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 + 20.25 + t * -39.15 + 6) * 0.5));
            m_painter.moveTo((int)(fact_two_obj[i].x + (c1 * 40 - 16.5 + t * 31.9) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 + 20.25 + t * -39.15) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 - 16.5 + t * 31.9 - 4) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 + 20.25 + t * -39.15 + 11) * 0.5));
        }
        if (fact_two_obj[i].d240 < -1e-08) {
            m_painter.moveTo((int)(fact_two_obj[i].x + (c1 * 40 + 16.5) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 - 20.25) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 + 16.5 + t * 31.9) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 - 20.25 + t * -39.15) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 + 16.5 + t * 31.9 + 10) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 - 20.25 + t * -39.15 - 6) * 0.5));
            m_painter.moveTo((int)(fact_two_obj[i].x + (c1 * 40 + 16.5 + t * 31.9) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 - 20.25 + t * -39.15) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 + 16.5 + t * 31.9 + 4) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 - 20.25 + t * -39.15 - 11) * 0.5));
        }
    }
    /* the front slip ring: drawn before the back half while d256 < pi */
    if (fact_two_obj[i].d256 < 3.141592653589793) {
        m_painter.setPen(QPen(Qt::black, 1, Qt::SolidLine));
        m_painter.setBrush(QBrush(QColor(250, 100, 100), Qt::SolidPattern));
        m_painter.Ellipse((int)(fact_two_obj[i].x - 27.200000000000003), (int)(fact_two_obj[i].y + 26.700000000000003),
                          (int)(fact_two_obj[i].x - 21.200000000000003), (int)(fact_two_obj[i].y + 32.7));
    }
    /* the back half, blue */
    m_painter.setPen(QPen(QColor(50, 50, 180), 3, Qt::SolidLine));
    line2(m_painter, fact_two_obj[i].x + (c1 * -9 - 70.4) * 0.5, fact_two_obj[i].y + (s1 * -9 + 86.4) * 0.5,
          fact_two_obj[i].x + (c1 * -9 - 17.6) * 0.5, fact_two_obj[i].y + (s1 * -9 + 21.6) * 0.5);
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * -40 - 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * -40 + 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * -40 + 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * -40 - 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + 8.8), (int)(fact_two_obj[i].y - 10.8));
    m_painter.setPen(QColor(170, 170, 250));
    m_painter.setPenWidth(1);
    line2(m_painter, fact_two_obj[i].x + (c1 * -9 - 70.4) * 0.5, fact_two_obj[i].y + (s1 * -9 + 86.4) * 0.5,
          fact_two_obj[i].x + (c1 * -9 - 17.6) * 0.5, fact_two_obj[i].y + (s1 * -9 + 21.6) * 0.5);
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * -40 - 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * -40 + 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * -40 + 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * -40 - 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + 8.8), (int)(fact_two_obj[i].y - 10.8));
    if (fact_two_obj[i].show == 1) {
        m_painter.setPen(Qt::black);
        m_painter.setPenWidth(2);
        double w = fabs(fact_two_obj[i].d264 * fact_two_obj[i].d272 / 10);
        float m = w;
        if (m < 1e-08)
            m = 1e-08;
        float t = fact_two_obj[i].d240 / m;
        if (fact_two_obj[i].d240 > 1e-08) {
            m_painter.moveTo((int)(fact_two_obj[i].x + (c2 * 40 + 16.5) * 0.5), (int)(fact_two_obj[i].y + (s2 * 40 - 20.25) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c2 * 40 + 16.5 + t * -31.9) * 0.5), (int)(fact_two_obj[i].y + (s2 * 40 - 20.25 + t * 39.15) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c2 * 40 + 16.5 + t * -31.9 + 10) * 0.5), (int)(fact_two_obj[i].y + (s2 * 40 - 20.25 + t * 39.15 - 6) * 0.5));
            m_painter.moveTo((int)(fact_two_obj[i].x + (c2 * 40 + 16.5 + t * -31.9) * 0.5), (int)(fact_two_obj[i].y + (s2 * 40 - 20.25 + t * 39.15) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c2 * 40 + 16.5 + t * -31.9 + 4) * 0.5), (int)(fact_two_obj[i].y + (s2 * 40 - 20.25 + t * 39.15 - 11) * 0.5));
        }
        if (fact_two_obj[i].d240 < -1e-08) {
            m_painter.moveTo((int)(fact_two_obj[i].x + (c2 * 40 - 16.5) * 0.5), (int)(fact_two_obj[i].y + (s2 * 40 + 20.25) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c2 * 40 - 16.5 + t * -31.9) * 0.5), (int)(fact_two_obj[i].y + (s2 * 40 + 20.25 + t * 39.15) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c2 * 40 - 16.5 + t * -31.9 - 10) * 0.5), (int)(fact_two_obj[i].y + (s2 * 40 + 20.25 + t * 39.15 + 6) * 0.5));
            m_painter.moveTo((int)(fact_two_obj[i].x + (c2 * 40 - 16.5 + t * -31.9) * 0.5), (int)(fact_two_obj[i].y + (s2 * 40 + 20.25 + t * 39.15) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c2 * 40 - 16.5 + t * -31.9 - 4) * 0.5), (int)(fact_two_obj[i].y + (s2 * 40 + 20.25 + t * 39.15 + 11) * 0.5));
        }
    }
    if (fact_two_obj[i].d256 >= 3.141592653589793) {
        m_painter.setPen(QPen(Qt::black, 1, Qt::SolidLine));
        m_painter.setBrush(QBrush(QColor(250, 100, 100), Qt::SolidPattern));
        m_painter.Ellipse((int)(fact_two_obj[i].x - 27.200000000000003), (int)(fact_two_obj[i].y + 26.700000000000003),
                          (int)(fact_two_obj[i].x - 21.200000000000003), (int)(fact_two_obj[i].y + 32.7));
    }
    /* the back slip ring */
    m_painter.setPen(Qt::black);
    m_painter.setPenWidth(1);
    m_painter.setBrush(QColor(120, 120, 250));
    m_painter.Ellipse((int)(fact_two_obj[i].x - 39.7), (int)(fact_two_obj[i].y + 38.7),
                      (int)(fact_two_obj[i].x - 30.700000000000003), (int)(fact_two_obj[i].y + 47.7));
    m_painter.drawImage(fact_two_obj[i].x + 9, fact_two_obj[i].y - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1] + 1, bmp_djcts);
    if (adjust_key == 93 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1]);
    }
}

void VLEDraw::Draw_ddszkg()
{
    for (int i = 0; i < 50; i++) {
        if (fact_ddszkg[i].w12 == 0)
            return;
        switch (fact_ddszkg[i].w20) {
        case 0:
            if (show_sign == 0) {
                m_painter.drawImage(fact_ddszkg[i].w4 - 26, fact_ddszkg[i].w8 - 17, bmp_shdkg0);
            } else {
                m_painter.setPen(Qt::black);
                m_painter.setBrush(Qt::NoBrush);
                m_painter.moveTo(fact_ddszkg[i].w4 - 1, fact_ddszkg[i].w8 + 3);
                m_painter.lineTo(fact_ddszkg[i].w4 + 13, fact_ddszkg[i].w8 - 8);
                m_painter.Ellipse(fact_ddszkg[i].w4 - 14, fact_ddszkg[i].w8 + 3, fact_ddszkg[i].w4 - 18, fact_ddszkg[i].w8 + 7);
                m_painter.Ellipse(fact_ddszkg[i].w4 - 2, fact_ddszkg[i].w8 + 3, fact_ddszkg[i].w4 + 2, fact_ddszkg[i].w8 + 7);
                m_painter.Ellipse(fact_ddszkg[i].w4 + 14, fact_ddszkg[i].w8 + 3, fact_ddszkg[i].w4 + 18, fact_ddszkg[i].w8 + 7);
                m_painter.moveTo(fact_ddszkg[i].w4 + 18, fact_ddszkg[i].w8 + 4);
                m_painter.lineTo(fact_ddszkg[i].w4 + 26, fact_ddszkg[i].w8 + 4);
                m_painter.moveTo(fact_ddszkg[i].w4 - 18, fact_ddszkg[i].w8 + 4);
                m_painter.lineTo(fact_ddszkg[i].w4 - 26, fact_ddszkg[i].w8 + 4);
                m_painter.moveTo(fact_ddszkg[i].w4 - 18, fact_ddszkg[i].w8 + 4);
                m_painter.lineTo(fact_ddszkg[i].w4 - 26, fact_ddszkg[i].w8 + 4);
                m_painter.moveTo(fact_ddszkg[i].w4, fact_ddszkg[i].w8 + 6);
                m_painter.lineTo(fact_ddszkg[i].w4, fact_ddszkg[i].w8 + 16);
                m_painter.moveTo(fact_ddszkg[i].w4 - 23, fact_ddszkg[i].w8 + 5);
                m_painter.lineTo(fact_ddszkg[i].w4 - 23, fact_ddszkg[i].w8 + 3);
                m_painter.moveTo(fact_ddszkg[i].w4 + 23, fact_ddszkg[i].w8 + 5);
                m_painter.lineTo(fact_ddszkg[i].w4 + 23, fact_ddszkg[i].w8 + 3);
                m_painter.moveTo(fact_ddszkg[i].w4 + 2, fact_ddszkg[i].w8 + 13);
                m_painter.lineTo(fact_ddszkg[i].w4 - 2, fact_ddszkg[i].w8 + 13);
            }
            break;
        case 1:
            if (show_sign == 0) {
                m_painter.drawImage(fact_ddszkg[i].w4 - 26, fact_ddszkg[i].w8 - 17, bmp_shdkg1);
            } else {
                m_painter.setPen(Qt::black);
                m_painter.setBrush(Qt::NoBrush);
                m_painter.moveTo(fact_ddszkg[i].w4 - 1, fact_ddszkg[i].w8 + 3);
                m_painter.lineTo(fact_ddszkg[i].w4 - 16, fact_ddszkg[i].w8 + 3);
                m_painter.Ellipse(fact_ddszkg[i].w4 - 14, fact_ddszkg[i].w8 + 3, fact_ddszkg[i].w4 - 18, fact_ddszkg[i].w8 + 7);
                m_painter.Ellipse(fact_ddszkg[i].w4 - 2, fact_ddszkg[i].w8 + 3, fact_ddszkg[i].w4 + 2, fact_ddszkg[i].w8 + 7);
                m_painter.Ellipse(fact_ddszkg[i].w4 + 14, fact_ddszkg[i].w8 + 3, fact_ddszkg[i].w4 + 18, fact_ddszkg[i].w8 + 7);
                m_painter.moveTo(fact_ddszkg[i].w4 + 18, fact_ddszkg[i].w8 + 4);
                m_painter.lineTo(fact_ddszkg[i].w4 + 26, fact_ddszkg[i].w8 + 4);
                m_painter.moveTo(fact_ddszkg[i].w4 - 18, fact_ddszkg[i].w8 + 4);
                m_painter.lineTo(fact_ddszkg[i].w4 - 26, fact_ddszkg[i].w8 + 4);
                m_painter.moveTo(fact_ddszkg[i].w4 - 18, fact_ddszkg[i].w8 + 4);
                m_painter.lineTo(fact_ddszkg[i].w4 - 26, fact_ddszkg[i].w8 + 4);
                m_painter.moveTo(fact_ddszkg[i].w4, fact_ddszkg[i].w8 + 6);
                m_painter.lineTo(fact_ddszkg[i].w4, fact_ddszkg[i].w8 + 16);
                m_painter.moveTo(fact_ddszkg[i].w4 - 23, fact_ddszkg[i].w8 + 5);
                m_painter.lineTo(fact_ddszkg[i].w4 - 23, fact_ddszkg[i].w8 + 3);
                m_painter.moveTo(fact_ddszkg[i].w4 + 23, fact_ddszkg[i].w8 + 5);
                m_painter.lineTo(fact_ddszkg[i].w4 + 23, fact_ddszkg[i].w8 + 3);
                m_painter.moveTo(fact_ddszkg[i].w4 + 2, fact_ddszkg[i].w8 + 13);
                m_painter.lineTo(fact_ddszkg[i].w4 - 2, fact_ddszkg[i].w8 + 13);
            }
            break;
        case 2:
            if (show_sign == 0) {
                m_painter.drawImage(fact_ddszkg[i].w4 - 26, fact_ddszkg[i].w8 - 17, bmp_shdkg2);
            } else {
                m_painter.setPen(Qt::black);
                m_painter.setBrush(Qt::NoBrush);
                m_painter.moveTo(fact_ddszkg[i].w4 - 1, fact_ddszkg[i].w8 + 3);
                m_painter.lineTo(fact_ddszkg[i].w4 + 16, fact_ddszkg[i].w8 + 3);
                m_painter.Ellipse(fact_ddszkg[i].w4 - 14, fact_ddszkg[i].w8 + 3, fact_ddszkg[i].w4 - 18, fact_ddszkg[i].w8 + 7);
                m_painter.Ellipse(fact_ddszkg[i].w4 - 2, fact_ddszkg[i].w8 + 3, fact_ddszkg[i].w4 + 2, fact_ddszkg[i].w8 + 7);
                m_painter.Ellipse(fact_ddszkg[i].w4 + 14, fact_ddszkg[i].w8 + 3, fact_ddszkg[i].w4 + 18, fact_ddszkg[i].w8 + 7);
                m_painter.moveTo(fact_ddszkg[i].w4 + 18, fact_ddszkg[i].w8 + 4);
                m_painter.lineTo(fact_ddszkg[i].w4 + 26, fact_ddszkg[i].w8 + 4);
                m_painter.moveTo(fact_ddszkg[i].w4 - 18, fact_ddszkg[i].w8 + 4);
                m_painter.lineTo(fact_ddszkg[i].w4 - 26, fact_ddszkg[i].w8 + 4);
                m_painter.moveTo(fact_ddszkg[i].w4 - 18, fact_ddszkg[i].w8 + 4);
                m_painter.lineTo(fact_ddszkg[i].w4 - 26, fact_ddszkg[i].w8 + 4);
                m_painter.moveTo(fact_ddszkg[i].w4, fact_ddszkg[i].w8 + 6);
                m_painter.lineTo(fact_ddszkg[i].w4, fact_ddszkg[i].w8 + 16);
                m_painter.moveTo(fact_ddszkg[i].w4 - 23, fact_ddszkg[i].w8 + 5);
                m_painter.lineTo(fact_ddszkg[i].w4 - 23, fact_ddszkg[i].w8 + 3);
                m_painter.moveTo(fact_ddszkg[i].w4 + 23, fact_ddszkg[i].w8 + 5);
                m_painter.lineTo(fact_ddszkg[i].w4 + 23, fact_ddszkg[i].w8 + 3);
                m_painter.moveTo(fact_ddszkg[i].w4 + 2, fact_ddszkg[i].w8 + 13);
                m_painter.lineTo(fact_ddszkg[i].w4 - 2, fact_ddszkg[i].w8 + 13);
            }
            break;
        }
        if (adjust_key == 71 && i == just_obj_no) {
            m_painter.setBrush(Qt::NoBrush);
            m_painter.setPen(Qt::red);
            m_painter.Rectangle(fact_ddszkg[i].w4 - 26, fact_ddszkg[i].w8 - 17, fact_ddszkg[i].w4 + 26, fact_ddszkg[i].w8 + 17);
        }
        if (show_sign == 0) {
            QPen pen = m_painter.pen();
            QBrush brush = m_painter.brush();
            m_painter.setPen(Qt::black);
            m_painter.setBrush(Qt::yellow);
            m_painter.Ellipse(fact_ddszkg[i].w4 + fact_ddszkg[i].w28 - 3, fact_ddszkg[i].w8 + fact_ddszkg[i].w32 - 3,
                              fact_ddszkg[i].w4 + fact_ddszkg[i].w28 + 3, fact_ddszkg[i].w8 + fact_ddszkg[i].w32 + 3);
            m_painter.Ellipse(fact_ddszkg[i].w4 + fact_ddszkg[i].w40 - 3, fact_ddszkg[i].w8 + fact_ddszkg[i].w44 - 3,
                              fact_ddszkg[i].w4 + fact_ddszkg[i].w40 + 3, fact_ddszkg[i].w8 + fact_ddszkg[i].w44 + 3);
            m_painter.Ellipse(fact_ddszkg[i].w4 + fact_ddszkg[i].w60 - 3, fact_ddszkg[i].w8 + fact_ddszkg[i].w64 - 3,
                              fact_ddszkg[i].w4 + fact_ddszkg[i].w60 + 3, fact_ddszkg[i].w8 + fact_ddszkg[i].w64 + 3);
            m_painter.setPen(pen);
            m_painter.setBrush(brush);
        }
    }
}

void VLEDraw::Draw_ZLFDJ(int i)
{
    fact_two_obj[i].d256 += fact_two_obj[i].d272 / 20;
    if (fact_two_obj[i].d256 >= 6.283185307179586)
        fact_two_obj[i].d256 = 0;
    float c1, s3, s1, c2, s2, c3;
    c1 = cos(fact_two_obj[i].d256);
    s1 = sin(fact_two_obj[i].d256);
    c2 = cos(fact_two_obj[i].d256 - 3.141592653589793);
    s2 = sin(fact_two_obj[i].d256 - 3.141592653589793);
    c3 = cos(fact_two_obj[i].d256 + 1.5707963267948966);
    s3 = sin(fact_two_obj[i].d256 + 1.5707963267948966);
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1], bmp_djctn);
    m_painter.setPen(QPen(Qt::black, 1, Qt::DashDotLine));
    m_painter.setBrush(Qt::white);
    m_painter.moveTo(fact_two_obj[i].x - 44, fact_two_obj[i].y + 54);
    m_painter.lineTo((int)(fact_two_obj[i].x + 16.5), (int)(fact_two_obj[i].y - 20.25));
    m_painter.setPen(QPen(s_lightRed, 2, Qt::SolidLine));
    m_painter.moveTo((int)(fact_two_obj[i].x - 23.4), (int)(fact_two_obj[i].y + 32.4));
    m_painter.lineTo((int)(fact_two_obj[i].x - 19.4), (int)(fact_two_obj[i].y + 36.4));
    m_painter.lineTo((int)(fact_two_obj[i].x + 1.6000000000000014), (int)(fact_two_obj[i].y + 36.4));
    m_painter.setPen(QPen(s_lightBlue, 2, Qt::SolidLine));
    m_painter.moveTo((int)(fact_two_obj[i].x - 29.4), (int)(fact_two_obj[i].y + 32.4));
    m_painter.lineTo((int)(fact_two_obj[i].x - 33.4), (int)(fact_two_obj[i].y + 36.4));
    m_painter.lineTo((int)(fact_two_obj[i].x - 33.4), (int)(fact_two_obj[i].y + 47.2));
    m_painter.lineTo((int)(fact_two_obj[i].x - 26.700000000000003), (int)(fact_two_obj[i].y + 47.2));
    m_painter.lineTo((int)(fact_two_obj[i].x - 5.700000000000003), (int)(fact_two_obj[i].y + 47.2));
    if (show_sign == 0) {
        QPen pen = m_painter.pen();
        QBrush brush = m_painter.brush();
        m_painter.setPen(Qt::black);
        m_painter.setBrush(Qt::yellow);
        m_painter.setPenWidth(1);
        m_painter.Ellipse(fact_two_obj[i].x + fact_two_obj[i].pt1[fact_two_obj[i].flag - 1][0] - 3, fact_two_obj[i].y + fact_two_obj[i].pt1[fact_two_obj[i].flag - 1][1] - 3,
                          fact_two_obj[i].x + fact_two_obj[i].pt1[fact_two_obj[i].flag - 1][0] + 3, fact_two_obj[i].y + fact_two_obj[i].pt1[fact_two_obj[i].flag - 1][1] + 3);
        m_painter.Ellipse(fact_two_obj[i].x + fact_two_obj[i].pt2[fact_two_obj[i].flag - 1][0] - 3, fact_two_obj[i].y + fact_two_obj[i].pt2[fact_two_obj[i].flag - 1][1] - 3,
                          fact_two_obj[i].x + fact_two_obj[i].pt2[fact_two_obj[i].flag - 1][0] + 3, fact_two_obj[i].y + fact_two_obj[i].pt2[fact_two_obj[i].flag - 1][1] + 3);
        m_painter.setPen(pen);
        m_painter.setBrush(brush);
    }
    m_painter.setPen(QPen(QColor(200, 50, 50), 3, Qt::SolidLine));
    line2(m_painter, fact_two_obj[i].x + (c1 * 9 - 52.8) * 0.5, fact_two_obj[i].y + (s1 * 9 + 64.8) * 0.5,
          fact_two_obj[i].x + (c1 * 9 - 17.6) * 0.5, fact_two_obj[i].y + (s1 * 9 + 21.6) * 0.5);
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 - 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 + 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 + 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 - 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + 8.8), (int)(fact_two_obj[i].y - 10.8));
    m_painter.setPen(QColor(250, 150, 150));
    m_painter.setPenWidth(1);
    line2(m_painter, fact_two_obj[i].x + (c1 * 9 - 52.8) * 0.5, fact_two_obj[i].y + (s1 * 9 + 64.8) * 0.5,
          fact_two_obj[i].x + (c1 * 9 - 17.6) * 0.5, fact_two_obj[i].y + (s1 * 9 + 21.6) * 0.5);
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 - 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 + 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 + 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 - 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + 8.8), (int)(fact_two_obj[i].y - 10.8));
    if (fact_two_obj[i].show == 1) {
        m_painter.setPen(Qt::black);
        m_painter.setPenWidth(2);
        double w = fabs(fact_two_obj[i].d264 * fact_two_obj[i].d272 / 10);
        float m = w;
        if (m < 1e-08)
            m = 1e-08;
        float e = sin(fact_two_obj[i].d256 - 1.5707963267948966) * fact_two_obj[i].d264 * fact_two_obj[i].d272 / 10;
        float t = e / m;
        if (e > 1e-08) {
            m_painter.moveTo((int)(fact_two_obj[i].x + (c1 * 40 - 16.5) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 + 20.25) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 - 16.5 + t * 31.9) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 + 20.25 + t * -39.15) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 - 16.5 + t * 31.9 - 10) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 + 20.25 + t * -39.15 + 6) * 0.5));
            m_painter.moveTo((int)(fact_two_obj[i].x + (c1 * 40 - 16.5 + t * 31.9) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 + 20.25 + t * -39.15) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 - 16.5 + t * 31.9 - 4) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 + 20.25 + t * -39.15 + 11) * 0.5));
        }
        if (e < -1e-08) {
            m_painter.moveTo((int)(fact_two_obj[i].x + (c1 * 40 + 16.5) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 - 20.25) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 + 16.5 + t * 31.9) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 - 20.25 + t * -39.15) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 + 16.5 + t * 31.9 + 10) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 - 20.25 + t * -39.15 - 6) * 0.5));
            m_painter.moveTo((int)(fact_two_obj[i].x + (c1 * 40 + 16.5 + t * 31.9) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 - 20.25 + t * -39.15) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 + 16.5 + t * 31.9 + 4) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 - 20.25 + t * -39.15 - 11) * 0.5));
        }
    }
    m_painter.setPen(QPen(QColor(50, 50, 180), 3, Qt::SolidLine));
    line2(m_painter, fact_two_obj[i].x + (c1 * -9 - 52.8) * 0.5, fact_two_obj[i].y + (s1 * -9 + 64.8) * 0.5,
          fact_two_obj[i].x + (c1 * -9 - 17.6) * 0.5, fact_two_obj[i].y + (s1 * -9 + 21.6) * 0.5);
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * -40 - 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * -40 + 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * -40 + 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * -40 - 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + 8.8), (int)(fact_two_obj[i].y - 10.8));
    m_painter.setPen(QColor(170, 170, 250));
    m_painter.setPenWidth(1);
    line2(m_painter, fact_two_obj[i].x + (c1 * -9 - 52.8) * 0.5, fact_two_obj[i].y + (s1 * -9 + 64.8) * 0.5,
          fact_two_obj[i].x + (c1 * -9 - 17.6) * 0.5, fact_two_obj[i].y + (s1 * -9 + 21.6) * 0.5);
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * -40 - 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * -40 + 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * -40 + 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * -40 - 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + 8.8), (int)(fact_two_obj[i].y - 10.8));
    if (fact_two_obj[i].show == 1) {
        m_painter.setPen(Qt::black);
        m_painter.setPenWidth(2);
        double w = fabs(fact_two_obj[i].d264 * fact_two_obj[i].d272 / 10);
        float m = w;
        if (m < 1e-08)
            m = 1e-08;
        float e = sin(fact_two_obj[i].d256 - 1.5707963267948966) * fact_two_obj[i].d264 * fact_two_obj[i].d272 / 10;
        float t = e / m;
        if (e > 1e-08) {
            m_painter.moveTo((int)(fact_two_obj[i].x + (c2 * 40 + 16.5) * 0.5), (int)(fact_two_obj[i].y + (s2 * 40 - 20.25) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c2 * 40 + 16.5 + t * -31.9) * 0.5), (int)(fact_two_obj[i].y + (s2 * 40 - 20.25 + t * 39.15) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c2 * 40 + 16.5 + t * -31.9 + 10) * 0.5), (int)(fact_two_obj[i].y + (s2 * 40 - 20.25 + t * 39.15 - 6) * 0.5));
            m_painter.moveTo((int)(fact_two_obj[i].x + (c2 * 40 + 16.5 + t * -31.9) * 0.5), (int)(fact_two_obj[i].y + (s2 * 40 - 20.25 + t * 39.15) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c2 * 40 + 16.5 + t * -31.9 + 4) * 0.5), (int)(fact_two_obj[i].y + (s2 * 40 - 20.25 + t * 39.15 - 11) * 0.5));
        }
        if (e < -1e-08) {
            m_painter.moveTo((int)(fact_two_obj[i].x + (c2 * 40 - 16.5) * 0.5), (int)(fact_two_obj[i].y + (s2 * 40 + 20.25) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c2 * 40 - 16.5 + t * -31.9) * 0.5), (int)(fact_two_obj[i].y + (s2 * 40 + 20.25 + t * 39.15) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c2 * 40 - 16.5 + t * -31.9 - 10) * 0.5), (int)(fact_two_obj[i].y + (s2 * 40 + 20.25 + t * 39.15 + 6) * 0.5));
            m_painter.moveTo((int)(fact_two_obj[i].x + (c2 * 40 - 16.5 + t * -31.9) * 0.5), (int)(fact_two_obj[i].y + (s2 * 40 + 20.25 + t * 39.15) * 0.5));
            m_painter.lineTo((int)(fact_two_obj[i].x + (c2 * 40 - 16.5 + t * -31.9 - 4) * 0.5), (int)(fact_two_obj[i].y + (s2 * 40 + 20.25 + t * 39.15 + 11) * 0.5));
        }
    }
    /* the commutator: two half discs split along d256 + pi/2 */
    m_painter.setPen(Qt::black);
    m_painter.setPenWidth(1);
    m_painter.setBrush(QColor(250, 120, 120));
    m_painter.Pie((int)(fact_two_obj[i].x - 30.9), (int)(fact_two_obj[i].y + 27.9),
                  (int)(fact_two_obj[i].x - 21.9), (int)(fact_two_obj[i].y + 36.9),
                  (int)(fact_two_obj[i].x + (c3 * 1000 - 52.8) * 0.5), (int)(fact_two_obj[i].y + (s3 * 1000 + 64.8) * 0.5),
                  (int)(fact_two_obj[i].x + (c3 * -1000 - 52.8) * 0.5), (int)(fact_two_obj[i].y + (s3 * -1000 + 64.8) * 0.5));
    m_painter.setBrush(QColor(120, 120, 250));
    m_painter.Pie((int)(fact_two_obj[i].x - 30.9), (int)(fact_two_obj[i].y + 27.9),
                  (int)(fact_two_obj[i].x - 21.9), (int)(fact_two_obj[i].y + 36.9),
                  (int)(fact_two_obj[i].x + (c3 * -1000 - 52.8) * 0.5), (int)(fact_two_obj[i].y + (s3 * -1000 + 64.8) * 0.5),
                  (int)(fact_two_obj[i].x + (c3 * 1000 - 52.8) * 0.5), (int)(fact_two_obj[i].y + (s3 * 1000 + 64.8) * 0.5));
    m_painter.drawImage(fact_two_obj[i].x + 9, fact_two_obj[i].y - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1] + 1, bmp_djcts);
    if (adjust_key == 95 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1]);
    }
}

void VLEDraw::Draw_ZLDDJ(int i)
{
    fact_two_obj[i].d272 = fact_two_obj[i].d304;
    if (fact_two_obj[i].d272 > 10)
        fact_two_obj[i].d272 = 10;
    else if (fact_two_obj[i].d272 < -10)
        fact_two_obj[i].d272 = -10;
    fact_two_obj[i].d256 += fact_two_obj[i].d272 / 20;
    if (fact_two_obj[i].d256 >= 6.283185307179586)
        fact_two_obj[i].d256 = 0;
    float c1 = cos(fact_two_obj[i].d256);
    float s1 = sin(fact_two_obj[i].d256);
    float c2 = cos(fact_two_obj[i].d256 + 1.5707963267948966);
    float s2 = sin(fact_two_obj[i].d256 + 1.5707963267948966);
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1], bmp_djctn);
    m_painter.setPen(QPen(Qt::black, 1, Qt::DashDotLine));
    m_painter.moveTo(fact_two_obj[i].x - 44, fact_two_obj[i].y + 54);
    m_painter.lineTo((int)(fact_two_obj[i].x + 16.5), (int)(fact_two_obj[i].y - 20.25));
    /* the brushes' leads: + in light red, - in light blue */
    m_painter.setPen(QPen(s_lightRed, 2, Qt::SolidLine));
    m_painter.moveTo((int)(fact_two_obj[i].x - 23.4), (int)(fact_two_obj[i].y + 32.4));
    m_painter.lineTo((int)(fact_two_obj[i].x - 19.4), (int)(fact_two_obj[i].y + 36.4));
    m_painter.lineTo((int)(fact_two_obj[i].x + 1.6000000000000014), (int)(fact_two_obj[i].y + 36.4));
    m_painter.setPen(QPen(s_lightBlue, 2, Qt::SolidLine));
    m_painter.moveTo((int)(fact_two_obj[i].x - 29.4), (int)(fact_two_obj[i].y + 32.4));
    m_painter.lineTo((int)(fact_two_obj[i].x - 33.4), (int)(fact_two_obj[i].y + 36.4));
    m_painter.lineTo((int)(fact_two_obj[i].x - 33.4), (int)(fact_two_obj[i].y + 47.2));
    m_painter.lineTo((int)(fact_two_obj[i].x - 26.700000000000003), (int)(fact_two_obj[i].y + 47.2));
    m_painter.lineTo((int)(fact_two_obj[i].x - 5.700000000000003), (int)(fact_two_obj[i].y + 47.2));
    if (show_sign == 0) {
        QPen pen = m_painter.pen();
        QBrush brush = m_painter.brush();
        m_painter.setPen(Qt::black);
        m_painter.setBrush(Qt::yellow);
        m_painter.setPenWidth(1);
        m_painter.Ellipse(fact_two_obj[i].x + fact_two_obj[i].pt1[fact_two_obj[i].flag - 1][0] - 3, fact_two_obj[i].y + fact_two_obj[i].pt1[fact_two_obj[i].flag - 1][1] - 3,
                          fact_two_obj[i].x + fact_two_obj[i].pt1[fact_two_obj[i].flag - 1][0] + 3, fact_two_obj[i].y + fact_two_obj[i].pt1[fact_two_obj[i].flag - 1][1] + 3);
        m_painter.Ellipse(fact_two_obj[i].x + fact_two_obj[i].pt2[fact_two_obj[i].flag - 1][0] - 3, fact_two_obj[i].y + fact_two_obj[i].pt2[fact_two_obj[i].flag - 1][1] - 3,
                          fact_two_obj[i].x + fact_two_obj[i].pt2[fact_two_obj[i].flag - 1][0] + 3, fact_two_obj[i].y + fact_two_obj[i].pt2[fact_two_obj[i].flag - 1][1] + 3);
        m_painter.setPen(pen);
        m_painter.setBrush(brush);
    }
    /* the armature coil, turning with d256: one half red, one blue */
    m_painter.setPen(QPen(QColor(200, 50, 50), 3, Qt::SolidLine));
    line2(m_painter, fact_two_obj[i].x + (c1 * 9 - 52.8) * 0.5, fact_two_obj[i].y + (s1 * 9 + 64.8) * 0.5,
          fact_two_obj[i].x + (c1 * 9 - 17.6) * 0.5, fact_two_obj[i].y + (s1 * 9 + 21.6) * 0.5);
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 - 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 + 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 + 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 - 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + 8.8), (int)(fact_two_obj[i].y - 10.8));
    m_painter.setPen(QColor(250, 150, 150));
    m_painter.setPenWidth(1);
    line2(m_painter, fact_two_obj[i].x + (c1 * 9 - 52.8) * 0.5, fact_two_obj[i].y + (s1 * 9 + 64.8) * 0.5,
          fact_two_obj[i].x + (c1 * 9 - 17.6) * 0.5, fact_two_obj[i].y + (s1 * 9 + 21.6) * 0.5);
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 - 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 + 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * 40 + 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * 40 - 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + 8.8), (int)(fact_two_obj[i].y - 10.8));
    m_painter.setPen(QPen(QColor(50, 50, 180), 3, Qt::SolidLine));
    line2(m_painter, fact_two_obj[i].x + (c1 * -9 - 52.8) * 0.5, fact_two_obj[i].y + (s1 * -9 + 64.8) * 0.5,
          fact_two_obj[i].x + (c1 * -9 - 17.6) * 0.5, fact_two_obj[i].y + (s1 * -9 + 21.6) * 0.5);
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * -40 - 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * -40 + 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * -40 + 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * -40 - 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + 8.8), (int)(fact_two_obj[i].y - 10.8));
    m_painter.setPen(QColor(170, 170, 250));
    m_painter.setPenWidth(1);
    line2(m_painter, fact_two_obj[i].x + (c1 * -9 - 52.8) * 0.5, fact_two_obj[i].y + (s1 * -9 + 64.8) * 0.5,
          fact_two_obj[i].x + (c1 * -9 - 17.6) * 0.5, fact_two_obj[i].y + (s1 * -9 + 21.6) * 0.5);
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * -40 - 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * -40 + 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + (c1 * -40 + 17.6) * 0.5), (int)(fact_two_obj[i].y + (s1 * -40 - 21.6) * 0.5));
    m_painter.lineTo((int)(fact_two_obj[i].x + 8.8), (int)(fact_two_obj[i].y - 10.8));
    /* the commutator: two half discs (radius 9) split along d256 + pi/2 */
    m_painter.setPen(Qt::black);
    m_painter.setPenWidth(1);
    m_painter.setBrush(QColor(250, 120, 120));
    m_painter.Pie((int)(fact_two_obj[i].x - 30.9), (int)(fact_two_obj[i].y + 27.9),
                  (int)(fact_two_obj[i].x - 21.9), (int)(fact_two_obj[i].y + 36.9),
                  (int)(fact_two_obj[i].x + (c2 * 1000 - 52.8) * 0.5), (int)(fact_two_obj[i].y + (s2 * 1000 + 64.8) * 0.5),
                  (int)(fact_two_obj[i].x + (c2 * -1000 - 52.8) * 0.5), (int)(fact_two_obj[i].y + (s2 * -1000 + 64.8) * 0.5));
    m_painter.setBrush(QColor(120, 120, 250));
    m_painter.Pie((int)(fact_two_obj[i].x - 30.9), (int)(fact_two_obj[i].y + 27.9),
                  (int)(fact_two_obj[i].x - 21.9), (int)(fact_two_obj[i].y + 36.9),
                  (int)(fact_two_obj[i].x + (c2 * -1000 - 52.8) * 0.5), (int)(fact_two_obj[i].y + (s2 * -1000 + 64.8) * 0.5),
                  (int)(fact_two_obj[i].x + (c2 * 1000 - 52.8) * 0.5), (int)(fact_two_obj[i].y + (s2 * 1000 + 64.8) * 0.5));
    m_painter.drawImage(fact_two_obj[i].x + 9, fact_two_obj[i].y - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1] + 1, bmp_djcts);
    if (adjust_key == 94 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1]);
    }
}

void VLEDraw::Draw_shuiweiji(int i)
{
    QBrush old = m_painter.brush();
    int top = (int)((double)fact_two_obj[i].y + fact_two_obj[i].d264 + 1.0);
    int h = (int)(35.0 - fact_two_obj[i].d264);
    QRect r(fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0] + 2, top, 48, h);
    m_painter.setBrush(QBrush(QColor(168, 182, 247), Qt::SolidPattern));
    m_painter.setPen(QColor(168, 182, 247));
    m_painter.drawRect(r);
    m_painter.setBrush(old);
    int k;
    k = fact_two_obj[i].flag - 1;
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] + 1,
                        *bmp_fact_two_obj[i]);
    double ly = (double)(fact_two_obj[i].y + 1) + fact_two_obj[i].d264 - 6.0;
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0] + 1,
                        (int)ly, bmp_swjyemian);
    if (adjust_key == 84 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}

double xy_to_rad(double x, double y);   /* vlmath.cpp */
void VLEDraw::drawDianXian()
{
    int e1x, e2x, e1y, e2y;      /* vendor: kept from the previous wire when an end is not found */
    int s = show_sign != 0;
    int j, k;
    int* p;
    for (int i = 0; i < 500; i++) {
        if (dianxian[i].mode == 0)
            return;
        if (dianxian[i].mode != 1 && dianxian[i].mode != 4)
            continue;
        m_painter.setPen(QPen(QColor((QRgb)dianxian[i].w4), 1, Qt::SolidLine));
        if (adjust_dianxian_key == 1 && i == adjust_dianxian_no)
            m_painter.setPen(Qt::red);
        for (j = 0; j < 200; j++) {
            if (fact_two_obj[j].flag == 0)
                break;
            if (dianxian[i].w8 == fact_two_obj[j].jd[0]) {
                k = s + fact_two_obj[j].flag - 1;
                e1x = fact_two_obj[j].x + fact_two_obj[j].pt1[k][0];
                e1y = fact_two_obj[j].y + fact_two_obj[j].pt1[k][1];
                goto end1;
            }
            if (dianxian[i].w8 == fact_two_obj[j].jd[1]) {
                k = s + fact_two_obj[j].flag - 1;
                e1x = fact_two_obj[j].x + fact_two_obj[j].pt2[k][0];
                e1y = fact_two_obj[j].y + fact_two_obj[j].pt2[k][1];
                goto end1;
            }
        }
        for (j = 0; j < 50; j++) {
            if (fact_ddszkg[j].w12 == 0)
                break;
            if (dianxian[i].w8 == fact_ddszkg[j].w24) {
                e1x = fact_ddszkg[j].w4 + fact_ddszkg[j].w28;
                e1y = fact_ddszkg[j].w8 + fact_ddszkg[j].w32;
                goto end1;
            }
            if (dianxian[i].w8 == fact_ddszkg[j].w36) {
                e1x = fact_ddszkg[j].w4 + fact_ddszkg[j].w40;
                e1y = fact_ddszkg[j].w8 + fact_ddszkg[j].w44;
                goto end1;
            }
            if (dianxian[i].w8 == fact_ddszkg[j].w56) {
                e1x = fact_ddszkg[j].w4 + fact_ddszkg[j].w60;
                e1y = fact_ddszkg[j].w8 + fact_ddszkg[j].w64;
                goto end1;
            }
        }
        for (j = 0; j < 50; j++) {
            if (fact_dcjdq[j].w12 == 0)
                break;
            if (dianxian[i].w8 == fact_dcjdq[j].w40) {
                e1x = fact_dcjdq[j].w4 + fact_dcjdq[j].w44;
                e1y = fact_dcjdq[j].w8 + fact_dcjdq[j].w48;
                goto end1;
            }
            if (dianxian[i].w8 == fact_dcjdq[j].w52) {
                e1x = fact_dcjdq[j].w4 + fact_dcjdq[j].w56;
                e1y = fact_dcjdq[j].w8 + fact_dcjdq[j].w60;
                goto end1;
            }
            if (dianxian[i].w8 == fact_dcjdq[j].w68) {
                e1x = fact_dcjdq[j].w4 + fact_dcjdq[j].w72;
                e1y = fact_dcjdq[j].w8 + fact_dcjdq[j].w76;
                goto end1;
            }
            if (dianxian[i].w8 == fact_dcjdq[j].w80) {
                e1x = fact_dcjdq[j].w4 + fact_dcjdq[j].w84;
                e1y = fact_dcjdq[j].w8 + fact_dcjdq[j].w88;
                goto end1;
            }
        }
        for (j = 0; j < 50; j++) {
            if (fact_hdbzq[j].w12 == 0)
                break;
            if (dianxian[i].w8 == fact_hdbzq[j].w96) {
                e1x = fact_hdbzq[j].w4 + fact_hdbzq[j].w100;
                e1y = fact_hdbzq[j].w8 + fact_hdbzq[j].w104;
                goto end1;
            }
            if (dianxian[i].w8 == fact_hdbzq[j].w124) {
                e1x = fact_hdbzq[j].w4 + fact_hdbzq[j].w116;
                e1y = fact_hdbzq[j].w8 + fact_hdbzq[j].w120;
                goto end1;
            }
            if (dianxian[i].w8 == fact_hdbzq[j].w128) {
                e1x = fact_hdbzq[j].w4 + fact_hdbzq[j].w132;
                e1y = fact_hdbzq[j].w8 + fact_hdbzq[j].w136;
                goto end1;
            }
            if (dianxian[i].w8 == fact_hdbzq[j].w156) {
                e1x = fact_hdbzq[j].w4 + fact_hdbzq[j].w148;
                e1y = fact_hdbzq[j].w8 + fact_hdbzq[j].w152;
                goto end1;
            }
        }
        for (j = 0; j < 200; j++) {
            if (fact_3_15vbiao[j].w32 == 0)
                break;
            if (dianxian[i].w8 == fact_3_15vbiao[j].w40) {
                e1x = fact_3_15vbiao[j].w4 + fact_3_15vbiao[j].w44;
                e1y = fact_3_15vbiao[j].w8 + fact_3_15vbiao[j].w48;
                goto end1;
            }
            if (dianxian[i].w8 == fact_3_15vbiao[j].w64) {
                e1x = fact_3_15vbiao[j].w4 + fact_3_15vbiao[j].w68;
                e1y = fact_3_15vbiao[j].w8 + fact_3_15vbiao[j].w72;
                goto end1;
            }
            if (dianxian[i].w8 == fact_3_15vbiao[j].w76) {
                e1x = fact_3_15vbiao[j].w4 + fact_3_15vbiao[j].w80;
                e1y = fact_3_15vbiao[j].w8 + fact_3_15vbiao[j].w84;
                goto end1;
            }
        }
        for (j = 0; j < 200; j++) {
            if (fact_06_3abiao[j].w32 == 0)
                break;
            if (dianxian[i].w8 == fact_06_3abiao[j].w40) {
                e1x = fact_06_3abiao[j].w4 + fact_06_3abiao[j].w44;
                e1y = fact_06_3abiao[j].w8 + fact_06_3abiao[j].w48;
                goto end1;
            }
            if (dianxian[i].w8 == fact_06_3abiao[j].w64) {
                e1x = fact_06_3abiao[j].w4 + fact_06_3abiao[j].w68;
                e1y = fact_06_3abiao[j].w8 + fact_06_3abiao[j].w72;
                goto end1;
            }
            if (dianxian[i].w8 == fact_06_3abiao[j].w76) {
                e1x = fact_06_3abiao[j].w4 + fact_06_3abiao[j].w80;
                e1y = fact_06_3abiao[j].w8 + fact_06_3abiao[j].w84;
                goto end1;
            }
        }
    end1:
        for (j = 0; j < 200; j++) {
            if (fact_two_obj[j].flag == 0)
                break;
            if (dianxian[i].w12 == fact_two_obj[j].jd[0]) {
                k = s + fact_two_obj[j].flag - 1;
                e2x = fact_two_obj[j].x + fact_two_obj[j].pt1[k][0];
                e2y = fact_two_obj[j].y + fact_two_obj[j].pt1[k][1];
                goto end2;
            }
            if (dianxian[i].w12 == fact_two_obj[j].jd[1]) {
                k = s + fact_two_obj[j].flag - 1;
                e2x = fact_two_obj[j].x + fact_two_obj[j].pt2[k][0];
                e2y = fact_two_obj[j].y + fact_two_obj[j].pt2[k][1];
                goto end2;
            }
        }
        for (j = 0; j < 50; j++) {
            if (fact_ddszkg[j].w12 == 0)
                break;
            if (dianxian[i].w12 == fact_ddszkg[j].w24) {
                e2x = fact_ddszkg[j].w4 + fact_ddszkg[j].w28;
                e2y = fact_ddszkg[j].w8 + fact_ddszkg[j].w32;
                goto end2;
            }
            if (dianxian[i].w12 == fact_ddszkg[j].w36) {
                e2x = fact_ddszkg[j].w4 + fact_ddszkg[j].w40;
                e2y = fact_ddszkg[j].w8 + fact_ddszkg[j].w44;
                goto end2;
            }
            if (dianxian[i].w12 == fact_ddszkg[j].w56) {
                e2x = fact_ddszkg[j].w4 + fact_ddszkg[j].w60;
                e2y = fact_ddszkg[j].w8 + fact_ddszkg[j].w64;
                goto end2;
            }
        }
        for (j = 0; j < 50; j++) {
            if (fact_dcjdq[j].w12 == 0)
                break;
            if (dianxian[i].w12 == fact_dcjdq[j].w40) {
                e2x = fact_dcjdq[j].w4 + fact_dcjdq[j].w44;
                e2y = fact_dcjdq[j].w8 + fact_dcjdq[j].w48;
                goto end2;
            }
            if (dianxian[i].w12 == fact_dcjdq[j].w52) {
                e2x = fact_dcjdq[j].w4 + fact_dcjdq[j].w56;
                e2y = fact_dcjdq[j].w8 + fact_dcjdq[j].w60;
                goto end2;
            }
            if (dianxian[i].w12 == fact_dcjdq[j].w68) {
                e2x = fact_dcjdq[j].w4 + fact_dcjdq[j].w72;
                e2y = fact_dcjdq[j].w8 + fact_dcjdq[j].w76;
                goto end2;
            }
            if (dianxian[i].w12 == fact_dcjdq[j].w80) {
                e2x = fact_dcjdq[j].w4 + fact_dcjdq[j].w84;
                e2y = fact_dcjdq[j].w8 + fact_dcjdq[j].w88;
                goto end2;
            }
        }
        for (j = 0; j < 50; j++) {
            if (fact_hdbzq[j].w12 == 0)
                break;
            if (dianxian[i].w12 == fact_hdbzq[j].w96) {
                e2x = fact_hdbzq[j].w4 + fact_hdbzq[j].w100;
                e2y = fact_hdbzq[j].w8 + fact_hdbzq[j].w104;
                goto end2;
            }
            if (dianxian[i].w12 == fact_hdbzq[j].w124) {
                e2x = fact_hdbzq[j].w4 + fact_hdbzq[j].w116;
                e2y = fact_hdbzq[j].w8 + fact_hdbzq[j].w120;
                goto end2;
            }
            if (dianxian[i].w12 == fact_hdbzq[j].w128) {
                e2x = fact_hdbzq[j].w4 + fact_hdbzq[j].w132;
                e2y = fact_hdbzq[j].w8 + fact_hdbzq[j].w136;
                goto end2;
            }
            if (dianxian[i].w12 == fact_hdbzq[j].w156) {
                e2x = fact_hdbzq[j].w4 + fact_hdbzq[j].w148;
                e2y = fact_hdbzq[j].w8 + fact_hdbzq[j].w152;
                goto end2;
            }
        }
        for (j = 0; j < 200; j++) {
            if (fact_3_15vbiao[j].w32 == 0)
                break;
            if (dianxian[i].w12 == fact_3_15vbiao[j].w40) {
                e2x = fact_3_15vbiao[j].w4 + fact_3_15vbiao[j].w44;
                e2y = fact_3_15vbiao[j].w8 + fact_3_15vbiao[j].w48;
                goto end2;
            }
            if (dianxian[i].w12 == fact_3_15vbiao[j].w64) {
                e2x = fact_3_15vbiao[j].w4 + fact_3_15vbiao[j].w68;
                e2y = fact_3_15vbiao[j].w8 + fact_3_15vbiao[j].w72;
                goto end2;
            }
            if (dianxian[i].w12 == fact_3_15vbiao[j].w76) {
                e2x = fact_3_15vbiao[j].w4 + fact_3_15vbiao[j].w80;
                e2y = fact_3_15vbiao[j].w8 + fact_3_15vbiao[j].w84;
                goto end2;
            }
        }
        for (j = 0; j < 200; j++) {
            if (fact_06_3abiao[j].w32 == 0)
                break;
            if (dianxian[i].w12 == fact_06_3abiao[j].w40) {
                e2x = fact_06_3abiao[j].w4 + fact_06_3abiao[j].w44;
                e2y = fact_06_3abiao[j].w8 + fact_06_3abiao[j].w48;
                goto end2;
            }
            if (dianxian[i].w12 == fact_06_3abiao[j].w64) {
                e2x = fact_06_3abiao[j].w4 + fact_06_3abiao[j].w68;
                e2y = fact_06_3abiao[j].w8 + fact_06_3abiao[j].w72;
                goto end2;
            }
            if (dianxian[i].w12 == fact_06_3abiao[j].w76) {
                e2x = fact_06_3abiao[j].w4 + fact_06_3abiao[j].w80;
                e2y = fact_06_3abiao[j].w8 + fact_06_3abiao[j].w84;
                goto end2;
            }
        }
    end2:
        int dir = 0;
        if (dianxian[i].d832 < -1e-06)
            dir = -1;
        else if (dianxian[i].d832 > 1e-06)
            dir = 1;
        if (dianxian[i].mode == 1) {
            m_painter.moveTo(e1x, e1y);
            for (k = 0; k < dianxian[i].w816; k++) {
                if (dir != 0 && draw_direct == 1) {
                    int mx, my;
                    float a;
                    if (k == 0) {
                        mx = (e1x + dianxian[i].pt[0][0]) / 2;
                        my = (e1y + dianxian[i].pt[0][1]) / 2;
                        a = xy_to_rad(dir * (dianxian[i].pt[0][0] - e1x), dir * (e1y - dianxian[i].pt[0][1]));
                    } else {
                        mx = (dianxian[i].pt[k - 1][0] + dianxian[i].pt[k][0]) / 2;
                        my = (dianxian[i].pt[k - 1][1] + dianxian[i].pt[k][1]) / 2;
                        a = xy_to_rad(dir * (dianxian[i].pt[k][0] - dianxian[i].pt[k - 1][0]),
                                      dir * (dianxian[i].pt[k - 1][1] - dianxian[i].pt[k][1]));
                    }
                    m_painter.moveTo((int)(mx + cos(a - 0.22) * -12.0), (int)(my + sin(a - 0.22) * 12.0));
                    m_painter.lineTo(mx, my);
                    m_painter.moveTo((int)(mx + cos(a + 0.22) * -12.0), (int)(my + sin(a + 0.22) * 12.0));
                    m_painter.lineTo(mx, my);
                }
                if (k == 0)
                    m_painter.moveTo(e1x, e1y);
                else
                    m_painter.moveTo(dianxian[i].pt[k - 1][0], dianxian[i].pt[k - 1][1]);
                m_painter.lineTo(dianxian[i].pt[k][0], dianxian[i].pt[k][1]);
            }
            int my, mx;
            float a;
            if (dianxian[i].w816 == 0) {
                mx = (e1x + e2x) / 2;
                my = (e1y + e2y) / 2;
                a = xy_to_rad(dir * (e2x - e1x), dir * (e1y - e2y));
            } else {
                mx = (dianxian[i].pt[dianxian[i].w816 - 1][0] + e2x) / 2;
                my = (dianxian[i].pt[dianxian[i].w816 - 1][1] + e2y) / 2;
                a = xy_to_rad(dir * (e2x - dianxian[i].pt[dianxian[i].w816 - 1][0]), dir * (dianxian[i].pt[dianxian[i].w816 - 1][1] - e2y));
            }
            m_painter.lineTo(e2x, e2y);
            if (dir != 0 && draw_direct == 1) {
                m_painter.moveTo((int)(mx + cos(a - 0.22) * -12.0), (int)(my + sin(a - 0.22) * 12.0));
                m_painter.lineTo(mx, my);
                m_painter.moveTo((int)(mx + cos(a + 0.22) * -12.0), (int)(my + sin(a + 0.22) * 12.0));
                m_painter.lineTo(mx, my);
            }
        } else if (dianxian[i].mode == 4) {
            int pt[103][2];
            for (j = 0; j < 103; j++) {
                pt[j][0] = 0;
                pt[j][1] = 0;
            }
            int n = dianxian[i].w816;
            pt[0][0] = e1x;
            pt[0][1] = e1y;
            for (j = 0; j < n; j++) {
                pt[j + 1][0] = dianxian[i].pt[j][0];
                pt[j + 1][1] = dianxian[i].pt[j][1];
            }
            int m = n + 1;
            pt[m][0] = e2x;
            pt[m][1] = e2y;
            int cnt;
            if (m % 3 == 1) {
                pt[n + 2][1] = e2y;
                pt[n + 3][1] = e2y;
                pt[n + 2][0] = e2x;
                pt[n + 3][0] = e2x;
                cnt = n + 4;
            } else if (m % 3 == 2) {
                pt[n + 2][0] = e2x;
                pt[n + 2][1] = e2y;
                pt[m][1] = pt[n][1];
                pt[m][0] = pt[n][0];
                cnt = n + 3;
            } else {
                cnt = n + 2;
            }
            QPointArray pa(cnt);
            for (j = 0; j < cnt; j++)
                pa.setPoint(j, pt[j][0], pt[j][1]);
            m_painter.drawQuadBezier(pa, 0);
            if (dir != 0 && draw_direct == 1) {
                for (j = 0; j < (cnt - 1) / 3; j++) {
                    /* the curve at t = 0.6 and t = 0.4 gives the direction,
                     * t = 0.5 the arrow's tip */
                    float x1 = pt[j * 3][0] * 8.0 / 125 + pt[j * 3 + 1][0] * 36.0 / 125 + pt[j * 3 + 2][0] * 54.0 / 125 + pt[j * 3 + 3][0] * 27.0 / 125;
                    float x2 = pt[j * 3][0] * 27.0 / 125 + pt[j * 3 + 1][0] * 54.0 / 125 + pt[j * 3 + 2][0] * 36.0 / 125 + pt[j * 3 + 3][0] * 8.0 / 125;
                    float y1 = pt[j * 3][1] * 8.0 / 125 + pt[j * 3 + 1][1] * 36.0 / 125 + pt[j * 3 + 2][1] * 54.0 / 125 + pt[j * 3 + 3][1] * 27.0 / 125;
                    float y2 = pt[j * 3][1] * 27.0 / 125 + pt[j * 3 + 1][1] * 54.0 / 125 + pt[j * 3 + 2][1] * 36.0 / 125 + pt[j * 3 + 3][1] * 8.0 / 125;
                    int my, mx;
                    mx = (int)(pt[j * 3][0] * 0.125 + pt[j * 3 + 1][0] * 3.0 * 0.125 + pt[j * 3 + 2][0] * 3.0 * 0.125 + pt[j * 3 + 3][0] * 0.125);
                    my = (int)(pt[j * 3][1] * 0.125 + pt[j * 3 + 1][1] * 3.0 * 0.125 + pt[j * 3 + 2][1] * 3.0 * 0.125 + pt[j * 3 + 3][1] * 0.125);
                    float a = xy_to_rad(dir * (x1 - x2), dir * -(y1 - y2));
                    m_painter.moveTo((int)(mx + cos(a - 0.22) * -12.0), (int)(my + sin(a - 0.22) * 12.0));
                    m_painter.lineTo(mx, my);
                    m_painter.moveTo((int)(mx + cos(a + 0.22) * -12.0), (int)(my + sin(a + 0.22) * 12.0));
                    m_painter.lineTo(mx, my);
                }
            }
        }
        if (adjust_dianxian_key == 1 && adjust_dianxian_no == i) {
            m_painter.setPen(Qt::red);
            m_painter.setBrush(Qt::red);
        } else {
            m_painter.setPen(QColor(180, 180, 50));
            m_painter.setBrush(QColor(180, 180, 50));
        }
        for (k = 0; k < dianxian[i].w816; k++)
            m_painter.drawEllipse(dianxian[i].pt[k][0] - 3, dianxian[i].pt[k][1] - 3, 6, 6);
    }
}

void VLEDraw::DrawWeiAnBiao(int i)
{
    if (show_sign == 0) {
        m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[0][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[0][1] + 1,
                            *bmp_fact_two_obj[i]);
        int r = (int)(fact_two_obj[i].d256 + 0.5);
        switch (r) {
        case 1: {
            m_painter.setBrush(Qt::NoBrush);
            m_painter.setPen(Qt::black);
            m_painter.TextOut(fact_two_obj[i].x - 28, fact_two_obj[i].y - 20, QString("0"));
            m_painter.TextOut(fact_two_obj[i].x - 20, fact_two_obj[i].y - 30, QString("100"));
            m_painter.TextOut(fact_two_obj[i].x + 2, fact_two_obj[i].y - 30, QString("200"));
            m_painter.TextOut(fact_two_obj[i].x + 17, fact_two_obj[i].y - 20, QString("300"));
            m_painter.TextOut(fact_two_obj[i].x - 6, fact_two_obj[i].y - 8, tr("\xa6\xcc" "A"));
            float v = -(float)fact_two_obj[i].d304;
            float p = v / 0.0003 * 107.328;
            float ang = 144.744 - p;
            double rad;
            if (ang > 150)
                rad = 2.6179938779914944;
            else if (ang < 30)
                rad = 0.5235987755982988;
            else
                rad = ang * 3.141592653589793 / 180.0;
            float cx = cos(rad) * 60.0 * 60.0 / 120.0;
            float sy = sin(rad) * 60.0 * 54.0 / 108.0;
            m_painter.setPen(Qt::red);
            m_painter.moveTo(fact_two_obj[i].x - 1, fact_two_obj[i].y + 8);
            m_painter.lineTo((int)(cx + (fact_two_obj[i].x - 1)),
                             (int)((fact_two_obj[i].y + 8) - sy));
            break;
        }
        case 2: {
            m_painter.setBrush(Qt::NoBrush);
            m_painter.setPen(Qt::black);
            m_painter.TextOut(fact_two_obj[i].x - 28, fact_two_obj[i].y - 20, QString("0"));
            m_painter.TextOut(fact_two_obj[i].x - 19, fact_two_obj[i].y - 30, QString("10"));
            m_painter.TextOut(fact_two_obj[i].x + 3, fact_two_obj[i].y - 30, QString("20"));
            m_painter.TextOut(fact_two_obj[i].x + 19, fact_two_obj[i].y - 20, QString("30"));
            m_painter.TextOut(fact_two_obj[i].x - 6, fact_two_obj[i].y - 8, QString("mV"));
            float v = -fact_two_obj[i].d304 * fact_two_obj[i].d232;
            float p = v / 0.03 * 107.328;
            float ang = 144.744 - p;
            double rad;
            if (ang > 150)
                rad = 2.6179938779914944;       /* 150 degrees */
            else if (ang < 30)
                rad = 0.5235987755982988;       /* 30 degrees */
            else
                rad = ang * 3.141592653589793 / 180.0;
            float cx = cos(rad) * 60.0 * 60.0 / 120.0;
            float sy = sin(rad) * 60.0 * 54.0 / 108.0;
            m_painter.setPen(Qt::red);
            m_painter.moveTo(fact_two_obj[i].x - 1, fact_two_obj[i].y + 8);
            m_painter.lineTo((int)(cx + (fact_two_obj[i].x - 1)),
                             (int)((fact_two_obj[i].y + 8) - sy));
            break;
        }
        case 3: {
            m_painter.setBrush(Qt::NoBrush);
            m_painter.setPen(Qt::black);
            m_painter.TextOut(fact_two_obj[i].x - 29, fact_two_obj[i].y - 20, QString("500"));
            m_painter.TextOut(fact_two_obj[i].x - 19, fact_two_obj[i].y - 30, QString("40"));
            m_painter.TextOut(fact_two_obj[i].x + 4, fact_two_obj[i].y - 30, QString("10"));
            m_painter.TextOut(fact_two_obj[i].x + 19, fact_two_obj[i].y - 20, QString("0"));
            m_painter.TextOut(fact_two_obj[i].x - 5, fact_two_obj[i].y - 8, tr("\xa6\xb8"));
            float v = fact_two_obj[i].d304 * 22.523 * 116.0;
            float ang = 150 - v;
            double rad;
            if (ang > 150)
                rad = 2.6179938779914944;
            else if (ang < 30)
                rad = 0.5235987755982988;
            else
                rad = ang * 3.141592653589793 / 180.0;
            float cx = cos(rad) * 60.0 * 60.0 / 120.0;
            float sy = sin(rad) * 60.0 * 54.0 / 108.0;
            m_painter.setPen(Qt::red);
            m_painter.moveTo(fact_two_obj[i].x - 1, fact_two_obj[i].y + 8);
            m_painter.lineTo((int)(cx + (fact_two_obj[i].x - 1)),
                             (int)((fact_two_obj[i].y + 8) - sy));
            break;
        }
        }
    } else {
        m_painter.setPen(QPen(Qt::black, 1, Qt::SolidLine));
        m_painter.setBrush(Qt::NoBrush);
        m_painter.Ellipse(fact_two_obj[i].x - 5, fact_two_obj[i].y + 19,
                          fact_two_obj[i].x + 6, fact_two_obj[i].y + 31);
        m_painter.setBrush(Qt::NoBrush);
        switch ((int)(fact_two_obj[i].d256 + 0.5)) {
        case 1:
            m_painter.TextOut(fact_two_obj[i].x - 5, fact_two_obj[i].y + 6, tr("\xa6\xcc" "A"));
            break;
        case 2:
            m_painter.TextOut(fact_two_obj[i].x - 5, fact_two_obj[i].y + 6, QString("mV"));
            break;
        case 3:
            m_painter.TextOut(fact_two_obj[i].x - 3, fact_two_obj[i].y + 17, tr("\xa6\xb8"));
            break;
        }
        m_painter.moveTo(fact_two_obj[i].x + 6, fact_two_obj[i].y + 25);
        m_painter.lineTo(fact_two_obj[i].x + 18, fact_two_obj[i].y + 25);
        m_painter.moveTo(fact_two_obj[i].x - 5, fact_two_obj[i].y + 25);
        m_painter.lineTo(fact_two_obj[i].x - 19, fact_two_obj[i].y + 25);
        m_painter.moveTo(fact_two_obj[i].x + fact_two_obj[i].pt1[0][0], fact_two_obj[i].y + 23);
        m_painter.lineTo(fact_two_obj[i].x + fact_two_obj[i].pt1[0][0], fact_two_obj[i].y + 27);
        m_painter.moveTo(fact_two_obj[i].x + fact_two_obj[i].pt2[0][0], fact_two_obj[i].y + 23);
        m_painter.lineTo(fact_two_obj[i].x + fact_two_obj[i].pt2[0][0], fact_two_obj[i].y + 27);
    }
    if (adjust_key == 55 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        int k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}

void VLEDraw::Draw_oumubiao(int i)
{
    QString s;
    if (show_sign == 0) {
        int k = fact_two_obj[i].flag - 1;
        m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] + 1,
                            *bmp_fact_two_obj[i]);
        double a = fabs(fact_two_obj[i].d304);
        float r;
        if (fact_two_obj[i].d304 < 1e-10)
            r = 10000000000.0;
        else
            r = fabs((float)((a * -10.0 + 1.0) / a));
        if (r < 0.00001) {
            s = "0.00";
        } else if (r > 10000000000.0f) {
            s = "max";
        } else {
            char buf[20];
            gcvt(r, 3, buf);
            s = buf;
        }
        m_painter.setPen(Qt::black);
        m_painter.setBrush(Qt::black);
        m_painter.Rectangle(fact_two_obj[i].x - 14, fact_two_obj[i].y - 2,
                            fact_two_obj[i].x + 14, fact_two_obj[i].y + 6);
        m_painter.setPen(QColor(0xffff00));
        m_painter.TextOut(fact_two_obj[i].x - 14, fact_two_obj[i].y - 7, s);
    } else {
        m_painter.setPen(QPen(Qt::black, 1, Qt::SolidLine));
        m_painter.setBrush(Qt::NoBrush);
        m_painter.Ellipse(fact_two_obj[i].x - 5, fact_two_obj[i].y + 9,
                          fact_two_obj[i].x + 6, fact_two_obj[i].y + 21);
        m_painter.setBrush(Qt::NoBrush);
        m_painter.TextOut(fact_two_obj[i].x - 3, fact_two_obj[i].y + 7, tr("\xa6\xb8"));   /* Ω */
        m_painter.moveTo(fact_two_obj[i].x + 6, fact_two_obj[i].y + 15);
        m_painter.lineTo(fact_two_obj[i].x + 10, fact_two_obj[i].y + 15);
        m_painter.moveTo(fact_two_obj[i].x - 6, fact_two_obj[i].y + 15);
        m_painter.lineTo(fact_two_obj[i].x - 10, fact_two_obj[i].y + 15);
        m_painter.moveTo(fact_two_obj[i].x + fact_two_obj[i].pt1[0][0], fact_two_obj[i].y + 13);
        m_painter.lineTo(fact_two_obj[i].x + fact_two_obj[i].pt1[0][0], fact_two_obj[i].y + 17);
        m_painter.moveTo(fact_two_obj[i].x + fact_two_obj[i].pt2[0][0], fact_two_obj[i].y + 13);
        m_painter.lineTo(fact_two_obj[i].x + fact_two_obj[i].pt2[0][0], fact_two_obj[i].y + 17);
    }
    if (adjust_key == 53 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        int k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}
void VLEDraw::Draw_lmdlj(int i)
{
    if (show_sign != 0) {
        m_painter.setPen(QPen(Qt::black, 1, Qt::SolidLine));
        m_painter.setBrush(Qt::NoBrush);
        m_painter.Ellipse(fact_two_obj[i].x - 7, fact_two_obj[i].y + 18,
                          fact_two_obj[i].x + 5, fact_two_obj[i].y + 30);
        m_painter.setBrush(Qt::NoBrush);
        m_painter.TextOut(fact_two_obj[i].x - 4, fact_two_obj[i].y + 15, QString("G"));
        m_painter.moveTo(fact_two_obj[i].x + 5, fact_two_obj[i].y + 24);
        m_painter.lineTo(fact_two_obj[i].x + 18, fact_two_obj[i].y + 24);
        m_painter.moveTo(fact_two_obj[i].x - 7, fact_two_obj[i].y + 24);
        m_painter.lineTo(fact_two_obj[i].x - 23, fact_two_obj[i].y + 24);
        m_painter.moveTo(fact_two_obj[i].x - 18, fact_two_obj[i].y + 22);
        m_painter.lineTo(fact_two_obj[i].x - 18, fact_two_obj[i].y + 26);
        m_painter.moveTo(fact_two_obj[i].x + 16, fact_two_obj[i].y + 22);
        m_painter.lineTo(fact_two_obj[i].x + 16, fact_two_obj[i].y + 26);
        m_painter.setPenWidth(1);
    } else {
        if (fact_two_obj[i].flag == 1)
            m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[0][0],
                                fact_two_obj[i].y - fact_two_obj[i].pt3[0][1] + 1, bmp_dianliuji);
        else if (fact_two_obj[i].flag == 2)
            m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[1][0],
                                fact_two_obj[i].y - fact_two_obj[i].pt3[1][1] + 1, bmp_dianliuji2);
        float v = -fact_two_obj[i].d304 * fact_two_obj[i].d256;
        v = v / 6;
        float p = v * 10000.0 * 110.328;
        float q = 143.664 - p;
        float ang = q - 53.664;
        double rad;
        if (ang > 150)
            rad = 2.6179938779914944;       /* 150 degrees */
        else if (ang < 30)
            rad = 0.5235987755982988;       /* 30 degrees */
        else
            rad = ang * 3.141592653589793 / 180.0;
        float cx = cos(rad) * 60.0 / 2;
        float sy = sin(rad) * 60.0 / 2;
        m_painter.setPen(Qt::red);
        m_painter.moveTo(fact_two_obj[i].x - 1, fact_two_obj[i].y + 8);
        m_painter.lineTo((int)(cx + (fact_two_obj[i].x - 1)),
                         (int)((fact_two_obj[i].y + 8) - sy));
    }
    if (adjust_key == 52 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        int k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}

void VLEDraw::Draw_dianliubiao(int i)
{
    QString s;
    if (show_sign == 0) {
        int k = fact_two_obj[i].flag - 1;
        m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] + 1,
                            *bmp_fact_two_obj[i]);
        double a = fabs(fact_two_obj[i].d304);
        if (a < 0.0001) {
            s = "0.00";
        } else if (a > 100000000.0) {
            s = "max err";
        } else {
            char buf[20];
            gcvt(-fact_two_obj[i].d304, 4, buf);
            s = buf;
        }
        m_painter.setPen(Qt::black);
        m_painter.setBrush(Qt::black);
        m_painter.Rectangle(fact_two_obj[i].x - 14, fact_two_obj[i].y - 2,
                            fact_two_obj[i].x + 14, fact_two_obj[i].y + 6);
        m_painter.setPen(QColor(0xffff00));
        m_painter.TextOut(fact_two_obj[i].x - 13, fact_two_obj[i].y - 6, s);
    } else {
        m_painter.setPen(QPen(Qt::black, 1, Qt::SolidLine));
        m_painter.setBrush(Qt::NoBrush);
        m_painter.Ellipse(fact_two_obj[i].x - 5, fact_two_obj[i].y + 9,
                          fact_two_obj[i].x + 6, fact_two_obj[i].y + 21);
        m_painter.setBrush(Qt::NoBrush);
        m_painter.TextOut(fact_two_obj[i].x - 2, fact_two_obj[i].y + 7, QString("A"));
        m_painter.moveTo(fact_two_obj[i].x + 6, fact_two_obj[i].y + 15);
        m_painter.lineTo(fact_two_obj[i].x + 10, fact_two_obj[i].y + 15);
        m_painter.moveTo(fact_two_obj[i].x - 6, fact_two_obj[i].y + 15);
        m_painter.lineTo(fact_two_obj[i].x - 10, fact_two_obj[i].y + 15);
        m_painter.moveTo(fact_two_obj[i].x + fact_two_obj[i].pt1[0][0], fact_two_obj[i].y + 14);
        m_painter.lineTo(fact_two_obj[i].x + fact_two_obj[i].pt1[0][0], fact_two_obj[i].y + 16);
        m_painter.moveTo(fact_two_obj[i].x + fact_two_obj[i].pt2[0][0], fact_two_obj[i].y + 14);
        m_painter.lineTo(fact_two_obj[i].x + fact_two_obj[i].pt2[0][0], fact_two_obj[i].y + 16);
    }
    if (adjust_key == 5 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        int k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}

void VLEDraw::Draw_dianyabiao(int i)
{
    QString s;
    if (show_sign == 0) {
        int k = fact_two_obj[i].flag - 1;
        m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] + 1,
                            *bmp_fact_two_obj[i]);
        float v = fact_two_obj[i].d296 - fact_two_obj[i].d288;
        if (fabs(v) < 0.0001) {
            s = "0.00";
        } else if (fabs(v) > 100000000.0f) {
            s = "max err";
        } else {
            char buf[20];
            gcvt(v, 4, buf);
            s = buf;
        }
        m_painter.setPen(Qt::black);
        m_painter.setBrush(Qt::black);
        m_painter.Rectangle(fact_two_obj[i].x - 14, fact_two_obj[i].y - 2,
                            fact_two_obj[i].x + 14, fact_two_obj[i].y + 6);
        m_painter.setPen(QColor(0xffff00));
        m_painter.TextOut(fact_two_obj[i].x - 13, fact_two_obj[i].y - 6, s);
    } else {
        m_painter.setPen(QPen(Qt::black, 1, Qt::SolidLine));
        m_painter.setBrush(Qt::NoBrush);
        m_painter.Ellipse(fact_two_obj[i].x - 5, fact_two_obj[i].y + 9,
                          fact_two_obj[i].x + 6, fact_two_obj[i].y + 21);
        m_painter.setBrush(Qt::NoBrush);
        m_painter.TextOut(fact_two_obj[i].x - 2, fact_two_obj[i].y + 7, QString("V"));
        m_painter.moveTo(fact_two_obj[i].x + 6, fact_two_obj[i].y + 15);
        m_painter.lineTo(fact_two_obj[i].x + 10, fact_two_obj[i].y + 15);
        m_painter.moveTo(fact_two_obj[i].x - 6, fact_two_obj[i].y + 15);
        m_painter.lineTo(fact_two_obj[i].x - 10, fact_two_obj[i].y + 15);
        m_painter.moveTo(fact_two_obj[i].x + fact_two_obj[i].pt1[0][0], fact_two_obj[i].y + 14);
        m_painter.lineTo(fact_two_obj[i].x + fact_two_obj[i].pt1[0][0], fact_two_obj[i].y + 16);
        m_painter.moveTo(fact_two_obj[i].x + fact_two_obj[i].pt2[0][0], fact_two_obj[i].y + 14);
        m_painter.lineTo(fact_two_obj[i].x + fact_two_obj[i].pt2[0][0], fact_two_obj[i].y + 16);
        m_painter.setPenWidth(1);
    }
    if (adjust_key == 4 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        int k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}
QString str_bl_to_str(const QString& s);   /* vlcal.cpp */
void VLEDraw::drawZhuShi(ZHU_SHI_S& z, bool sel, int dx, int dy)
{
    QString t;
    QString line;
    m_painter.setBrush(Qt::NoBrush);
    m_painter.setPen(QColor((QRgb)z.w24));
    int k = 0;
    int maxw = 0;
    while (k < z.lines.count()) {
        line = str_bl_to_str(z.lines[k]);
        char buf[1000];
        char tok[1000];
        strcpy(buf, QTextCodec::codecForName("GBK", 0)->fromUnicode(line));
        int len = strlen(buf);
        int x = dx + z.x;
        int y = (int)(z.y + fabs(z.w28 * 1.1 * (k + 1)) + dy);
        tok[0] = 0;
        int n = 0;
        int j = 0;
        while (j < len) {
            char c = buf[j];
            if ((c == '\xa8' && buf[j + 1] == 'T')
                || c == '+' || c == '-' || (c >= '0' && c <= '9')) {
                if (n != 0) {
                    t = QTextCodec::codecForName("GBK", 0)->toUnicode(tok);
                    m_painter.drawText(x, y, t);
                    x += m_painter.TextWidth(t);
                    tok[0] = 0;
                }
                int type = 0;
                if (buf[j] == '+' || buf[j] == '-') {
                    if (j != 0 && buf[j - 1] != ' '
                        && (buf[j + 1] == ' ' || buf[j + 1] == 0 || buf[j + 1] == '+' || buf[j + 1] == '-'))
                        type = 1;
                } else if (buf[j] >= '0' && buf[j] <= '9') {
                    if (j != 0 && buf[j - 1] != ' ') {
                        if (buf[j + 1] == '+' || buf[j + 1] == '-')
                            type = 1;
                        else if ((buf[j - 1] >= 'A' && buf[j - 1] <= 'Z') || (buf[j - 1] >= 'a' && buf[j - 1] <= 'z') || buf[j - 1] == ']' || buf[j - 1] == ')')
                            type = 2;
                    }
                } else if (buf[j] == '\xa8' && buf[j + 1] == 'T')
                    type = 3;
                switch (type) {
                case 3: {
                    m_painter.drawText(x, y, tr("\xa8T\xa8T"));
                    int w = m_painter.TextWidth(tr("\xa8T\xa8T"));
                    j += 2;
                    int m = 0;
                    while (j < len) {
                        tok[m] = buf[j];
                        if (tok[m] == ' ')
                            break;
                        j++;
                        m++;
                    }
                    tok[m] = 0;
                    t = QTextCodec::codecForName("GBK", 0)->toUnicode(tok);
                    int tw = m_painter.TextWidth(t);
                    x += w;
                    m_painter.drawText(x - w + (w - tw) / 2, (int)(y - 6.0), t);
                    j = j + 1;
                    n = 0;
                    break;
                }
                case 0:
                    tok[0] = c;
                    tok[1] = 0;
                    t = QTextCodec::codecForName("GBK", 0)->toUnicode(tok);
                    m_painter.drawText(x, y, t);
                    x += m_painter.TextWidth(t);
                    j++;
                    n = 0;
                    tok[0] = 0;
                    break;
                case 1:
                    tok[0] = c;
                    tok[1] = 0;
                    t = QTextCodec::codecForName("GBK", 0)->toUnicode(tok);
                    m_painter.drawText(x, (int)(y + fabs((double)m_painter.TextHeight()) * -0.25), t);
                    x += m_painter.TextWidth(t);
                    j++;
                    n = 0;
                    tok[0] = 0;
                    break;
                case 2:
                    tok[0] = c;
                    tok[1] = 0;
                    t = QTextCodec::codecForName("GBK", 0)->toUnicode(tok);
                    m_painter.drawText(x, (int)(y + fabs((double)m_painter.TextHeight()) / 1.5), t);
                    x += m_painter.TextWidth(t);
                    j++;
                    n = 0;
                    tok[0] = 0;
                    break;
                }
            } else {
                tok[n] = c;
                n++;
                tok[n] = 0;
                j++;
            }
        }
        if (n != 0) {
            t = QTextCodec::codecForName("GBK", 0)->toUnicode(tok);
            m_painter.drawText(x, y, t);
            x += m_painter.TextWidth(t);
            tok[0] = 0;
        }
        int lw = x - (dx + z.x);
        if (lw > maxw)
            maxw = lw;
        k++;
    }
    z.w12 = maxw;
    if (sel && z.lines.count() != 0) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        m_painter.Rectangle(dx + z.x - 2, dy + z.y,
                            dx + z.x + 1 + z.w12, dy + z.y + z.w16);
    }
}

void VLEDraw::Draw_zhu_shi_s()
{
    for (int i = 0; i < 100; i++) {
        if (zhu_shi_s[i].flag == 0)
            return;
        int sel = adjust_key == 1000 ? (i == just_obj_no) : 0;   /* an int
                                   * temporary: the vendor's xor operand order */
        drawZhuShi(zhu_shi_s[i], sel, 0, 0);
    }
}

void VLEDraw::Draw_pic()
{
    for (int i = 0; i < 200; i++) {
        if (pic[i].flag == 0)
            break;
        m_painter.drawImage(pic[i].x - pic[i].img->width() / 2,
                            pic[i].y - pic[i].img->height() / 2, *pic[i].img);
        if (adjust_key == 4000 && just_obj_no == i) {
            m_painter.setPen(Qt::red);
            m_painter.setBrush(Qt::NoBrush);      /* the selection frame */
            m_painter.Rectangle(pic[i].x - pic[i].img->width() / 2,
                                pic[i].y - pic[i].img->height() / 2,
                                pic[i].x + pic[i].img->width() / 2,
                                pic[i].y + pic[i].img->height() / 2);
        }
    }
}
void VLEDraw::Draw_xianquan_and_citie(int i)
{
    /* The record is re-addressed after every call, as in the vendor.
     * dx/dy (the coil half-size) sit at pt3[k][0] and pt3[k][1]
     * with k = flag - 1 (a local, as in Draw_dianyuan: it keeps the -1
     * in the index). */

    /* IMAGE 1, the magnet: the sign of d272 picks citie0/citie1. */
    if (fact_two_obj[i].d272 >= 0.0)
        m_painter.drawImage(fact_two_obj[i].x - 16, (int)(fact_two_obj[i].y - fact_two_obj[i].d256),
                            bmp_citie0, 0, 0, -1, -1);
    else
        m_painter.drawImage(fact_two_obj[i].x - 16, (int)(fact_two_obj[i].y - fact_two_obj[i].d256),
                            bmp_citie1, 0, 0, -1, -1);

    /* IMAGE 2, the coil: the sign of d264 picks xianquan0/xianquan1;
     * y is one pixel below the top of the coil rectangle. */
    int k;
    if (fact_two_obj[i].d264 >= 0.0) {
        k = fact_two_obj[i].flag - 1;
        m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] + 1,
                            bmp_xianquan0, 0, 0, -1, -1);
    } else {
        k = fact_two_obj[i].flag - 1;
        m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] + 1,
                            bmp_xianquan1, 0, 0, -1, -1);
    }

    /* The selection frame around the coil (type-91 marker). */
    if (adjust_key == 91 && just_obj_no == i) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}
void VLEDraw::Draw_06_3abiao()
{
    for (int i = 0; i < 200; i++) {
        if (fact_06_3abiao[i].w32 == 0)
            return;
        if (show_sign == 0) {
            if (fact_06_3abiao[i].w32 == 1)
                m_painter.drawImage(fact_06_3abiao[i].w4 - 30, fact_06_3abiao[i].w8 - 27, bmp_06_3liu);
            else if (fact_06_3abiao[i].w32 == 2)
                m_painter.drawImage(fact_06_3abiao[i].w4 - 30, fact_06_3abiao[i].w8 - 27, bmp_06_3liu2);
            float v = (fact_06_3abiao[i].d112 - fact_06_3abiao[i].d88) / fact_06_3abiao[i].d16;
            float d = v / 3.0 * 107.328;
            float ang = 143.664 - d;
            double rad;
            if (ang > 150)
                rad = 2.6179938779914944;       /* 150 degrees */
            else if (ang < 30)
                rad = 0.5235987755982988;       /* 30 degrees */
            else
                rad = ang * 3.141592653589793 / 180.0;
            double cx = cos(rad) * 60.0 / 2;
            double sy = sin(rad) * 60.0 / 2;
            m_painter.setPen(Qt::red);
            m_painter.moveTo(fact_06_3abiao[i].w4 - 1, fact_06_3abiao[i].w8 + 8);
            m_painter.lineTo((int)((float)cx + (float)(fact_06_3abiao[i].w4 - 1)),
                             (int)((float)(fact_06_3abiao[i].w8 + 8) - (float)sy));
        } else {
            m_painter.setPen(QPen(Qt::black, 1, Qt::SolidLine));
            m_painter.setBrush(Qt::NoBrush);
            m_painter.Ellipse(fact_06_3abiao[i].w4 - 13, fact_06_3abiao[i].w8 + 18, fact_06_3abiao[i].w4 - 1, fact_06_3abiao[i].w8 + 30);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut(fact_06_3abiao[i].w4 - 10, fact_06_3abiao[i].w8 + 15, QString("A"));
            m_painter.moveTo(fact_06_3abiao[i].w4 - 1, fact_06_3abiao[i].w8 + 24);
            m_painter.lineTo(fact_06_3abiao[i].w4 + 20, fact_06_3abiao[i].w8 + 24);
            m_painter.moveTo(fact_06_3abiao[i].w4 - 13, fact_06_3abiao[i].w8 + 24);
            m_painter.lineTo(fact_06_3abiao[i].w4 - 21, fact_06_3abiao[i].w8 + 24);
            m_painter.moveTo(fact_06_3abiao[i].w4 - 18, fact_06_3abiao[i].w8 + 23);
            m_painter.lineTo(fact_06_3abiao[i].w4 - 18, fact_06_3abiao[i].w8 + 25);
            m_painter.moveTo(fact_06_3abiao[i].w4 + 3, fact_06_3abiao[i].w8 + 23);
            m_painter.lineTo(fact_06_3abiao[i].w4 + 3, fact_06_3abiao[i].w8 + 25);
            m_painter.moveTo(fact_06_3abiao[i].w4 + 16, fact_06_3abiao[i].w8 + 23);
            m_painter.lineTo(fact_06_3abiao[i].w4 + 16, fact_06_3abiao[i].w8 + 25);
        }
        if (adjust_key == 51 && i == just_obj_no) {
            m_painter.setBrush(Qt::NoBrush);
            m_painter.setPen(Qt::red);
            m_painter.Rectangle(fact_06_3abiao[i].w4 - 30, fact_06_3abiao[i].w8 - 27, fact_06_3abiao[i].w4 + 30, fact_06_3abiao[i].w8 + 27);
        }
        if (show_sign == 0) {
            QPen pen = m_painter.pen();
            QBrush brush = m_painter.brush();
            m_painter.setPen(Qt::black);
            m_painter.setBrush(Qt::yellow);
            m_painter.setPenWidth(1);
            m_painter.Ellipse(fact_06_3abiao[i].w4 + fact_06_3abiao[i].w44 - 3, fact_06_3abiao[i].w8 + fact_06_3abiao[i].w48 - 3,
                              fact_06_3abiao[i].w4 + fact_06_3abiao[i].w44 + 3, fact_06_3abiao[i].w8 + fact_06_3abiao[i].w48 + 3);
            m_painter.Ellipse(fact_06_3abiao[i].w4 + fact_06_3abiao[i].w68 - 3, fact_06_3abiao[i].w8 + fact_06_3abiao[i].w72 - 3,
                              fact_06_3abiao[i].w4 + fact_06_3abiao[i].w68 + 3, fact_06_3abiao[i].w8 + fact_06_3abiao[i].w72 + 3);
            m_painter.Ellipse(fact_06_3abiao[i].w4 + fact_06_3abiao[i].w80 - 3, fact_06_3abiao[i].w8 + fact_06_3abiao[i].w84 - 3,
                              fact_06_3abiao[i].w4 + fact_06_3abiao[i].w80 + 3, fact_06_3abiao[i].w8 + fact_06_3abiao[i].w84 + 3);
            m_painter.setPen(pen);
            m_painter.setBrush(brush);
        }
    }
}

void VLEDraw::Draw_3_15vbiao()
{
    for (int i = 0; i < 200; i++) {
        if (fact_3_15vbiao[i].w32 == 0)
            return;
        if (show_sign == 0) {
            if (fact_3_15vbiao[i].w32 == 1)
                m_painter.drawImage(fact_3_15vbiao[i].w4 - 30, fact_3_15vbiao[i].w8 - 27, bmp_3_15ya);
            else if (fact_3_15vbiao[i].w32 == 2)
                m_painter.drawImage(fact_3_15vbiao[i].w4 - 30, fact_3_15vbiao[i].w8 - 27, bmp_3_15ya2);
            float v = fact_3_15vbiao[i].d96 - fact_3_15vbiao[i].d88;
            float d = v / 3.0 * 107.328;
            float ang = 143.664 - d;
            double rad;
            if (ang > 150)
                rad = 2.6179938779914944;       /* 150 degrees */
            else if (ang < 30)
                rad = 0.5235987755982988;       /* 30 degrees */
            else
                rad = ang * 3.141592653589793 / 180.0;
            double cx = cos(rad) * 60.0 / 2;
            double sy = sin(rad) * 60.0 / 2;
            m_painter.setPen(Qt::red);
            m_painter.moveTo(fact_3_15vbiao[i].w4 - 1, fact_3_15vbiao[i].w8 + 8);
            m_painter.lineTo((int)((float)cx + (float)(fact_3_15vbiao[i].w4 - 1)),
                             (int)((float)(fact_3_15vbiao[i].w8 + 8) - (float)sy));
        } else {
            m_painter.setPen(QPen(Qt::black, 1, Qt::SolidLine));
            m_painter.setBrush(Qt::NoBrush);
            m_painter.Ellipse(fact_3_15vbiao[i].w4 - 13, fact_3_15vbiao[i].w8 + 18, fact_3_15vbiao[i].w4 - 1, fact_3_15vbiao[i].w8 + 30);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut(fact_3_15vbiao[i].w4 - 10, fact_3_15vbiao[i].w8 + 16, QString("V"));
            m_painter.moveTo(fact_3_15vbiao[i].w4 - 1, fact_3_15vbiao[i].w8 + 24);
            m_painter.lineTo(fact_3_15vbiao[i].w4 + 20, fact_3_15vbiao[i].w8 + 24);
            m_painter.moveTo(fact_3_15vbiao[i].w4 - 13, fact_3_15vbiao[i].w8 + 24);
            m_painter.lineTo(fact_3_15vbiao[i].w4 - 21, fact_3_15vbiao[i].w8 + 24);
            m_painter.moveTo(fact_3_15vbiao[i].w4 - 18, fact_3_15vbiao[i].w8 + 23);
            m_painter.lineTo(fact_3_15vbiao[i].w4 - 18, fact_3_15vbiao[i].w8 + 25);
            m_painter.moveTo(fact_3_15vbiao[i].w4 + 3, fact_3_15vbiao[i].w8 + 23);
            m_painter.lineTo(fact_3_15vbiao[i].w4 + 3, fact_3_15vbiao[i].w8 + 25);
            m_painter.moveTo(fact_3_15vbiao[i].w4 + 16, fact_3_15vbiao[i].w8 + 23);
            m_painter.lineTo(fact_3_15vbiao[i].w4 + 16, fact_3_15vbiao[i].w8 + 25);
            m_painter.setPenWidth(1);
        }
        if (adjust_key == 41 && i == just_obj_no) {
            m_painter.setBrush(Qt::NoBrush);
            m_painter.setPen(Qt::red);
            m_painter.Rectangle(fact_3_15vbiao[i].w4 - 30, fact_3_15vbiao[i].w8 - 27, fact_3_15vbiao[i].w4 + 30, fact_3_15vbiao[i].w8 + 27);
        }
        if (show_sign == 0) {
            QPen pen = m_painter.pen();
            QBrush brush = m_painter.brush();
            m_painter.setPen(Qt::black);
            m_painter.setBrush(Qt::yellow);
            m_painter.setPenWidth(1);
            m_painter.Ellipse(fact_3_15vbiao[i].w4 + fact_3_15vbiao[i].w44 - 3, fact_3_15vbiao[i].w8 + fact_3_15vbiao[i].w48 - 3,
                              fact_3_15vbiao[i].w4 + fact_3_15vbiao[i].w44 + 3, fact_3_15vbiao[i].w8 + fact_3_15vbiao[i].w48 + 3);
            m_painter.Ellipse(fact_3_15vbiao[i].w4 + fact_3_15vbiao[i].w68 - 3, fact_3_15vbiao[i].w8 + fact_3_15vbiao[i].w72 - 3,
                              fact_3_15vbiao[i].w4 + fact_3_15vbiao[i].w68 + 3, fact_3_15vbiao[i].w8 + fact_3_15vbiao[i].w72 + 3);
            m_painter.Ellipse(fact_3_15vbiao[i].w4 + fact_3_15vbiao[i].w80 - 3, fact_3_15vbiao[i].w8 + fact_3_15vbiao[i].w84 - 3,
                              fact_3_15vbiao[i].w4 + fact_3_15vbiao[i].w80 + 3, fact_3_15vbiao[i].w8 + fact_3_15vbiao[i].w84 + 3);
            m_painter.setPen(pen);
            m_painter.setBrush(brush);
        }
    }
}

void VLEDraw::Draw_diandeng(int i)
{
    if (fabs(fact_two_obj[i].d304) > fact_two_obj[i].d248) {
        need_redo = 1;
        fact_two_obj[i].w16 = 1;
    }
    if (show_sign == 0) {
        if (fact_two_obj[i].w16 == 1) {
            objmap = bmp_deng[10].copy();
        } else {
            double w = fabs((fact_two_obj[i].d296 - fact_two_obj[i].d288) * fact_two_obj[i].d304);
            float p = w;
            int n = (int)(p * fact_two_obj[i].d264 / fact_two_obj[i].d256);
            n = n > 9 ? 9 : n;
            n = n < 0 ? 0 : n;
            objmap = bmp_deng[n].copy();
        }
        makeFactImageTurn2(i, 1);
    }
    int k = fact_two_obj[i].flag - 1;
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                        *bmp_fact_two_obj[i]);
    if (fact_two_obj[i].show == 1) {
        QString s;
        char buf[20];
        gcvt(sqrt(fact_two_obj[i].d232 * fact_two_obj[i].d256), 4, buf);
        s = buf;
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 45, tr("\xb6\xee\xb6\xa8\xb5\xe7\xd1\xb9") + ": " + s
                                  + " " + tr("\xb7\xfc\xcc\xd8"));   /* 额定电压 ... 伏特 */
        s = QString::number(fact_two_obj[i].d256, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 30, tr("\xb6\xee\xb6\xa8\xb9\xa6\xc2\xca") + ": " + s
                                  + " " + tr("\xcd\xdf\xcc\xd8"));   /* 额定功率 ... 瓦特 */
        s = QString::number(fact_two_obj[i].d248, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 15, tr("\xd7\xee\xb4\xf3\xb5\xe7\xc1\xf7") + ": " + s
                                  + " " + tr("\xb0\xb2\xc5\xe0"));   /* 最大电流 ... 安培 */
    }
    if (adjust_key == 6 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}

void VLEDraw::Draw_hdbzq()
{
    int i;
    for (i = 0; i < 50; i++) {
        if (show_sign == 0) {
            fact_hdbzq[i].w100 = -47;
            fact_hdbzq[i].w104 = -13;
            fact_hdbzq[i].w116 = 47;
            fact_hdbzq[i].w120 = -13;
            fact_hdbzq[i].w132 = -23;
            fact_hdbzq[i].w136 = 11;
            fact_hdbzq[i].w148 = 24;
            fact_hdbzq[i].w152 = 11;
        } else if (show_sign == 1) {
            fact_hdbzq[i].w100 = -31;
            fact_hdbzq[i].w104 = -8;
            fact_hdbzq[i].w116 = 31;
            fact_hdbzq[i].w120 = -8;
            fact_hdbzq[i].w132 = -31;
            fact_hdbzq[i].w136 = 3;
            fact_hdbzq[i].w148 = 31;
            fact_hdbzq[i].w152 = 3;
        }
    }
    for (i = 0; i < 50; i++) {
        if (fact_hdbzq[i].w12 == 0)
            return;
        if (show_sign == 0) {
            m_painter.drawImage(fact_hdbzq[i].w4 - 48, fact_hdbzq[i].w8 - 19, bmp_hdbzq);
        } else {
            m_painter.setPen(Qt::black);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.setPenWidth(2);
            m_painter.Rectangle(fact_hdbzq[i].w4 - 16, fact_hdbzq[i].w8 - 1, fact_hdbzq[i].w4 + 16, fact_hdbzq[i].w8 + 8);
            m_painter.moveTo(fact_hdbzq[i].w4 - 34, fact_hdbzq[i].w8 - 8);
            m_painter.lineTo(fact_hdbzq[i].w4 + 34, fact_hdbzq[i].w8 - 8);
            m_painter.moveTo(fact_hdbzq[i].w4 - 34, fact_hdbzq[i].w8 + 3);
            m_painter.lineTo(fact_hdbzq[i].w4 - 16, fact_hdbzq[i].w8 + 3);
            m_painter.moveTo(fact_hdbzq[i].w4 + 34, fact_hdbzq[i].w8 + 3);
            m_painter.lineTo(fact_hdbzq[i].w4 + 16, fact_hdbzq[i].w8 + 3);
            m_painter.moveTo(fact_hdbzq[i].w4 - 31, fact_hdbzq[i].w8 - 9);
            m_painter.lineTo(fact_hdbzq[i].w4 - 31, fact_hdbzq[i].w8 - 7);
            m_painter.moveTo(fact_hdbzq[i].w4 + 31, fact_hdbzq[i].w8 - 9);
            m_painter.lineTo(fact_hdbzq[i].w4 + 31, fact_hdbzq[i].w8 - 7);
            m_painter.moveTo(fact_hdbzq[i].w4 + 31, fact_hdbzq[i].w8 + 4);
            m_painter.lineTo(fact_hdbzq[i].w4 + 31, fact_hdbzq[i].w8 + 2);
            m_painter.moveTo(fact_hdbzq[i].w4 - 31, fact_hdbzq[i].w8 + 4);
            m_painter.lineTo(fact_hdbzq[i].w4 - 31, fact_hdbzq[i].w8 + 2);
            float f = fact_hdbzq[i].d40 * 60.0;
            int sx = ((int)f * 97 - 3007) / 193 + fact_hdbzq[i].w4;
            m_painter.moveTo(sx, fact_hdbzq[i].w8 - 8);
            m_painter.lineTo(sx, fact_hdbzq[i].w8 - 1);
            m_painter.moveTo(sx, fact_hdbzq[i].w8 - 1);
            m_painter.lineTo(sx - 2, fact_hdbzq[i].w8 - 4);
            m_painter.moveTo(sx, fact_hdbzq[i].w8 - 1);
            m_painter.lineTo(sx + 2, fact_hdbzq[i].w8 - 4);
            m_painter.setPenWidth(1);
        }
        if (fact_hdbzq[i].w16 == 1) {
            QString s = QString::number(fact_hdbzq[i].d24, 'g', 6);
            m_painter.setPen(Qt::blue);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut(fact_hdbzq[i].w4 - bmp_hdbzq.width() / 2,
                              fact_hdbzq[i].w8 - bmp_hdbzq.height() / 2 - 2 * m_painter.TextHeight(),
                              tr("\xd7\xdc\xd7\xe8\xd6\xb5") + ": " + s + " " + tr("\xc5\xb7\xc4\xb7"));
            s = QString::number(fact_hdbzq[i].d40 * 100.0, 'g', 6);
            m_painter.setPen(Qt::blue);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut(fact_hdbzq[i].w4 - bmp_hdbzq.width() / 2,
                              fact_hdbzq[i].w8 - bmp_hdbzq.height() / 2 - m_painter.TextHeight(),
                              tr("\xbb\xac\xc6\xac\xce\xbb\xd6\xc3:") + s + "%");
        }
        if (show_sign == 0) {
            float f = fact_hdbzq[i].d40 * 93.0;
            m_painter.drawImage(((int)f * 97 - 5141) / 193 + fact_hdbzq[i].w4, fact_hdbzq[i].w8 - 17, bmp_hk);
            QPen pen = m_painter.pen();
            QBrush brush = m_painter.brush();
            m_painter.setPen(Qt::black);
            m_painter.setBrush(Qt::yellow);
            m_painter.Ellipse(fact_hdbzq[i].w4 + fact_hdbzq[i].w100 - 3, fact_hdbzq[i].w8 + fact_hdbzq[i].w104 - 3,
                              fact_hdbzq[i].w4 + fact_hdbzq[i].w100 + 3, fact_hdbzq[i].w8 + fact_hdbzq[i].w104 + 3);
            m_painter.Ellipse(fact_hdbzq[i].w4 + fact_hdbzq[i].w116 - 3, fact_hdbzq[i].w8 + fact_hdbzq[i].w120 - 3,
                              fact_hdbzq[i].w4 + fact_hdbzq[i].w116 + 3, fact_hdbzq[i].w8 + fact_hdbzq[i].w120 + 3);
            m_painter.Ellipse(fact_hdbzq[i].w4 + fact_hdbzq[i].w132 - 3, fact_hdbzq[i].w8 + fact_hdbzq[i].w136 - 3,
                              fact_hdbzq[i].w4 + fact_hdbzq[i].w132 + 3, fact_hdbzq[i].w8 + fact_hdbzq[i].w136 + 3);
            m_painter.Ellipse(fact_hdbzq[i].w4 + fact_hdbzq[i].w148 - 3, fact_hdbzq[i].w8 + fact_hdbzq[i].w152 - 3,
                              fact_hdbzq[i].w4 + fact_hdbzq[i].w148 + 3, fact_hdbzq[i].w8 + fact_hdbzq[i].w152 + 3);
            m_painter.setPen(pen);
            m_painter.setBrush(brush);
        }
        if (adjust_key == 12 && just_obj_no == i) {
            m_painter.setBrush(Qt::NoBrush);
            m_painter.setPen(Qt::red);
            m_painter.Rectangle(fact_hdbzq[i].w4 - 48, fact_hdbzq[i].w8 - 19, fact_hdbzq[i].w4 + 48, fact_hdbzq[i].w8 + 19);
        }
    }
}

void VLEDraw::Draw_dcjdq()
{
    for (int i = 0; i < 50; i++) {
        if (fact_dcjdq[i].w12 == 0)
            return;
        if (fabs(fact_dcjdq[i].d128) >= fact_dcjdq[i].d32) {
            if (fact_dcjdq[i].w20 == 0) {
                fact_dcjdq[i].w20 = 1;
                need_redo = 1;
            }
        } else {
            if (fact_dcjdq[i].w20 == 1) {
                fact_dcjdq[i].w20 = 0;
                need_redo = 1;
            }
        }
        switch (fact_dcjdq[i].w20) {
        case 0:
            if (show_sign == 0) {
                m_painter.drawImage(fact_dcjdq[i].w4 - 21, fact_dcjdq[i].w8 - 14, bmp_dcjdq0);
            } else {
                m_painter.setPen(Qt::black);
                m_painter.setBrush(Qt::NoBrush);
                m_painter.Rectangle(fact_dcjdq[i].w4, fact_dcjdq[i].w8 - 4, fact_dcjdq[i].w4 + 16, fact_dcjdq[i].w8 + 10);
                m_painter.moveTo(fact_dcjdq[i].w4 + 13, fact_dcjdq[i].w8 - 1);
                m_painter.lineTo(fact_dcjdq[i].w4 + 21, fact_dcjdq[i].w8 - 1);
                m_painter.moveTo(fact_dcjdq[i].w4 + 13, fact_dcjdq[i].w8 + 6);
                m_painter.lineTo(fact_dcjdq[i].w4 + 21, fact_dcjdq[i].w8 + 6);
                m_painter.moveTo(fact_dcjdq[i].w4 + 2, fact_dcjdq[i].w8 - 1);
                m_painter.lineTo(fact_dcjdq[i].w4 - 17, fact_dcjdq[i].w8 - 1);
                m_painter.moveTo(fact_dcjdq[i].w4 + 2, fact_dcjdq[i].w8 + 6);
                m_painter.lineTo(fact_dcjdq[i].w4 - 5, fact_dcjdq[i].w8 + 6);
                m_painter.moveTo(fact_dcjdq[i].w4 + 3, fact_dcjdq[i].w8 - 1);
                m_painter.lineTo(fact_dcjdq[i].w4 + 3, fact_dcjdq[i].w8 + 6);
                m_painter.moveTo(fact_dcjdq[i].w4 - 17, fact_dcjdq[i].w8 - 1);
                m_painter.lineTo(fact_dcjdq[i].w4 - 17, fact_dcjdq[i].w8 + 15);
                m_painter.moveTo(fact_dcjdq[i].w4 - 5, fact_dcjdq[i].w8 + 6);
                m_painter.lineTo(fact_dcjdq[i].w4 - 5, fact_dcjdq[i].w8 + 15);
                m_painter.moveTo(fact_dcjdq[i].w4 + 19, fact_dcjdq[i].w8 - 2);
                m_painter.lineTo(fact_dcjdq[i].w4 + 19, fact_dcjdq[i].w8);
                m_painter.moveTo(fact_dcjdq[i].w4 + 19, fact_dcjdq[i].w8 + 5);
                m_painter.lineTo(fact_dcjdq[i].w4 + 19, fact_dcjdq[i].w8 + 7);
                m_painter.moveTo(fact_dcjdq[i].w4 - 18, fact_dcjdq[i].w8 + 13);
                m_painter.lineTo(fact_dcjdq[i].w4 - 16, fact_dcjdq[i].w8 + 13);
                m_painter.moveTo(fact_dcjdq[i].w4 - 6, fact_dcjdq[i].w8 + 13);
                m_painter.lineTo(fact_dcjdq[i].w4 - 4, fact_dcjdq[i].w8 + 13);
            }
            break;
        case 1:
            if (show_sign == 0) {
                m_painter.drawImage(fact_dcjdq[i].w4 - 21, fact_dcjdq[i].w8 - 14, bmp_dcjdq1);
            } else {
                m_painter.setPen(Qt::black);
                m_painter.setBrush(Qt::NoBrush);
                m_painter.setPenWidth(2);
                m_painter.Rectangle(fact_dcjdq[i].w4, fact_dcjdq[i].w8 - 4, fact_dcjdq[i].w4 + 16, fact_dcjdq[i].w8 + 10);
                m_painter.moveTo(fact_dcjdq[i].w4 + 13, fact_dcjdq[i].w8 - 1);
                m_painter.lineTo(fact_dcjdq[i].w4 + 21, fact_dcjdq[i].w8 - 1);
                m_painter.moveTo(fact_dcjdq[i].w4 + 13, fact_dcjdq[i].w8 + 6);
                m_painter.lineTo(fact_dcjdq[i].w4 + 21, fact_dcjdq[i].w8 + 6);
                m_painter.moveTo(fact_dcjdq[i].w4 + 2, fact_dcjdq[i].w8 - 1);
                m_painter.lineTo(fact_dcjdq[i].w4 - 17, fact_dcjdq[i].w8 - 1);
                m_painter.moveTo(fact_dcjdq[i].w4 + 2, fact_dcjdq[i].w8 + 6);
                m_painter.lineTo(fact_dcjdq[i].w4 - 5, fact_dcjdq[i].w8 + 6);
                m_painter.moveTo(fact_dcjdq[i].w4 + 3, fact_dcjdq[i].w8 - 1);
                m_painter.lineTo(fact_dcjdq[i].w4 + 3, fact_dcjdq[i].w8 + 6);
                m_painter.moveTo(fact_dcjdq[i].w4 - 17, fact_dcjdq[i].w8 - 1);
                m_painter.lineTo(fact_dcjdq[i].w4 - 17, fact_dcjdq[i].w8 + 15);
                m_painter.moveTo(fact_dcjdq[i].w4 - 5, fact_dcjdq[i].w8 + 6);
                m_painter.lineTo(fact_dcjdq[i].w4 - 5, fact_dcjdq[i].w8 + 15);
                m_painter.moveTo(fact_dcjdq[i].w4 + 19, fact_dcjdq[i].w8 - 2);
                m_painter.lineTo(fact_dcjdq[i].w4 + 19, fact_dcjdq[i].w8);
                m_painter.moveTo(fact_dcjdq[i].w4 + 19, fact_dcjdq[i].w8 + 5);
                m_painter.lineTo(fact_dcjdq[i].w4 + 19, fact_dcjdq[i].w8 + 7);
                m_painter.moveTo(fact_dcjdq[i].w4 - 18, fact_dcjdq[i].w8 + 13);
                m_painter.lineTo(fact_dcjdq[i].w4 - 16, fact_dcjdq[i].w8 + 13);
                m_painter.moveTo(fact_dcjdq[i].w4 - 6, fact_dcjdq[i].w8 + 13);
                m_painter.lineTo(fact_dcjdq[i].w4 - 4, fact_dcjdq[i].w8 + 13);
                m_painter.setPenWidth(1);
            }
            break;
        }
        if (fact_dcjdq[i].w16 == 1) {
            QString s = QString::number(fact_dcjdq[i].d24, 'g', 6);
            m_painter.setPen(Qt::blue);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut(fact_dcjdq[i].w4 - 20, fact_dcjdq[i].w8 - 35,
                              tr("\xcf\xdf\xc8\xa6\xb5\xe7\xd7\xe8") + ": " + s + " " + tr("\xc5\xb7\xc4\xb7"));
            s = QString::number(fact_dcjdq[i].d32, 'g', 6);
            m_painter.setPen(Qt::blue);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut(fact_dcjdq[i].w4 - 20, fact_dcjdq[i].w8 - 22,
                              tr("\xce\xfc\xba\xcf\xb5\xe7\xc1\xf7:") + s + tr("\xb0\xb2\xc5\xe0"));
        }
        if (adjust_key == 81 && i == just_obj_no) {
            m_painter.setBrush(Qt::NoBrush);
            m_painter.setPen(Qt::red);
            m_painter.Rectangle(fact_dcjdq[i].w4 - 21, fact_dcjdq[i].w8 - 14, fact_dcjdq[i].w4 + 21, fact_dcjdq[i].w8 + 14);
        }
        if (show_sign == 0) {
            QPen pen = m_painter.pen();
            QBrush brush = m_painter.brush();
            m_painter.setPen(Qt::black);
            m_painter.setBrush(Qt::yellow);
            m_painter.setPenWidth(1);
            m_painter.Ellipse(fact_dcjdq[i].w4 + fact_dcjdq[i].w44 - 3, fact_dcjdq[i].w8 + fact_dcjdq[i].w48 - 3,
                              fact_dcjdq[i].w4 + fact_dcjdq[i].w44 + 3, fact_dcjdq[i].w8 + fact_dcjdq[i].w48 + 3);
            m_painter.Ellipse(fact_dcjdq[i].w4 + fact_dcjdq[i].w56 - 3, fact_dcjdq[i].w8 + fact_dcjdq[i].w60 - 3,
                              fact_dcjdq[i].w4 + fact_dcjdq[i].w56 + 3, fact_dcjdq[i].w8 + fact_dcjdq[i].w60 + 3);
            m_painter.Ellipse(fact_dcjdq[i].w4 + fact_dcjdq[i].w72 - 3, fact_dcjdq[i].w8 + fact_dcjdq[i].w76 - 3,
                              fact_dcjdq[i].w4 + fact_dcjdq[i].w72 + 3, fact_dcjdq[i].w8 + fact_dcjdq[i].w76 + 3);
            m_painter.Ellipse(fact_dcjdq[i].w4 + fact_dcjdq[i].w84 - 3, fact_dcjdq[i].w8 + fact_dcjdq[i].w88 - 3,
                              fact_dcjdq[i].w4 + fact_dcjdq[i].w84 + 3, fact_dcjdq[i].w8 + fact_dcjdq[i].w88 + 3);
            m_painter.setPen(pen);
            m_painter.setBrush(brush);
        }
    }
}

void VLEDraw::Draw_qiege_and_jinshugan(int i)
{
    if (fact_two_obj[i].d264 >= 0)
        m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1] + 1, bmp_qiege0);
    else
        m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1] + 1, bmp_qiege1);
    m_painter.drawImage((int)(fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0] + fact_two_obj[i].d256),
                        fact_two_obj[i].y - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1] + 3, bmp_jinshugan);
    /* the rod's step: half the speed d272, clamped to +-20 and lifted to
     * +-1 when between 0.01 and 1 in size */
    float v = fact_two_obj[i].d272 * 0.5;
    if (v > 20)
        v = 20;
    else if (v < -20)
        v = -20;
    else if (fabs(v) < 1 && fabs(v) > 0.01) {
        if (v > 0)
            v = 1;
        else if (v < 0)
            v = -1;
    }
    clock_t now = clock();
    float dt = (double)(now - s_qiegeTime[i]) / 1000;
    if (dt >= 100) {
        s_qiegeTime[i] = now;
        fact_two_obj[i].d256 += v;
    }
    /* the rod runs between 5 and 118 and wraps around */
    if (fact_two_obj[i].d256 > 118)
        fact_two_obj[i].d256 = 5;
    else if (fact_two_obj[i].d256 < 5)
        fact_two_obj[i].d256 = 118;
    m_painter.setPen(QColor(0, 0, 0));
    /* the current arrow on the rod */
    if (fact_two_obj[i].d304 > 0.0001) {
        m_painter.moveTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 10 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 15);
        m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 10 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 15);
        m_painter.moveTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 10 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 15);
        m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 13 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 5);
        m_painter.moveTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 10 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 15);
        m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 7 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 5);
        m_painter.setPen(Qt::black);
        m_painter.setBrush(Qt::NoBrush);
        m_painter.TextOut((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 18 + fact_two_obj[i].d256), fact_two_obj[i].y - 5, "I");
    } else if (fact_two_obj[i].d304 < -0.0001) {
        m_painter.moveTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 10 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 15);
        m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 10 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 15);
        m_painter.moveTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 10 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 15);
        m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 13 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 5);
        m_painter.moveTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 10 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 15);
        m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 7 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 5);
        m_painter.setPen(Qt::black);
        m_painter.setBrush(Qt::NoBrush);
        m_painter.TextOut((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 18 + fact_two_obj[i].d256), fact_two_obj[i].y - 5, "I");
    }
    QString s;
    char buf[50];
    switch (fact_two_obj[i].show) {
    case 1: {
        gcvt(fact_two_obj[i].d272, 3, buf);
        s = buf;
        /* 金属杆的速度 / 米/秒 */
        s = tr("\xbd\xf0\xca\xf4\xb8\xcb\xb5\xc4\xcb\xd9\xb6\xc8") + " = " + s + " " + tr("\xc3\xd7/\xc3\xeb");
        m_painter.setPen(Qt::blue);
        m_painter.setPen(QColor(0, 0, 250));
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0],
                          fact_two_obj[i].y - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1] - 15, s);
        m_painter.setPen(QColor(0, 0, 250));
        m_painter.moveTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 10);
        if (fact_two_obj[i].d272 > 1e-05) {
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + 40 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 10);
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + 30 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 13);
            m_painter.moveTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + 40 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 10);
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + 30 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 7);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + fact_two_obj[i].d256 + 2 + 45), fact_two_obj[i].y - 10, "V");
        } else if (fact_two_obj[i].d272 < -1e-05) {
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 40 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 10);
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 30 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 13);
            m_painter.moveTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 40 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 10);
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 30 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 7);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + fact_two_obj[i].d256 + 2 - 45), fact_two_obj[i].y - 10, "V");
        }
        break;
    }
    case 2: {
        float f = fact_two_obj[i].d264 * fact_two_obj[i].d304 * fact_two_obj[i].d280;
        double F;
        if (fabs(f) < 1e-08)
            F = 0;
        else
            F = f;
        gcvt(F, 3, buf);
        s = buf;
        /* 金属杆受到的安培力 / 牛顿 */
        s = tr("\xbd\xf0\xca\xf4\xb8\xcb\xca\xdc\xb5\xbd\xb5\xc4\xb0\xb2\xc5\xe0\xc1\xa6") + " = " + s + " " + tr("\xc5\xa3\xb6\xd9");
        m_painter.setPen(Qt::blue);
        m_painter.setPen(QColor(200, 0, 0));
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0],
                          fact_two_obj[i].y - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1] - 15, s);
        m_painter.setPen(QColor(250, 0, 0));
        m_painter.moveTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 10);
        if (F > 1e-08) {
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + 40 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 10);
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + 30 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 7);
            m_painter.moveTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + 40 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 10);
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + 30 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 13);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + fact_two_obj[i].d256 + 2 + 45), fact_two_obj[i].y + 10, "F");
        } else if (F < -1e-08) {
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 40 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 10);
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 30 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 7);
            m_painter.moveTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 40 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 10);
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 30 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 13);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + fact_two_obj[i].d256 + 2 - 45), fact_two_obj[i].y + 10, "F");
        }
        break;
    }
    case 3: {
        gcvt(fact_two_obj[i].d272, 3, buf);
        s = buf;
        /* 金属杆的速度 / 米/秒 */
        s = tr("\xbd\xf0\xca\xf4\xb8\xcb\xb5\xc4\xcb\xd9\xb6\xc8") + " = " + s + " " + tr("\xc3\xd7/\xc3\xeb");
        m_painter.setPen(Qt::blue);
        m_painter.setPen(QColor(0, 0, 125));
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0],
                          fact_two_obj[i].y - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1] - 30, s);
        m_painter.setPen(QColor(250, 0, 0));
        m_painter.moveTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 10);
        m_painter.setPen(QColor(0, 0, 250));
        m_painter.moveTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 10);
        m_painter.setPen(QColor(0, 0, 250));
        m_painter.moveTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 10);
        if (fact_two_obj[i].d272 > 1e-05) {
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + 40 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 10);
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + 30 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 13);
            m_painter.moveTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + 40 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 10);
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + 30 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 7);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + fact_two_obj[i].d256 + 2 + 45), fact_two_obj[i].y - 10, "V");
        } else if (fact_two_obj[i].d272 < -1e-05) {
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 40 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 10);
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 30 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 13);
            m_painter.moveTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 40 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 10);
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 30 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y - 7);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + fact_two_obj[i].d256 + 2 - 45), fact_two_obj[i].y - 10, "V");
        }
        float f = fact_two_obj[i].d264 * fact_two_obj[i].d304 * fact_two_obj[i].d280;
        double F;
        if (fabs(f) < 1e-08)
            F = 0;
        else
            F = f;
        gcvt(F, 3, buf);
        s = buf;
        /* 金属杆受到的安培力 / 牛顿 */
        s = tr("\xbd\xf0\xca\xf4\xb8\xcb\xca\xdc\xb5\xbd\xb5\xc4\xb0\xb2\xc5\xe0\xc1\xa6") + " = " + s + " " + tr("\xc5\xa3\xb6\xd9");
        m_painter.setPen(Qt::blue);
        m_painter.setPen(QColor(200, 0, 0));
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0],
                          fact_two_obj[i].y - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1] - 15, s);
        m_painter.setPen(QColor(250, 0, 0));
        m_painter.moveTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 10);
        if (F > 1e-08) {
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + 40 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 10);
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + 30 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 7);
            m_painter.moveTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + 40 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 10);
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + 30 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 13);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + fact_two_obj[i].d256 + 2 + 45), fact_two_obj[i].y + 10, "F");
        } else if (F < -1e-08) {
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 40 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 10);
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 30 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 7);
            m_painter.moveTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 40 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 10);
            m_painter.lineTo((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) - 30 + fact_two_obj[i].d256 + 2), fact_two_obj[i].y + 13);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut((int)((fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]) + fact_two_obj[i].d256 + 2 - 45), fact_two_obj[i].y + 10, "F");
        }
        break;
    }
    }
    if (adjust_key == 92 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1]);
    }
}

void VLEDraw::Draw_dianyuan(int i)
{
    int k = fact_two_obj[i].flag - 1;
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] + 1,
                        *bmp_fact_two_obj[i]);
    if (fact_two_obj[i].show == 1) {
        QString s;
        s = QString::number(fact_two_obj[i].d240, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 30, tr("\xb5\xe7\xd1\xb9\xd6\xb5") + ": " + s
                                  + " " + tr("\xb7\xfc\xcc\xd8"));
                                  /* 电压值 @0x5D2920, 伏特 @0x5CE384 */
        s = QString::number(fact_two_obj[i].d232, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 15, tr("\xc4\xda\xd7\xe8\xd6\xb5") + ": " + s
                                  + " " + tr("\xc5\xb7\xc4\xb7"));
                                  /* 内阻值 @0x5D2928, 欧姆 @0x5CE054 */
    }
    if (adjust_key == 2 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}

void VLEDraw::Draw_bianzuxiang(int i)
{
    int k = fact_two_obj[i].flag - 1;
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] + 1,
                        *bmp_fact_two_obj[i]);
    if (fact_two_obj[i].show == 1) {
        QString s;
        s = QString::number(fact_two_obj[i].d232 + 0.005, 'f', 6);
        s = s.left(s.find(".") + 3);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 15, tr("\xb5\xe7\xd7\xe8\xd6\xb5") + ": " + s
                                  + " " + tr("\xc5\xb7\xc4\xb7"));   /* 电阻值 ... 欧姆 */
    }
    if (adjust_key == 14 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1] + 1);
    }
}

void VLEDraw::Draw_dianzusi(int i)
{
    int k = fact_two_obj[i].flag - 1;
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] + 1,
                        *bmp_fact_two_obj[i]);
    if (fact_two_obj[i].show == 1) {
        QString s;
        s = QString::number(fact_two_obj[i].d256, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                          fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 45, tr("\xb5\xe7\xd7\xe8\xc2\xca") + ": " + s);   /* 电阻率 */
        s = QString::number(fact_two_obj[i].d264, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 30, tr("\xb5\xe7\xd7\xe8\xcb\xbf\xb3\xa4\xb6\xc8") + ": " + s
                                  + " " + tr("\xc3\xd7"));   /* 电阻丝长度 ... 米 */
        s = QString::number(fact_two_obj[i].d272, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 15, tr("\xb5\xe7\xd7\xe8\xcb\xbf\xbd\xd8\xc3\xe6\xbb\xfd") + ": " + s
                                  + " " + tr("\xc3\xd7") + "*" + tr("\xc3\xd7"));
                                  /* 电阻丝截面积 ... 米*米 */
    }
    if (adjust_key == 13 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}

void VLEDraw::Draw_dianzu(int i)
{
    int k = fact_two_obj[i].flag - 1;
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                        *bmp_fact_two_obj[i]);
    if (fact_two_obj[i].show == 1) {
        QString s;
        s = QString::number(fact_two_obj[i].d232, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 15, tr("\xb5\xe7\xd7\xe8\xd6\xb5") + ": " + s
                                  + " " + tr("\xc5\xb7\xc4\xb7"));
                                  /* 电阻值 @0x5CEB68, 欧姆 @0x5CE054 */
    }
    if (adjust_key == 1 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}

/* Draw_9vdianchi — @0x57E918 (4660 B). Type 25, 9V电池 (9 V battery). Same code as Draw_dianyuan. */
void VLEDraw::Draw_9vdianchi(int i)
{
    int k = fact_two_obj[i].flag - 1;
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] + 1,
                        *bmp_fact_two_obj[i]);
    if (fact_two_obj[i].show == 1) {
        QString s;
        s = QString::number(fact_two_obj[i].d240, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 30, tr("\xb5\xe7\xd1\xb9\xd6\xb5") + ": " + s
                                  + " " + tr("\xb7\xfc\xcc\xd8"));
                                  /* 电压值 @0x5D2920, 伏特 @0x5CE384 */
        s = QString::number(fact_two_obj[i].d232, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 15, tr("\xc4\xda\xd7\xe8\xd6\xb5") + ": " + s
                                  + " " + tr("\xc5\xb7\xc4\xb7"));
                                  /* 内阻值 @0x5D2928, 欧姆 @0x5CE054 */
    }
    if (adjust_key == 25 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}

void VLEDraw::Draw_xudianchizu(int i)
{
    int k = fact_two_obj[i].flag - 1;
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] + 1,
                        *bmp_fact_two_obj[i]);
    if (fact_two_obj[i].show == 1) {
        QString s;
        /* Per-cell voltage = d240 / d256 (the series count); the
         * vendor's div.d @0x57fd7c (fixed 2026-12-19; ours showed d240). */
        s = QString::number(fact_two_obj[i].d240 / fact_two_obj[i].d256, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 45, tr("\xb5\xa5\xbd\xda\xb5\xe7\xd1\xb9") + ": " + s
                                  + " " + tr("\xb7\xfc\xcc\xd8"));   /* 单节电压 ... 伏特 */
        s = QString::number(fact_two_obj[i].d264, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 30, tr("\xb5\xa5\xbd\xda\xc4\xda\xd7\xe8") + ": " + s
                                  + " " + tr("\xc5\xb7\xc4\xb7"));   /* 单节内阻 ... 欧姆 */
        s = QString::number(fact_two_obj[i].d256, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 15, tr("\xb4\xae\xc1\xaa\xbd\xda\xca\xfd") + ": " + s
                                  + " " + tr("\xbd\xda"));   /* 串联节数 ... 节 */
    }
    if (adjust_key == 24 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}

/* Draw_gandianchizu — @0x5814FC. Type 23, 干电池组 (dry-cell pack):
 * as Draw_xudianchizu, with selection key 23, except that the
 * per-cell voltage is the literal "1.5" rather than d240 / d256. */
void VLEDraw::Draw_gandianchizu(int i)
{
    int k = fact_two_obj[i].flag - 1;
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] + 1,
                        *bmp_fact_two_obj[i]);
    if (fact_two_obj[i].show == 1) {
        QString s;
        s = "1.5";   /* @0x5D2974 — the cell voltage is fixed */
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 45, tr("\xb5\xa5\xbd\xda\xb5\xe7\xd1\xb9") + ": " + s
                                  + " " + tr("\xb7\xfc\xcc\xd8"));   /* 单节电压 ... 伏特 */
        s = QString::number(fact_two_obj[i].d264, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 30, tr("\xb5\xa5\xbd\xda\xc4\xda\xd7\xe8") + ": " + s
                                  + " " + tr("\xc5\xb7\xc4\xb7"));   /* 单节内阻 ... 欧姆 */
        s = QString::number(fact_two_obj[i].d256, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 15, tr("\xb4\xae\xc1\xaa\xbd\xda\xca\xfd") + ": " + s
                                  + " " + tr("\xbd\xda"));   /* 串联节数 ... 节 */
    }
    if (adjust_key == 23 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0] - 1,
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1] + 1);
    }
}

/* Draw_xudianchi — @0x582E64 (4660 B). Type 22, 蓄电池 (accumulator). Same code as Draw_dianyuan. */
void VLEDraw::Draw_xudianchi(int i)
{
    int k = fact_two_obj[i].flag - 1;
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] + 1,
                        *bmp_fact_two_obj[i]);
    if (fact_two_obj[i].show == 1) {
        QString s;
        s = QString::number(fact_two_obj[i].d240, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 30, tr("\xb5\xe7\xd1\xb9\xd6\xb5") + ": " + s
                                  + " " + tr("\xb7\xfc\xcc\xd8"));
                                  /* 电压值 @0x5D2920, 伏特 @0x5CE384 */
        s = QString::number(fact_two_obj[i].d232, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 15, tr("\xc4\xda\xd7\xe8\xd6\xb5") + ": " + s
                                  + " " + tr("\xc5\xb7\xc4\xb7"));
                                  /* 内阻值 @0x5D2928, 欧姆 @0x5CE054 */
    }
    if (adjust_key == 22 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}

extern QString DATA_PATH;         /* vlfile.cpp */
void VLEDraw::Draw_baoxiansi(int i)
{
    if (fact_two_obj[i].w16 == 0 && fabs(fact_two_obj[i].d304) > fact_two_obj[i].d248) {
        fact_two_obj[i].w16 = 1;
        NK2Mp3::playMp3(QTextCodec::codecForName("GBK", 0)
                            ->fromUnicode(DATA_PATH + "fulmination.mp3"));
        need_redo = 1;
    }
    if (fact_two_obj[i].w16 == 1) {
        if (show_sign == 0)
            *bmp_fact_two_obj[i] = bmp_baoxiansi1.copy();
        else
            Draw_baoxiansi_sign(i, 1);
    } else {
        if (show_sign == 0)
            *bmp_fact_two_obj[i] = bmp_baoxiansi0.copy();
        else
            Draw_baoxiansi_sign(i, 0);
    }
    makeFactImageTurn2(i, 0);
    int k = fact_two_obj[i].flag - 1;
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] + 1,
                        *bmp_fact_two_obj[i]);
    if (fact_two_obj[i].show == 1) {
        QString s;
        s = QString::number(fact_two_obj[i].d248, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 15, tr("\xc8\xdb\xb6\xcf\xb5\xe7\xc1\xf7") + ": " + s
                                  + " " + tr("\xb0\xb2\xc5\xe0"));   /* 熔断电流 ... 安培 */
    }
    if (adjust_key == 8 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1] + 2);
    }
}

void VLEDraw::Draw_dianling(int i)
{
    if (fabs(fact_two_obj[i].d304) >= fact_two_obj[i].d256 - 0.001) {
        if (show_sign == 0)
            objmap = bmp_dianling1.copy();
    } else {
        if (show_sign == 0)
            objmap = bmp_dianling.copy();
    }
    if (show_sign == 0)
        makeFactImageTurn2(i, 1);
    int k = fact_two_obj[i].flag - 1;
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                        *bmp_fact_two_obj[i]);
    if (fact_two_obj[i].show == 1) {
        QString s;
        s = QString::number(fact_two_obj[i].d232, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 30, tr("\xb5\xe7\xc1\xe5\xc4\xda\xd7\xe8") + ": " + s
                                  + " " + tr("\xc5\xb7\xc4\xb7"));   /* 电铃内阻 ... 欧姆 */
        s = QString::number(fact_two_obj[i].d256, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 15, tr("\xc6\xf0\xd5\xf0\xb5\xe7\xc1\xf7") + ": " + s
                                  + " " + tr("\xb0\xb2\xc5\xe0"));   /* 起震电流 ... 安培 */
    }
    if (adjust_key == 62 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}

void VLEDraw::Draw_xinhaodeng(int i)
{
    if (fabs(fact_two_obj[i].d304) >= fact_two_obj[i].d256 - 0.001) {
        if (show_sign == 0) {
            int c = (int)fact_two_obj[i].d264;
            if (c == 1)
                objmap = bmp_xinhaodeng_hong.copy();
            else if (c == 2)
                objmap = bmp_xinhaodeng_cheng.copy();
            else if (c == 3)
                objmap = bmp_xinhaodeng_huang.copy();
            else if (c == 4)
                objmap = bmp_xinhaodeng_lv.copy();
            else if (c == 5)
                objmap = bmp_xinhaodeng_qing.copy();
            else if (c == 6)
                objmap = bmp_xinhaodeng_lan.copy();
            else if (c == 7)
                objmap = bmp_xinhaodeng_zi.copy();
        }
    } else {
        if (show_sign == 0)
            objmap = bmp_xinhaodeng.copy();
    }
    if (show_sign == 0)
        makeFactImageTurn2(i, 1);
    int k = fact_two_obj[i].flag - 1;
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                        *bmp_fact_two_obj[i]);
    if (fact_two_obj[i].show == 1) {
        QString s;
        s = QString::number(fact_two_obj[i].d232, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 30, tr("\xb5\xe7\xd7\xe8\xd6\xb5") + ": " + s
                                  + " " + tr("\xc5\xb7\xc4\xb7"));   /* 电阻值 ... 欧姆 */
        s = QString::number(fact_two_obj[i].d256, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 15, tr("\xc6\xf0\xc1\xc1\xb5\xe7\xc1\xf7") + ": " + s
                                  + " " + tr("\xb0\xb2\xc5\xe0"));   /* 起亮电流 ... 安培 */
    }
    if (adjust_key == 61 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}

/* Draw_gandianchi — @0x5877F0 (4660 B). Type 21, 干电池 (dry cell). Same code as Draw_dianyuan. */
void VLEDraw::Draw_gandianchi(int i)
{
    int k = fact_two_obj[i].flag - 1;
    m_painter.drawImage(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                        fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] + 1,
                        *bmp_fact_two_obj[i]);
    if (fact_two_obj[i].show == 1) {
        QString s;
        s = QString::number(fact_two_obj[i].d240, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 30, tr("\xb5\xe7\xd1\xb9\xd6\xb5") + ": " + s
                                  + " " + tr("\xb7\xfc\xcc\xd8"));
                                  /* 电压值 @0x5D2920, 伏特 @0x5CE384 */
        s = QString::number(fact_two_obj[i].d232, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = fact_two_obj[i].flag - 1;
        m_painter.TextOut(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0], fact_two_obj[i].y - fact_two_obj[i].pt3[k][1] - 15, tr("\xc4\xda\xd7\xe8\xd6\xb5") + ": " + s
                                  + " " + tr("\xc5\xb7\xc4\xb7"));
                                  /* 内阻值 @0x5D2928, 欧姆 @0x5CE054 */
    }
    if (adjust_key == 21 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = fact_two_obj[i].flag - 1;
        m_painter.Rectangle(fact_two_obj[i].x - fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y - fact_two_obj[i].pt3[k][1],
                            fact_two_obj[i].x + fact_two_obj[i].pt3[k][0],
                            fact_two_obj[i].y + fact_two_obj[i].pt3[k][1]);
    }
}

void VLEDraw::Draw_two_obj()
{
    for (int i = 0; i < 200; i++) {
        if (fact_two_obj[i].flag == 0)
            return;
        switch (fact_two_obj[i].type) {
        case 1:  Draw_dianzu(i);        break;
        case 7:  Draw_dddzkg(i);        break;
        case 8:  Draw_baoxiansi(i);     break;
        case 13: Draw_dianzusi(i);      break;
        case 4:  Draw_dianyabiao(i);    break;
        case 5:  Draw_dianliubiao(i);   break;
        case 2:  Draw_dianyuan(i);      break;
        case 14: Draw_bianzuxiang(i);   break;
        case 21: Draw_gandianchi(i);    break;
        case 22: Draw_xudianchi(i);     break;
        case 23: Draw_gandianchizu(i);  break;
        case 24: Draw_xudianchizu(i);   break;
        case 25: Draw_9vdianchi(i);     break;
        case 52: Draw_lmdlj(i);         break;
        case 53: Draw_oumubiao(i);      break;
        case 54: Draw_wanyongbiao(i);   break;
        case 55: DrawWeiAnBiao(i);      break;
        case 61: Draw_xinhaodeng(i);    break;
        case 62: Draw_dianling(i);      break;
        case 82: Draw_erjiguan(i);      break;
        case 83: Draw_yinchuxian(i);    break;
        case 84: Draw_shuiweiji(i);     break;
        case 85: Draw_wenduji(i);       break;
        case 6:  Draw_diandeng(i);      break;
        }
        if (show_sign == 0) {
            QPen pen = m_painter.pen();
            QBrush brush = m_painter.brush();
            m_painter.setPen(Qt::black);
            m_painter.setBrush(Qt::yellow);
            int k = fact_two_obj[i].flag - 1;
            m_painter.Ellipse(fact_two_obj[i].x + fact_two_obj[i].pt1[k][0] - 3,
                              fact_two_obj[i].y + fact_two_obj[i].pt1[k][1] - 3,
                              fact_two_obj[i].x + fact_two_obj[i].pt1[k][0] + 3,
                              fact_two_obj[i].y + fact_two_obj[i].pt1[k][1] + 3);
            k = fact_two_obj[i].flag - 1;
            m_painter.Ellipse(fact_two_obj[i].x + fact_two_obj[i].pt2[k][0] - 3,
                              fact_two_obj[i].y + fact_two_obj[i].pt2[k][1] - 3,
                              fact_two_obj[i].x + fact_two_obj[i].pt2[k][0] + 3,
                              fact_two_obj[i].y + fact_two_obj[i].pt2[k][1] + 3);
            m_painter.setPen(pen);
            m_painter.setBrush(brush);
        }
    }
}
void VLEDraw::Draw_heihezi()
{
    for (int i = 0; i < 100; i++) {
        if (heihezi[i].w0 == 0)
            break;
        m_painter.setPen(Qt::black);
        m_painter.setBrush(QBrush(QColor(heihezi[i].w20), Qt::SolidPattern));
        m_painter.Rectangle(heihezi[i].w4, heihezi[i].w8, heihezi[i].w4 + heihezi[i].w12,
                            heihezi[i].w8 + heihezi[i].w16);
    }
}

#include "vledraw.moc"
