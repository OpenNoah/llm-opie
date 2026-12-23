/* vlckernel.cpp: the chemistry kernel: the objects of an experiment, the reactions in the
 * containers, and the gas and liquid that move between them. One step is
 * VLCCanvasView::procTiming. */

#include "vlcdefs.h"
#include "vlcdata.h"
#include "vlallbl.h"
#include "vlcbuble.h"
#include "vlcypmanager.h"
#include "nk2messagebox.h"
#include "vldeps.h"
#include "vlpainter.h"
#include <qobject.h>
#include <qimage.h>
#include <qregion.h>
#include <qtextcodec.h>
#include <stdio.h>
#include <math.h>

extern QString DATA_PATH;

struct COLOR_PART {
    double r, g, b;
};

YAOPIN* gs_pYpH2O;           /* water */
YAOPIN* gs_pYpDxqt;          /* 惰性气体, the inert gas */
YAOPIN* gs_pYpCuSO4;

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
TBuble* myrq_buble[100];
TDeposit* myrq_deposit[100];

/* The container that the mouth of gas bottle rq is under water in, -1: none. */
int pan_duan_jiqp1(int rq)
{
    for (int i = 0; i < myrq_count; i++) {
        if (i == rq)
            continue;
        if (myrq[rq]->x - 8 > myrq[i]->x - myrq_bitmap[i]->width() / 2 + 3
            && myrq[rq]->x + 8 < myrq[i]->x + myrq_bitmap[i]->width() / 2 - 3
            && myrq[rq]->y + myrq_bitmap[rq]->height() / 2 < myrq[i]->y + myrq_bitmap[i]->height() / 2
            && myrq[rq]->y + myrq_bitmap[rq]->height() / 2 > myrq[i]->y + myrq_bitmap[i]->height() / 2 - myrq[i]->d48)
            return i;
    }
    return -1;
}

/* The mass and the volume of the reagents in container rq, from their amounts of substance. */
void jisuan_zhiliang_tiji_in_myrq_k(int rq)
{
    myrq[rq]->d17976 = 0;
    myrq[rq]->d17984 = 0;
    myrq[rq]->d17992 = 0;
    myrq[rq]->d18000 = 0;
    for (int i = 0; i < myrq[rq]->yp_count; i++) {
        if (myrq[rq]->yp[i] == 0)
            continue;
        myrq[rq]->d656[i] = myrq[rq]->d2256[i] * myrq[rq]->yp[i]->fenziliang;
        if (myrq[rq]->d2256[i] < -1e-10)
            return;
        if (myrq[rq]->yp[i]->wutai == 1) {
            myrq[rq]->d1456[i] = myrq[rq]->d656[i] / myrq[rq]->yp[i]->midu;
            myrq[rq]->d18000 += myrq[rq]->d1456[i];
        } else if (myrq[rq]->yp[i]->wutai == 2) {
            myrq[rq]->d1456[i] = myrq[rq]->d656[i] / myrq[rq]->yp[i]->midu;
            myrq[rq]->d17976 += myrq[rq]->d1456[i];
        } else if (myrq[rq]->yp[i]->wutai == 3) {
            myrq[rq]->d1456[i] = myrq[rq]->d2256[i] * 22400.0;
            myrq[rq]->d17984 += myrq[rq]->d2256[i];
        }
    }
    myrq[rq]->d17992 = myrq[rq]->d17984 * 22400.0;
    myrq[rq]->d168 = (myrq[rq]->d17992 - (myrq[rq]->d40 - myrq[rq]->d17976)) / 22400.0;
    if (myrq[rq]->d168 < 0)
        myrq[rq]->d168 = 0;
}

/* The colour of the solids in container rq that are not dissolved, mixed by volume; 0: none.
 * model 2: darker, for the edge. */
uint get_myrq_guti_col(int rq, int model)
{
    double total = 0;
    for (int i = 0; i < myrq[rq]->yp_count; i++) {
        if (myrq[rq]->yp[i] == 0)
            continue;
        if (myrq[rq]->yp[i]->wutai == 1) {
            double v = myrq[rq]->d16368[i] * myrq[rq]->yp[i]->fenziliang / myrq[rq]->yp[i]->midu;
            if (v < myrq[rq]->d17976)
                total += myrq[rq]->d1456[i] - v;
            else
                total += myrq[rq]->d1456[i];
        }
    }
    if (total < 1e-10)
        return 0;
    COLOR_PART part[100];
    int n = 0;
    for (int i = 0; i < myrq[rq]->yp_count; i++) {
        if (myrq[rq]->yp[i] == 0)
            continue;
        if (myrq[rq]->yp[i]->wutai == 1) {
            double k = (myrq[rq]->d1456[i] - myrq[rq]->d16368[i] * myrq[rq]->yp[i]->fenziliang / myrq[rq]->yp[i]->midu) / total;
            part[n].r = k * qRed(myrq[rq]->yp[i]->color);
            part[n].g = k * qGreen(myrq[rq]->yp[i]->color);
            part[n].b = k * qBlue(myrq[rq]->yp[i]->color);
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
    uint col = c.rgb;
    if (model == 1)
        return col;
    if (model == 2) {
        COLOR_RGB d;
        d.r = (uint)(qRed(col) / 6.0 * 5.0);
        d.g = (uint)(qGreen(col) / 6.0 * 5.0);
        d.b = (uint)(qBlue(col) / 6.0 * 5.0);
        d.a = 0;
        return d.rgb;
    }
    return 0;
}

/* The temperatures: containers over a burning lamp get warmer, up to 100 degrees with a liquid in
 * them and 800 without; the others cool down to 20. */
void rongqi_wendu()
{
    for (int i = 0; i < myrq_count; i++) {
        double k = myrq[i]->w16264[2];   /* the speed, 1..19, 10: normal */
        if (k < 1)
            k = 1;
        if (k > 19)
            k = 19;
        if (fabs(k - 10) < 0.1)
            k = 1;
        else if (k > 10)
            k = k - 9;
        else if (k < 10)
            k = k / 10;
        switch (myrq[i]->w8) {
        case 101:
        case 102:
        case 103:
        case 104:
        case 105:
        case 106:
        case 108:
        case 121:
            if (myrq[i]->w156[1] == 1) {
                if (myrq[i]->d17976 > 0.001) {
                    myrq[i]->d136 += step_t * 5.0 * k;
                    if (myrq[i]->d136 > 100)
                        myrq[i]->d136 = 100;
                } else {
                    myrq[i]->d136 += step_t * 50.0 * k;
                    if (myrq[i]->d136 > 800)
                        myrq[i]->d136 = 800;
                }
            } else if (myrq[i]->w156[1] == 0) {
                myrq[i]->d136 -= step_t * 5.0 * k;
                if (myrq[i]->d136 < 20)
                    myrq[i]->d136 = 20;
            }
            break;
        }
    }
}

/* Whether two equations are the same: the same reagents on both sides and, unless model is 2, the
 * same condition. */
int comp_fcs(FANGCHENGSHI* a, FANGCHENGSHI* b, int model)
{
    if (a->source_count != b->source_count)
        return 0;
    if (a->target_count != b->target_count)
        return 0;
    if (model != 2 && a->tiaojian != b->tiaojian)
        return 0;
    int n = 0;
    int m = 0;
    for (int i = 0; i < a->source_count; i++) {
        for (int j = 0; j < b->source_count; j++) {
            if (a->a_source[i] == b->a_source[j]) {
                n++;
                break;
            }
        }
    }
    for (int i = 0; i < a->target_count; i++) {
        for (int j = 0; j < b->target_count; j++) {
            if (a->a_target[i] == b->a_target[j]) {
                m++;
                break;
            }
        }
    }
    return a->source_count == n && a->target_count == m;
}

/* 1 when all products of equation fcs (of all_fcs) are in container rq, else -1. */
int find_scw_rq_fcs(int rq, int fcs)
{
    int n = 0;
    for (int i = 0; i < all_fcs[fcs]->target_count; i++)
        for (int j = 0; j < myrq[rq]->yp_count; j++)
            if (myrq[rq]->yp_name[j] == all_fcs[fcs]->a_target[i])
                n++;
    if (n == all_fcs[fcs]->target_count)
        return 1;
    return -1;
}

/* The same for its reactants. */
int find_fyw_rq_fcs(int rq, int fcs)
{
    int n = 0;
    for (int i = 0; i < all_fcs[fcs]->source_count; i++)
        for (int j = 0; j < myrq[rq]->yp_count; j++)
            if (myrq[rq]->yp_name[j] == all_fcs[fcs]->a_source[i])
                n++;
    if (n == all_fcs[fcs]->source_count)
        return 1;
    return -1;
}

int mydg_name_to_index(const QString& name)
{
    for (int i = 0; i < mydg_count; i++)
        if (mydg[i]->name == name)
            return i;
    return -1;
}

int myrq_name_to_index(const QString& name)
{
    for (int i = 0; i < myrq_count; i++)
        if (myrq[i]->name == name)
            return i;
    return -1;
}

int ypname_to_index_in_myrq(int rq, const QString& name)
{
    for (int i = 0; i < myrq[rq]->yp_count; i++)
        if (myrq[rq]->yp_name[i] == name)
            return i;
    return -1;
}

bool PtInRegion(const QPointArray& a, int x, int y)
{
    QRegion r(a);
    return r.contains(QPoint(x, y));
}

void save_yp_file(const QString& path)
{
    VLCYpManager::writeData(path);
}

void read_all_yp(const QString& path)
{
    VLCYpManager::readData(path);
}

void deal_fun_graph_data()
{
    qDebug("deal_fun_graph_data()");
}

/* The edges of a container's picture. */
#define RQ_LEFT(i)   (myrq[i]->x - myrq_bitmap[i]->width() * 0.5)
#define RQ_RIGHT(i)  (myrq[i]->x + myrq_bitmap[i]->width() * 0.5)
#define RQ_TOP(i)    (myrq[i]->y - myrq_bitmap[i]->height() * 0.5)
#define RQ_BOTTOM(i) (myrq[i]->y + myrq_bitmap[i]->height() * 0.5)
/* Container i now stands on (hangs from) j: how, and j's name. */
#define RQ_HANG(i, j, how) \
    myrq[i]->w132 = how; \
    myrq[i]->s128 = myrq[j]->name
/* Moves what belongs to container i along, too. */
#define RQ_MOVED(i, dx, dy) \
    make_cong_shu_position(myrq[i]->name, dx, dy); \
    make_dg_cong_shu_rq_position(myrq[i]->name, dx, dy)
/* The clamp and the ring of iron stand j, from the middle of the stand. */
#define JIAZI_Y(j) (myrq_bitmap[j]->height() * 0.5 - myrq[j]->w116)
#define TIEQUAN_Y(j) (myrq_bitmap[j]->height() * 0.5 - myrq[j]->w124 + 6.0)

/* Which container stands on which: on the foot, in the clamp or on the ring of an iron stand, on
 * a block of wood, a funnel in a bottle. A container near its place is moved there, with
 * everything that belongs to it. */
void make_cong_shu()
{
    for (int i = 0; i < myrq_count; i++) {
        int dx, dy;
        myrq[i]->w132 = 0;
        myrq[i]->s128 = "";
        if (myrq[i]->w8 == 102 || myrq[i]->w8 == 103 || myrq[i]->w8 == 105 || myrq[i]->w8 == 107 || myrq[i]->w8 == 302) {
            for (int j = 0; j < myrq_count; j++) {   /* the foot of a stand */
                if (myrq[j]->w8 != 301)
                    continue;
                if (myrq[j]->x - (myrq_bitmap[j]->width() * 0.5 + 10.0) < RQ_LEFT(i)
                    && RQ_RIGHT(i) < myrq[j]->x + (myrq_bitmap[j]->width() * 0.5 + 10.0)
                    && myrq[j]->y + myrq_bitmap[j]->height() / 2 - 15 < RQ_BOTTOM(i)
                    && RQ_BOTTOM(i) < myrq[j]->y + myrq_bitmap[j]->height() / 2 + 1) {
                    RQ_HANG(i, j, 301);
                    dy = myrq[i]->y;
                    myrq[i]->y = (int)(myrq[j]->y + (myrq_bitmap[j]->height() * 0.5 - myrq_bitmap[j]->height() * 7.0 / 206.0 - myrq_bitmap[i]->height() * 0.5));
                    dy = myrq[i]->y - dy;
                    RQ_MOVED(i, 0, dy);
                    goto next;
                }
            }
        }
        if (myrq[i]->w8 == 102 || myrq[i]->w8 == 103) {
            for (int j = 0; j < myrq_count; j++) {   /* the ring, with the gauze on it */
                if (myrq[j]->w8 != 301)
                    continue;
                if (myrq[j]->w108 != 2)
                    continue;
                if (myrq[j]->x - (myrq_bitmap[j]->width() * 0.5 + 10.0) < RQ_LEFT(i)
                    && RQ_RIGHT(i) < myrq[j]->x + (myrq_bitmap[j]->width() * 0.5 - 4.0 + 10.0)
                    && myrq[j]->y + (TIEQUAN_Y(j) - 8.0) < RQ_BOTTOM(i)
                    && RQ_BOTTOM(i) < myrq[j]->y + (TIEQUAN_Y(j) + 8.0)) {
                    RQ_HANG(i, j, 3012);
                    dy = myrq[i]->y;
                    myrq[i]->y = (int)(myrq[j]->y + (myrq_bitmap[j]->height() * 0.5 - 2.0 - myrq[j]->w124 + 6.0 - myrq_bitmap[i]->height() * 0.5));
                    dy = myrq[i]->y - dy;
                    RQ_MOVED(i, 0, dy);
                    goto next;
                }
            }
        }
        if (myrq[i]->w8 == 209) {
            for (int j = 0; j < myrq_count; j++) {   /* a funnel in the ring */
                if (myrq[j]->w8 != 301)
                    continue;
                if (myrq[j]->w108 != 1)
                    continue;
                if (myrq[j]->x - (myrq_bitmap[j]->width() * 0.5 + 10.0) < RQ_LEFT(i)
                    && RQ_RIGHT(i) < myrq[j]->x + (myrq_bitmap[j]->width() * 0.5 - 4.0 + 10.0)
                    && myrq[j]->y + (TIEQUAN_Y(j) - 8.0) + 48.0 < RQ_BOTTOM(i)
                    && RQ_BOTTOM(i) < myrq[j]->y + (TIEQUAN_Y(j) + 8.0) + 48.0) {
                    RQ_HANG(i, j, 3012);
                    dy = myrq[i]->y;
                    myrq[i]->y = (int)(myrq[j]->y + (TIEQUAN_Y(j) - myrq_bitmap[i]->height() * 0.5) + 48.0);
                    dy = myrq[i]->y - dy;
                    RQ_MOVED(i, 0, dy);
                    goto next;
                }
            }
        }
        if (myrq[i]->w8 == 121) {
            for (int j = 0; j < myrq_count; j++) {   /* an evaporating dish in the ring */
                if (myrq[j]->w8 != 301)
                    continue;
                if (myrq[j]->w108 != 1)
                    continue;
                if (myrq[j]->x - (myrq_bitmap[j]->width() * 0.5 + 10.0) < RQ_LEFT(i)
                    && RQ_RIGHT(i) < myrq[j]->x + (myrq_bitmap[j]->width() * 0.5 - 4.0 + 10.0)
                    && myrq[j]->y + (TIEQUAN_Y(j) - 8.0) + 12.0 < RQ_BOTTOM(i)
                    && RQ_BOTTOM(i) < myrq[j]->y + (TIEQUAN_Y(j) + 8.0) + 12.0) {
                    RQ_HANG(i, j, 3012);
                    dy = myrq[i]->y;
                    myrq[i]->y = (int)(myrq[j]->y + (TIEQUAN_Y(j) - myrq_bitmap[i]->height() * 0.5) + 12.0);
                    dy = myrq[i]->y - dy;
                    RQ_MOVED(i, 0, dy);
                    goto next;
                }
            }
        }
        if (myrq[i]->w8 == 104 || myrq[i]->w8 == 105) {
            for (int j = 0; j < myrq_count; j++) {   /* a flask in the clamp, seen from the front */
                if (myrq[j]->w8 != 301)
                    continue;
                if (myrq[j]->w104 != 1)
                    continue;
                if (myrq[j]->w12 != 0)
                    continue;
                if (myrq[j]->x - 9 < myrq[i]->x - 7
                    && myrq[i]->x + 7 < myrq[j]->x + 17
                    && RQ_TOP(i) < myrq[j]->y + (JIAZI_Y(j) + 2.0)
                    && myrq[j]->y + (JIAZI_Y(j) - 26.0) < RQ_TOP(i)) {
                    RQ_HANG(i, j, 3011);
                    dx = myrq[i]->x;
                    myrq[i]->x = (int)(myrq[j]->x + myrq_bitmap[j]->width() * 7.0 / 88.0);
                    dx = myrq[i]->x - dx;
                    RQ_MOVED(i, dx, 0);
                    goto next;
                }
            }
        }
        if (myrq[i]->w8 == 101 && myrq[i]->w12 == 0) {
            for (int j = 0; j < myrq_count; j++) {   /* an upright test tube in it */
                if (myrq[j]->w8 != 301)
                    continue;
                if (myrq[j]->w104 != 1)
                    continue;
                if (myrq[j]->w12 != 0)
                    continue;
                if (myrq[j]->x - 9 < myrq[i]->x - 7.0
                    && myrq[i]->x + 7.0 < myrq[j]->x + 17.0
                    && RQ_TOP(i) < myrq[j]->y + myrq_bitmap[j]->height() / 2 - myrq[j]->w116 + 2
                    && myrq[j]->y + myrq_bitmap[j]->height() / 2 - myrq[j]->w116 + 15 < RQ_BOTTOM(i)) {
                    RQ_HANG(i, j, 3011);
                    dx = myrq[i]->x;
                    myrq[i]->x = (int)(myrq[j]->x + myrq_bitmap[j]->width() * 7.0 / 88.0);
                    dx = myrq[i]->x - dx;
                    RQ_MOVED(i, dx, 0);
                    goto next;
                }
            }
        }
        if (myrq[i]->w8 == 104 || myrq[i]->w8 == 105) {
            for (int j = 0; j < myrq_count; j++) {   /* a flask in the clamp, seen from the side */
                if (myrq[j]->w8 != 301)
                    continue;
                if (myrq[j]->w104 != 1)
                    continue;
                if (myrq[j]->w12 != 1)
                    continue;
                if (myrq[j]->x - 15.0 < myrq[i]->x - 7.0
                    && myrq[i]->x + 7.0 < myrq[j]->x + 12.0
                    && RQ_TOP(i) < myrq[j]->y + (JIAZI_Y(j) + 2.0)
                    && myrq[j]->y + (JIAZI_Y(j) - 26.0) < RQ_TOP(i)) {
                    RQ_HANG(i, j, 3011);
                    dx = myrq[i]->x;
                    myrq[i]->x = (int)(myrq[j]->x - 2.0);
                    dx = myrq[i]->x - dx;
                    RQ_MOVED(i, dx, 0);
                    goto next;
                }
            }
        }
        if (myrq[i]->w8 == 101) {
            if (myrq[i]->w12 == 0) {
                for (int j = 0; j < myrq_count; j++) {
                    if (myrq[j]->w8 != 301)
                        continue;
                    if (myrq[j]->w104 != 1)
                        continue;
                    if (myrq[j]->w12 != 1)
                        continue;
                    if (myrq[j]->x - 15.0 < myrq[i]->x - 7.0
                        && myrq[i]->x + 7.0 < myrq[j]->x + 12.0
                        && RQ_TOP(i) < myrq[j]->y + (JIAZI_Y(j) + 2.0)
                        && myrq[j]->y + (JIAZI_Y(j) + 15.0) < RQ_BOTTOM(i)) {
                        RQ_HANG(i, j, 3011);
                        dx = myrq[i]->x;
                        myrq[i]->x = myrq[j]->x - 1;
                        dx = myrq[i]->x - dx;
                        RQ_MOVED(i, dx, 0);
                        goto next;
                    }
                }
            } else if (myrq[i]->w12 == 97) {
                for (int j = 0; j < myrq_count; j++) {   /* nearly level */
                    if (myrq[j]->w8 != 301)
                        continue;
                    if (myrq[j]->w104 != 1)
                        continue;
                    if (myrq[j]->w12 != 1)
                        continue;
                    if (RQ_LEFT(i) < myrq[j]->x - 8
                        && myrq[j]->x + 4 < RQ_RIGHT(i)
                        && RQ_TOP(i) < myrq[j]->y + (JIAZI_Y(j) + 8.0)
                        && myrq[j]->y + (JIAZI_Y(j) + 14.0) < RQ_BOTTOM(i)) {
                        double d = (myrq[i]->x - myrq[j]->x + 2) * sin(3 * M_PI / 180);
                        RQ_HANG(i, j, 3011);
                        dy = myrq[i]->y;
                        myrq[i]->y = (int)(d + myrq[j]->y + (myrq_bitmap[j]->height() / 2 - myrq[j]->w116 + 10));
                        dy = myrq[i]->y - dy;
                        RQ_MOVED(i, 0, dy);
                        goto next;
                    }
                }
            } else if (myrq[i]->w12 == 45) {
                for (int j = 0; j < myrq_count; j++) {   /* slanting */
                    if (myrq[j]->w8 != 301)
                        continue;
                    if (myrq[j]->w104 != 1)
                        continue;
                    if (myrq[j]->w12 != 1)
                        continue;
                    double d = (myrq[i]->x - myrq[j]->x + 2) * 1.38 * sin(45 * M_PI / 180);
                    if (RQ_LEFT(i) < myrq[j]->x - 8.0
                        && myrq[j]->x + 4.0 < RQ_RIGHT(i)
                        && d + myrq[i]->y < myrq[j]->y + (JIAZI_Y(j) + 21.0)
                        && myrq[j]->y + (JIAZI_Y(j) + 5.0) < d + myrq[i]->y) {
                        RQ_HANG(i, j, 3011);
                        dy = myrq[i]->y;
                        myrq[i]->y = (int)(myrq[j]->y - d + (JIAZI_Y(j) + 10.0));
                        dy = myrq[i]->y - dy;
                        RQ_MOVED(i, 0, dy);
                        goto next;
                    }
                }
            }
        }
        if (myrq[i]->w8 == 106) {
            for (int j = 0; j < myrq_count; j++) {   /* a hard glass tube */
                if (myrq[j]->w8 != 301)
                    continue;
                if (myrq[j]->w104 != 1)
                    continue;
                if (myrq[j]->w12 != 1)
                    continue;
                if (RQ_LEFT(i) < myrq[j]->x - 8.0
                    && myrq[j]->x + 4.0 < RQ_RIGHT(i)
                    && RQ_TOP(i) < myrq[j]->y + myrq_bitmap[j]->height() / 2 - myrq[j]->w116 + 8
                    && myrq[j]->y + myrq_bitmap[j]->height() / 2 - myrq[j]->w116 + 14 < RQ_BOTTOM(i)) {
                    RQ_HANG(i, j, 3011);
                    dy = myrq[i]->y;
                    myrq[i]->y = (int)(myrq[j]->y + (JIAZI_Y(j) + 11.0));
                    dy = myrq[i]->y - dy;
                    RQ_MOVED(i, 0, dy);
                    goto next;
                }
            }
        }
        if (myrq[i]->w8 == 102 || myrq[i]->w8 == 103 || myrq[i]->w8 == 105 || myrq[i]->w8 == 107 || myrq[i]->w8 == 201
            || myrq[i]->w8 == 202 || myrq[i]->w8 == 212 || myrq[i]->w8 == 301 || myrq[i]->w8 == 302 || myrq[i]->w8 == 316) {
            for (int j = 0; j < myrq_count; j++) {   /* on a block of wood */
                if (myrq[j]->w8 != 316)
                    continue;
                if (myrq[j]->x - (myrq_bitmap[j]->width() * 0.5 + 15.0) < RQ_LEFT(i)
                    && RQ_RIGHT(i) < myrq[j]->x + (myrq_bitmap[j]->width() * 0.5 + 15.0)
                    && myrq[j]->y - myrq_bitmap[j]->height() / 2 - 10 < RQ_BOTTOM(i)
                    && RQ_BOTTOM(i) < myrq[j]->y - myrq_bitmap[j]->height() / 2 + 10) {
                    RQ_HANG(i, j, 316);
                    dy = myrq[i]->y;
                    myrq[i]->y = (int)(myrq[j]->y + (-myrq_bitmap[j]->height() * 0.5 - myrq_bitmap[i]->height() * 0.5));
                    dy = myrq[i]->y - dy;
                    RQ_MOVED(i, 0, dy);
                    goto next;
                }
            }
        }
/* funnel i in the mouth of bottle j: within dx1/dx2 of its middle, the tip between y1 and y2 */
#define IN_MOUTH(dx1, dx2, y2) \
    (myrq[j]->x - dx1 < myrq[i]->x && myrq[i]->x < myrq[j]->x + dx2 \
     && myrq[j]->y - (myrq_bitmap[j]->height() * 0.5 - 6.0) < RQ_BOTTOM(i) && RQ_BOTTOM(i) < y2)
#define IN_BOTTLE(how) \
    { \
        RQ_HANG(i, j, how); \
        goto next; \
    }
        if (myrq[i]->w8 == 209) {
            for (int j = 0; j < myrq_count; j++) {
                if (myrq[j]->w8 == 103) {
                    if (IN_MOUTH(4.0, 5.0, myrq[j]->y + (myrq_bitmap[j]->height() * 0.5 - 25.0)) && myrq[j]->w12 == 100)
                        IN_BOTTLE(103)
                    if (IN_MOUTH(6.0, 6.0, myrq[j]->y + (myrq_bitmap[j]->height() * 0.5 - 39.0)) && myrq[j]->w12 == 250)
                        IN_BOTTLE(103)
                } else if (myrq[j]->w8 == 104) {
                    if (myrq[j]->x - 4.0 < myrq[i]->x && myrq[i]->x < myrq[j]->x + 5.0
                        && myrq[j]->y - myrq_bitmap[j]->height() / 2 + 6 < RQ_BOTTOM(i)
                        && RQ_BOTTOM(i) < myrq[j]->y + myrq_bitmap[j]->height() / 2 - 56)
                        IN_BOTTLE(104)
                } else if (myrq[j]->w8 == 105) {
                    if (IN_MOUTH(4.0, 5.0, myrq[j]->y + (myrq_bitmap[j]->height() * 0.5 - 53.0)))
                        IN_BOTTLE(105)
                } else if (myrq[j]->w8 == 107) {
                    if (IN_MOUTH(7.0, 7.0, myrq[j]->y + (myrq_bitmap[j]->height() * 0.5 - 28.0)))
                        IN_BOTTLE(107)
                } else if (myrq[j]->w8 == 101 && myrq[j]->w12 == 0) {
                    if (IN_MOUTH(4.0, 4.0, myrq[j]->y + (myrq_bitmap[j]->height() * 0.5 - 42.0)))
                        IN_BOTTLE(101)
                }
            }
        }
        if (myrq[i]->w8 == 210) {
            for (int j = 0; j < myrq_count; j++) {
                if (myrq[j]->w8 == 103) {
                    if (IN_MOUTH(4.0, 5.0, RQ_BOTTOM(j)) && myrq[j]->w12 == 100)
                        IN_BOTTLE(103)
                    if (IN_MOUTH(6.0, 6.0, RQ_BOTTOM(j)) && myrq[j]->w12 == 250)
                        IN_BOTTLE(103)
                } else if (myrq[j]->w8 == 104) {
                    if (IN_MOUTH(4.0, 5.0, myrq[j]->y + (myrq_bitmap[j]->height() * 0.5 - 9.0)))
                        IN_BOTTLE(104)
                } else if (myrq[j]->w8 == 105) {
                    if (IN_MOUTH(4.0, 5.0, myrq[j]->y + (myrq_bitmap[j]->height() * 0.5 - 6.0)))
                        IN_BOTTLE(105)
                } else if (myrq[j]->w8 == 107) {
                    if (IN_MOUTH(7.0, 7.0, RQ_BOTTOM(j)))
                        IN_BOTTLE(107)
                } else if (myrq[j]->w8 == 101 && myrq[j]->w12 == 0) {
                    if (IN_MOUTH(4.0, 4.0, RQ_BOTTOM(j)))
                        IN_BOTTLE(101)
                }
            }
        }
        if (myrq[i]->w8 == 211) {
            for (int j = 0; j < myrq_count; j++) {
                if (myrq[j]->w8 == 103) {
                    if (IN_MOUTH(4.0, 5.0, RQ_BOTTOM(j)) && myrq[j]->w12 == 100)
                        IN_BOTTLE(103)
                    if (IN_MOUTH(6.0, 6.0, RQ_BOTTOM(j)) && myrq[j]->w12 == 250)
                        IN_BOTTLE(103)
                } else if (myrq[j]->w8 == 104) {
                    if (IN_MOUTH(4.0, 5.0, myrq[j]->y + (myrq_bitmap[j]->height() * 0.5 - 14.0)))
                        IN_BOTTLE(104)
                } else if (myrq[j]->w8 == 105) {
                    if (IN_MOUTH(4.0, 5.0, myrq[j]->y + (myrq_bitmap[j]->height() * 0.5 - 11.0)))
                        IN_BOTTLE(105)
                } else if (myrq[j]->w8 == 107) {
                    if (IN_MOUTH(7.0, 7.0, RQ_BOTTOM(j)))
                        IN_BOTTLE(107)
                } else if (myrq[j]->w8 == 101 && myrq[j]->w12 == 0) {
                    if (IN_MOUTH(4.0, 4.0, RQ_BOTTOM(j)))
                        IN_BOTTLE(101)
                }
            }
        }
    next:;
    }
}

/* tube i's end 1 (2) is in container j */
#define DG_LINK1(i, j) \
    mydg[i]->key1 = myrq[j]->w8; \
    mydg[i]->link1 = myrq[j]->name
#define DG_LINK2(i, j) \
    mydg[i]->key2 = myrq[j]->w8; \
    mydg[i]->link2 = myrq[j]->name
#define X1 mydg[i]->x1
#define Y1 mydg[i]->y1
#define X2 mydg[i]->x2
#define Y2 mydg[i]->y2
#define NEAR(v, m, d) ((m) - d < v && v < (m) + d)
/* the end goes down into the container, the other one is above it */
#define DIPS(end, other) (RQ_TOP(j) < end && end < RQ_BOTTOM(j) && other < RQ_TOP(j))
/* the end goes up into an upturned bottle, the other one is below it */
#define RISES(end, other) (end < RQ_BOTTOM(j) && RQ_TOP(j) < end && RQ_BOTTOM(j) < other)

/* Which ends of the glass tubes are in which container, and which are joined with another tube. */
void make_dg_cong_shu()
{
    for (int i = 0; i < mydg_count; i++) {
        mydg[i]->key1 = 0;
        mydg[i]->done1 = 0;
        mydg[i]->link1 = "";
        mydg[i]->key2 = 0;
        mydg[i]->done2 = 0;
        mydg[i]->link2 = "";
    }
    for (int i = 0; i < mydg_count; i++) {
        for (int j = 0; j < myrq_count; j++) {
            if (myrq[j]->w8 == 101 && myrq[j]->w12 == 0) {   /* test tube, upright */
                if (mydg[i]->shape == 1 && NEAR(X1, myrq[j]->x, 5.0) && DIPS(Y1, Y2)) {
                    DG_LINK1(i, j);
                }
                if (mydg[i]->shape == 2 && NEAR(X2, myrq[j]->x, 5.0) && DIPS(Y2, Y1)) {
                    DG_LINK2(i, j);
                }
                if (mydg[i]->shape == 4 && NEAR(X1, myrq[j]->x, 5.0) && (DIPS(Y1, Y2) || DIPS(Y2, Y1))) {
                    if (RQ_TOP(j) < Y1) {
                        DG_LINK1(i, j);
                    } else if (RQ_TOP(j) < Y2) {
                        DG_LINK2(i, j);
                    }
                }
                if (mydg[i]->shape == 5 && NEAR(X1, myrq[j]->x, 5.0) && NEAR(X2, myrq[j]->x, 5.0) && (DIPS(Y1, Y2) || DIPS(Y2, Y1))) {
                    if (RQ_TOP(j) < Y1) {
                        DG_LINK1(i, j);
                    } else if (RQ_TOP(j) < Y2) {
                        DG_LINK2(i, j);
                    }
                }
            }
            if (myrq[j]->w8 == 101 && myrq[j]->w12 == 45) {   /* slanting */
                if (mydg[i]->shape == 5) {
                    double d1 = X1 - myrq[j]->x;
                    double d2 = X2 - myrq[j]->x;
                    if (myrq[j]->x - 30 < X1 && X1 < myrq[j]->x + 29 && myrq[j]->x + 32 < X2
                        && fabs(Y1 - (myrq[j]->y - d1)) < 8.0 && fabs(Y2 - (myrq[j]->y - d2)) < 10.0) {
                        DG_LINK1(i, j);
                    }
                    if (myrq[j]->x - 30 < X2 && X2 < myrq[j]->x + 29 && myrq[j]->x + 32 < X1
                        && fabs(Y2 - (myrq[j]->y - d2)) < 8.0 && fabs(Y1 - (myrq[j]->y - d1)) < 10.0) {
                        DG_LINK2(i, j);
                    }
                }
            }
            if (myrq[j]->w8 == 101 && myrq[j]->w12 == 97) {   /* nearly level */
                if (mydg[i]->shape == 1 && NEAR(Y2, myrq[j]->y, 6.0) && myrq[j]->x - 45.0 < X2 && X2 < myrq[j]->x + 40.0 && myrq[j]->x + 43.0 < X1) {
                    DG_LINK2(i, j);
                }
                if (mydg[i]->shape == 2 && NEAR(Y1, myrq[j]->y, 6.0) && myrq[j]->x - 45.0 < X1 && X1 < myrq[j]->x + 40.0 && myrq[j]->x + 43.0 < X2) {
                    DG_LINK1(i, j);
                }
                if (mydg[i]->shape == 3) {
                    if (NEAR(Y1, myrq[j]->y, 6.0) && NEAR(Y2, myrq[j]->y, 6.0) && myrq[j]->x - 45.0 < X1 && X1 < myrq[j]->x + 40.0 && myrq[j]->x + 43.0 < X2) {
                        DG_LINK1(i, j);
                    }
                    if (NEAR(Y1, myrq[j]->y, 6.0) && NEAR(Y2, myrq[j]->y, 6.0) && myrq[j]->x - 45.0 < X2 && X2 < myrq[j]->x + 40.0 && myrq[j]->x + 43.0 < X1) {
                        DG_LINK2(i, j);
                    }
                }
                if (mydg[i]->shape == 5) {
                    if (NEAR(Y1, myrq[j]->y, 6.0) && myrq[j]->x - 45.0 < X1 && X1 < myrq[j]->x + 40.0 && myrq[j]->x + 43.0 < X2
                        && fabs(Y2 - (myrq[j]->y + (X2 - myrq[j]->x) * tan(4 * M_PI / 180))) < 12.0) {
                        DG_LINK1(i, j);
                    }
                    if (NEAR(Y2, myrq[j]->y, 6.0) && myrq[j]->x - 45.0 < X2 && X2 < myrq[j]->x + 40.0 && myrq[j]->x + 43.0 < X1
                        && fabs(Y1 - (myrq[j]->y + (X1 - myrq[j]->x) * tan(4 * M_PI / 180))) < 12.0) {
                        DG_LINK2(i, j);
                    }
                }
            }
        }
        for (int j = 0; j < myrq_count; j++) {
            if (myrq[j]->w8 == 102) {   /* beaker */
                int x1 = 0;
                int x2 = 0;
                if (myrq[j]->w12 == 100) {
                    x1 = 14;
                    x2 = 18;
                } else if (myrq[j]->w12 == 200) {
                    x1 = 19;
                    x2 = 25;
                } else if (myrq[j]->w12 == 500) {
                    x1 = 30;
                    x2 = 35;
                }
                if (mydg[i]->shape == 1 && myrq[j]->x - x1 < X1 && X1 < myrq[j]->x + x2 && DIPS(Y1, Y2)) {
                    DG_LINK1(i, j);
                }
                if (mydg[i]->shape == 2 && myrq[j]->x - x1 < X2 && X2 < myrq[j]->x + x2 && DIPS(Y2, Y1)) {
                    DG_LINK2(i, j);
                }
                if (mydg[i]->shape == 4 && myrq[j]->x - x1 < X1 && X1 < myrq[j]->x + x2 && (DIPS(Y1, Y2) || DIPS(Y2, Y1))) {
                    if (RQ_TOP(j) < Y1) {
                        DG_LINK1(i, j);
                    } else if (RQ_TOP(j) < Y2) {
                        DG_LINK2(i, j);
                    }
                }
                if (mydg[i]->shape == 5 && myrq[j]->x - x1 < X1 && X1 < myrq[j]->x + x2 && myrq[j]->x - x1 < X2 && X2 < myrq[j]->x + x2
                    && (DIPS(Y1, Y2) || DIPS(Y2, Y1))) {
                    if (RQ_TOP(j) < Y1) {
                        DG_LINK1(i, j);
                    } else if (RQ_TOP(j) < Y2) {
                        DG_LINK2(i, j);
                    }
                }
            }
        }
        for (int j = 0; j < myrq_count; j++) {
            if (myrq[j]->w8 == 103) {   /* conical flask, 100 or 250 ml */
#define IN_NECK(end) ((NEAR(end, myrq[j]->x, 5.0) && myrq[j]->w12 == 100) || (NEAR(end, myrq[j]->x, 7.0) && myrq[j]->w12 == 250))
                if (mydg[i]->shape == 1 && IN_NECK(X1) && DIPS(Y1, Y2)) {
                    DG_LINK1(i, j);
                }
                if (mydg[i]->shape == 2 && IN_NECK(X2) && DIPS(Y2, Y1)) {
                    DG_LINK2(i, j);
                }
                if (mydg[i]->shape == 4 && IN_NECK(X1) && (DIPS(Y1, Y2) || DIPS(Y2, Y1))) {
                    if (RQ_TOP(j) < Y1) {
                        DG_LINK1(i, j);
                    } else if (RQ_TOP(j) < Y2) {
                        DG_LINK2(i, j);
                    }
                }
                if (mydg[i]->shape == 5 && IN_NECK(X1) && IN_NECK(X2) && (DIPS(Y1, Y2) || DIPS(Y2, Y1))) {
                    if (RQ_TOP(j) < Y1) {
                        DG_LINK1(i, j);
                    } else if (RQ_TOP(j) < Y2) {
                        DG_LINK2(i, j);
                    }
                }
            }
        }
        for (int j = 0; j < myrq_count; j++) {
            if (myrq[j]->w8 == 104 || myrq[j]->w8 == 105) {   /* flasks */
                if (mydg[i]->shape == 1 && NEAR(X1, myrq[j]->x, 6.0) && DIPS(Y1, Y2)) {
                    DG_LINK1(i, j);
                }
                if (mydg[i]->shape == 2 && NEAR(X2, myrq[j]->x, 6.0) && DIPS(Y2, Y1)) {
                    DG_LINK2(i, j);
                }
                if (mydg[i]->shape == 4 && NEAR(X1, myrq[j]->x, 6.0) && (DIPS(Y1, Y2) || DIPS(Y2, Y1))) {
                    if (RQ_TOP(j) < Y1) {
                        DG_LINK1(i, j);
                    } else if (RQ_TOP(j) < Y2) {
                        DG_LINK2(i, j);
                    }
                }
                if (mydg[i]->shape == 5 && NEAR(X1, myrq[j]->x, 6.0) && NEAR(X2, myrq[j]->x, 6.0) && (DIPS(Y1, Y2) || DIPS(Y2, Y1))) {
                    if (RQ_TOP(j) < Y1) {
                        DG_LINK1(i, j);
                    } else if (RQ_TOP(j) < Y2) {
                        DG_LINK2(i, j);
                    }
                }
            }
        }
        for (int j = 0; j < myrq_count; j++) {
            if (myrq[j]->w8 == 106) {   /* hard glass tube, open at both sides */
#define INSIDE(end, other) (RQ_LEFT(j) < end && end < RQ_RIGHT(j) && (other < RQ_LEFT(j) || RQ_RIGHT(j) < other))
                if (mydg[i]->shape == 1 && NEAR(Y2, myrq[j]->y, 7.0) && INSIDE(X2, X1)) {
                    DG_LINK2(i, j);
                }
                if (mydg[i]->shape == 2 && NEAR(Y1, myrq[j]->y, 7.0) && INSIDE(X1, X2)) {
                    DG_LINK1(i, j);
                }
                if (mydg[i]->shape == 3) {
                    if (NEAR(Y1, myrq[j]->y, 7.0) && NEAR(Y2, myrq[j]->y, 7.0) && INSIDE(X1, X2)) {
                        DG_LINK1(i, j);
                    }
                    if (NEAR(Y1, myrq[j]->y, 7.0) && NEAR(Y2, myrq[j]->y, 7.0) && INSIDE(X2, X1)) {
                        DG_LINK2(i, j);
                    }
                }
                if (mydg[i]->shape == 5) {
                    if (NEAR(Y1, myrq[j]->y, 7.0) && NEAR(Y2, myrq[j]->y, 7.0) && INSIDE(X1, X2)) {
                        DG_LINK1(i, j);
                    }
                    if (NEAR(Y1, myrq[j]->y, 7.0) && NEAR(Y2, myrq[j]->y, 7.0) && INSIDE(X2, X1)) {
                        DG_LINK2(i, j);
                    }
                }
            }
        }
        for (int j = 0; j < myrq_count; j++) {
            if (myrq[j]->w8 == 107 && myrq[j]->w24 == 0) {   /* gas bottle */
                if (mydg[i]->shape == 1 && NEAR(X1, myrq[j]->x, 8.0) && DIPS(Y1, Y2)) {
                    DG_LINK1(i, j);
                }
                if (mydg[i]->shape == 2 && NEAR(X2, myrq[j]->x, 8.0) && DIPS(Y2, Y1)) {
                    DG_LINK2(i, j);
                }
                if (mydg[i]->shape == 4 && NEAR(X1, myrq[j]->x, 8.0) && (DIPS(Y1, Y2) || DIPS(Y2, Y1))) {
                    if (RQ_TOP(j) < Y1) {
                        DG_LINK1(i, j);
                    } else if (RQ_TOP(j) < Y2) {
                        DG_LINK2(i, j);
                    }
                }
                if (mydg[i]->shape == 5 && NEAR(X1, myrq[j]->x, 8.0) && NEAR(X2, myrq[j]->x, 8.0) && (DIPS(Y1, Y2) || DIPS(Y2, Y1))) {
                    if (RQ_TOP(j) < Y1) {
                        DG_LINK1(i, j);
                    } else if (RQ_TOP(j) < Y2) {
                        DG_LINK2(i, j);
                    }
                }
            }
            if (myrq[j]->w8 == 107 && myrq[j]->w24 == 1) {   /* upside down */
                if (mydg[i]->shape == 1 && NEAR(X1, myrq[j]->x, 8.0) && RISES(Y1, Y2)) {
                    DG_LINK1(i, j);
                }
                if (mydg[i]->shape == 2 && NEAR(X2, myrq[j]->x, 8.0) && RISES(Y2, Y1)) {
                    DG_LINK2(i, j);
                }
                if (mydg[i]->shape == 4 && NEAR(X1, myrq[j]->x, 8.0) && (RISES(Y2, Y1) || RISES(Y1, Y2))) {
                    if (Y2 < RQ_BOTTOM(j)) {
                        DG_LINK2(i, j);
                    } else if (Y1 < RQ_BOTTOM(j)) {
                        DG_LINK1(i, j);
                    }
                }
                if (mydg[i]->shape == 5 && NEAR(X1, myrq[j]->x, 8.0) && NEAR(X2, myrq[j]->x, 8.0) && (RISES(Y2, Y1) || RISES(Y1, Y2))) {
                    if (Y2 < RQ_BOTTOM(j)) {
                        DG_LINK2(i, j);
                    } else if (Y1 < RQ_BOTTOM(j)) {
                        DG_LINK1(i, j);
                    }
                }
            }
        }
        for (int j = 0; j < myrq_count; j++) {
            if (myrq[j]->w8 == 108) {   /* U-shaped drying tube: either arm */
#define IN_ARM(end) ((myrq[j]->x - 22.0 < end && end < myrq[j]->x - 11.0) || (myrq[j]->x + 11.0 < end && end < myrq[j]->x + 22.0))
                if (mydg[i]->shape == 1 && IN_ARM(X1) && DIPS(Y1, Y2)) {
                    DG_LINK1(i, j);
                }
                if (mydg[i]->shape == 2 && IN_ARM(X2) && DIPS(Y2, Y1)) {
                    DG_LINK2(i, j);
                }
                if (mydg[i]->shape == 4 && IN_ARM(X1) && (DIPS(Y1, Y2) || DIPS(Y2, Y1))) {
                    if (RQ_TOP(j) < Y1) {
                        DG_LINK1(i, j);
                    } else if (RQ_TOP(j) < Y2) {
                        DG_LINK2(i, j);
                    }
                }
                if (mydg[i]->shape == 5 && IN_ARM(X1) && IN_ARM(X2) && (DIPS(Y1, Y2) || DIPS(Y2, Y1))) {
                    if (RQ_TOP(j) < Y1) {
                        DG_LINK1(i, j);
                    } else if (RQ_TOP(j) < Y2) {
                        DG_LINK2(i, j);
                    }
                }
            }
        }
    }
    for (int i = 0; i < mydg_count; i++) {
        for (int j = 0; j < mydg_count; j++) {
            if (j != i && mydg[i]->key1 == 0 && mydg[j]->key1 == 0
                && fabs((double)(mydg[i]->x1 - mydg[j]->x1)) < 5.0 && fabs((double)(mydg[i]->y1 - mydg[j]->y1)) < 5.0) {
                mydg[i]->key1 = 1001;
                mydg[i]->link1 = mydg[j]->name;
                mydg[j]->key1 = 1001;
                mydg[j]->link1 = mydg[i]->name;
                make_dg_cong_shu_position(mydg[j]->name, 0, 0);
            }
        }
        for (int j = 0; j < mydg_count; j++) {
            if (j != i && mydg[i]->key1 == 0 && mydg[j]->key2 == 0
                && fabs((double)(mydg[i]->x1 - mydg[j]->x2)) < 5.0 && fabs((double)(mydg[i]->y1 - mydg[j]->y2)) < 5.0) {
                mydg[i]->key1 = 1002;
                mydg[i]->link1 = mydg[j]->name;
                mydg[j]->key2 = 1001;
                mydg[j]->link2 = mydg[i]->name;
                make_dg_cong_shu_position(mydg[j]->name, 0, 0);
            }
        }
    }
    for (int i = 0; i < mydg_count; i++) {
        if (mydg[i]->key2 != 0)
            continue;
        for (int j = 0; j < mydg_count; j++) {
            if (j != i && mydg[i]->key2 == 0 && mydg[j]->key1 == 0
                && fabs((double)(mydg[i]->x2 - mydg[j]->x1)) < 5.0 && fabs((double)(mydg[i]->y2 - mydg[j]->y1)) < 5.0) {
                mydg[i]->key2 = 1001;
                mydg[i]->link2 = mydg[j]->name;
                mydg[j]->key1 = 1002;
                mydg[j]->link1 = mydg[i]->name;
                make_dg_cong_shu_position(mydg[j]->name, 0, 0);
            }
        }
        for (int j = 0; j < mydg_count; j++) {
            if (j != i && mydg[i]->key2 == 0 && mydg[j]->key2 == 0
                && fabs((double)(mydg[i]->x2 - mydg[j]->x2)) < 5.0 && fabs((double)(mydg[i]->y2 - mydg[j]->y2)) < 5.0) {
                mydg[i]->key2 = 1002;
                mydg[i]->link2 = mydg[j]->name;
                mydg[j]->key2 = 1002;
                mydg[j]->link2 = mydg[i]->name;
                make_dg_cong_shu_position(mydg[j]->name, 0, 0);
            }
        }
    }
}

/* Container i starts empty: a name, no reagents, 20 degrees. */
int new_myrq_i_data(int i)
{
    if (myrq_bitmap_white[i] == 0)
        myrq_bitmap_white[i] = new QImage;
    if (myrq_bitmap_black[i] == 0)
        myrq_bitmap_black[i] = new QImage;
    if (myrq_bitmap[i] == 0)
        myrq_bitmap[i] = new QImage;
    if (myrq_bitmap1[i] == 0)
        myrq_bitmap1[i] = new QImage;
    myrq[i]->type = 0;
    myrq[i]->name = "";
    myrq[i]->w8 = 0;
    myrq[i]->w12 = 0;
    myrq[i]->x = 0;
    myrq[i]->y = 0;
    myrq[i]->w24 = 0;
    myrq[i]->d32 = 0;
    myrq[i]->d40 = 0;
    myrq[i]->d48 = 0;
    myrq[i]->w56 = 0;
    myrq[i]->w60 = 0;
    myrq[i]->w64 = 0;
    myrq[i]->w68 = 0;
    myrq[i]->w72 = 0;
    myrq[i]->w76 = 0xff646464;
    myrq[i]->w80 = 0;
    myrq[i]->w84 = 0;
    myrq[i]->w88 = 0;
    myrq[i]->w92 = 0;
    myrq[i]->w96 = 0;
    myrq[i]->w100 = 0xff646464;
    myrq[i]->w104 = 0;
    myrq[i]->w108 = 0;
    myrq[i]->w112 = 0;
    myrq[i]->w116 = 0;
    myrq[i]->w120 = 0;
    myrq[i]->w124 = 0;
    myrq[i]->s128 = "";
    myrq[i]->w132 = 0;
    myrq[i]->d136 = 20.0;
    myrq[i]->s144 = "";
    myrq[i]->s148 = "";
    myrq[i]->s152 = "";
    myrq[i]->w156[0] = 0;
    myrq[i]->w156[1] = 0;
    myrq[i]->w156[2] = 1;
    myrq[i]->d168 = 0;
    myrq[i]->d176 = 0;
    myrq[i]->d184 = 0;
    myrq[i]->zhu_shi.x = 0;
    myrq[i]->zhu_shi.y = 90;
    for (int j = 0; j < 20; j++)
        myrq[i]->w16264[j] = 0;
    myrq[i]->w16264[1] = 1;
    myrq[i]->w16264[2] = 10;
    myrq[i]->fcs_count = 0;
    myrq[i]->d17976 = 0;
    myrq[i]->d17984 = 0;
    myrq[i]->d17992 = 0;
    myrq[i]->yp_count = 0;
    myrq[i]->w248 = 0;
    for (int j = 0; j < 100; j++) {
        myrq[i]->s3456[j] = "";
        myrq[i]->s3856[j] = "";
        myrq[i]->yp_name[j] = "";
        myrq[i]->d656[j] = 0;
        myrq[i]->yp[j] = 0;
        myrq[i]->d16368[j] = 0;
        myrq[i]->d17168[j] = 0;
        myrq[i]->d2256[j] = 0;
        myrq[i]->d1456[j] = 0;
    }
    myrq[i]->w18012 = 1;
    myrq[i]->w18008 = 0;
    myrq[i]->d18000 = 0;
    myrq[i]->d17968 = 0;
    myrq[i]->w16360 = 0;
    myrq[i]->d16352 = 0;
    myrq[i]->d16344 = 0;
    return 1;
}

/* A reversible reaction: equation fcs of container rq moves towards its balance, at most k times
 * its speed (d_mol) in a step. */
void runKeNiFcs(int rq, int n, double k)
{
    QString name;
    double balance = myrq[rq]->fcs[n].balance;
    int flag = 0;           /* 1: one liquid that falls into two ions, which has an exact solution */
    double bi = 0;          /* its moles per ml */
    double n0 = 0, n1 = 0, n2 = 0;
    if (myrq[rq]->fcs[n].source_count == 1 && myrq[rq]->fcs[n].i_source[0] == 1
        && myrq[rq]->fcs[n].target_count == 2 && myrq[rq]->fcs[n].i_target[0] == 1
        && myrq[rq]->fcs[n].i_target[1] == 1) {
        int a = ypname_to_index_in_myrq(rq, myrq[rq]->fcs[n].a_source[0]);
        if (a < 0)
            return;
        if (myrq[rq]->yp[a] == 0)
            return;
        bi = myrq[rq]->yp[a]->fenziliang / myrq[rq]->yp[a]->midu;
        n0 = myrq[rq]->d2256[a];
        n1 = myrq[rq]->d2256[ypname_to_index_in_myrq(rq, myrq[rq]->fcs[n].a_target[0])];
        n2 = myrq[rq]->d2256[ypname_to_index_in_myrq(rq, myrq[rq]->fcs[n].a_target[1])];
        flag = 1;
    }
    double min = 0;
    double min_s = 0;       /* how far it can go on each side */
    double min_t = 0;
    double step = 0;
    do {
        for (int i = 0; i < myrq[rq]->fcs[n].source_count; i++) {
            int j = ypname_to_index_in_myrq(rq, myrq[rq]->fcs[n].a_source[i]);
            double v = myrq[rq]->d2256[j] / myrq[rq]->fcs[n].i_source[i];
            if (i == 0 || v < min) {
                min = v;
                min_s = v;
            }
        }
        for (int i = 0; i < myrq[rq]->fcs[n].target_count; i++) {
            int j = ypname_to_index_in_myrq(rq, myrq[rq]->fcs[n].a_target[i]);
            double v = myrq[rq]->d2256[j] / myrq[rq]->fcs[n].i_target[i];
            if (i == 0 || v < min) {
                min = v;
                min_t = v;
            }
        }
        double v_ye = 0;
        double v_qi = 0;
        double v_gu = 0;
        for (int i = 0; i < myrq[rq]->yp_count; i++) {
            if (myrq[rq]->yp[i] == 0)
                continue;
            if (myrq[rq]->yp[i]->wutai == 2)
                v_ye += myrq[rq]->d1456[i];
            else if (myrq[rq]->yp[i]->wutai == 3)
                v_qi += myrq[rq]->d1456[i];
            else if (myrq[rq]->yp[i]->wutai == 1)
                v_gu += myrq[rq]->d1456[i];
        }
        double c_s[10], i_s[10];    /* the concentrations and the exponents */
        double c_t[10], i_t[10];
#ifdef NOAH_HOST_PORT           /* a reagent that is not there, or of volume 0 */
        for (int i = 0; i < 10; i++)
            c_s[i] = c_t[i] = 0;
#endif
        for (int i = 0; i < myrq[rq]->fcs[n].source_count; i++) {
            i_s[i] = myrq[rq]->fcs[n].i_source[i];
            int j = ypname_to_index_in_myrq(rq, myrq[rq]->fcs[n].a_source[i]);
            if (myrq[rq]->yp[j] == 0)
                continue;
            if (myrq[rq]->yp[j]->wutai == 4 || myrq[rq]->yp[j]->wutai == 5 || myrq[rq]->yp[j]->wutai == 2) {
                if (fabs(v_ye) < 1e-20)
                    return;
                c_s[i] = myrq[rq]->d2256[j] / v_ye * 1000.0;
            } else if (myrq[rq]->yp[j]->wutai == 3) {
                if (v_qi > 1e-10)
                    c_s[i] = myrq[rq]->d2256[j] / v_qi * 1000.0;
            } else if (myrq[rq]->yp[j]->wutai == 1) {
                if (v_gu > 1e-10)
                    c_s[i] = myrq[rq]->d2256[j] / v_gu * 1000.0;
            }
            if (fabs(c_s[i]) > 1e200)
                return;
        }
        for (int i = 0; i < myrq[rq]->fcs[n].target_count; i++) {
            i_t[i] = myrq[rq]->fcs[n].i_target[i];
            int j = ypname_to_index_in_myrq(rq, myrq[rq]->fcs[n].a_target[i]);
            if (myrq[rq]->yp[j] == 0)
                continue;
            if (myrq[rq]->yp[j]->wutai == 4 || myrq[rq]->yp[j]->wutai == 5 || myrq[rq]->yp[j]->wutai == 2) {
                if (fabs(v_ye) < 1e-20)
                    return;
                c_t[i] = myrq[rq]->d2256[j] / v_ye * 1000.0;
            } else if (myrq[rq]->yp[j]->wutai == 3) {
                if (v_qi > 1e-10)
                    c_t[i] = myrq[rq]->d2256[j] / v_qi * 1000.0;
            } else if (myrq[rq]->yp[j]->wutai == 1) {
                if (v_gu > 1e-10)
                    c_t[i] = myrq[rq]->d2256[j] / v_gu * 1000.0;
            }
            if (fabs(c_t[i]) > 1e200)
                return;
        }
        double p_s = 1;
        for (int i = 0; i < myrq[rq]->fcs[n].source_count; i++)
            p_s *= pow(c_s[i], i_s[i]);
        double p_t = 1;
        for (int i = 0; i < myrq[rq]->fcs[n].target_count; i++)
            p_t *= pow(c_t[i], i_t[i]);
        int dir = 0;        /* 1: to the products, 2: back */
        if (p_t < 1e-100 && p_s < 1e-100)
            return;
        if (p_s < 1e-100) {
            dir = 2;
        } else {
            if (fabs(p_t / p_s - balance) < balance / 10000.0)
                return;
            double b = p_t / p_s;
            myrq[rq]->w18012 = 1;
            if (b < balance)
                dir = 1;
            else if (b > balance)
                dir = 2;
            else
                return;
        }
        if (dir == 1) {
            if (flag == 1) {
                double kc = balance / 1000.0;
                double p = (v_ye * kc + bi * (n0 * kc) + n1 + n2) / (bi * kc - 1);
                double q = (v_ye * (n0 * kc) - n1 * n2) / (bi * kc - 1);
                double s = sqrt(p * p - 4 * q);
                double x1 = (p + s) / 2.0;
                double x2 = (p - s) / 2.0;
                step = fabs(x1);
                if (fabs(x2) < step && x2 >= 0)
                    step = fabs(x2);
            } else {
                if (min_s < 1e-100) {
                    for (int i = 0; i < myrq[rq]->fcs[n].source_count; i++) {
                        int j = ypname_to_index_in_myrq(rq, myrq[rq]->fcs[n].a_source[i]);
                        double v = myrq[rq]->d2256[j] / myrq[rq]->fcs[n].i_source[i];
                        if (i == 0 || v < min) {
                            min = v;
                            min_s = myrq[rq]->d2256[j];
                        }
                    }
                }
                if (step < 1e-100)
                    step = min_s / 2.0;
                else
                    step = step / 2.0;
            }
            int full;
            double x;
            if (myrq[rq]->fcs[n].d_mol * step_t * k < step) {
                x = myrq[rq]->fcs[n].d_mol * step_t * k;
                full = 1;
            } else {
                x = step;
                full = 0;
            }
            for (int i = 0; i < myrq[rq]->fcs[n].source_count; i++) {
                name = myrq[rq]->fcs[n].a_source[i];
                int j = ypname_to_index_in_myrq(rq, name);
                double y = x * myrq[rq]->fcs[n].i_source[i];
                myrq[rq]->d2256[j] -= y;
                if (myrq[rq]->yp[j] == 0)
                    continue;
                if (myrq[rq]->yp[j]->wutai == 1 && myrq[rq]->d16368[j] > 0) {
                    if (y < myrq[rq]->d16368[j]) {
                        myrq[rq]->d16368[j] -= y;
                        myrq[rq]->d17168[j] -= y;
                    } else {
                        myrq[rq]->d17168[j] -= myrq[rq]->d16368[j];
                        myrq[rq]->d16368[j] = 0;
                    }
                }
            }
            for (int i = 0; i < myrq[rq]->fcs[n].target_count; i++) {
                name = myrq[rq]->fcs[n].a_target[i];
                int j = ypname_to_index_in_myrq(rq, name);
                double y = x * myrq[rq]->fcs[n].i_target[i];
                myrq[rq]->d2256[j] += y;
                if (myrq[rq]->yp[j] == 0)
                    continue;
                if (myrq[rq]->yp[j]->wutai == 1 && myrq[rq]->d48 > 1) {
                    myrq[rq]->d16368[j] += y;
                    myrq[rq]->d17168[j] += y;
                }
                if (myrq[rq]->yp[j]->wutai == 3)
                    myrq[rq]->d16344 += y;
            }
            if (full == 1)
                return;
        }
        if (dir == 2) {
            if (flag == 1) {
                double kc = balance / 1000.0;
                double p = (kc * v_ye + kc * n0 * bi + n1 + n2) / (kc * bi - 1);
                double q = (kc * n0 * v_ye - n1 * n2) / (kc * bi - 1);
                double s = sqrt(p * p - 4 * q);
                double x1 = (p + s) / 2.0;
                double x2 = (p - s) / 2.0;
                step = fabs(x2);
                if (fabs(x1) < step && x1 <= 0)
                    step = fabs(x1);
            } else {
                if (min_t < 1e-100) {
                    for (int i = 0; i < myrq[rq]->fcs[n].target_count; i++) {
                        int j = ypname_to_index_in_myrq(rq, myrq[rq]->fcs[n].a_target[i]);
                        double v = myrq[rq]->d2256[j] / myrq[rq]->fcs[n].i_target[i];
                        if (i == 0 || v < min) {
                            min = v;
                            min_t = myrq[rq]->d2256[j];
                        }
                    }
                }
                if (step < 1e-100)
                    step = min_t / 2.0;
                else
                    step = step / 2.0;
            }
            int full;
            double x;
            if (myrq[rq]->fcs[n].d_mol * step_t * k < step) {
                x = myrq[rq]->fcs[n].d_mol * step_t * k;
                full = 1;
            } else {
                x = step;
                full = 0;
            }
            for (int i = 0; i < myrq[rq]->fcs[n].source_count; i++) {
                name = myrq[rq]->fcs[n].a_source[i];
                int j = ypname_to_index_in_myrq(rq, name);
                double y = x * myrq[rq]->fcs[n].i_source[i];
                myrq[rq]->d2256[j] += y;
                if (myrq[rq]->yp[j] == 0)
                    continue;
                if (myrq[rq]->yp[j]->wutai == 1) {
                    if (myrq[rq]->d48 > 1) {
                        myrq[rq]->d16368[j] += y;
                        myrq[rq]->d17168[j] += y;
                    }
                } else if (myrq[rq]->yp[j]->wutai == 3) {
                    myrq[rq]->d16344 += y;
                }
            }
            for (int i = 0; i < myrq[rq]->fcs[n].target_count; i++) {
                name = myrq[rq]->fcs[n].a_target[i];
                int j = ypname_to_index_in_myrq(rq, name);
                double y = x * myrq[rq]->fcs[n].i_target[i];
                myrq[rq]->d2256[j] -= y;
                if (myrq[rq]->yp[j] == 0)
                    continue;
                if (myrq[rq]->yp[j]->wutai == 1 && myrq[rq]->d16368[j] > 0) {
                    if (y < myrq[rq]->d16368[j]) {
                        myrq[rq]->d16368[j] -= y;
                        myrq[rq]->d17168[j] -= y;
                    } else {
                        myrq[rq]->d17168[j] -= myrq[rq]->d16368[j];
                        myrq[rq]->d16368[j] = 0;
                    }
                }
            }
            if (full == 1)
                return;
        }
    } while (flag != 1);
}

/* A reaction that goes one way: equation n of container rq, k times its speed. A solid or a gas
 * that comes from a solid or a gas makes no deposit and no bubbles. */
void runDanXiangFcs(int rq, int n, double k)
{
    QString name;
    int gu = 0;
    int qi = 0;
    for (int i = 0; i < myrq[rq]->fcs[n].source_count; i++) {
        name = myrq[rq]->fcs[n].a_source[i];
        int j = ypname_to_index_in_myrq(rq, name);
        if (myrq[rq]->d2256[j] > 1e-10) {
            if (myrq[rq]->yp[j] == 0)
                continue;
            if (myrq[rq]->yp[j]->wutai == 1) {
                gu = 1;
                break;
            }
            if (myrq[rq]->yp[j]->wutai == 3) {
                qi = 1;
                break;
            }
        }
    }
    int full = 1;           /* there is enough of all reactants for a whole step */
    for (int i = 0; i < myrq[rq]->fcs[n].source_count; i++) {
        name = myrq[rq]->fcs[n].a_source[i];
        if (myrq[rq]->fcs[n].i_source[i] * myrq[rq]->fcs[n].d_mol * step_t * k > myrq[rq]->d2256[ypname_to_index_in_myrq(rq, name)])
            full = 0;
    }
    if (full == 1) {
        myrq[rq]->w18012 = 1;
        for (int i = 0; i < myrq[rq]->fcs[n].source_count; i++) {
            name = myrq[rq]->fcs[n].a_source[i];
            int j = ypname_to_index_in_myrq(rq, name);
            double y = myrq[rq]->fcs[n].i_source[i] * myrq[rq]->fcs[n].d_mol * step_t * k;
            myrq[rq]->d2256[j] -= y;
            if (myrq[rq]->yp[j] == 0)
                continue;
            if (myrq[rq]->yp[j]->wutai == 1 && myrq[rq]->d16368[j] > 0) {
                if (y < myrq[rq]->d16368[j]) {
                    myrq[rq]->d16368[j] -= y;
                    myrq[rq]->d17168[j] -= y;
                } else {
                    myrq[rq]->d17168[j] -= myrq[rq]->d16368[j];
                    myrq[rq]->d16368[j] = 0;
                }
            }
        }
        for (int i = 0; i < myrq[rq]->fcs[n].target_count; i++) {
            name = myrq[rq]->fcs[n].a_target[i];
            int j = ypname_to_index_in_myrq(rq, name);
            double y = myrq[rq]->fcs[n].i_target[i] * myrq[rq]->fcs[n].d_mol * step_t * k;
            myrq[rq]->d2256[j] += y;
            if (myrq[rq]->yp[j] == 0)
                continue;
            if (myrq[rq]->yp[j]->wutai == 1) {
                if (myrq[rq]->d48 > 1 && gu == 0) {
                    myrq[rq]->d16368[j] += y;
                    myrq[rq]->d17168[j] += y;
                }
            } else if (myrq[rq]->yp[j]->wutai == 3) {
                if (qi == 0)
                    myrq[rq]->d16344 += y;
            }
        }
    } else if (full == 0) {
        name = myrq[rq]->fcs[n].a_source[0];
        double x = myrq[rq]->d2256[ypname_to_index_in_myrq(rq, name)] / myrq[rq]->fcs[n].i_source[0];
        for (int i = 1; i < myrq[rq]->fcs[n].source_count; i++) {
            name = myrq[rq]->fcs[n].a_source[i];
            int j = ypname_to_index_in_myrq(rq, name);
            if (myrq[rq]->d2256[j] < x * myrq[rq]->fcs[n].i_source[i])
                x = myrq[rq]->d2256[j] / myrq[rq]->fcs[n].i_source[i];
        }
        if (x < 1e-50)
            return;
        myrq[rq]->w18012 = 1;
        for (int i = 0; i < myrq[rq]->fcs[n].source_count; i++) {
            name = myrq[rq]->fcs[n].a_source[i];
            int j = ypname_to_index_in_myrq(rq, name);
            double y = myrq[rq]->fcs[n].i_source[i] * x;
            myrq[rq]->d2256[j] -= y;
            if (myrq[rq]->yp[j] == 0)
                continue;
            if (myrq[rq]->yp[j]->wutai == 1 && myrq[rq]->d16368[j] > 0) {
                if (y < myrq[rq]->d16368[j]) {
                    myrq[rq]->d16368[j] -= y;
                    myrq[rq]->d17168[j] -= y;
                } else {
                    myrq[rq]->d17168[j] -= myrq[rq]->d16368[j];
                    myrq[rq]->d16368[j] = 0;
                }
            }
        }
        for (int i = 0; i < myrq[rq]->fcs[n].target_count; i++) {
            name = myrq[rq]->fcs[n].a_target[i];
            int j = ypname_to_index_in_myrq(rq, name);
            double y = myrq[rq]->fcs[n].i_target[i] * x;
            myrq[rq]->d2256[j] += y;
            if (myrq[rq]->yp[j] == 0)
                continue;
            if (myrq[rq]->yp[j]->wutai == 1) {
                if (myrq[rq]->d48 > 1 && gu == 0) {
                    myrq[rq]->d16368[j] += y;
                    myrq[rq]->d17168[j] += y;
                }
            } else if (myrq[rq]->yp[j]->wutai == 3) {
                if (qi == 0)
                    myrq[rq]->d16344 += y;
            }
        }
    }
}

/* Whether the catalyst (催化剂) name is in container rq, with or without the state's mark. */
bool check_activator(const QString& name, int rq)
{
    QString s = name.lower();
    QString sign;
    for (int i = 0; i < myrq[rq]->yp_count; i++) {
        sign = yp_chem_sign(myrq[rq]->yp_name[i]);
        if ((s == sign.lower() || s == myrq[rq]->yp_name[i].lower())
            && myrq[rq]->d2256[i] > 0.001)
            return true;
    }
    return false;
}

/* Draws the next piece of every curve. */
void run_fun_graph()
{
    QPixmap pix;
    VLPainter p;
    for (int i = 0; i < 8; i++) {
        if (fun_graph[i].type == 0)
            return;
        pix = fun_graph_map[i];
        p.begin(&pix);
        p.setPenWidth(1);
        for (int j = 0; j < 5; j++) {
            if (fun_graph[i].x_name[j] == QObject::tr("\xca\xfd\xd6\xb5""0") && fun_graph[i].y_name[j] == QObject::tr("\xca\xfd\xd6\xb5""0"))   /* 数值0, 数值0 */
                continue;
            if (fun_graph[i].x_name[j] == QObject::tr("\xca\xfd\xd6\xb5""0"))   /* 数值0 */
                fun_graph[i].cur_x[j] = 0;
            else
                fun_graph[i].cur_x[j] = myallbl.b[myallbl.nametoindex(fun_graph[i].x_name[j])].value.toDouble();
            if (fun_graph[i].y_name[j] == QObject::tr("\xca\xfd\xd6\xb5""0"))   /* 数值0 */
                fun_graph[i].cur_y[j] = 0;
            else
                fun_graph[i].cur_y[j] = myallbl.b[myallbl.nametoindex(fun_graph[i].y_name[j])].value.toDouble();
            p.setPen(QColor(fun_graph[i].color[j]));
            p.moveTo((int)(fun_graph[i].prev_x[j] / fun_graph[i].d16 * 20.0 + fun_graph[i].origin_x + 0.5),
                     (int)(120 - fun_graph[i].origin_y - fun_graph[i].prev_y[j] / fun_graph[i].d24 * 20.0 + 0.5));
            p.lineTo((int)(fun_graph[i].cur_x[j] / fun_graph[i].d16 * 20.0 + fun_graph[i].origin_x + 0.5),
                     (int)(120 - fun_graph[i].origin_y - fun_graph[i].cur_y[j] / fun_graph[i].d24 * 20.0 + 0.5));
            fun_graph[i].prev_x[j] = fun_graph[i].cur_x[j];
            fun_graph[i].prev_y[j] = fun_graph[i].cur_y[j];
        }
        p.end();
        fun_graph_map[i] = pix;
    }
}

/* Clears the curve windows and sets the curves' starting points. A variable that is gone becomes
 * 数值0. */
void prepar_fun_graph()
{
    for (int i = 0; i < 8; i++) {
        if (fun_graph[i].type == 0)
            return;
        make_fun_graph_bitmap(fun_graph_map[i], i);
        for (int j = 0; j < 5; j++) {
            if (myallbl.nametoindex(fun_graph[i].x_name[j]) == -1)
                fun_graph[i].x_name[j] = QObject::tr("\xca\xfd\xd6\xb5""0");   /* 数值0 */
            if (myallbl.nametoindex(fun_graph[i].y_name[j]) == -1)
                fun_graph[i].y_name[j] = QObject::tr("\xca\xfd\xd6\xb5""0");   /* 数值0 */
            if (fun_graph[i].x_name[j] == QObject::tr("\xca\xfd\xd6\xb5""0") && fun_graph[i].y_name[j] == QObject::tr("\xca\xfd\xd6\xb5""0"))   /* 数值0, 数值0 */
                continue;
            if (fun_graph[i].x_name[j] == QObject::tr("\xca\xfd\xd6\xb5""0"))   /* 数值0 */
                fun_graph[i].prev_x[j] = 0;
            else
                fun_graph[i].prev_x[j] = myallbl.b[myallbl.nametoindex(fun_graph[i].x_name[j])].value.toDouble();
            if (fun_graph[i].y_name[j] == QObject::tr("\xca\xfd\xd6\xb5""0")) {   /* 数值0 */
                fun_graph[i].prev_y[j] = 0;
            } else {
                QString s = myallbl.b[myallbl.nametoindex(fun_graph[i].y_name[j])].value;
                fun_graph[i].prev_y[j] = myallbl.b[myallbl.nametoindex(fun_graph[i].y_name[j])].value.toDouble();
            }
        }
    }
}

/* A new experiment. The argument is not used. */
void new_all_data(int)
{
    int i, j;
    show_enlarge = 1.0;
    text_out_bit = 3;
    copy_rect_x1 = 0;
    copy_rect_x2 = 0;
    copy_rect_y1 = 0;
    copy_rect_y2 = 0;
    TTT = 0;
    step_t = 0;
    doing_key = 0;
    copy_key = 0;
    show_rq_key = 0;
    show_rq_no = 0;
    creat_key = 0;
    creat_model = 0;
    creat_station = 0;
    adjust_key = 0;
    adjust_no = 0;
    adjust_in = 0;
    for (i = 0; i < 100; i++) {
        myrq_buble[i] = 0;
        myrq_deposit[i] = 0;
        myrq[i] = 0;
    }
    myrq_count = 0;
    myrq_add_no = 0;
    for (i = 0; i < 100; i++)
        mydg[i] = 0;
    mydg_count = 0;
    mydg_add_no = 0;
    for (i = 0; i < 102; i++) {
        zhu_shi_s[i].flag = 0;
        zhu_shi_s[i].s20 = "GB2312_CHARSET";
        zhu_shi_s[i].color = 0x800000;
        zhu_shi_s[i].w28 = -14;
        zhu_shi_s[i].s32 = "";
        zhu_shi_s[i].w36 = 12;
        zhu_shi_s[i].s40 = "";
        zhu_shi_s[i].font = QTextCodec::codecForName("GBK")->toUnicode("\xcb\xce\xcc\xe5");   /* 宋体 */
    }
    for (i = 0; i < 102; i++) {
        mybutton[i].type = 0;
        mybutton[i].s20 = "GB2312_CHARSET";
        mybutton[i].color = 0;
        mybutton[i].w28 = -14;
        mybutton[i].s32 = "";
        mybutton[i].w36 = 12;
        mybutton[i].s40 = "";
        mybutton[i].font = QTextCodec::codecForName("GBK")->toUnicode("\xcb\xce\xcc\xe5");   /* 宋体 */
        mybutton[i].w = 0;
        mybutton[i].h = 0;
        mybutton[i].w60 = 1;
        mybutton[i].w64 = 0xff969696;
        mybutton[i].w68 = 0xff969696;
        mybutton[i].w72 = 0xffbfbfbf;
        mybutton[i].w76 = 0xffdcdcdc;
        mybutton[i].w80 = 0;
        mybutton[i].w84 = 0;
        mybutton[i].w88 = 0;
    }
    for (i = 0; i < 10; i++) {
        fun_graph[i].type = 0;
        fun_graph[i].d16 = 1.0;
        fun_graph[i].d24 = 1.0;
        fun_graph[i].origin_x = 120;
        fun_graph[i].origin_y = 120;
        fun_graph[i].bk_color = 0xffffff;
        fun_graph[i].w52 = 0;
        for (j = 0; j < 5; j++) {
            fun_graph[i].color[j] = 0xff000080;
            fun_graph[i].w80[j] = 0;
            fun_graph[i].x_name[j] = QObject::tr("\xca\xfd\xd6\xb5""0");   /* 数值0 */
            fun_graph[i].prev_x[j] = 0;
            fun_graph[i].cur_x[j] = 0;
            fun_graph[i].w184[j] = 0;
            fun_graph[i].y_name[j] = QObject::tr("\xca\xfd\xd6\xb5""0");   /* 数值0 */
            fun_graph[i].prev_y[j] = 0;
            fun_graph[i].cur_y[j] = 0;
        }
    }
    myallbl.clear();
    myallcx.clear();
}

/* The pH value in container rq: 7 without water. */
double getRqPhVal(int rq)
{
    double v = 0;
    double h = 0;
    bool has_h2o = false;
    bool has_h = false;
    for (int i = 0; i < myrq[rq]->yp_count; i++) {
        if (myrq[rq]->yp_name[i] == QObject::tr("H2O(\xd2\xba\xcc\xe5)")) {   /* H2O(液体) */
            v = myrq[rq]->d1456[i];
            has_h2o = true;
        } else if (myrq[rq]->yp_name[i] == QObject::tr("H+(\xc0\xeb\xd7\xd3)")) {   /* H+(离子) */
            h = myrq[rq]->d2256[i];
            has_h = true;
        }
        if (has_h2o && has_h)
            break;
    }
    if (v < 1e-10)
        return 7.0;
    double c = h * 1000.0 / v;
    if (c < 1e-100)
        return 7.0;
    return -log10(c);
}

/* The concentration of reagent name in container rq, mol/l. */
double getMolChroma(int rq, const QString& name)
{
    double v = 0;
    double n = 0;
    bool has_h2o = false;
    bool has_yp = false;
    QString s;
    for (int i = 0; i < myrq[rq]->yp_count; i++) {
        s = myrq[rq]->yp_name[i];
        if (s == QObject::tr("H2O(\xd2\xba\xcc\xe5)")) {   /* H2O(液体) */
            v = myrq[rq]->d1456[i];
            has_h2o = true;
        } else if (name == s || name == yp_chem_sign(s)) {
            if (myrq[rq]->yp[i] == 0)
                continue;
            if (myrq[rq]->yp[i]->wutai == 4 || myrq[rq]->yp[i]->wutai == 5) {
                if (myrq[rq]->d2256[i] > 1e-10) {
                    n = myrq[rq]->d2256[i];
                    has_yp = true;
                }
            }
        }
        if (has_h2o && has_yp)
            break;
    }
    if (!has_h2o || !has_yp)
        return 0;
    if (v < 1e-10)
        return 0;
    return n * 1000.0 / v;
}

/* The comparison at pos in a condition: its length. op: 1 >, 2 <, 3 != or <>, 4 =, 5 >=, 6 <=. */
static int getCompareOp(const QString& s, int pos, int& op)
{
    if (s.mid(pos, 2) == "!=") {
        op = 3;
        return 2;
    }
    op = 0;
    QString c = s.mid(pos, 1);
    if (c == ">")
        op |= 1;
    else if (c == "<")
        op |= 2;
    else if (c == "=")
        op |= 4;
    else
        return 0;
    c = s.mid(pos + 1, 1);
    if (c == ">")
        op |= 1;
    else if (c == "<")
        op |= 2;
    else if (c == "=")
        op |= 4;
    else
        return 1;
    return 2;
}

/* The colour of the liquid in container rq: the liquids mixed by volume, what is dissolved in
 * them, and the indicators. model 2: darker, for the edge. */
uint get_myrq_yeti_col(int rq, int model)
{
    double total = 0;
    double h2o = 0;
    for (int i = 0; i < myrq[rq]->yp_count; i++) {
        if (myrq[rq]->yp[i] == 0)
            continue;
        if (myrq[rq]->yp[i]->wutai == 2) {
            if (myrq[rq]->yp_name[i] == QObject::tr("Br2(\xd2\xba\xcc\xe5)"))   /* Br2(液体) */
                total += myrq[rq]->d1456[i] * 100.0;
            else
                total += myrq[rq]->d1456[i];
        }
        if (myrq[rq]->yp_name[i] == QObject::tr("H2O(\xd2\xba\xcc\xe5)"))   /* H2O(液体) */
            h2o = myrq[rq]->d1456[i];
    }
    if (total < 1e-10)
        return 0xffffff;
    COLOR_PART part[100];
    double weight[100];
    int n = 0;
    for (int i = 0; i < myrq[rq]->yp_count; i++) {
        if (myrq[rq]->yp[i] == 0)
            continue;
        if (myrq[rq]->yp[i]->wutai == 2) {
            uint col = myrq[rq]->yp[i]->color;
            if (myrq[rq]->yp_name[i] == QObject::tr("Br2(\xd2\xba\xcc\xe5)")) {   /* Br2(液体) */
                double k = myrq[rq]->d1456[i] / total * 100.0;
                part[n].r = k * qRed(col);
                part[n].g = k * qGreen(col);
                part[n].b = k * qBlue(col);
            } else {
                double k = myrq[rq]->d1456[i] / total;
                part[n].r = k * qRed(col);
                part[n].g = k * qGreen(col);
                part[n].b = k * qBlue(col);
            }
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
    COLOR_RGB c1;
    c1.r = (uint)r;
    c1.g = (uint)g;
    c1.b = (uint)b;
    c1.a = 0;
    int m = 0;
    double sum = 0;
    for (int i = 0; i < myrq[rq]->yp_count; i++) {
        if (myrq[rq]->yp[i] == 0)
            continue;
        if (myrq[rq]->yp[i]->wutai == 4 || myrq[rq]->yp[i]->wutai == 5) {
            if (myrq[rq]->d2256[i] > 1e-10) {
                uint col = myrq[rq]->yp[i]->color;
                if (col == 0)
                    continue;
                double k = myrq[rq]->d2256[i] / h2o * 1000.0;
                if (k > 0.5) {
                    part[m].r = qRed(col);
                    part[m].g = qGreen(col);
                    part[m].b = qBlue(col);
                } else {
                    part[m].r = 235 - k * (235.0 - qRed(col)) * 2;
                    part[m].g = 245 - k * (245.0 - qGreen(col)) * 2;
                    part[m].b = 248 - k * (248.0 - qBlue(col)) * 2;
                }
                weight[m] = k;
                sum += k;
                m++;
            }
        }
    }
    COLOR_RGB c2;
    r = 0;
    g = 0;
    b = 0;
    for (int i = 0; i < m; i++) {
        r += weight[i] / sum * part[i].r;
        g += weight[i] / sum * part[i].g;
        b += weight[i] / sum * part[i].b;
    }
    c2.r = (uint)r;
    c2.g = (uint)g;
    c2.b = (uint)b;
    c2.a = 0;
    if (m == 0) {
        c2.r = c1.r;
        c2.g = c1.g;
        c2.b = c1.b;
        c2.a = 0;
    }
    COLOR_RGB c;
    c.r = (c1.r + c2.r * 2) / 3;
    c.g = (c1.g + c2.g * 2) / 3;
    c.b = (c1.b + c2.b * 2) / 3;
    c.a = 0;
    double ph = getRqPhVal(rq);
    /* With an indicator: a colour of its own in water, else mixed with the liquid's (the
     * vendor mixes the red part into all three). */
#define ZHI_SHI(cr, cg, cb, mr, mg, mb) \
    if (c.rgb == gs_pYpH2O->color) { \
        c.r = cr; \
        c.g = cg; \
        c.b = cb; \
    } else { \
        c.r = (c.r + mr) / 2; \
        c.g = (c.r + mg) / 2; \
        c.b = (c.r + mb) / 2; \
    }
    for (int i = 0; i < myrq[rq]->yp_count; i++) {
        if (myrq[rq]->yp_name[i] == QObject::tr("\xbc\xd7\xbb\xf9\xb3\xc8(\xd6\xb8\xca\xbe\xbc\xc1)") && myrq[rq]->d2256[i] > 1e-10) {   /* 甲基橙(指示剂) */
            if (ph < 3.2) {
                ZHI_SHI(255, 127, 127, 220, 50, 50)
            } else if (ph >= 3.2 && ph < 4.5) {
                ZHI_SHI(255, 185, 127, 255, 115, 0)
            } else if (ph >= 4.5) {
                ZHI_SHI(255, 229, 127, 255, 204, 0)
            }
        } else if (myrq[rq]->yp_name[i] == QObject::tr("\xca\xaf\xc8\xef(\xd6\xb8\xca\xbe\xbc\xc1)") && myrq[rq]->d2256[i] > 1e-10) {   /* 石蕊(指示剂) */
            if (ph < 5) {
                ZHI_SHI(255, 127, 127, 220, 50, 50)
            } else if (ph >= 5 && ph < 8) {
                ZHI_SHI(195, 127, 195, 135, 0, 135)
            } else if (ph >= 8) {
                ZHI_SHI(162, 167, 217, 70, 80, 180)
            }
        } else if (myrq[rq]->yp_name[i] == QObject::tr("\xb7\xd3\xcc\xaa(\xd6\xb8\xca\xbe\xbc\xc1)") && myrq[rq]->d2256[i] > 1e-10) {   /* 酚酞(指示剂) */
            if (ph < 8) {
            } else if (ph >= 8 && ph < 10) {
                ZHI_SHI(240, 182, 240, 225, 110, 225)
            } else if (ph >= 10) {
                ZHI_SHI(240, 127, 157, 225, 0, 60)
            }
        } else if (myrq[rq]->yp_name[i] == QObject::tr("Fe(SCN)3(\xc8\xdc\xbd\xe2)") && myrq[rq]->d2256[i] > 1e-10) {   /* Fe(SCN)3(溶解) */
            c.r = (c.r + 510) / 5;
            c.g = c.g / 25;
            c.b = c.b / 25;
        }
    }
#undef ZHI_SHI
    if (model == 1)
        return c.rgb;
    if (model == 2) {
        COLOR_RGB d;
        d.r = (uint)(c.r / 7.0 * 6.0);
        d.g = (uint)(c.g / 7.0 * 6.0);
        d.b = (uint)(c.b / 7.0 * 6.0);
        d.a = 0;
        return d.rgb;
    }
    return c.rgb;
}

/* Before a run: inert gas fills what is empty in every container. */
void add_duo_qi_before_runing()
{
    for (int i = 0; i < myrq_count; i++) {
        int k = ypname_to_index_in_myrq(i, QObject::tr("\xb6\xe8\xd0\xd4\xc6\xf8\xcc\xe5(\xc6\xf8\xcc\xe5)"));   /* 惰性气体(气体) */
        if (k == -1) {
            k = myrq[i]->yp_count;
            myrq[i]->yp[k] = gs_pYpDxqt;
            myrq[i]->yp_count++;
        }
        myrq[i]->yp_name[k] = QObject::tr("\xb6\xe8\xd0\xd4\xc6\xf8\xcc\xe5(\xc6\xf8\xcc\xe5)");   /* 惰性气体(气体) */
        myrq[i]->d2256[k] = 0;
        myrq[i]->d656[k] = 0;
        myrq[i]->d1456[k] = 0;
        double v = myrq[i]->d40 - myrq[i]->d17976;
        double qi = 0;
        for (int j = 0; j < myrq[i]->yp_count; j++) {
            if (myrq[i]->yp[j] == 0)
                continue;
            if (myrq[i]->yp[j]->wutai == 3)
                qi += myrq[i]->d2256[j];
        }
        qi *= 22400.0;
        if (qi < v) {
            myrq[i]->d2256[k] = (v - qi) / 22400.0;
            myrq[i]->d656[k] = myrq[i]->d2256[k] * gs_pYpDxqt->fenziliang;
        }
    }
}

/* Finds a reagent by its symbol. warn: say so when there is none. */
int allyp_name_to_index(const QString& name, bool warn)
{
    for (int i = 0; i < all_yp_count; i++)
        if (all_yp[i]->symbol == name)
            return i;
    if (warn)
        NK2MessageBox::warning(0, QString(""), QObject::tr("\xce\xde\xd0\xa7\xb5\xc4\xd2\xa9\xc6\xb7\xc3\xfb\xb3\xc6\xa3\xba") + name, QString::null, QString::null, QString::null, 0, -1);   /* 无效的药品名称： */
    return -1;
}

/* Moves v ml of the solids in container from to container to. */
void deal_send_guti(int from, int to, double v)
{
    double total = 0;
    QString name;
    for (int i = 0; i < myrq[from]->yp_count; i++) {
        if (myrq[from]->yp[i] == 0)
            continue;
        if (myrq[from]->yp[i]->wutai == 1)
            total += myrq[from]->d1456[i];
    }
    if (total < 1e-20)
        return;
    double x;               /* what there is to move */
    if (total < v)
        x = total;
    else
        x = v;
    double k = x / total;
    for (int i = 0; i < myrq[from]->yp_count; i++) {
        if (myrq[from]->yp[i] == 0)
            continue;
        if (myrq[from]->yp[i]->wutai == 1) {
            name = myrq[from]->yp_name[i];
            double y = k * myrq[from]->d2256[i];
            myrq[from]->d2256[i] -= y;
            if (ypname_to_index_in_myrq(to, name) == -1) {
                int n = myrq[to]->yp_count;
                int j = allyp_name_to_index(name, true);
                if (j >= 0)
                    myrq[to]->yp[n] = all_yp[j];
                myrq[to]->yp_name[n] = name;
                myrq[to]->d2256[n] = y;
                myrq[to]->yp_count++;
            } else {
                myrq[to]->d2256[ypname_to_index_in_myrq(to, name)] += y;
            }
        }
    }
    double t = myrq[to]->d17976 + myrq[to]->d18000;
    if (x + t > 1e-10)
        myrq[to]->d136 = (t * myrq[to]->d136 + x * myrq[from]->d136) / (x + t);
    jisuan_zhiliang_tiji_in_myrq_k(from);
    jisuan_zhiliang_tiji_in_myrq_k(to);
    myrq[from]->w18012 = 1;
    myrq[to]->w18012 = 1;
}

/* The same for the liquids and what is dissolved in them. */
void deal_send_yeti(int from, int to, double v)
{
    double total = 0;
    QString name;
    for (int i = 0; i < myrq[from]->yp_count; i++) {
        if (myrq[from]->yp[i] == 0)
            continue;
        if (myrq[from]->yp[i]->wutai == 2)
            total += myrq[from]->d1456[i];
    }
    if (total < 1e-20)
        return;
    double x;               /* what there is to move */
    if (total < v)
        x = total;
    else
        x = v;
    double k = x / total;
    for (int i = 0; i < myrq[from]->yp_count; i++) {
        if (myrq[from]->yp[i] == 0)
            continue;
        if (myrq[from]->yp[i]->wutai == 2 || myrq[from]->yp[i]->wutai == 4
            || myrq[from]->yp[i]->wutai == 5 || myrq[from]->yp[i]->wutai == 6) {
            name = myrq[from]->yp_name[i];
            double y = k * myrq[from]->d2256[i];
            myrq[from]->d2256[i] -= y;
            if (ypname_to_index_in_myrq(to, name) == -1) {
                int n = myrq[to]->yp_count;
                int j = allyp_name_to_index(name, true);
                if (j >= 0)
                    myrq[to]->yp[n] = all_yp[j];
                myrq[to]->yp_name[n] = name;
                myrq[to]->d2256[n] = y;
                myrq[to]->yp_count++;
            } else {
                myrq[to]->d2256[ypname_to_index_in_myrq(to, name)] += y;
            }
        }
    }
    double t = myrq[to]->d17976 + myrq[to]->d18000;
    if (x + t > 1e-10)
        myrq[to]->d136 = (t * myrq[to]->d136 + x * myrq[from]->d136) / (x + t);
    jisuan_zhiliang_tiji_in_myrq_k(from);
    jisuan_zhiliang_tiji_in_myrq_k(to);
    myrq[from]->w18012 = 1;
    myrq[to]->w18012 = 1;
}

/* Finds the chains of tubes and how much gas goes through each: a container's excess gas is
 * divided among its chains. */
void set_dg_before_send()
{
    for (int i = 0; i < mydg_count; i++) {
        mydg[i]->w68 = 0;
        mydg[i]->visited = 0;
    }
    new_big_dg();
    for (int i = 0; i < mydg_count; i++) {
        if (mydg[i]->visited == 1)
            continue;
        if (mydg[i]->key1 > 100 && mydg[i]->key1 < 300) {
            if (procDgInKey(i, 1) == 0)
                return;
        } else if (mydg[i]->key2 > 100 && mydg[i]->key2 < 300) {
            if (procDgInKey(i, 2) == 0)
                return;
        }
    }
    QString s;
    for (int i = 0; i < big_dg_count; i++) {
        if (big_dg[i].type == -1) {
            s = big_dg[i].start_name;
            big_dg[i].start_name = big_dg[i].end_name;
            big_dg[i].end_name = s;
            s = big_dg[i].start_dg_name;
            big_dg[i].start_dg_name = big_dg[i].end_dg_name;
            big_dg[i].end_dg_name = s;
            int dk = big_dg[i].start_dk;
            big_dg[i].start_dk = big_dg[i].end_dk;
            big_dg[i].end_dk = dk;
            big_dg[i].type = 1;
        }
    }
    for (int i = 0; i < big_dg_count; i++) {
        if (big_dg[i].type != 1)
            continue;
        if (big_dg[i].start_name == QObject::tr("\xbf\xd5") || big_dg[i].start_name == QObject::tr("\xb5\xbc\xb9\xdc\xb7\xe2\xb1\xd5"))   /* 空, 导管封闭 */
            NK2MessageBox::warning(0, "", QObject::tr("\xb4\xf3\xb5\xbc\xb9\xdc\xca\xfd\xbe\xdd\xb3\xf6\xb4\xed."), QString::null, QString::null, QString::null);   /* 大导管数据出错. */
        s = big_dg[i].start_name;
        int n = 1;
        for (int j = 0; j < big_dg_count; j++) {
            if (i == j)
                continue;
            if (big_dg[j].start_name == s && big_dg[j].type == 1) {
                if (big_dg[j].end_name == QObject::tr("\xbf\xd5") || big_dg[j].end_name == QObject::tr("\xb5\xbc\xb9\xdc\xb7\xe2\xb1\xd5")) {   /* 空, 导管封闭 */
                } else {
                    myrq_name_to_index(big_dg[j].end_name);
                }
                n++;
            }
        }
        int rq = myrq_name_to_index(s);
        big_dg[i].d32 = myrq[rq]->d168 / n;
        if (big_dg[i].d32 < 0)
            big_dg[i].d32 = 0;
    }
}

/* Moves the gas through the chains of tubes. */
void send_by_big_dg()
{
    double duo = 0;
    QString start, end;
    QString name;
    for (int i = 0; i < big_dg_count; i++) {
        if (big_dg[i].type != 1)
            continue;
        start = big_dg[i].start_name;
        end = big_dg[i].end_name;
        int from = myrq_name_to_index(start);
        int to = myrq_name_to_index(end);
        int dg = mydg_name_to_index(big_dg[i].end_dg_name);
        double k;
        if (fabs(myrq[from]->d168) > 1e-20 && myrq[from]->d17984 > 1e-20)
            k = big_dg[i].d32 / myrq[from]->d17984;
        else
            k = 0;
        for (int j = 0; j < myrq[from]->yp_count; j++) {
            if (myrq[from]->yp[j] == 0)
                continue;
            if (myrq[from]->yp[j]->wutai != 3)
                continue;
            name = myrq[from]->yp_name[j];
            if (end == QObject::tr("\xbf\xd5")) {   /* 空 */
                double v = myrq[from]->d40 - myrq[from]->d17976;
                double qi = 0;
                for (int m = 0; m < myrq[from]->yp_count; m++) {
                    if (myrq[from]->yp[m] == 0)
                        continue;
                    if (myrq[from]->yp[m]->wutai == 3)
                        qi += myrq[from]->d2256[m];
                }
                qi *= 22400.0;
                if (qi > v)
                    duo = qi - v;
                double x;
                if (qi < 1e-100)
                    x = 0;
                else
                    x = duo * myrq[from]->d2256[j] / qi;
                if (x < 0)
                    x = 0;
                if (x > myrq[from]->d2256[j])
                    x = myrq[from]->d2256[j];
                if (x > 0) {
                    myrq[from]->d2256[j] -= x;
                    myrq[from]->w18012 = 1;
                }
            } else if (end != QObject::tr("\xb5\xbc\xb9\xdc\xb7\xe2\xb1\xd5")) {   /* 导管封闭 */
                double x = k * myrq[from]->d2256[j];
                if (x < 0)
                    x = 0;
                if (x > myrq[from]->d2256[j])
                    x = myrq[from]->d2256[j];
                if (x > 0) {
                    myrq[from]->d2256[j] -= x;
                    myrq[from]->w18012 = 1;
                }
                int m = ypname_to_index_in_myrq(to, name);
                if (m == -1) {
                    int n = myrq[to]->yp_count;
                    int l = allyp_name_to_index(name, true);
                    if (l >= 0)
                        myrq[to]->yp[n] = all_yp[l];
                    myrq[to]->yp_name[n] = name;
                    myrq[to]->d2256[n] = x;
                    myrq[to]->yp_count++;
                    if (x > 0)
                        myrq[to]->w18012 = 1;
                    if (myrq[to]->yp_count >= 100)
                        NK2MessageBox::warning(0, "", QObject::tr("\xc8\xdd\xc6\xf7\xd6\xd0\xb5\xc4\xd2\xa9\xc6\xb7\xd2\xd1\xd3\xd0""100\xd6\xd6\xa3\xa1"), QString::null, QString::null, QString::null);   /* 容器中的药品已有100种！ */
                } else if (x > 0) {
                    myrq[to]->w18012 = 1;
                    myrq[to]->d2256[m] += x;
                }
                if (big_dg[i].end_dg_name != "") {   /* bubbles, when the end is under the liquid */
                    int y = 0;
                    if (big_dg[i].end_dk == 1)
                        y = mydg[dg]->y1;
                    else if (big_dg[i].end_dk == 2)
                        y = mydg[dg]->y2;
                    if (y > myrq[to]->y + myrq_bitmap[to]->height() / 2 - (int)myrq[to]->d48) {
                        mydg[dg]->qipao_end = big_dg[i].end_dk;
                        mydg[dg]->qipao += x * 200000.0;
                    } else {
                        mydg[dg]->qipao = 0;
                    }
                }
            }
        }
    }
}

/* The gas in the open containers: lighter or heavier gas than the mixture escapes, by the side
 * the mouth is on, the inert gas (air) comes in, and what is too much goes out. In a gas bottle
 * with its mouth under water the gas pushes the water out instead. */
void send_by_rq()
{
    for (int i = 0; i < myrq_count; i++) {
        if (!(myrq[i]->w8 > 100 && myrq[i]->w8 < 300))
            continue;
        if (myrq[i]->w56 != 0)
            continue;
        double v = myrq[i]->d40 - myrq[i]->d17976;
        if (v < 0)
            v = 0;
        double n = 0;
        double m = 0;
        for (int j = 0; j < myrq[i]->yp_count; j++) {
            if (myrq[i]->yp[j] == 0)
                continue;
            if (myrq[i]->yp[j]->wutai == 3) {
                m += myrq[i]->d2256[j] * myrq[i]->yp[j]->fenziliang;
                n += myrq[i]->d2256[j];
            }
        }
        if (n < 1e-20)
            continue;
        if (myrq[i]->w8 == 107 && myrq[i]->w24 == 1 && pan_duan_jiqp1(i) != -1) {
            if (myrq[i]->d17976 > 1e-10 && v < n * 22400.0) {
                double duo = n * 22400.0 - v;
                for (int j = 0; j < myrq[i]->yp_count; j++) {
                    if (myrq[i]->yp[j] == 0)
                        continue;
                    if (myrq[i]->yp[j]->wutai == 2 || myrq[i]->yp[j]->wutai == 4) {
                        myrq[i]->d656[j] -= duo * myrq[i]->d656[j] / myrq[i]->d17976;
                        myrq[i]->d2256[j] -= duo * myrq[i]->d2256[j] / myrq[i]->d17976;
                        if (myrq[i]->d656[j] < 0 || myrq[i]->d2256[j] < 0) {
                            myrq[i]->d656[j] = 0;
                            myrq[i]->d2256[j] = 0;
                        }
                    }
                }
            }
        } else {
            double fzl = m / n;
            if (myrq[i]->w24 == 0) {
                for (int j = 0; j < myrq[i]->yp_count; j++) {
                    if (myrq[i]->yp[j] == 0)
                        continue;
                    if (myrq[i]->yp[j]->wutai == 3 && myrq[i]->yp[j]->fenziliang < fzl - 0.01) {
                        myrq[i]->d656[j] = 0;
                        myrq[i]->d2256[j] = 0;
                    }
                }
            } else if (myrq[i]->w24 == 1) {
                for (int j = 0; j < myrq[i]->yp_count; j++) {
                    if (myrq[i]->yp[j] == 0)
                        continue;
                    if (myrq[i]->yp[j]->wutai == 3 && myrq[i]->yp[j]->fenziliang > fzl + 0.01) {
                        myrq[i]->d656[j] = 0;
                        myrq[i]->d2256[j] = 0;
                    }
                }
            }
            double qi = 0;
            for (int j = 0; j < myrq[i]->yp_count; j++) {
                if (myrq[i]->yp[j] == 0)
                    continue;
                if (myrq[i]->yp[j]->wutai == 3)
                    qi += myrq[i]->d2256[j];
            }
            qi *= 22400.0;
            if (qi < v) {
                double x = v - qi;
                myrq[i]->d2256[ypname_to_index_in_myrq(i, QObject::tr("\xb6\xe8\xd0\xd4\xc6\xf8\xcc\xe5(\xc6\xf8\xcc\xe5)"))] += x / 22400.0;   /* 惰性气体(气体) */
            }
        }
        v = myrq[i]->d40 - myrq[i]->d17976;
        if (v < 0)
            v = 0;
        double qi = 0;
        for (int j = 0; j < myrq[i]->yp_count; j++) {
            if (myrq[i]->yp[j] == 0)
                continue;
            if (myrq[i]->yp[j]->wutai == 3)
                qi += myrq[i]->d2256[j];
        }
        qi *= 22400.0;
        if (qi > v && qi > 1e-20) {
            double duo = qi - v;
            for (int j = 0; j < myrq[i]->yp_count; j++) {
                if (myrq[i]->yp[j] == 0)
                    continue;
                if (myrq[i]->yp[j]->wutai == 3) {
                    myrq[i]->d656[j] -= duo * myrq[i]->d656[j] / qi;
                    myrq[i]->d2256[j] -= duo * myrq[i]->d2256[j] / qi;
                }
            }
        }
        jisuan_zhiliang_tiji_in_myrq_k(i);
    }
}

/* The state of matter in a symbol's suffix: 1 solid, 2 liquid, 3 gas, 4 in solution, 5 ion,
 * 6 indicator, 0 none. */
int ypBiaoShiToWuTai(const QString& s)
{
    if (s.contains(QObject::tr("(\xb9\xcc\xcc\xe5)")))   /* (固体) */
        return 1;
    if (s.contains(QObject::tr("(\xd2\xba\xcc\xe5)")))   /* (液体) */
        return 2;
    if (s.contains(QObject::tr("(\xc6\xf8\xcc\xe5)")))   /* (气体) */
        return 3;
    if (s.contains(QObject::tr("(\xc8\xdc\xbd\xe2)")))   /* (溶解) */
        return 4;
    if (s.contains(QObject::tr("(\xc0\xeb\xd7\xd3)")))   /* (离子) */
        return 5;
    if (s.contains(QObject::tr("(\xd6\xb8\xca\xbe\xbc\xc1)")))   /* (指示剂) */
        return 6;
    return 0;
}

QString vlc_yp_biao_shi(const QString& s)
{
    if (s.contains(QObject::tr("(\xb9\xcc\xcc\xe5)")))   /* (固体) */
        return QObject::tr("(\xb9\xcc\xcc\xe5)");   /* (固体) */
    if (s.contains(QObject::tr("(\xd2\xba\xcc\xe5)")))   /* (液体) */
        return QObject::tr("(\xd2\xba\xcc\xe5)");   /* (液体) */
    if (s.contains(QObject::tr("(\xc6\xf8\xcc\xe5)")))   /* (气体) */
        return QObject::tr("(\xc6\xf8\xcc\xe5)");   /* (气体) */
    if (s.contains(QObject::tr("(\xc8\xdc\xbd\xe2)")))   /* (溶解) */
        return QObject::tr("(\xc8\xdc\xbd\xe2)");   /* (溶解) */
    if (s.contains(QObject::tr("(\xd6\xb8\xca\xbe\xbc\xc1)")))   /* (指示剂) */
        return QObject::tr("(\xd6\xb8\xca\xbe\xbc\xc1)");   /* (指示剂) */
    if (s.contains(QObject::tr("(\xc0\xeb\xd7\xd3)")))   /* (离子) */
        return QObject::tr("(\xc0\xeb\xd7\xd3)");   /* (离子) */
    return "";
}

/* Writes the equations to path, or to DATA_PATH's vlcfcs.con. */
void save_fcs_file(const QString& path)
{
    int i, j;
    QString file = path;
    if (file.isEmpty())
        file = DATA_PATH + "vlcfcs.con";
    NK2Config cfg(file);
    cfg.setGroup("count");
    cfg.writeEntry("count", all_fcs_count);
    char buf[10] = "";
    for (i = 0; i < all_fcs_count; i++) {
        sprintf(buf, "fcs%03d", i);
        cfg.setGroup(buf);
        cfg.writeEntry("name", all_fcs[i]->name);
        cfg.writeEntry("source_count", all_fcs[i]->source_count);
        cfg.writeEntry("target_count", all_fcs[i]->target_count);
        for (j = 0; j < all_fcs[i]->source_count; j++)
            cfg.writeEntry(QString("a_source%1").arg(j), all_fcs[i]->a_source[j]);
        for (j = 0; j < all_fcs[i]->target_count; j++)
            cfg.writeEntry(QString("a_target%1").arg(j), all_fcs[i]->a_target[j]);
        for (j = 0; j < all_fcs[i]->source_count; j++)
            cfg.writeEntry(QString("i_source%1").arg(j), all_fcs[i]->i_source[j]);
        for (j = 0; j < all_fcs[i]->target_count; j++)
            cfg.writeEntry(QString("i_target%1").arg(j), all_fcs[i]->i_target[j]);
        cfg.writeEntry("fanyingre", QString::number(all_fcs[i]->fanyingre));
        cfg.writeEntry("tiaojian", all_fcs[i]->tiaojian);
        cfg.writeEntry("d_mol", QString::number(all_fcs[i]->d_mol));
        cfg.writeEntry("balance", QString::number(all_fcs[i]->balance));
        cfg.writeEntry("balance_type", all_fcs[i]->balance_type);
        cfg.writeEntry("fanying_type", all_fcs[i]->fanying_type);
        cfg.writeEntry("a_data1", all_fcs[i]->a_data1);
        cfg.writeEntry("a_data2", all_fcs[i]->a_data2);
        cfg.writeEntry("a_data3", all_fcs[i]->a_data3);
    }
    cfg.write(QString::null);
}

/* Whether the condition of an equation holds in container rq: words such as 加热, 催化剂MnO2,
 * 温度>200, 浓度HCl>5 or PH<7. rq -1: whether it can be understood at all. */
bool fcsTiaoJianIsValid(const FANGCHENGSHI* fcs, int rq)
{
    if (fcs == 0)
        return false;
    QStringList list;
    QString s;
    int n = 0;
    if (!fcs->tiaojian.isEmpty()) {
        list = QStringList::split(' ', fcs->tiaojian);
        n = list.count();
        if (n >= 10)
            n = 9;
    }
    if (rq >= 0) {
        for (int i = 0; i < n; i++) {
            s = list[i].left(2);
            if (list[i] == QObject::tr("\xbc\xd3\xc8\xc8")) {   /* 加热 */
                if (myrq[rq]->w156[1] == 0)
                    return false;
            } else if (list[i] == QObject::tr("\xbc\xd3\xc7\xbf\xc8\xc8") || list[i] == QObject::tr("\xb8\xdf\xce\xc2")) {   /* 加强热, 高温 */
                if (myrq[rq]->w156[1] == 0)
                    return false;
                if (myrq[rq]->d136 < 200)
                    return false;
            } else if (list[i].left(3) == QObject::tr("\xb4\xdf\xbb\xaf\xbc\xc1")) {   /* 催化剂 */
                s = list[i].right(list[i].length() - 3);
                if (!check_activator(s, rq))
                    return false;
            } else if (s == QObject::tr("\xce\xc2\xb6\xc8")) {   /* 温度 */
                int op = 0;
                int len = getCompareOp(list[i], 2, op);
                if (op == 0)
                    return false;
                s = list[i].right(list[i].length() - 2 - len);
                bool ok = false;
                double v = s.toDouble(&ok);
                if (!ok)
                    return false;
                switch (op) {
                case 1:
                    if (myrq[rq]->d136 <= v)
                        return false;
                    break;
                case 2:
                    if (myrq[rq]->d136 >= v)
                        return false;
                    break;
                case 3:
                    if (myrq[rq]->d136 == v)
                        return false;
                    break;
                case 4:
                    if (myrq[rq]->d136 != v)
                        return false;
                    break;
                case 5:
                    if (myrq[rq]->d136 < v)
                        return false;
                    break;
                case 6:
                    if (myrq[rq]->d136 > v)
                        return false;
                    break;
                default:
                    return false;
                }
            } else if (s == QObject::tr("\xc5\xa8\xb6\xc8")) {   /* 浓度 */
                int op = 0;
                int len = list[i].length();
                int l = 0;
                int k;
                for (k = 3; k < len - 1; k++) {
                    l = getCompareOp(list[i], k, op);
                    if (op > 0)
                        break;
                }
                if (op == 0)
                    return false;
                QString name = list[i].mid(2, k - 2);
                double c = getMolChroma(rq, name);
                if (c < 1e-10)
                    return false;
                s = list[i].right(len - k - l);
                bool ok = false;
                double v = s.toDouble(&ok);
                if (!ok)
                    return false;
                switch (op) {
                case 1:
                    if (c <= v)
                        return false;
                    break;
                case 2:
                    if (c >= v)
                        return false;
                    break;
                case 3:
                    if (c == v)
                        return false;
                    break;
                case 4:
                    if (c != v)
                        return false;
                    break;
                case 5:
                    if (c < v)
                        return false;
                    break;
                case 6:
                    if (c > v)
                        return false;
                    break;
                default:
                    return false;
                }
            } else if (s == "PH") {
                int op = 0;
                int len = getCompareOp(list[i], 2, op);
                if (op == 0)
                    return false;
                s = list[i].right(list[i].length() - 2 - len);
                bool ok = false;
                double v = s.toDouble(&ok);
                if (!ok)
                    return false;
                double ph = getRqPhVal(rq);
                switch (op) {
                case 1:
                    if (ph <= v)
                        return false;
                    break;
                case 2:
                    if (ph >= v)
                        return false;
                    break;
                case 3:
                    if (ph == v)
                        return false;
                    break;
                case 4:
                    if (ph != v)
                        return false;
                    break;
                case 5:
                    if (ph < v)
                        return false;
                    break;
                case 6:
                    if (ph > v)
                        return false;
                    break;
                default:
                    return false;
                }
            } else {
                return false;
            }
        }
    } else {
        for (int i = 0; i < n; i++) {
            s = list[i].left(2);
            if (list[i] != QObject::tr("\xbc\xd3\xc8\xc8") && list[i] != QObject::tr("\xbc\xd3\xc7\xbf\xc8\xc8") && list[i] != QObject::tr("\xb8\xdf\xce\xc2")   /* 加热, 加强热, 高温 */
                && list[i].left(3) != QObject::tr("\xb4\xdf\xbb\xaf\xbc\xc1") && s != QObject::tr("\xce\xc2\xb6\xc8") && s != QObject::tr("\xc5\xa8\xb6\xc8")   /* 催化剂, 温度, 浓度 */
                && s != "PH")
                return false;
        }
    }
    return true;
}

/* One step of the reactions in container rq. */
void run_fcs(int rq)
{
    myrq[rq]->d16344 = 0;
    double k = myrq[rq]->w16264[2];   /* the speed, as in rongqi_wendu */
    if (k < 1)
        k = 1;
    if (k > 19)
        k = 19;
    if (fabs(k - 10) < 0.1)
        k = 1;
    else if (k > 10)
        k = k - 9;
    else if (k < 10)
        k = k / 10;
    for (int i = 0; i < myrq[rq]->fcs_count; i++) {
        if (!fcsTiaoJianIsValid(&myrq[rq]->fcs[i], rq))
            continue;
        if (myrq[rq]->fcs[i].i_type == 1)
            runDanXiangFcs(rq, i, k);
        else
            runKeNiFcs(rq, i, k);
    }
    double total = 0;
    for (int i = 0; i < myrq[rq]->yp_count; i++)
        total += myrq[rq]->d16368[i];
    if (total < 1e-10)
        myrq[rq]->d17968 = 0;
    else if (total > myrq[rq]->d17968)
        myrq[rq]->d17968 = total;
}

void run(int rq)
{
    if (myrq[rq]->w16264[1] == 1)
        run_rongjie(rq);
    run_fcs(rq);
    if (myrq[rq]->w16264[1] == 1)
        run_rongjie(rq);
}

/* Deletes the containers and the tubes. */
void free_all_data()
{
    for (int i = 0; i < myrq_count; i++) {
        if (myrq_deposit[i]) {
            delete myrq_deposit[i];
            myrq_deposit[i] = 0;
        }
        if (myrq_buble[i]) {
            delete myrq_buble[i];
            myrq_buble[i] = 0;
        }
        if (myrq[i]) {
            delete myrq[i];
            myrq[i] = 0;
        }
        if (myrq_bitmap_white[i]) {
            delete myrq_bitmap_white[i];
            myrq_bitmap_white[i] = 0;
        }
        if (myrq_bitmap_black[i]) {
            delete myrq_bitmap_black[i];
            myrq_bitmap_black[i] = 0;
        }
        if (myrq_bitmap[i]) {
            delete myrq_bitmap[i];
            myrq_bitmap[i] = 0;
        }
        if (myrq_bitmap1[i]) {
            delete myrq_bitmap1[i];
            myrq_bitmap1[i] = 0;
        }
    }
    myrq_count = 0;
    for (int i = 0; i < mydg_count; i++) {
        if (mydg[i]) {
            delete mydg[i];
            mydg[i] = 0;
        }
    }
    mydg_count = 0;
}

/* Reads the equations from path, or from DATA_PATH's vlcfcs.con. */
void read_all_fcs(const QString& path)
{
    int i, j;
    for (i = 0; i < all_fcs_count; i++) {
        if (all_fcs[i])
            delete all_fcs[i];
        all_fcs[i] = 0;
    }
    QString file = path;
    if (file.isEmpty())
        file = DATA_PATH + "vlcfcs.con";
    NK2Config cfg(file);
    cfg.setGroup("count");
    all_fcs_count = cfg.readNumEntry("count", 0);
    char buf[10] = "";
    if (all_fcs_count <= 0) {
        qWarning("fcs config file is null!!!!");
    } else {
        for (i = 0; i < all_fcs_count; i++) {
            sprintf(buf, "fcs%03d", i);
            cfg.setGroup(buf);
            all_fcs[i] = new FANGCHENGSHI;
            all_fcs[i]->name = cfg.readEntry("name", "");
            all_fcs[i]->source_count = cfg.readNumEntry("source_count", 0);
            all_fcs[i]->target_count = cfg.readNumEntry("target_count", 0);
            for (j = 0; j < all_fcs[i]->source_count; j++)
                all_fcs[i]->a_source[j] = cfg.readEntry(QString("a_source%1").arg(j), "");
            for (j = 0; j < all_fcs[i]->target_count; j++)
                all_fcs[i]->a_target[j] = cfg.readEntry(QString("a_target%1").arg(j), "");
            for (j = 0; j < all_fcs[i]->source_count; j++)
                all_fcs[i]->i_source[j] = cfg.readNumEntry(QString("i_source%1").arg(j), 0);
            for (j = 0; j < all_fcs[i]->target_count; j++)
                all_fcs[i]->i_target[j] = cfg.readNumEntry(QString("i_target%1").arg(j), 0);
            all_fcs[i]->fanyingre = cfg.readEntry("fanyingre", "0").toDouble();
            all_fcs[i]->tiaojian = cfg.readEntry("tiaojian", "").stripWhiteSpace();
            all_fcs[i]->d_mol = cfg.readEntry("d_mol", "0").toDouble();
            all_fcs[i]->balance = cfg.readEntry("balance", "0").toDouble();
            all_fcs[i]->balance_type = cfg.readEntry("balance_type", "");
            all_fcs[i]->fanying_type = cfg.readEntry("fanying_type", "");
            all_fcs[i]->a_data1 = cfg.readEntry("a_data1", "");
            all_fcs[i]->a_data2 = cfg.readEntry("a_data2", "");
            all_fcs[i]->a_data3 = cfg.readEntry("a_data3", "");
            VLCYpManager::resetFcsTypeI(*all_fcs[i]);
        }
    }
}

/* Follows the chain of tubes that starts with end dk of tube dg, on a container, and adds it to
 * big_dg. The gas goes by the excess in the two containers, except into an end that is under the
 * liquid. 0: an error. */
int procDgInKey(int dg, int dk)
{
    QString start, end;
    if (big_dg_count >= 100) {
        NK2MessageBox::warning(0, "", QObject::tr("\xc4\xfa\xca\xb9\xd3\xc3\xc1\xcb\xcc\xab\xb6\xe0\xb5\xc4\xb5\xbc\xb9\xdc."), QString::null, QString::null, QString::null);   /* 您使用了太多的导管. */
        return 0;
    }
    tmp_start_dg_no = dg;
    tmp_start_dg_name = mydg[dg]->name;
    tmp_end_dg_name = "";
    tmp_end_dg_dk = 0;
    if (dk == 1) {
        start = mydg[dg]->link1;
        tmp_start_dg_dk = 1;
        end = find_dg_end(dg, 2, mydg[dg]->link2);
    } else {
        start = mydg[dg]->link2;
        tmp_start_dg_dk = 2;
        end = find_dg_end(dg, 1, mydg[dg]->link1);
    }
    int rq = myrq_name_to_index(start);
    if (rq < 0) {
        puts("Error RqName");
        return 0;
    }
    int in1 = 0;            /* the two ends: 1: under the liquid or in an open container */
    int in2 = 0;
    int y = (int)(myrq[rq]->y + myrq_bitmap[rq]->height() / 2 - myrq[rq]->d48);
    if (myrq[rq]->w56 == 0)
        in1 = 1;
    if (y < mydg[dg]->y1)
        in1 = 1;
    if (mydg[tmp_end_dg_no]->key1 == 1001 || mydg[tmp_end_dg_no]->key1 == 1002) {
        if (mydg[tmp_end_dg_no]->key2 == 0) {
            in2 = 1;
        } else if (mydg[tmp_end_dg_no]->key2 > 100 && mydg[tmp_end_dg_no]->key2 < 300) {
            int k = myrq_name_to_index(mydg[tmp_end_dg_no]->link2);
            if (k < 0) {
                puts("Error RqName");
                return 0;
            }
            if (myrq[k]->w56 == 0)
                in2 = 1;
            if (myrq[k]->y + myrq_bitmap[k]->height() / 2 - myrq[k]->d48 < mydg[tmp_end_dg_no]->y2)
                in2 = 1;
        }
    }
    if (mydg[tmp_end_dg_no]->key2 == 1001 || mydg[tmp_end_dg_no]->key2 == 1002) {
        if (mydg[tmp_end_dg_no]->key1 == 0) {
            in2 = 1;
        } else if (mydg[tmp_end_dg_no]->key1 > 100 && mydg[tmp_end_dg_no]->key1 < 300) {
            int k = myrq_name_to_index(mydg[tmp_end_dg_no]->link1);
            if (k < 0) {
                puts("Error RqName");
                return 0;
            }
            if (myrq[k]->w56 == 0)
                in2 = 1;
            if (myrq_bitmap[k]->height() / 2 + myrq[k]->y - myrq[k]->d48 < mydg[tmp_end_dg_no]->y1)
                in2 = 1;
        }
    }
    if (in1 == 0) {
        if (in2 == 0)
            big_dg[big_dg_count].type = 0;
        else if (in2 == 1)
            big_dg[big_dg_count].type = 1;
        else if (in2 == 2)
            big_dg[big_dg_count].type = -1;
    } else if (in1 == 1) {
        if (in2 == 0)
            big_dg[big_dg_count].type = -1;
        else if (in2 == 1)
            big_dg[big_dg_count].type = 2;
        else if (in2 == 2)
            big_dg[big_dg_count].type = -1;
    } else if (in1 == 2) {
        if (in2 == 0)
            big_dg[big_dg_count].type = 1;
        else if (in2 == 1)
            big_dg[big_dg_count].type = 1;
        else if (in2 == 2)
            big_dg[big_dg_count].type = 2;
    }
    if (end == QObject::tr("\xbf\xd5") || end == QObject::tr("\xb5\xbc\xb9\xdc\xb7\xe2\xb1\xd5")) {   /* 空, 导管封闭 */
        if (big_dg[big_dg_count].type == 0)
            big_dg[big_dg_count].type = 1;
        else if (big_dg[big_dg_count].type == -1)
            big_dg[big_dg_count].type = 2;
    } else {
        if (myrq[rq]->d168 > myrq[myrq_name_to_index(end)]->d168) {
            if (big_dg[big_dg_count].type == 0)
                big_dg[big_dg_count].type = 1;
            else if (big_dg[big_dg_count].type == -1)
                big_dg[big_dg_count].type = 2;
        } else {
            if (big_dg[big_dg_count].type == 0)
                big_dg[big_dg_count].type = -1;
            else if (big_dg[big_dg_count].type == 1)
                big_dg[big_dg_count].type = 2;
        }
    }
    big_dg[big_dg_count].start_name = start;
    big_dg[big_dg_count].end_name = end;
    big_dg[big_dg_count].start_dg_name = tmp_start_dg_name;
    big_dg[big_dg_count].end_dg_name = tmp_end_dg_name;
    big_dg[big_dg_count].start_dk = tmp_start_dg_dk;
    big_dg[big_dg_count].end_dk = tmp_end_dg_dk;
    big_dg_count++;
    return 1;
}
