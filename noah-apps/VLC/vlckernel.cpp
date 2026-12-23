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
#include <qobject.h>
#include <qimage.h>
#include <qregion.h>
#include <qtextcodec.h>
#include <stdio.h>
#include <math.h>

extern QString DATA_PATH;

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
    myrq[i]->w156 = 0;
    myrq[i]->w160 = 0;
    myrq[i]->w164 = 1;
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
    if (all_fcs_count <= 0)
        qWarning("fcs config file is null!!!!");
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
