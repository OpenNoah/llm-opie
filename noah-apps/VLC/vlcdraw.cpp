/* vlcdraw.cpp: VLCDraw draws everything on the canvas. See vlcdraw.h. */

#include "vlcqingdao.h"
#include <qimage.h>
#include "vlcbuble.h"
#include <math.h>
#include <qpointarray.h>
#include "vlallbl.h"
#include "vlcdefs.h"
#include <stdlib.h>
#include "vlcdraw.h"
#include "vlcpub.h"
#include <qiconset.h>
#include <qiconview.h>
#include <qfileinfo.h>

/* what VLCDraw draws: all kinds, and which objects of a kind (VLCCanvasView::drawRestingObjects) */
bool can_draw_rq[1000];
bool can_draw_dg[1000];
bool can_draw_rq_key;
bool can_draw_dg_key;
bool can_draw_fun_graph_key;
bool can_draw_zhu_shi_s_key;
bool can_draw_mybutton_key;

int mouse_down_key;
int mouse_X;
int mouse_Y;

/* the pictures of the containers: with a white and a black ground, the one drawn, the original */
QImage* myrq_bitmap_white[100];
QImage* myrq_bitmap_black[100];
QImage* myrq_bitmap[100];
QImage* myrq_bitmap1[100];
QImage copy_myrq_bitmap_white;
QImage copy_myrq_bitmap_black;
QImage copy_myrq_bitmap;
QImage copy_myrq_bitmap1;
QImage bitmap_guti_fen;      /* a powder */
QImage fun_graph_map[1];     /* there is one curve window */
QImage bitmap_mukuai;        /* wood grain */

struct COLOR_PART {
    double r, g, b;
};

int plusWordState(const QString& s, int i);

/* the picture effects (vlceffect.cpp) */
void Pipe(int w, VLPainter& p, double x1, double y1, double x2, double y2, uint color);
void drawFlame(const QRect& rect, int c1, int c2, int c3, int back, VLPainter* p, double k, int type);
void paintCopyImage(QImage& dst, QImage& src);
void TouMing(int x, int y, QImage& src, QImage& dst, double k, int back);
void TouMing_all(int x, int y, QImage& src, QImage& dst, double k);
void TouMing_color(QImage& image, uint color, double k);

/* While an object is dragged the resting ones are drawn once: which of them to draw now. */
#define SHOWN(key, one) ((key && !one) || (!key && one) || mouse_down_key_for_mask == 0)
#define RQ_SHOWN(i) SHOWN(can_draw_rq_key, can_draw_rq[i])
#define DG_SHOWN(i) SHOWN(can_draw_dg_key, can_draw_dg[i])

#define BW(i) (myrq_bitmap[i]->width())
#define BH(i) (myrq_bitmap[i]->height())
#define ROUND(v) ((int)((v) + 0.5))

/* The surface of the liquid: a frame a little darker than the liquid. */
void VLCDraw::draw_myrq_yemian(VLPainter& p, int no)
{
    COLOR_RGB c;
    c.rgb = myrq[no]->w16360;
    COLOR_RGB c1;
    c1.r = (uint)(c.r / 7.0 * 6.0);
    c1.g = (uint)(c.g / 7.0 * 6.0);
    c1.b = (uint)(c.b / 7.0 * 6.0);
    p.setPen(QColor(c1.rgb));
    p.setBrush(Qt::NoBrush);
    switch (myrq[no]->w8) {
    case 101:
    case 102:
    case 103:
    case 104:
    case 105:
    case 106:
    case 107:
    case 108:
    case 121:
    case 201:
    case 202:
    case 204:
    case 207:
    case 208:
    case 209:
    case 210:
    case 211:
    case 212:
        p.Rectangle(0, (int)(BH(no) - myrq[no]->d48), BW(no), BH(no));
        break;
    }
}

void VLCDraw::draw_fun_graph()
{
    for (int i = 0; i < 9; i++) {
        if (fun_graph[i].type == 0)
            break;
        if (mouse_down_key == 1 && adjust_key == 3000) {
            if (can_draw_fun_graph_key) {
                if (i == adjust_no)
                    continue;
            } else {
                if (i != adjust_no)
                    continue;
            }
        }
        m_painter.drawImage(fun_graph[i].x - 80, fun_graph[i].y - 60, fun_graph_map[i]);
        if (adjust_key == 3000 && i == adjust_no) {
            m_painter.setPen(Qt::red);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.Rectangle(fun_graph[i].x - 80, fun_graph[i].y - 60, fun_graph[i].x + 80, fun_graph[i].y + 60);
        }
    }
}

/* The stands' lower parts. */
void VLCDraw::draw_tiejt1()
{
    for (int i = 0; i < myrq_count; i++) {
        if (myrq[i]->w8 != 301)
            continue;
        if (!RQ_SHOWN(i))
            continue;
        if (myrq[i]->w12 == 0)
            m_painter.drawImage(myrq[i]->x - BW(i) / 2, myrq[i]->y - BH(i) / 2, *myrq_bitmap[i]);
        else if (myrq[i]->w12 == 1)
            m_painter.drawImage(myrq[i]->x - BW(i) / 2, myrq[i]->y - BH(i) / 2, *myrq_bitmap[i]);
        if (adjust_key == 301 && adjust_no == i) {
            m_painter.setPen(Qt::red);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.Rectangle((int)(myrq[i]->x - BW(i) / 2.0 - 2.0), (int)(myrq[i]->y - BH(i) / 2.0 - 2.0),
                                (int)(myrq[i]->x + BW(i) / 2.0 + 2.0), (int)(myrq[i]->y + BH(i) / 2.0 + 2.0));
        }
    }
}

/* The second stopper. */
void VLCDraw::draw_rq_gaizi2(int no)
{
    m_painter.setPen(QColor((QRgb)myrq[no]->w100));
    m_painter.setBrush(QBrush(QColor((QRgb)myrq[no]->w100)));
    m_painter.Rectangle(ROUND(myrq[no]->x + myrq[no]->w84), ROUND(myrq[no]->y + myrq[no]->w88),
                        ROUND(myrq[no]->x + myrq[no]->w92), ROUND(myrq[no]->y + myrq[no]->w96));
}

/* The gas: its colour, mixed with white when it does not fill the space above the liquid. */
void VLCDraw::draw_myrq_qiti(VLPainter& p, int no)
{
    double room = myrq[no]->d40 - myrq[no]->d17976;
    if (room <= 0)
        return;
    double total = 0;
    for (int i = 0; i < myrq[no]->yp_count; i++) {
        if (myrq[no]->yp[i] == 0)
            continue;
        if (myrq[no]->yp[i]->wutai == 3)
            total += myrq[no]->d2256[i] * 22400.0;
    }
    if (total < 0.1)
        return;
    COLOR_PART part[100];
    int n = 0;
    for (int i = 0; i < myrq[no]->yp_count; i++) {
        if (myrq[no]->yp[i] == 0)
            continue;
        if (myrq[no]->yp[i]->wutai == 3) {
            uint col = myrq[no]->yp[i]->color;
            part[n].r = myrq[no]->d2256[i] * 22400.0 * qRed(col) / total;
            part[n].g = myrq[no]->d2256[i] * 22400.0 * qGreen(col) / total;
            part[n].b = myrq[no]->d2256[i] * 22400.0 * qBlue(col) / total;
            n++;
        }
    }
    double r = 0;
    double g = 0;
    double b = 0;
    for (int i = 0; i < n; i++) {
        r += part[i].r;
        g += part[i].g;
        b += part[i].b;
    }
    COLOR_RGB c;
    c.r = (uint)r;
    c.g = (uint)g;
    c.b = (uint)b;
    c.a = 0;
    COLOR_RGB c1;
    if (room <= total) {
        c1.r = c.r;
        c1.g = c.g;
        c1.b = c.b;
        c1.a = 0;
    } else {
        c1.r = (uint)(c.r * total / room + (room - total) * 255.0 / room);
        c1.g = (uint)(c.g * total / room + (room - total) * 255.0 / room);
        c1.b = (uint)(c.b * total / room + (room - total) * 255.0 / room);
        c1.a = 0;
    }
    if (c1.r >= 253 && c1.g >= 253 && c1.b >= 253) {
        c1.r = 255;
        c1.g = 255;
        c1.b = 255;
    }
    p.setPen(QColor(c1.rgb));
    p.setBrush(QBrush(QColor(c1.rgb)));
    p.Rectangle(0, 0, BW(no), (int)(BH(no) - myrq[no]->d48));
}

/* The bubbles: those of a reaction, and those from tubes that end under the liquid. */
void VLCDraw::draw_rq_buble(VLPainter& p, int no)
{
    if (myrq[no]->d48 <= 1.0 || myrq[no]->w8 < 101 || myrq[no]->w8 >= 200)
        return;
    if (mouse_down_key == 1)
        myrq_buble[no]->Draw_Particle(p);
    else {
        myrq_buble[no]->ChangeLiquidface((int)(BH(no) - myrq[no]->d48 - 5.0));
        myrq[no]->d16352 += myrq[no]->d16344 * 200000.0;
        if (myrq[no]->d16352 > 10.0)
            myrq[no]->d16352 = 10.0;
        if (myrq[no]->d16352 >= 1.0) {
            int n = (int)myrq[no]->d16352;
            if (myrq[no]->w8 == 101)
                myrq_buble[no]->CreateParticle(3, BW(no), 5, n, 1, 3, 0, 0, 0);
            else
                myrq_buble[no]->CreateParticle(10, BW(no), 5, n, 1, 3, 0, 0, 0);
            myrq[no]->d16352 = 0;
        }
        for (int i = 0; i < mydg_count; i++) {
            if (mydg[i]->qipao_end == 1 && mydg[i]->link1 == myrq[no]->name) {
                if (mydg[i]->qipao > 10.0)
                    mydg[i]->qipao = 10.0;
                if (mydg[i]->qipao >= 1.0) {
                    int n = (int)mydg[i]->qipao;
                    if (myrq[no]->w8 != 107 || myrq[no]->w24 != 1)
                        myrq_buble[no]->CreateParticle(0, 0, 0, n, 1, 3, mydg[i]->x1 - (myrq[no]->x - BW(no) / 2),
                                                       mydg[i]->y1 - (myrq[no]->y - BH(no) / 2), 0);
                    else
                        myrq_buble[no]->CreateParticle(0, 0, 0, n, 1, 3, mydg[i]->x1 - (myrq[no]->x - BW(no) / 2),
                                                       mydg[i]->y1 - (myrq[no]->y - BH(no) / 2), 1);
                    mydg[i]->qipao = 0;
                }
            } else if (mydg[i]->qipao_end == 2 && mydg[i]->link2 == myrq[no]->name) {
                if (mydg[i]->qipao > 10.0)
                    mydg[i]->qipao = 10.0;
                if (mydg[i]->qipao >= 1.0) {
                    int n = (int)mydg[i]->qipao;
                    if (myrq[no]->w8 != 107 || myrq[no]->w24 != 1)
                        myrq_buble[no]->CreateParticle(0, 0, 0, n, 1, 3, mydg[i]->x2 - (myrq[no]->x - BW(no) / 2),
                                                       mydg[i]->y2 - (myrq[no]->y - BH(no) / 2), 0);
                    else
                        myrq_buble[no]->CreateParticle(0, 0, 0, n, 1, 3, mydg[i]->x2 - (myrq[no]->x - BW(no) / 2),
                                                       mydg[i]->y2 - (myrq[no]->y - BH(no) / 2), 1);
                    mydg[i]->qipao = 0;
                }
            }
        }
        myrq_buble[no]->MoveParticle();
        myrq_buble[no]->Draw_Particle(p);
    }
}

/* The settling solids. A solid that dissolves takes its particles away. */
void VLCDraw::draw_rq_deposit(VLPainter& p, int no)
{
    if (myrq[no]->d48 <= 1.0 || myrq[no]->w8 < 101 || myrq[no]->w8 >= 200)
        return;
    if (mouse_down_key != 1) {
        QRect rect;
        rect = QRect(0, (int)(BH(no) - myrq[no]->d48), BW(no), (int)myrq[no]->d48);
        myrq_deposit[no]->ChangeBackColor(myrq[no]->w16360);
        myrq_deposit[no]->ChangeRect(rect);
        myrq_deposit[no]->PrepareChange();
        double total = 0;
        double gone = 0;
        uint color;
        double size;
        for (int i = 0; i < myrq[no]->yp_count; i++) {
            if (myrq[no]->yp[i] == 0)
                continue;
            if (myrq[no]->yp[i]->wutai == 1 && myrq[no]->d17168[i] * 20000.0 > 1.0) {
                color = myrq[no]->yp[i]->color;
                size = myrq[no]->d17168[i] * 20000.0;
                myrq[no]->d17168[i] = 0;
                myrq_deposit[no]->CreateParticle(&color, &size, 1, BW(no) / 3 + random(BW(no) / 2),
                                                 (int)(myrq[no]->d48 / 3.0 + random((int)(myrq[no]->d48 / 3.0))));
            }
            if (myrq[no]->d17168[i] < 0)
                gone += fabs(myrq[no]->d17168[i]);
            total += myrq[no]->d16368[i];
        }
        if (gone * 20000.0 > 0.01) {
            double k = 1.0 - fabs(gone / (gone + total));
            myrq_deposit[no]->Disappear_Particle(p, k);
            for (int i = 0; i < myrq[no]->yp_count; i++) {
                if (myrq[no]->d17168[i] < 0)
                    myrq[no]->d17168[i] = 0;
            }
            if ((int)(k * 100.0) < 2) {
                myrq_deposit[no]->Disappear_Particle(p, 0);
                for (int i = 0; i < myrq[no]->yp_count; i++) {
                    if (myrq[no]->d17168[i] < 0)
                        myrq[no]->d17168[i] = 0;
                }
                myrq_deposit[no]->ClearParticle();
            }
            if (myrq[no]->d17968 > 1e-10) {
                COLOR_RGB c;
                uint back = myrq[no]->w16360;
                c.rgb = 0;
                for (int i = 0; i < myrq[no]->yp_count; i++) {
                    if (myrq[no]->d16368[i] > 1e-20 && myrq[no]->yp[i] != 0) {
                        c.r = (uint)(c.r + (myrq[no]->d16368[i] * qRed(myrq[no]->yp[i]->color) / total + 0.5));
                        c.g = (uint)(c.g + (myrq[no]->d16368[i] * qGreen(myrq[no]->yp[i]->color) / total + 0.5));
                        c.b = (uint)(c.b + (myrq[no]->d16368[i] * qBlue(myrq[no]->yp[i]->color) / total + 0.5));
                    }
                }
                double k1 = total / myrq[no]->d17968;
                c.r = (uint)(qRed(back) * (1.0 - k1) + k1 * c.r + 0.5);
                c.g = (uint)(qGreen(back) * (1.0 - k1) + k1 * c.g + 0.5);
                c.b = (uint)(qBlue(back) * (1.0 - k1) + k1 * c.b + 0.5);
                color = c.rgb;
                size = 1.0;
                myrq_deposit[no]->CreateParticle(&color, &size, 1, BW(no) / 3 + random(BW(no) / 2),
                                                 (int)(myrq[no]->d48 / 3.0 + random((int)(myrq[no]->d48 / 3.0))));
            }
        }
        myrq_deposit[no]->MoveParticle();
        myrq_deposit[no]->Draw_Particle(p);
    } else
        myrq_deposit[no]->Draw_Particle(p);
}

/* The four squares at the corners of a selected block or picture. */
#define DRAW_CORNERS() \
    m_painter.setBrush(Qt::white); \
    m_painter.setPen(Qt::black); \
    m_painter.Rectangle((int)(myrq[i]->x - BW(i) / 2.0 - 3.0 + 1.0), (int)(myrq[i]->y - BH(i) / 2.0 - 3.0 + 1.0), \
                        (int)(myrq[i]->x - BW(i) / 2.0 + 3.0 + 1.0), (int)(myrq[i]->y - BH(i) / 2.0 + 3.0 + 1.0)); \
    m_painter.Rectangle((int)(myrq[i]->x - BW(i) / 2.0 - 3.0 + 1.0), (int)(myrq[i]->y + BH(i) / 2.0 - 3.0 - 1.0), \
                        (int)(myrq[i]->x - BW(i) / 2.0 + 3.0 + 1.0), (int)(myrq[i]->y + BH(i) / 2.0 + 3.0 - 1.0)); \
    m_painter.Rectangle((int)(myrq[i]->x + BW(i) / 2.0 - 3.0), (int)(myrq[i]->y - BH(i) / 2.0 - 3.0 + 1.0), \
                        (int)(myrq[i]->x + BW(i) / 2.0 + 3.0), (int)(myrq[i]->y - BH(i) / 2.0 + 3.0 + 1.0)); \
    m_painter.Rectangle((int)(myrq[i]->x + BW(i) / 2.0 - 3.0), (int)(myrq[i]->y + BH(i) / 2.0 - 3.0 - 1.0), \
                        (int)(myrq[i]->x + BW(i) / 2.0 + 3.0), (int)(myrq[i]->y + BH(i) / 2.0 + 3.0 - 1.0))

#define DRAW_FRAME() \
    m_painter.Rectangle((int)(myrq[i]->x - BW(i) / 2.0), (int)(myrq[i]->y - BH(i) / 2.0), \
                        (int)(myrq[i]->x + BW(i) / 2.0 + 1.0), (int)(myrq[i]->y + BH(i) / 2.0))

/* The wooden blocks. */
void VLCDraw::draw_muk()
{
    for (int i = 0; i < myrq_count; i++) {
        if (!RQ_SHOWN(i))
            continue;
        if (myrq[i]->w8 == 316) {
            int w = BW(i);
            int h = BH(i);
            myrq[i]->w60 = w;
            myrq[i]->w64 = h;
            m_painter.drawImage(myrq[i]->x - BW(i) / 2, myrq[i]->y - BH(i) / 2, *myrq_bitmap[i]);
            if (adjust_key == 316 && adjust_no == i) {
                m_painter.setPen(Qt::red);
                m_painter.setBrush(Qt::NoBrush);
                DRAW_FRAME();
                DRAW_CORNERS();
            } else {
                m_painter.setPen(QColor(124, 88, 67));
                m_painter.setBrush(Qt::NoBrush);
                DRAW_FRAME();
            }
        }
    }
}

/* The inserted pictures. */
void VLCDraw::draw_picobj()
{
    for (int i = 0; i < myrq_count; i++) {
        if (!RQ_SHOWN(i))
            continue;
        if (myrq[i]->w8 == 318) {
            int w = BW(i);
            int h = BH(i);
            myrq[i]->w60 = w;
            myrq[i]->w64 = h;
            m_painter.drawImage(myrq[i]->x - BW(i) / 2, myrq[i]->y - BH(i) / 2, *myrq_bitmap[i]);
            if (adjust_key == 318 && adjust_no == i) {
                m_painter.setPen(Qt::red);
                m_painter.setBrush(Qt::NoBrush);
                DRAW_FRAME();
                DRAW_CORNERS();
            }
        }
    }
}

/* Lets what is behind the container shine through its picture. */
void VLCDraw::touMingToDesktop(int no)
{
    int w = BW(no);
    int h = BH(no);
    QPixmap pm(w, h);
    QImage image;
    int x1 = myrq[no]->x - w / 2;
    int y1 = myrq[no]->y - h / 2;
    int x2 = x1 + w;
    int y2 = y1 + h;
    int dx = 0;
    int dy = 0;
    if (x1 < 0) {
        dx = -x1;
        x1 = 0;
    }
    if (y1 < 0) {
        dy = -y1;
        y1 = 0;
    }
    pm.fill(Qt::white);
    bitBlt(&pm, dx, dy, m_painter.device(), x1, y1, x2 - x1, y2 - y1);
    image = pm;
    TouMing(0, 0, image, *myrq_bitmap[no], 0.8, groundcolor);
}

void VLCDraw::draw_rq_end(int no)
{
    touMingToDesktop(no);
    m_painter.drawImage(myrq[no]->x - BW(no) / 2, myrq[no]->y - BH(no) / 2, *myrq_bitmap[no]);
    if (no == adjust_no && adjust_key >= 101 && adjust_key < 300) {
        m_painter.setPen(Qt::red);
        m_painter.setBrush(Qt::NoBrush);
        m_painter.Rectangle(myrq[no]->x - BW(no) / 2 - 2, myrq[no]->y - BH(no) / 2 - 2,
                            myrq[no]->x + BW(no) / 2 + 2, myrq[no]->y + BH(no) / 2 + 2);
    }
}

/* The liquid. Sets its volume (d17976), its height in the picture (d48) and its colour. */
void VLCDraw::draw_myrq_yeti(VLPainter& p, int no)
{
    double v = 0;
    double h;
    for (int i = 0; i < myrq[no]->yp_count; i++) {
        if (myrq[no]->yp[i] == 0)
            continue;
        if (myrq[no]->yp[i]->wutai == 2)
            v += myrq[no]->d1456[i];
    }
    if (v < 1e-10)
        return;
    COLOR_RGB c;
    c.rgb = get_myrq_yeti_col(no, 1);
    COLOR_RGB c1;
    c1.r = (uint)(c.r / 7.0 * 6.0);
    c1.g = (uint)(c.g / 7.0 * 6.0);
    c1.b = (uint)(c.b / 7.0 * 6.0);
    myrq[no]->w16360 = c.rgb;
    p.setBrush(QBrush(QColor(c.rgb)));
    p.setPen(QColor(c1.rgb));
    if (v > myrq[no]->d40)
        v = myrq[no]->d40;
    switch (myrq[no]->w8) {
    case 204: {
        double t = v / myrq[no]->d40 * BH(no) + 0.5;
        if (t > 53.7)
            t = 53.7;
        h = t * (BH(no) / 76.0);
        p.Rectangle(0, (int)(BH(no) - h), BW(no), BH(no));
        break;
    }
    case 103:
    case 104:
    case 105:
        h = BH(no) - pow((myrq[no]->d40 - v) / myrq[no]->d40, 1.0 / 3.0) * BH(no);
        p.Rectangle(0, (int)(BH(no) - h), BW(no), BH(no));
        break;
    case 101:
    case 102:
    case 106:
    case 107:
    case 108:
    case 121:
    case 201:
    case 202:
    case 212:
        h = v / myrq[no]->d40 * BH(no) + 0.5;
        p.Rectangle(0, (int)(BH(no) - h), BW(no), BH(no));
        break;
    case 211: {
        double k = BH(no) / 115.0;
        h = k * (v / 2.0 + 77.0);
        p.Rectangle(0, (int)(BH(no) - h), BW(no), (int)(BH(no) - k * 77.0));
        break;
    }
    case 210: {
        double k = BH(no) / 98.0;
        h = k * (v / 5.0 * 2.0 + 76.0);
        p.Rectangle(0, (int)(BH(no) - h), BW(no), (int)(BH(no) - k * 77.0));
        break;
    }
    case 209: {
        if (v > 50.0)
            v = 50.0;
        h = (pow((myrq[no]->d40 - (50.0 - v)) / myrq[no]->d40, 1.0 / 3.0) * 25.0 + 30.0) * (BH(no) / 57.0);
        p.Rectangle(0, (int)(BH(no) - h), BW(no), BH(no));
        break;
    }
    case 207:
    case 208: {
        double k = BH(no) / 243.5;
        h = k * (v * 4.0 + 22.0);
        p.Rectangle(0, (int)(BH(no) - h), BW(no), (int)(BH(no) - k * 22.0));
        break;
    }
    }
    myrq[no]->d48 = h;
    myrq[no]->d17976 = v;
}

/* The volume of a solid that has dissolved in the liquid. */
#define RONG_TIJI(i) (myrq[no]->d16368[i] * myrq[no]->yp[i]->fenziliang / myrq[no]->yp[i]->midu)

/* The solid: a heap in the mean colour with the powder's texture, blended into the picture. */
void VLCDraw::draw_myrq_guti(int no)
{
    double v = 0;
    for (int i = 0; i < myrq[no]->yp_count; i++) {
        if (myrq[no]->yp[i] == 0)
            continue;
        if (myrq[no]->yp[i]->wutai == 1) {
            if (RONG_TIJI(i) < myrq[no]->d17976)
                v += myrq[no]->d1456[i] - RONG_TIJI(i);
            else
                v += myrq[no]->d1456[i];
        }
    }
    if (v < 1e-10)
        return;
    COLOR_PART part[100];
    int n = 0;
    for (int i = 0; i < myrq[no]->yp_count; i++) {
        if (myrq[no]->yp[i] == 0)
            continue;
        if (myrq[no]->yp[i]->wutai == 1) {
            uint col = myrq[no]->yp[i]->color;
            part[n].r = (myrq[no]->d1456[i] - RONG_TIJI(i)) * qRed(col) / v;
            part[n].g = (myrq[no]->d1456[i] - RONG_TIJI(i)) * qGreen(col) / v;
            part[n].b = (myrq[no]->d1456[i] - RONG_TIJI(i)) * qBlue(col) / v;
            n++;
        }
    }
    double r = 0;
    double g = 0;
    double b = 0;
    for (int i = 0; i < n; i++) {
        r += part[i].r;
        g += part[i].g;
        b += part[i].b;
    }
    COLOR_RGB c;
    c.r = (uint)r;
    c.g = (uint)g;
    c.b = (uint)b;
    c.a = 0;
    QPixmap pm(myrq_bitmap[no]->size());
    QImage image;
    pm.fill(Qt::white);
    VLPainter p(&pm);
    p.setBrush(QBrush(Qt::black));
    p.setPen(Qt::black);
    if (v > myrq[no]->d40)
        v = myrq[no]->d40;
    int w = BW(no);
    int h = BH(no);
    double t;
    int y;
    switch (myrq[no]->w8) {
    case 102:
    case 107:
    case 121:
    case 201:
    case 202:
        t = v / myrq[no]->d40 * h;
        y = (int)(h - t + w / 4);
        p.Ellipse(0, (int)(h - 2 - t), w, (int)(h - t + w / 2));
        p.setPen(p.brush().color());
        p.Rectangle(0, y, w, h);
        break;
    case 209: {
        t = h - h * pow((myrq[no]->d40 - v) / myrq[no]->d40, 1.0 / 3.0);
        int dy = -h / 2;
        y = (int)(h - t + w / 4);
        p.Ellipse(0, (int)(h + dy - 2 - t), w, (int)(h - t + w / 2) + dy);
        p.setPen(p.brush().color());
        p.Rectangle(0, y + dy, w, h + dy);
        break;
    }
    case 108:
        t = v / myrq[no]->d40 * h;
        y = (int)(h - t + w / 4);
        p.Rectangle(0, (int)(h - 2 - t), w, (int)(h - t + w / 2));
        p.setPen(p.brush().color());
        p.Rectangle(0, y, w, h);
        break;
    case 103:
    case 104:
    case 105:
        t = h - h * pow((myrq[no]->d40 - v) / myrq[no]->d40, 1.0 / 3.0);
        y = (int)(h - t + w / 4);
        p.Ellipse(0, (int)(h - 2 - t), w, (int)(h - t + w / 2));
        p.setPen(p.brush().color());
        p.Rectangle(0, y, w, h);
        break;
    case 106:
        t = v / myrq[no]->d40 * w;
        p.Ellipse((int)(w / 2 - t), (int)(h - 4 - t / 2.0), (int)(t + w / 2), (int)(h - 3 + t / 2.0 * 3.0));
        break;
    case 101:
        if (myrq[no]->w12 == 0) {
            t = v / myrq[no]->d40 * h;
            y = (int)(h - t + w / 4);
            p.Ellipse(0, (int)(h - 2 - t), w, (int)(h - t + w / 2));
            p.setPen(p.brush().color());
            p.Rectangle(0, y, w, h);
        } else if (myrq[no]->w12 == 45) {
            t = v / myrq[no]->d40 * h;
            p.Ellipse((int)(t - 8.0), (int)(h - 5 - t), (int)(t + 8.0), (int)(h + 8 - t));
            p.setPen(p.brush().color());
            p.Rectangle(0, (int)(h - t), w, h);
        } else if (myrq[no]->w12 == 97) {
            t = v / myrq[no]->d40 * w;
            p.Ellipse((int)(w * (5.0 - t / 10.0) / 90.0), (int)((11.0 - t / 5.0) * h / 23.0),
                      (int)(w * (t * 2.0 + 5.0) / 90.0), (int)(h * (h + (12.0 - t / 5.0) * 2.0) / 23.0));
        }
        break;
    }
    p.end();
    image = pm;
    paintCopyImage(image, bitmap_guti_fen);
    TouMing_color(image, c.rgb, 0.15);
    TouMing(0, 0, image, *myrq_bitmap[no], 0.15, 0xffffff);
}

/* The rubber ends of a tube that is joined to another one: 5 pixels back from (x, y). */
#define SHOW_LINK(x, y) \
    p->setPen(QColor(150, 0, 0)); \
    p->setPenWidth(5); \
    p->moveTo(x, y)

#define DG_LINKED(key) (mydg[no]->key >= 1001 && mydg[no]->key <= 1002)

void VLCDraw::draw_dg_byNo(int no, VLPainter* p)
{
    if (p == 0)
        p = &m_painter;
    QPen pen = p->pen();
    uint color;
    if (adjust_key == 1001 && no == adjust_no)
        color = 0xff0000;
    else if (i_bitmap_type == 0)
        color = 0;
    else
        color = 0x5c5c5c;
    p->setPen(QColor(color));
    p->setPenWidth(4);
    switch (mydg[no]->shape) {
    case 1:
        p->moveTo(mydg[no]->x1, mydg[no]->y1);
        p->lineTo(mydg[no]->x1, mydg[no]->y2);
        p->lineTo(mydg[no]->x2, mydg[no]->y2);
        p->setPen(Qt::white);
        p->setPenWidth(1);
        p->moveTo(mydg[no]->x1, mydg[no]->y1);
        p->lineTo(mydg[no]->x1, mydg[no]->y2);
        p->lineTo(mydg[no]->x2, mydg[no]->y2);
        if (DG_LINKED(key1)) {
            SHOW_LINK(mydg[no]->x1, mydg[no]->y1);
            if (mydg[no]->y2 - mydg[no]->y1 > 5)
                p->lineTo(mydg[no]->x1, mydg[no]->y1 + 5);
            else if (mydg[no]->y1 - mydg[no]->y2 > 5)
                p->lineTo(mydg[no]->x1, mydg[no]->y1 - 5);
        }
        if (DG_LINKED(key2)) {
            SHOW_LINK(mydg[no]->x2, mydg[no]->y2);
            if (mydg[no]->x2 - mydg[no]->x1 > 5)
                p->lineTo(mydg[no]->x2 - 5, mydg[no]->y2);
            else if (mydg[no]->x1 - mydg[no]->x2 > 5)
                p->lineTo(mydg[no]->x2 + 5, mydg[no]->y2);
        }
        break;
    case 2:
        p->moveTo(mydg[no]->x1, mydg[no]->y1);
        p->lineTo(mydg[no]->x2, mydg[no]->y1);
        p->lineTo(mydg[no]->x2, mydg[no]->y2);
        p->setPen(Qt::white);
        p->setPenWidth(1);
        p->moveTo(mydg[no]->x1, mydg[no]->y1);
        p->lineTo(mydg[no]->x2, mydg[no]->y1);
        p->lineTo(mydg[no]->x2, mydg[no]->y2);
        if (DG_LINKED(key1)) {
            SHOW_LINK(mydg[no]->x1, mydg[no]->y1);
            if (mydg[no]->x2 - mydg[no]->x1 > 5)
                p->lineTo(mydg[no]->x1 + 5, mydg[no]->y1);
            else if (mydg[no]->x1 - mydg[no]->x2 > 5)
                p->lineTo(mydg[no]->x1 - 5, mydg[no]->y1);
        }
        if (DG_LINKED(key2)) {
            SHOW_LINK(mydg[no]->x2, mydg[no]->y2);
            if (mydg[no]->y2 - mydg[no]->y1 > 5)
                p->lineTo(mydg[no]->x2, mydg[no]->y2 - 5);
            else if (mydg[no]->y1 - mydg[no]->y2 > 5)
                p->lineTo(mydg[no]->x2, mydg[no]->y2 + 5);
        }
        break;
    case 3:
        p->moveTo(mydg[no]->x1, mydg[no]->y1);
        p->lineTo(mydg[no]->x2, mydg[no]->y1);
        p->setPen(Qt::white);
        p->setPenWidth(1);
        p->moveTo(mydg[no]->x1, mydg[no]->y1);
        p->lineTo(mydg[no]->x2, mydg[no]->y1);
        if (DG_LINKED(key1)) {
            SHOW_LINK(mydg[no]->x1, mydg[no]->y1);
            if (mydg[no]->x2 - mydg[no]->x1 > 5)
                p->lineTo(mydg[no]->x1 + 5, mydg[no]->y1);
            else if (mydg[no]->x1 - mydg[no]->x2 > 5)
                p->lineTo(mydg[no]->x1 - 5, mydg[no]->y1);
        }
        if (DG_LINKED(key2)) {
            SHOW_LINK(mydg[no]->x2, mydg[no]->y1);
            if (mydg[no]->x2 - mydg[no]->x1 > 5)
                p->lineTo(mydg[no]->x2 - 5, mydg[no]->y1);
            else if (mydg[no]->x1 - mydg[no]->x2 > 5)
                p->lineTo(mydg[no]->x2 + 5, mydg[no]->y1);
        }
        break;
    case 4:
        p->moveTo(mydg[no]->x1, mydg[no]->y1);
        p->lineTo(mydg[no]->x1, mydg[no]->y2);
        p->setPen(Qt::white);
        p->setPenWidth(1);
        p->moveTo(mydg[no]->x1, mydg[no]->y1);
        p->lineTo(mydg[no]->x1, mydg[no]->y2);
        if (DG_LINKED(key1)) {
            SHOW_LINK(mydg[no]->x1, mydg[no]->y1);
            if (mydg[no]->y2 - mydg[no]->y1 > 5)
                p->lineTo(mydg[no]->x1, mydg[no]->y1 + 5);
            else if (mydg[no]->y1 - mydg[no]->y2 > 5)
                p->lineTo(mydg[no]->x1, mydg[no]->y1 - 5);
        }
        if (DG_LINKED(key2)) {
            SHOW_LINK(mydg[no]->x2, mydg[no]->y2);
            if (mydg[no]->y2 - mydg[no]->y1 > 5)
                p->lineTo(mydg[no]->x2, mydg[no]->y2 - 5);
            else if (mydg[no]->y1 - mydg[no]->y2 > 5)
                p->lineTo(mydg[no]->x2, mydg[no]->y2 + 5);
        }
        break;
    case 5:
        p->setPenWidth(1);
        Pipe(3, *p, mydg[no]->x1, mydg[no]->y1, mydg[no]->x2, mydg[no]->y2, color);
        break;
    }
    p->setPen(pen);
}

void VLCDraw::draw_dg()
{
    for (int i = 0; i < mydg_count; i++) {
        if (!DG_SHOWN(i))
            continue;
        draw_dg_byNo(i, 0);
    }
}

/* The spirit lamps with their flames. */
void VLCDraw::draw_jiujd()
{
    for (int i = 0; i < myrq_count; i++) {
        if (myrq[i]->w8 != 302)
            continue;
        if (RQ_SHOWN(i)) {
            m_painter.drawImage(myrq[i]->x - BW(i) / 2, myrq[i]->y - BH(i) / 2, *myrq_bitmap[i]);
            if (myrq[i]->w56 == 1)
                m_painter.drawImage(myrq[i]->x - myrq_bitmap_white[i]->width() / 2, myrq[i]->y - BH(i) / 2,
                                    *myrq_bitmap_white[i]);
            else if (myrq[i]->w56 == 0) {
                QRect rect(myrq[i]->x - 10, myrq[i]->y - myrq[i]->w96 - 12, 20, myrq[i]->w96);
                drawFlame(rect, 0xff0000, 0xfffafa64, 0xffc8c8ff, groundcolor, &m_painter, 0.5, myrq[i]->w80);
            }
            if (adjust_key == 302 && adjust_no == i) {
                m_painter.setPen(Qt::red);
                m_painter.setBrush(Qt::NoBrush);
                m_painter.Rectangle(myrq[i]->x - BW(i) / 2 - 2, myrq[i]->y - BH(i) / 2 - 2,
                                    myrq[i]->x + BW(i) / 2 + 2, myrq[i]->y + BH(i) / 2 + 2);
            }
        }
        m_painter.setBrush(Qt::NoBrush);
    }
}

/* A lamp's flame (its shape w80 and height w96) under what stands above it; marks what is
 * heated (w156[1]). */
void VLCDraw::set_jiujd()
{
    if (!g_bSetJiujd)
        return;
    g_bSetJiujd = false;
    for (int i = 0; i < myrq_count; i++) {
        if (myrq[i]->w8 == 301 || (myrq[i]->w8 >= 101 && myrq[i]->w8 < 300))
            myrq[i]->w156[1] = 0;
    }
    for (int i = 0; i < myrq_count; i++) {
        if (myrq[i]->w8 != 302)
            continue;
        if (myrq[i]->w56 == 1)
            continue;
        myrq[i]->w80 = 1;
        myrq[i]->w92 = 36;
        myrq[i]->w96 = 18;
        for (int j = 0; j < myrq_count; j++) {
            if (j == i)
                continue;
            int w = BW(j);
            int h = BH(j);
            if (myrq[j]->w8 == 301) {
                if (myrq[j]->w108 == 2) {
                    if (fabs((double)(myrq[j]->x - myrq[i]->x)) < 25.0) {
                        double d = myrq[i]->y - 12.0 - (myrq[j]->y + h / 2.0 - myrq[j]->w124);
                        if (d < 38.0 && d > 12.0) {
                            int t = (int)(d * 2.0 - 22.0);
                            if (t < myrq[i]->w96 || myrq[i]->w80 == 1)
                                myrq[i]->w96 = (int)(t - 3.0);
                            myrq[j]->w156[1] = 1;
                            myrq[i]->w80 = 0;
                            myrq[i]->w92 = 36;
                        }
                    }
                }
            } else if (myrq[j]->w8 == 101) {
                if (myrq[j]->w12 == 0) {
                    if (fabs((double)(myrq[j]->x - myrq[i]->x)) < w / 2.0 - 2.0) {
                        double d = myrq[i]->y - 12.0 - (myrq[j]->y + h / 2.0);
                        if (d < 20.0 && d > 3.0) {
                            myrq[j]->w156[1] = 1;
                            myrq[i]->w80 = 1;
                            myrq[i]->w92 = 36;
                        }
                    }
                } else if (myrq[j]->w12 == 45) {
                    if (fabs(myrq[j]->x - w * 29.0 / 71.0 - myrq[i]->x) < 10.0) {
                        double d = myrq[i]->y - 12.0 - (myrq[j]->y + h / 2.0);
                        if (d < 20.0 && d > 3.0) {
                            int t = (int)(d * 2.0 - 2.0);
                            if (t < myrq[i]->w96 || myrq[i]->w80 == 1)
                                myrq[i]->w96 = t + 5;
                            myrq[i]->w80 = 3;
                            myrq[j]->w156[1] = 1;
                            myrq[i]->w92 = 36;
                        }
                    }
                } else if (myrq[j]->w12 == 97) {
                    if (fabs(myrq[j]->x - 15.0 - myrq[i]->x) < 25.0) {
                        double d = myrq[i]->y - 12.0 - (myrq[j]->y + h / 2.0);
                        if (d < 20.0 && d > 3.0) {
                            d = myrq[i]->y - 12.0 - (myrq[j]->y + h / 2.0 - 8.0);
                            int t = (int)(d * 2.0 - 2.0);
                            if (t < myrq[i]->w96 || myrq[i]->w80 == 1)
                                myrq[i]->w96 = t - 6;
                            myrq[j]->w156[1] = 1;
                            myrq[i]->w80 = 2;
                            myrq[i]->w92 = 36;
                        }
                    }
                }
            } else if (myrq[j]->w8 == 102) {
                if (fabs((double)(myrq[j]->x - myrq[i]->x)) < w / 2.0 - 10.0) {
                    double d = myrq[i]->y - 12.0 - (myrq[j]->y + h / 2.0);
                    if (d < 20.0 && d > 3.0) {
                        int t = (int)(d * 2.0 - 2.0);
                        if (t < myrq[i]->w96 || myrq[i]->w80 == 1)
                            myrq[i]->w96 = t - 3;
                        myrq[j]->w156[1] = 1;
                        myrq[i]->w80 = 0;
                        myrq[i]->w92 = 36;
                    }
                }
            } else if (myrq[j]->w8 == 103) {
                if (fabs((double)(myrq[j]->x - myrq[i]->x)) < w / 2.0 - 10.0) {
                    double d = myrq[i]->y - 12.0 - (myrq[j]->y + h / 2.0);
                    if (d < 20.0 && d > 3.0) {
                        int t = (int)(d * 2.0 - 2.0);
                        if (t < myrq[i]->w96 || myrq[i]->w80 == 1)
                            myrq[i]->w96 = t - 3;
                        myrq[j]->w156[1] = 1;
                        myrq[i]->w80 = 0;
                        myrq[i]->w92 = 36;
                    }
                }
            } else if (myrq[j]->w8 == 106) {
                if (fabs((double)(myrq[j]->x - myrq[i]->x)) < w / 2.0 - 10.0) {
                    double d = myrq[i]->y - 12.0 - (myrq[j]->y + h / 2.0 - 1.0);
                    if (d < 20.0 && d > 3.0) {
                        int t = (int)(d * 2.0 - 2.0);
                        if (t < myrq[i]->w96 || myrq[i]->w80 == 1)
                            myrq[i]->w96 = t - 3;
                        myrq[j]->w156[1] = 1;
                        myrq[i]->w80 = 0;
                        myrq[i]->w92 = 36;
                    }
                }
            } else if (myrq[j]->w8 == 121) {
                if (fabs((double)(myrq[j]->x - myrq[i]->x)) < w / 2.0 - 10.0) {
                    double d = myrq[i]->y - 12.0 - (myrq[j]->y + h / 2.0 - 6.0);
                    if (d < 20.0 && d > 3.0) {
                        int t = (int)(d * 2.0 - 2.0);
                        if (t < myrq[i]->w96 || myrq[i]->w80 == 1)
                            myrq[i]->w96 = t - 3;
                        myrq[j]->w156[1] = 1;
                        myrq[i]->w80 = 0;
                        myrq[i]->w92 = 36;
                    }
                }
            } else if (myrq[j]->w8 == 104 || myrq[j]->w8 == 105) {
                if (fabs((double)(myrq[j]->x - myrq[i]->x)) < w / 2.0 - 10.0) {
                    double d = myrq[i]->y - 12.0 - (myrq[j]->y + h / 2.0);
                    if (d < 20.0 && d > 3.0)
                        myrq[j]->w156[1] = 1;
                }
            }
        }
    }
    for (int i = 0; i < myrq_count; i++) {
        if (myrq[i]->w8 >= 101 && myrq[i]->w8 < 300) {
            int k = myrq_name_to_index(myrq[i]->s128);
            if (k != -1 && myrq[k]->w8 == 301 && myrq[k]->w108 == 2 && myrq[k]->w156[0] == 1)
                myrq[i]->w156[0] = 1;
        }
    }
}

/* The glass rods. */
void VLCDraw::draw_bolb()
{
    for (int i = 0; i < myrq_count; i++) {
        if (!RQ_SHOWN(i))
            continue;
        if (myrq[i]->w8 == 311) {
            m_painter.drawImage(myrq[i]->x - BW(i) / 2, myrq[i]->y - BH(i) / 2, *myrq_bitmap[i]);
            if (adjust_key == 311 && adjust_no == i) {
                m_painter.setBrush(Qt::NoBrush);
                m_painter.setPen(Qt::red);
                m_painter.drawRect(myrq[i]->x - BW(i) / 2, myrq[i]->y - BH(i) / 2, BW(i), BH(i));
            }
        }
    }
}

/* The buttons of the experiment. One with w60 set has a raised frame, which sinks while it is
 * pressed. */
#define HOVERED (mouse_X > x1 && mouse_X < x2 && mouse_Y > y1 && mouse_Y < y2 && doing_key == 1)
#define PRESSED (HOVERED && mouse_down_key == 1)
#define EDGE(fr, fg, fb) \
    c.r = (uint)(fr); \
    c.g = (uint)(fg); \
    c.b = (uint)(fb)
#define EDGE_LIGHT() EDGE((c.r + 255 * 5) / 6, (c.g + 255 * 5) / 6, (c.b + 255 * 5) / 6)
#define EDGE_LIGHT2() EDGE((c.r + 127) / 1.5, (c.g + 127) / 1.5, (c.b + 127) / 1.5)
#define EDGE_DARK() EDGE(c.r / 2.5, c.g / 2.5, c.b / 2.5)
#define EDGE_DARK2() EDGE(c.r / 1.3, c.g / 1.3, c.b / 1.3)

void VLCDraw::draw_mybutton()
{
    QColor color;
    for (int i = 0; i < 100; i++) {
        if (mybutton[i].type == 0)
            break;
        if (mouse_down_key == 1 && adjust_key == 2000) {
            if (can_draw_mybutton_key) {
                if (i == adjust_no)
                    continue;
            } else {
                if (i != adjust_no)
                    continue;
            }
        }
        int x1 = mybutton[i].x - mybutton[i].w / 2;
        int y1 = mybutton[i].y - mybutton[i].h / 2;
        int x2 = mybutton[i].x + mybutton[i].w / 2;
        int y2 = mybutton[i].y + mybutton[i].h / 2;
        if (mybutton[i].w60 == 1) {
            m_painter.setPen(QColor((QRgb)mybutton[i].w64));
            if (HOVERED)
                color = QColor((QRgb)mybutton[i].w76);
            else
                color = QColor((QRgb)mybutton[i].w72);
            m_painter.setBrush(QBrush(QColor(color)));
            m_painter.Rectangle(x1, y1, x2, y2);
            COLOR_RGB c;
            c.rgb = color.rgb() & 0xffffff;
            if (PRESSED) {
                EDGE_DARK();
            } else {
                EDGE_LIGHT();
            }
            c.a = 0;
            m_painter.setPen(QColor(c.r, c.g, c.b));
            m_painter.moveTo(x1, y2 - 1);
            m_painter.lineTo(x1, y1);
            m_painter.lineTo(x2, y1);
            c.rgb = color.rgb() & 0xffffff;
            if (PRESSED) {
                EDGE_DARK2();
            } else {
                EDGE_LIGHT2();
            }
            c.a = 0;
            m_painter.setPen(QColor(c.r, c.g, c.b));
            m_painter.moveTo(x1 + 1, y2 - 1);
            m_painter.lineTo(x1 + 1, y1 + 1);
            m_painter.lineTo(x2, y1 + 1);
            c.rgb = color.rgb() & 0xffffff;
            if (PRESSED) {
                EDGE_LIGHT2();
            } else {
                EDGE_DARK2();
            }
            c.a = 0;
            m_painter.setPen(QColor(c.r, c.g, c.b));
            m_painter.moveTo(x1 + 2, y2 - 2);
            m_painter.lineTo(x2 - 2, y2 - 2);
            m_painter.lineTo(x2 - 2, y1 + 2);
            c.rgb = color.rgb() & 0xffffff;
            if (PRESSED) {
                EDGE_LIGHT();
            } else {
                EDGE_DARK();
            }
            c.a = 0;
            m_painter.setPen(QColor(c.r, c.g, c.b));
            m_painter.moveTo(x1 + 1, y2 - 1);
            m_painter.lineTo(x2 - 1, y2 - 1);
            m_painter.lineTo(x2 - 1, y1 + 1);
        }
        m_painter.setPen(QColor((QRgb)mybutton[i].color));
        m_painter.setBrush(Qt::NoBrush);
        if (PRESSED)
            m_painter.drawText(x1 + 1, y1 + 1, x2 - x1, y2 - y1, Qt::AlignCenter, mybutton[i].text);
        else
            m_painter.drawText(x1, y1, x2 - x1, y2 - y1, Qt::AlignCenter, mybutton[i].text);
        if (adjust_key == 2000 && adjust_no == i && doing_key == 0) {
            m_painter.setPen(Qt::red);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.Rectangle(x1, y1, x2, y2);
            m_painter.setBrush(Qt::white);
            m_painter.setPen(Qt::black);
            m_painter.Rectangle(x1 - 2, y1 - 2, x1 + 4, y1 + 4);
            m_painter.Rectangle(x1 - 2, y2 - 4, x1 + 4, y2 + 2);
            m_painter.Rectangle(x2 - 3, y1 - 2, x2 + 3, y1 + 4);
            m_painter.Rectangle(x2 - 3, y2 - 4, x2 + 3, y2 + 2);
        }
    }
}

/* The stopper of a container; a test tube's lies as the tube does. */
void VLCDraw::draw_rq_gaizi1(int no)
{
    if (myrq[no]->w8 != 101) {
        m_painter.setPen(QColor((QRgb)myrq[no]->w76));
        m_painter.setBrush(QBrush(QColor((QRgb)myrq[no]->w76)));
        m_painter.Rectangle(ROUND(myrq[no]->x + myrq[no]->w60), ROUND(myrq[no]->y + myrq[no]->w64),
                            ROUND(myrq[no]->x + myrq[no]->w68), ROUND(myrq[no]->y + myrq[no]->w72));
    } else {
        if (myrq[no]->w12 == 0) {
            m_painter.setPen(QColor((QRgb)myrq[no]->w76));
            m_painter.setBrush(QBrush(QColor((QRgb)myrq[no]->w76)));
            m_painter.Rectangle(ROUND(myrq[no]->x + myrq[no]->w60), ROUND(myrq[no]->y + myrq[no]->w64),
                                ROUND(myrq[no]->x + myrq[no]->w68), ROUND(myrq[no]->y + myrq[no]->w72));
        } else if (myrq[no]->w12 == 45) {
            m_painter.setPen(QColor((QRgb)myrq[no]->w76));
            m_painter.setBrush(QBrush(QColor((QRgb)myrq[no]->w76)));
            QPointArray pt(4);
            int x1 = myrq[no]->x + BW(no) * 21 / 71;
            int y1 = ROUND(myrq[no]->y - BH(no) * 31 / 72);
            int x2 = myrq[no]->x + BW(no) * 30 / 71;
            int y2 = ROUND(myrq[no]->y - BH(no) * 22 / 72);
            int x3 = myrq[no]->x + BW(no) * 38 / 71;
            int y3 = ROUND(myrq[no]->y - BH(no) * 30 / 72);
            int x4 = myrq[no]->x + BW(no) * 29 / 71;
            int y4 = ROUND(myrq[no]->y - BH(no) * 39 / 72);
            pt.setPoint(0, x1, y1);
            pt.setPoint(1, x2, y2);
            pt.setPoint(2, x3, y3);
            pt.setPoint(3, x4, y4);
            m_painter.drawPolygon(pt);
        } else if (myrq[no]->w12 == 97) {
            m_painter.setPen(QColor((QRgb)myrq[no]->w76));
            m_painter.setBrush(QBrush(QColor((QRgb)myrq[no]->w76)));
            m_painter.Rectangle(myrq[no]->x + BW(no) * 37 / 90, myrq[no]->y - BH(no) * 5 / 23,
                                myrq[no]->x + BW(no) * 50 / 90, myrq[no]->y + BH(no) * 8 / 23);
        }
    }
}

/* An upright container: its contents, then the glass over them. */
void VLCDraw::draw_rq_normal(int no)
{
    if (myrq[no]->w56 == 1)
        draw_rq_gaizi1(no);
    if (myrq[no]->w80 == 1)
        draw_rq_gaizi2(no);
    QPixmap pm(myrq_bitmap[no]->size());
    VLPainter p;
    pm.fill(Qt::white);
    p.begin(&pm);
    myrq[no]->d48 = 0;
    draw_myrq_yeti(p, no);
    draw_myrq_qiti(p, no);
    draw_rq_deposit(p, no);
    if (myrq[no]->d48 > 1.0)
        draw_myrq_yemian(p, no);
    p.end();
    *myrq_bitmap[no] = pm;
    draw_myrq_guti(no);
    pm = *myrq_bitmap[no];
    p.begin(&pm);
    if (doing_key != 0)
        draw_rq_buble(p, no);
    p.end();
    *myrq_bitmap[no] = pm;
    paintCopyImage(*myrq_bitmap[no], *myrq_bitmap_black[no]);
    if ((myrq[no]->w8 == 201 || myrq[no]->w8 == 202) && myrq[no]->w12 == 1000)
        TouMing_all(0, 0, *myrq_bitmap_white[no], *myrq_bitmap[no], 0.3);
    else
        TouMing_all(0, 0, *myrq_bitmap_white[no], *myrq_bitmap[no], 1.0);
}

/* The contents of a tilted hard glass tube. */
void VLCDraw::draw_rq_qingdao_blg(VLPainter& p, int no)
{
    int w = BW(no);
    int h = BH(no);
    int x1 = w / 9;
    int x2 = w * 16 / 18;
    int y = h * 96 / 99;
    QPointArray pt(3);
    pt.setPoint(0, x1, y);
    pt.setPoint(1, x2, y);
    p.setPen(Qt::NoPen);
    pt.setPoint(2, x2, (int)(y - h * 0.93 / 99.0 * myrq[no]->d17976));
    p.setBrush(QColor(get_myrq_yeti_col(no, 1)));
    p.drawPolygon(pt);
    p.setBrush(QColor(get_myrq_guti_col(no, 1)));
    int r = (int)(h * (myrq[no]->d18000 / myrq[no]->d40));
    p.Ellipse(BW(no) - r / 2 - 4, BH(no) / 2 - r, BW(no) + r / 2 * 3 - 3, BH(no) / 2 + r);
}

/* The contents of another tilted container: a triangle on the line (x1, y)-(x2, y), k pixels
 * high for one ml. */
void VLCDraw::draw_rq_qingdao_yigu(VLPainter& p, int no, int x1, int y, int x2, double k)
{
    QPointArray pt(3);
    pt.setPoint(0, x1, y);
    pt.setPoint(1, x2, y);
    p.setPen(Qt::NoPen);
    pt.setPoint(2, x2, (int)(y - k * myrq[no]->d17976));
    p.setBrush(QColor(get_myrq_yeti_col(no, 1)));
    p.drawPolygon(pt);
    pt.setPoint(2, x2, (int)(y - k * myrq[no]->d18000));
    p.setBrush(QColor(get_myrq_guti_col(no, 1)));
    p.drawPolygon(pt);
}

void VLCDraw::draw_rq_qingdao(int no)
{
    QPixmap pm(myrq_bitmap[no]->size());
    VLPainter p;
    pm.fill(Qt::white);
    p.begin(&pm);
    int w = BW(no);
    int h = BH(no);
    switch (myrq[no]->w8) {
    case 101:
        if (myrq[no]->w12 == 0 || myrq[no]->w12 == 45)
            draw_rq_qingdao_yigu(p, no, 1, h * 15 / 18, w * 87 / 88, h * 0.26 / 18.0);
        break;
    case 102:
        if (myrq[no]->w12 == 100)
            draw_rq_qingdao_yigu(p, no, 1, h * 35 / 42, w * 45 / 46, h * 0.7 / 42.0);
        if (myrq[no]->w12 == 200)
            draw_rq_qingdao_yigu(p, no, 1, h * 46 / 53, w * 57 / 58, h * 0.45 / 53.0);
        if (myrq[no]->w12 == 500)
            draw_rq_qingdao_yigu(p, no, 1, h * 68 / 75, w * 81 / 82, h * 0.272 / 75.0);
        break;
    case 103:
        if (myrq[no]->w12 == 100)
            draw_rq_qingdao_yigu(p, no, w * 12 / 65, h * 41 / 60, w * 62 / 65, h * 0.37 / 60.0);
        if (myrq[no]->w12 == 250)
            draw_rq_qingdao_yigu(p, no, w * 16 / 84, h * 55 / 79, w * 81 / 84, h * 0.204 / 79.0);
        break;
    case 104:
        if (myrq[no]->w12 == 100)
            draw_rq_qingdao_yigu(p, no, w * 9 / 92, h * 46 / 63, w * 84 / 92, h * 0.4 / 63.0);
        break;
    case 105:
        if (myrq[no]->w12 == 100)
            draw_rq_qingdao_yigu(p, no, w * 9 / 89, h * 46 / 62, w * 84 / 89, h * 0.39 / 62.0);
        break;
    case 106:
        draw_rq_qingdao_blg(p, no);
        break;
    case 121:
        if (myrq[no]->w12 == 50)
            draw_rq_qingdao_yigu(p, no, 1, h * 39 / 44, w * 15 / 17, h * 0.78 / 44.0);
        break;
    case 201:
        draw_rq_qingdao_yigu(p, no, w * 3 / 49, h * 29 / 30, w * 48 / 49, h * 0.6 / 30.0);
        break;
    case 202:
        draw_rq_qingdao_yigu(p, no, w * 3 / 52, h * 29 / 30, w * 51 / 52, h * 0.6 / 30.0);
        break;
    }
    p.end();
    *myrq_bitmap[no] = pm;
    paintCopyImage(*myrq_bitmap[no], *myrq_bitmap_black[no]);
    if ((myrq[no]->w8 == 201 || myrq[no]->w8 == 202) && myrq[no]->w12 == 1000)
        TouMing_all(0, 0, *myrq_bitmap_white[no], *myrq_bitmap[no], 0.3);
    else
        TouMing_all(0, 0, *myrq_bitmap_white[no], *myrq_bitmap[no], 1.0);
}

/* The thermometers. One whose bulb is in a container's liquid shows its temperature. */
#define TW_X myrq[i]->x
#define TW_Y (myrq[i]->y + BH(i) / 2)
#define IN_YETI (TW_Y - 4 < myrq[j]->y + BH(j) / 2 && myrq[j]->y + BH(j) / 2 - myrq[j]->d48 < TW_Y - 8)

void VLCDraw::draw_wendj()
{
    for (int i = 0; i < myrq_count; i++) {
        if (myrq[i]->w8 != 303)
            continue;
        if (!RQ_SHOWN(i))
            continue;
        m_painter.drawImage(myrq[i]->x - BW(i) / 2, myrq[i]->y - BH(i) / 2, *myrq_bitmap[i]);
        myrq[i]->d136 = 20.0;
        for (int j = 0; j < myrq_count; j++) {
            switch (myrq[j]->w8) {
            case 102:
                if (TW_X > myrq[j]->x - BW(j) / 2 + 9 && TW_X < myrq[j]->x + BW(j) / 2 - 4 && IN_YETI)
                    myrq[i]->d136 = myrq[j]->d136;
                break;
            case 105:
                if (TW_X > myrq[j]->x - 4 && TW_X < myrq[j]->x + 4 && IN_YETI)
                    myrq[i]->d136 = myrq[j]->d136;
                break;
            case 121:
                if (TW_X > myrq[j]->x - BW(j) / 2 + 2 && TW_X < myrq[j]->x + BW(j) / 2 - 2 && IN_YETI)
                    myrq[i]->d136 = myrq[j]->d136;
                break;
            case 104:
                if (TW_X > myrq[j]->x - 4 && TW_X < myrq[j]->x + 4 && IN_YETI)
                    myrq[i]->d136 = myrq[j]->d136;
                break;
            case 103:
                if (myrq[j]->w12 == 100) {
                    if (TW_X > myrq[j]->x - 4 && TW_X < myrq[j]->x + 4 && IN_YETI)
                        myrq[i]->d136 = myrq[j]->d136;
                } else if (myrq[j]->w12 == 250) {
                    if (TW_X > myrq[j]->x - BW(j) / 2 + 6 && TW_X < myrq[j]->x + BW(j) / 2 - 6 && IN_YETI)
                        myrq[i]->d136 = myrq[j]->d136;
                }
                break;
            case 101:
                if (myrq[j]->w12 == 0) {
                    if (TW_X > myrq[j]->x - 5 && TW_X < myrq[j]->x + 5 && IN_YETI)
                        myrq[i]->d136 = myrq[j]->d136;
                }
                break;
            case 107:
                if (myrq[j]->w12 == 100) {
                    if (TW_X > myrq[j]->x - 6 && TW_X < myrq[j]->x + 6 && IN_YETI)
                        myrq[i]->d136 = myrq[j]->d136;
                }
                break;
            }
        }
        double t = myrq[i]->d136;
        if (t > 100.0)
            t = 100.0;
        m_painter.setPen(Qt::red);
        m_painter.moveTo(myrq[i]->x, myrq[i]->y + BH(i) / 2 - BH(i) * 8 / 122);
        m_painter.lineTo(myrq[i]->x, (int)(myrq[i]->y + BH(i) / 2 + BH(i) * (-15.0 - t) / 122.0));
        m_painter.setPen(Qt::black);
        char buf[20];
        gcvt(t, 3, buf);
        m_painter.drawText(myrq[i]->x + 5, (int)(myrq[i]->y - BH(i) / 2.0 + 1.0 + m_painter.TextHeight()), buf);
        m_painter.setBrush(Qt::NoBrush);
        if (adjust_key == 303 && i == adjust_no) {
            m_painter.setPen(Qt::red);
            m_painter.setBrush(Qt::NoBrush);
            DRAW_FRAME();
        }
    }
}

/* The buttons beside a dropper (204), a burette (207, 208) and a separating funnel (211). */
QRect VLCDraw::getControlButtonRect(int rq, int no)
{
    QRect rect;
    int x = myrq[rq]->x;
    int y = myrq[rq]->y;
    int w1 = myrq_bitmap[rq]->width() / 2;
    int h1 = myrq_bitmap[rq]->height() / 2;
    int w = m_painter.TextWidth(QObject::tr("\xce\xfc\xc8\xa1")) + 2;   /* 吸取 */
    int h = m_painter.TextHeight() + 2;
    switch (myrq[rq]->w8) {
    case 204:
    case 211:
        rect.setRect(x + w1 + 4, y - h1 + no * (h + 2), w, h);
        break;
    case 207:
    case 208:
        rect.setRect(x + w1 + 4, y + h1 - h * 3 - 4 + no * (h + 2), w, h);
        break;
    }
    return rect;
}

/* Draws them for the selected container; the pressed one is black, that of an open tap green. */
#define DRAW_KONGZHI(n, text) { \
        rect = getControlButtonRect(no, n); \
        m_painter.drawRect(rect); \
        m_painter.drawText(rect, Qt::AlignCenter, QObject::tr(text)); \
    }

void VLCDraw::draw_rq_kongzhi(int no)
{
    if (adjust_key < 101 || adjust_key >= 300)
        return;
    if (adjust_no != no)
        return;
    QRect rect;
    m_painter.setPen(QColor(0, 50, 200));
    switch (myrq[no]->w8) {
    case 204:
        if (mouse_down_key == 1 && adjust_in == 1)
            m_painter.setBrush(QBrush(Qt::black));
        else
            m_painter.setBrush(Qt::NoBrush);
        DRAW_KONGZHI(0, "\xce\xfc\xc8\xa1");   /* 吸取 */
        if (mouse_down_key == 1 && adjust_in == 2)
            m_painter.setBrush(QBrush(Qt::black));
        else
            m_painter.setBrush(Qt::NoBrush);
        DRAW_KONGZHI(1, "\xb5\xe3\xb5\xce");   /* 点滴 */
        break;
    case 207:
    case 208:
    case 211:
        if (mouse_down_key == 1 && adjust_in == 1)
            m_painter.setBrush(QBrush(Qt::black));
        else if (myrq[no]->w104 == 0)
            m_painter.setBrush(QBrush(QColor(200, 255, 200)));
        else
            m_painter.setBrush(Qt::NoBrush);
        DRAW_KONGZHI(0, "\xb4\xf2\xbf\xaa");   /* 打开 */
        m_painter.setBrush(Qt::NoBrush);
        if (mouse_down_key == 1 && adjust_in == 2)
            m_painter.setBrush(QBrush(Qt::black));
        else
            m_painter.setBrush(Qt::NoBrush);
        DRAW_KONGZHI(1, "\xb9\xd8\xb1\xd5");   /* 关闭 */
        if (mouse_down_key == 1 && adjust_in == 3)
            m_painter.setBrush(QBrush(Qt::black));
        else
            m_painter.setBrush(Qt::NoBrush);
        DRAW_KONGZHI(2, "\xb5\xe3\xb5\xce");   /* 点滴 */
        break;
    }
}

/* The containers. */
void VLCDraw::draw_rq()
{
    int no[1000];
    int n = 0;
    for (int i = 0; i < myrq_count; i++) {
        if (myrq[i]->w8 >= 101 && myrq[i]->w8 < 300) {
            if (!RQ_SHOWN(i))
                continue;
            no[n] = i;
            n++;
        }
    }
    for (int i = 0; i < n; i++) {
        int k = no[i];
        if (myrq[k]->w24 == 2 && myrq[k]->w56 == 0)
            draw_rq_qingdao(k);
        else
            draw_rq_normal(k);
        draw_rq_end(k);
    }
    if (doing_key == 1) {
        for (int i = 0; i < n; i++)
            draw_rq_kongzhi(no[i]);
    }
}

/* Replaces every "{name}" of a variable by its value. */
QString VLCDraw::str_bl_to_str(const QString& s)
{
    QString r = s;
    QString name;
    int a, b, from = 0;
    while (from >= 0) {
        a = s.find(QChar('{'), from, TRUE);
        b = s.find(QChar('}'), a, TRUE);
        if (a < 0 || b < 0)
            break;
        from = a + 1;
        name = s.mid(a + 1, b - a - 1);
        int k = myallbl.nametoindex(name);
        if (k >= 0)
            r.replace(QRegExp("{" + name + "}", TRUE, FALSE), myallbl.b[k].value);
    }
    return r;
}

/* A note or a label at (dx, dy). The digits and charges of formulas are lowered and raised. */
#define IS_BIG(s) (s >= "A" && s <= "Z")
#define IS_SMALL(s) (s >= "a" && s <= "z")
#define IS_DIGIT(s) (s >= "0" && s <= "9")
#define OUT(y) \
    m_painter.drawText(x, y, t); \
    x += m_painter.TextWidth(t); \
    t = ""

void VLCDraw::drawZhuShi(ZHU_SHI_S& z, bool sel, int dx, int dy)
{
    QString line;
    QString t;
    QString c;
    QString prev;
    QString next;
    QString next2;
    m_painter.setBrush(Qt::NoBrush);
    m_painter.setPen(QColor((QRgb)z.color));
    int k = 0;
    int maxw = 0;
    while (k < z.lines.count()) {
        line = str_bl_to_str(z.lines[k]);
        int len = line.length();
        t = "";
        int x = dx + z.x;
        int y = (int)(z.y + fabs(z.w28 * 1.1 * (k + 1)) + dy);
        int n = 0;
        for (int i = 0; i < len; i++) {
            c = line.mid(i, 1);
            if (i > 0)
                prev = line.mid(i - 1, 1);
            else
                prev = "";
            if (i < len - 1)
                next = line.mid(i + 1, 1);
            else
                next = "";
            if (i < len - 2)
                next2 = line.mid(i + 2, 1);
            else
                next2 = "";
            if ("+" == c || "-" == c || IS_DIGIT(c)) {
                if (n != 0) {
                    OUT(y);
                }
                n = 0;
                int type = 0;
                if ("+" == c)
                    type = plusWordState(line, i);
                else if ("-" == c) {
                    if (IS_BIG(prev) || IS_SMALL(prev) || IS_DIGIT(prev))
                        type = 1;
                } else {
                    if (i != 0 && !(" " == prev)) {
                        if (next == "-" || (next == "+" && plusWordState(line, i + 1)))
                            type = 1;
                        else if (IS_BIG(prev) || IS_SMALL(prev) || prev == "]" || prev == ")")
                            type = 2;
                    }
                }
                if (type == 0) {
                    t += c;
                    n++;
                } else if (type == 1) {
                    t += c;
                    OUT(y - m_painter.TextHeight() / 4);
                } else if (type == 2) {
                    t += c;
                    OUT(y + m_painter.TextHeight() / 3);
                }
            } else {
                t += c;
                n++;
            }
        }
        if (n != 0) {
            OUT(y);
        }
        int w = x - (dx + z.x);
        if (w > maxw)
            maxw = w;
        k++;
    }
    z.w12 = maxw;
    if (sel && z.lines.count() != 0) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        m_painter.Rectangle(dx + z.x - 2, dy + z.y, dx + z.x + 1 + z.w12, dy + z.y + z.w16);
    }
}

void VLCDraw::draw_zhu_shi_s()
{
    for (int i = 0; i < 100; i++) {
        if (zhu_shi_s[i].flag == 0)
            return;
        if (mouse_down_key == 1 && adjust_key == 1000) {
            if (can_draw_zhu_shi_s_key) {
                if (i == adjust_no)
                    continue;
            } else {
                if (i != adjust_no)
                    continue;
            }
        }
        int sel = adjust_key == 1000 ? (i == adjust_no) : 0;
        drawZhuShi(zhu_shi_s[i], sel, 0, 0);
    }
}

/* The containers' labels. */
void VLCDraw::draw_rq_zhu_shi_s()
{
    for (int i = 0; i < myrq_count; i++) {
        if (!RQ_SHOWN(i))
            continue;
        int sel = adjust_key == myrq[i]->w8 && i == adjust_no ? (adjust_in == 12) : 0;
        drawZhuShi(myrq[i]->zhu_shi, sel, myrq[i]->x, myrq[i]->y);
    }
}

/* The clamp, for the angle at which it holds the container. */
void VLCDraw::reloadTieJ1Bitmap(int no)
{
    if (fabs(myrq[no]->d32) < 0.1)
        myrq_bitmap_black[no]->load(bitmap_path + "tiej1_90.bmp");
    else if (fabs(myrq[no]->d32 - 97.0) < 0.1)
        myrq_bitmap_black[no]->load(bitmap_path + "tiej1_97.bmp");
    else if (fabs(myrq[no]->d32 - 45.0) < 0.1)
        myrq_bitmap_black[no]->load(bitmap_path + "tiej1_45.bmp");
    else if (fabs(myrq[no]->d32 - 90.0) < 0.1)
        myrq_bitmap_black[no]->load(bitmap_path + "tiej1_0.bmp");
    else
        myrq_bitmap_black[no]->load(bitmap_path + "tiej1.bmp");
    vlcMakeImageTransparent(*myrq_bitmap_black[no], Qt::white);
}

/* The stand's clamp and ring, in front of the container. */
void VLCDraw::draw_tiejt2_byNo(int no, VLPainter* p)
{
    if (p == 0)
        p = &m_painter;
    QImage image;
    if (myrq[no]->w12 == 0) {
        if (myrq[no]->w104 == 1)
            p->drawImage(myrq[no]->x - BW(no) / 2, myrq[no]->y + BH(no) / 2 - myrq[no]->w116, *myrq_bitmap_black[no]);
        if (myrq[no]->w108 == 1 || myrq[no]->w108 == 2)
            p->drawImage(myrq[no]->x - BW(no) / 2, myrq[no]->y + BH(no) / 2 - myrq[no]->w124, *myrq_bitmap_white[no]);
        if (myrq[no]->w108 == 2)
            p->drawImage(myrq[no]->x - BW(no) / 2 + 8, myrq[no]->y + BH(no) / 2 - myrq[no]->w124 + 2,
                         *myrq_bitmap1[no]);
    } else if (myrq[no]->w12 == 1) {
        if (myrq[no]->w104 == 1) {
            double oldRad = myrq[no]->d32;
            for (int i = 0; i < myrq_count; i++) {
                if (myrq[i]->s128 == myrq[no]->name && myrq[i]->w132 == 3011) {
                    if (myrq[i]->w8 == 101) {
                        if (myrq[i]->w12 == 97) {
                            myrq[no]->d32 = 0;
                            break;
                        }
                        if (myrq[i]->w12 == 45) {
                            myrq[no]->d32 = 45.0;
                            break;
                        }
                        if (myrq[i]->w12 == 0) {
                            myrq[no]->d32 = 90.0;
                            break;
                        }
                    } else if (myrq[i]->w8 == 106) {
                        myrq[no]->d32 = 0;
                        break;
                    } else if (myrq[i]->w8 == 104 || myrq[i]->w8 == 105) {
                        myrq[no]->d32 = 90.0;
                        break;
                    }
                }
            }
            if (oldRad != myrq[no]->d32) {
                qDebug("oldRad: %f, myrq[i]->rad:%f", oldRad, myrq[no]->d32);
                reloadTieJ1Bitmap(no);
            }
            p->drawImage(myrq[no]->x - myrq_bitmap_black[no]->width() / 2,
                         myrq[no]->y + BH(no) / 2 - myrq[no]->w116, *myrq_bitmap_black[no]);
        }
        if (myrq[no]->w108 == 1 || myrq[no]->w108 == 2)
            p->drawImage(myrq[no]->x - myrq_bitmap_white[no]->width() / 2,
                         myrq[no]->y + BH(no) / 2 - myrq[no]->w124, *myrq_bitmap_white[no]);
        if (myrq[no]->w108 == 2)
            p->drawImage(myrq[no]->x - myrq_bitmap1[no]->width() / 2, myrq[no]->y + BH(no) / 2 - myrq[no]->w124,
                         *myrq_bitmap1[no]);
    }
}

void VLCDraw::draw_tiejt2()
{
    for (int i = 0; i < myrq_count; i++) {
        if (myrq[i]->w8 != 301)
            continue;
        if (!RQ_SHOWN(i))
            continue;
        draw_tiejt2_byNo(i, 0);
    }
}

VLCDraw::VLCDraw()
{
}

VLCDraw::~VLCDraw()
{
}

void VLCDraw::redraw(QPixmap& pm)
{
    if (pm.isNull())
        return;
    m_painter.begin(&pm);
    m_painter.setFontSize(12);
    m_painter.setPenWidth(1);
    set_jiujd();
    draw_picobj();
    draw_fun_graph();
    draw_zhu_shi_s();
    draw_muk();
    draw_jiujd();
    draw_tiejt1();
    draw_dg();
    draw_wendj();
    draw_bolb();
    if (doing_key == 1 && mouse_down_key == 0)
        QingDao::draw(m_painter);
    draw_rq();
    draw_rq_zhu_shi_s();
    draw_tiejt2();
    draw_mybutton();
    m_painter.end();
}

/* 1: the '+' at i is a charge (it follows a symbol), 0: it is a sign between formulas. */
int plusWordState(const QString& s, int i)
{
    if ("+" != s.mid(i, 1))
        return 0;
    QString prev = "";
    QString next = "";
    QString next2 = "";
    int len = s.length();
    if (i > 0)
        prev = s.mid(i - 1, 1);
    if (i < len - 1)
        next = s.mid(i + 1, 1);
    if (i < len - 2)
        next2 = s.mid(i + 2, 1);
    if (i == 0 || " " == prev)
        return 0;
    if (IS_BIG(next) || IS_DIGIT(next))
        return 0;
    if (next == " " && IS_BIG(next2))
        return 0;
    if (next == " " && IS_DIGIT(next2))
        return 0;
    if (IS_BIG(prev) || IS_SMALL(prev) || IS_DIGIT(prev))
        return 1;
    return 0;
}
