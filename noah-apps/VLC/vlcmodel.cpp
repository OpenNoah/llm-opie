/* vlcmodel.cpp: the globals of the data model and the functions that keep them consistent. */

#include <iostream>
#include "vlcdefs.h"
#include "vlcdata.h"
#include "vlallbl.h"
#include <qobject.h>
#include <math.h>

QString bitmap_path;
int i_bitmap_type;           /* 1: 光影 pictures, 0: 黑白 */
int form4_show_key;          /* 1: a container's properties are open */
int doing_key;
int show_rq_key, show_rq_no;
int copy_rect_x1, copy_rect_y1, copy_rect_x2, copy_rect_y2;
int creat_key, creat_model, creat_station;
int adjust_key, adjust_no, adjust_in;
int copy_key;
QString start_path;
int groundcolor;
double TTT, step_t;
int now_t;
bool g_bSetJiujd = true;
int mouse_down_key_for_mask = 1;
double show_enlarge = 1.0;
int text_out_bit = 3;

ZHU_SHI_S zhu_shi_s[102];
YAOPIN* all_yp[1000];
int all_yp_count;
FANGCHENGSHI* all_fcs[1000];
int all_fcs_count;
RONGQI* myrq[100];
MYRQ_FCS* t_myrq_fcs[100];
int t_myrq_fcs_count;
int myrq_count;
int myrq_add_no;
RONGQI copy_myrq;
DAOGUAN* mydg[100];
int mydg_count;
int mydg_add_no;
MYBUTTON mybutton[102];
FUN_GRAPH fun_graph[10];
BIG_DG big_dg[100];
int big_dg_count;
int tmp_start_dg_no, tmp_end_dg_no;
QString tmp_start_dg_name, tmp_end_dg_name;
int tmp_start_dg_dk, tmp_end_dg_dk;
allbl myallbl;
allcx myallcx;
int errortype;    /* why runcx failed: 1 an exception, 5 a bad statement, 30/40 the condition of a 判断/循环, 31/41 its
                   * end is missing */
int errorbh;      /* the program */
int errorhs;      /* and its line */
int runbh;        /* the program that runs */

int fcsname_to_index_in_myrq(int rq, const QString& name)
{
    for (int i = 0; i < myrq[rq]->fcs_count; i++)
        if (myrq[rq]->fcs[i].name == name)
            return i;
    return -1;
}

/* Closes the gap that a deleted button leaves. */
void deal_mybutton_data()
{
    for (int i = 0; i < 100; i++) {
        if (mybutton[i].type == 0) {
            for (int j = i; j < 99; j++)
                mybutton[j] = mybutton[j + 1];
            return;
        }
    }
}

/* Tube `name` has moved: moves the tubes that hang on it, and what hangs on those. Tubes of shape
 * 3 stay level, tubes of shape 4 upright. (dx, dy) are not used. */
int make_dg_cong_shu_position(const QString& name, int dx, int dy)
{
    int x1, y1, x2, y2;
    for (int i = 0; i < mydg_count; i++) {
        if (mydg[i]->name == name)
            continue;
        if (adjust_key == 1001 && i == adjust_no)
            continue;
        if (mydg[i]->key1 != 0) {
            if (mydg[i]->link1 == name && mydg[i]->done1 == 0) {
                x1 = mydg[i]->x1;
                y1 = mydg[i]->y1;
                x2 = mydg[i]->x2;
                y2 = mydg[i]->y2;
                if (mydg[i]->key1 == 1001) {
                    mydg[i]->x1 = mydg[mydg_name_to_index(name)]->x1;
                    mydg[i]->y1 = mydg[mydg_name_to_index(name)]->y1;
                } else if (mydg[i]->key1 == 1002) {
                    mydg[i]->x1 = mydg[mydg_name_to_index(name)]->x2;
                    mydg[i]->y1 = mydg[mydg_name_to_index(name)]->y2;
                }
                mydg[i]->done1 = 1;
                if (mydg[i]->key2 != 0) {
                    if (mydg[i]->shape == 3)
                        mydg[i]->y2 = mydg[i]->y1;
                    if (mydg[i]->shape == 4)
                        mydg[i]->x2 = mydg[i]->x1;
                    make_dg_cong_shu_position(mydg[i]->name, mydg[i]->x2 - x2, mydg[i]->y2 - y2);
                } else {
                    mydg[i]->x2 += mydg[i]->x1 - x1;
                    mydg[i]->y2 += mydg[i]->y1 - y1;
                    if (mydg[i]->shape == 3)
                        mydg[i]->y2 = mydg[i]->y1;
                    if (mydg[i]->shape == 4)
                        mydg[i]->x2 = mydg[i]->x1;
                }
            }
        }
        if (mydg[i]->key2 != 0) {
            if (mydg[i]->link2 == name && mydg[i]->done2 == 0) {
                x1 = mydg[i]->x1;
                y1 = mydg[i]->y1;
                x2 = mydg[i]->x2;
                y2 = mydg[i]->y2;
                if (mydg[i]->key2 == 1001) {
                    mydg[i]->x2 = mydg[mydg_name_to_index(name)]->x1;
                    mydg[i]->y2 = mydg[mydg_name_to_index(name)]->y1;
                } else if (mydg[i]->key2 == 1002) {
                    mydg[i]->x2 = mydg[mydg_name_to_index(name)]->x2;
                    mydg[i]->y2 = mydg[mydg_name_to_index(name)]->y2;
                }
                mydg[i]->done2 = 1;
                if (mydg[i]->key1 != 0) {
                    if (mydg[i]->shape == 3)
                        mydg[i]->y1 = mydg[i]->y2;
                    if (mydg[i]->shape == 4)
                        mydg[i]->x1 = mydg[i]->x2;
                    make_dg_cong_shu_position(mydg[i]->name, mydg[i]->x1 - x1, mydg[i]->y1 - y1);
                } else {
                    mydg[i]->x1 += mydg[i]->x2 - x2;
                    mydg[i]->y1 += mydg[i]->y2 - y2;
                    if (mydg[i]->shape == 3)
                        mydg[i]->y1 = mydg[i]->y2;
                    if (mydg[i]->shape == 4)
                        mydg[i]->x1 = mydg[i]->x2;
                }
            }
        }
    }
    return 0;
}

/* Container `name` has moved by (dx, dy): moves the tubes on it. */
int make_dg_cong_shu_rq_position(const QString& name, int dx, int dy)
{
    int x1, y1, x2, y2;
    for (int i = 0; i < mydg_count; i++) {
        mydg[i]->done1 = 0;
        mydg[i]->done2 = 0;
    }
    for (int i = 0; i < mydg_count; i++) {
        if (mydg[i]->key1 != 0 && mydg[i]->key1 < 1001) {
            if (mydg[i]->link1 == name) {
                x2 = mydg[i]->x2;
                y2 = mydg[i]->y2;
                mydg[i]->x1 += dx;
                mydg[i]->y1 += dy;
                mydg[i]->done1 = 1;
                if (mydg[i]->key2 == 0) {
                    mydg[i]->x2 += dx;
                    mydg[i]->y2 += dy;
                    if (mydg[i]->shape == 3)
                        mydg[i]->y2 = mydg[i]->y1;
                    if (mydg[i]->shape == 4)
                        mydg[i]->x2 = mydg[i]->x1;
                } else {
                    if (mydg[i]->shape == 3)
                        mydg[i]->y2 = mydg[i]->y1;
                    if (mydg[i]->shape == 4)
                        mydg[i]->x2 = mydg[i]->x1;
                    make_dg_cong_shu_position(mydg[i]->name, mydg[i]->x2 - x2, mydg[i]->y2 - y2);
                }
            }
        }
        if (mydg[i]->key2 != 0 && mydg[i]->key2 < 1001) {
            if (mydg[i]->link2 == name) {
                x1 = mydg[i]->x1;
                y1 = mydg[i]->y1;
                mydg[i]->x2 += dx;
                mydg[i]->y2 += dy;
                mydg[i]->done2 = 1;
                if (mydg[i]->key1 == 0) {
                    mydg[i]->x1 += dx;
                    mydg[i]->y1 += dy;
                    if (mydg[i]->shape == 3)
                        mydg[i]->y1 = mydg[i]->y2;
                    if (mydg[i]->shape == 4)
                        mydg[i]->x1 = mydg[i]->x2;
                } else {
                    if (mydg[i]->shape == 3)
                        mydg[i]->y1 = mydg[i]->y2;
                    if (mydg[i]->shape == 4)
                        mydg[i]->x1 = mydg[i]->x2;
                    make_dg_cong_shu_position(mydg[i]->name, mydg[i]->x1 - x1, mydg[i]->y1 - y1);
                }
            }
        }
    }
    return 0;
}

/* What the selected container carries moves with it: everything on `name` for the whole object
 * (adjust_in 0), or only what hangs on the ring (3011) or the clamp (3012) of an iron stand. */
int make_cong_shu_position(const QString& name, int dx, int dy)
{
    for (int i = 0; i < myrq_count; i++) {
        if (adjust_in == 0) {
            if (myrq[i]->w132 != 0 && myrq[i]->s128 == name) {
                myrq[i]->x += dx;
                myrq[i]->y += dy;
                make_cong_shu_position(myrq[i]->name, dx, dy);
                make_dg_cong_shu_rq_position(myrq[i]->name, dx, dy);
            }
        }
        if (adjust_in == 1) {
            if (myrq[i]->w132 == 3011 && myrq[i]->s128 == name) {
                myrq[i]->x += dx;
                myrq[i]->y += dy;
                make_cong_shu_position(myrq[i]->name, dx, dy);
                make_dg_cong_shu_rq_position(myrq[i]->name, dx, dy);
            }
            if (myrq[i]->s128 == name && myrq[i]->w132 != 0 && myrq[i]->w132 != 301
                && myrq[i]->w132 != 3011 && myrq[i]->w132 != 3012) {
                myrq[i]->x += dx;
                myrq[i]->y += dy;
                make_cong_shu_position(myrq[i]->name, dx, dy);
                make_dg_cong_shu_rq_position(myrq[i]->name, dx, dy);
            }
        }
        if (adjust_in == 2) {
            if (myrq[i]->w132 == 3012 && myrq[i]->s128 == name) {
                myrq[i]->x += dx;
                myrq[i]->y += dy;
                make_cong_shu_position(myrq[i]->name, dx, dy);
                make_dg_cong_shu_rq_position(myrq[i]->name, dx, dy);
            }
            if (myrq[i]->s128 == name && myrq[i]->w132 != 0 && myrq[i]->w132 != 301
                && myrq[i]->w132 != 3011 && myrq[i]->w132 != 3012) {
                myrq[i]->x += dx;
                myrq[i]->y += dy;
                make_cong_shu_position(myrq[i]->name, dx, dy);
                make_dg_cong_shu_rq_position(myrq[i]->name, dx, dy);
            }
        }
    }
    return 0;
}

void new_big_dg()
{
    big_dg_count = 0;
    for (int i = 0; i < 100; i++) {
        big_dg[i].type = 0;
        big_dg[i].start_name = "";
        big_dg[i].end_name = "";
        big_dg[i].d32 = 0;
        big_dg[i].w40 = 0;
    }
    big_dg_count = 0;
}

/* Nobody calls it; name ours. Adds to the container every equation all of whose reactants are in it. */
void add_fcs_by_source(int rq)
{
    for (int i = 0; i < all_fcs_count; i++) {
        int j;
        for (j = 0; j < all_fcs[i]->source_count; j++)
            if (ypname_to_index_in_myrq(rq, all_fcs[i]->a_source[j]) == -1)
                break;
        if (all_fcs[i]->source_count == j && fcsname_to_index_in_myrq(rq, all_fcs[i]->name) == -1) {
            myrq[rq]->fcs[myrq[rq]->fcs_count] = *all_fcs[i];
            myrq[rq]->fcs_count++;
        }
    }
}

void jisuan_zhiliang_tiji_in_myrq()
{
    for (int i = 0; i < myrq_count; i++)
        if (myrq[i]->w8 > 100 && myrq[i]->w8 < 300)
            jisuan_zhiliang_tiji_in_myrq_k(i);
}

/* The tube within 5 pixels of (x, y), or -1. Shape 1 goes down then across, shape 2 across then
 * down, 3 is level, 4 upright, 5 straight. */
int find_dao_guan(int x, int y)
{
    for (int i = 0; i < mydg_count; i++) {
        if (mydg[i]->shape == 1) {
            if (mydg[i]->y1 <= mydg[i]->y2)
                if (x > mydg[i]->x1 - 5 && x < mydg[i]->x1 + 5 && y > mydg[i]->y1 - 5 && y < mydg[i]->y2 + 5)
                    return i;
            if (mydg[i]->y1 >= mydg[i]->y2)
                if (x > mydg[i]->x1 - 5 && x < mydg[i]->x1 + 5 && y > mydg[i]->y2 - 5 && y < mydg[i]->y1 + 5)
                    return i;
            if (mydg[i]->x1 <= mydg[i]->x2)
                if (x > mydg[i]->x1 - 5 && x < mydg[i]->x2 + 5 && y > mydg[i]->y2 - 5 && y < mydg[i]->y2 + 5)
                    return i;
            if (mydg[i]->x1 >= mydg[i]->x2)
                if (x > mydg[i]->x2 - 5 && x < mydg[i]->x1 + 5 && y > mydg[i]->y2 - 5 && y < mydg[i]->y2 + 5)
                    return i;
        } else if (mydg[i]->shape == 2) {
            if (mydg[i]->x1 <= mydg[i]->x2)
                if (x > mydg[i]->x1 - 5 && x < mydg[i]->x2 + 5 && y > mydg[i]->y1 - 5 && y < mydg[i]->y1 + 5)
                    return i;
            if (mydg[i]->x1 >= mydg[i]->x2)
                if (x > mydg[i]->x2 - 5 && x < mydg[i]->x1 + 5 && y > mydg[i]->y1 - 5 && y < mydg[i]->y1 + 5)
                    return i;
            if (mydg[i]->y1 <= mydg[i]->y2)
                if (x > mydg[i]->x2 - 5 && x < mydg[i]->x2 + 5 && y > mydg[i]->y1 - 5 && y < mydg[i]->y2 + 5)
                    return i;
            if (mydg[i]->y1 >= mydg[i]->y2)
                if (x > mydg[i]->x2 - 5 && x < mydg[i]->x2 + 5 && y > mydg[i]->y2 - 5 && y < mydg[i]->y1 + 5)
                    return i;
        } else if (mydg[i]->shape == 3) {
            if (mydg[i]->x1 <= mydg[i]->x2)
                if (x > mydg[i]->x1 - 5 && x < mydg[i]->x2 + 5 && y > mydg[i]->y1 - 5 && y < mydg[i]->y1 + 5)
                    return i;
            if (mydg[i]->x1 >= mydg[i]->x2)
                if (x > mydg[i]->x2 - 5 && x < mydg[i]->x1 + 5 && y > mydg[i]->y1 - 5 && y < mydg[i]->y1 + 5)
                    return i;
        } else if (mydg[i]->shape == 4) {
            if (mydg[i]->y1 <= mydg[i]->y2)
                if (x > mydg[i]->x1 - 5 && x < mydg[i]->x1 + 5 && y > mydg[i]->y1 - 5 && y < mydg[i]->y2 + 5)
                    return i;
            if (mydg[i]->y1 >= mydg[i]->y2)
                if (x > mydg[i]->x1 - 5 && x < mydg[i]->x1 + 5 && y > mydg[i]->y2 - 5 && y < mydg[i]->y1 + 5)
                    return i;
        } else if (mydg[i]->shape == 5) {
            double l = sqrt((double)(mydg[i]->x1 - mydg[i]->x2) * (double)(mydg[i]->x1 - mydg[i]->x2)
                            + (double)(mydg[i]->y1 - mydg[i]->y2) * (double)(mydg[i]->y1 - mydg[i]->y2));
            double l1 = sqrt((double)(mydg[i]->x1 - x) * (double)(mydg[i]->x1 - x)
                             + (double)(mydg[i]->y1 - y) * (double)(mydg[i]->y1 - y));
            double l2 = sqrt((double)(mydg[i]->x2 - x) * (double)(mydg[i]->x2 - x)
                             + (double)(mydg[i]->y2 - y) * (double)(mydg[i]->y2 - y));
            if (fabs(l1 + l2 - l) < 1.0)
                return i;
        }
    }
    return -1;
}

QString yp_chem_sign(const QString& name)
{
    int i = name.findRev('(');
    if (i > 0)
        return name.left(i);
    return "";
}

/* Nobody calls it; name ours. The same for the equations whose reactants and products are all in it. */
void add_fcs_by_source_target(int rq)
{
    for (int i = 0; i < all_fcs_count; i++) {
        int j, k;
        for (j = 0; j < all_fcs[i]->source_count; j++)
            if (ypname_to_index_in_myrq(rq, all_fcs[i]->a_source[j]) == -1)
                break;
        for (k = 0; k < all_fcs[i]->target_count; k++)
            if (ypname_to_index_in_myrq(rq, all_fcs[i]->a_target[k]) == -1)
                break;
        if (all_fcs[i]->source_count == j && all_fcs[i]->target_count == k
            && fcsname_to_index_in_myrq(rq, all_fcs[i]->name) == -1) {
            myrq[rq]->fcs[myrq[rq]->fcs_count] = *all_fcs[i];
            myrq[rq]->fcs_count++;
        }
    }
}

/* Adds the products and reactants of equation `fcs` that container `rq` does not have yet, with
 * the amount 0. */
void add_yp_by_all_fcs(int rq, int fcs)
{
    QString s;
    for (int i = 0; i < all_fcs[fcs]->target_count; i++) {
        s = all_fcs[fcs]->a_target[i];
        int j;
        for (j = 0; j < myrq[rq]->yp_count; j++)
            if (s == myrq[rq]->yp_name[j])
                break;
        if (myrq[rq]->yp_count == j) {
            int n = allyp_name_to_index(s, true);
            if (n >= 0)
                myrq[rq]->yp[myrq[rq]->yp_count] = all_yp[n];
            myrq[rq]->yp_name[myrq[rq]->yp_count] = s;
            myrq[rq]->d656[myrq[rq]->yp_count] = 0;
            myrq[rq]->d2256[myrq[rq]->yp_count] = 0;
            myrq[rq]->d1456[myrq[rq]->yp_count] = 0;
            myrq[rq]->s3456[myrq[rq]->yp_count] = "";
            myrq[rq]->s3856[myrq[rq]->yp_count] = "";
            myrq[rq]->d16368[myrq[rq]->yp_count] = 0;
            myrq[rq]->d17168[myrq[rq]->yp_count] = 0;
            myrq[rq]->yp_count++;
        }
    }
    for (int i = 0; i < all_fcs[fcs]->source_count; i++) {
        s = all_fcs[fcs]->a_source[i];
        int j;
        for (j = 0; j < myrq[rq]->yp_count; j++)
            if (s == myrq[rq]->yp_name[j])
                break;
        if (myrq[rq]->yp_count == j) {
            int n = allyp_name_to_index(s, true);
            if (n >= 0)
                myrq[rq]->yp[myrq[rq]->yp_count] = all_yp[n];
            myrq[rq]->yp_name[myrq[rq]->yp_count] = s;
            myrq[rq]->d656[myrq[rq]->yp_count] = 0;
            myrq[rq]->d2256[myrq[rq]->yp_count] = 0;
            myrq[rq]->d1456[myrq[rq]->yp_count] = 0;
            myrq[rq]->s3456[myrq[rq]->yp_count] = "";
            myrq[rq]->s3856[myrq[rq]->yp_count] = "";
            myrq[rq]->d16368[myrq[rq]->yp_count] = 0;
            myrq[rq]->d17168[myrq[rq]->yp_count] = 0;
            myrq[rq]->yp_count++;
        }
    }
}

/* Closes the gap that a deleted note leaves. */
void deal_zhu_shi_s_data()
{
    for (int i = 0; i < 100; i++) {
        if (zhu_shi_s[i].flag == 0) {
            zhu_shi_s[i].lines.clear();
            for (int j = i; j < 99; j++)
                zhu_shi_s[j] = zhu_shi_s[j + 1];
            return;
        }
    }
}

/* Variable `name` was renamed (or deleted: new_name ""): the curves follow, and with in_rq 1 the
 * reagent amounts tied to it. */
void after_bl(const QString& name, const QString& new_name, int in_rq)
{
    for (int i = 0; i < 10; i++) {
        if (fun_graph[i].type == 0)
            break;
        for (int j = 0; j < 5; j++) {
            if (fun_graph[i].x_name[j] == name) {
                fun_graph[i].x_name[j] = new_name;
                if (fun_graph[i].x_name[j] == "")
                    fun_graph[i].x_name[j] = QObject::tr("\xca\xfd\xd6\xb5""0");   /* 数值0 */
            }
            if (fun_graph[i].y_name[j] == name) {
                fun_graph[i].y_name[j] = new_name;
                if (fun_graph[i].y_name[j] == "")
                    fun_graph[i].y_name[j] = QObject::tr("\xca\xfd\xd6\xb5""0");
            }
        }
    }
    if (in_rq == 1) {
        for (int i = 0; i < myrq_count; i++) {
            for (int j = 0; j < myrq[i]->yp_count; j++) {
                if (myrq[i]->s3456[j] == name)
                    myrq[i]->s3456[j] = new_name;
                if (myrq[i]->s3856[j] == name)
                    myrq[i]->s3856[j] = new_name;
            }
        }
    }
}

/* The programs have run: takes the amounts back from the variables tied to them (s3856: mol,
 * s3456: gram). Negative amounts become 0. A reagent that is not in the table ends the loop over
 * this container. */
void write_bl_back()
{
    for (int i = 0; i < myrq_count; i++) {
        for (int j = 0; j < myrq[i]->yp_count; j++) {
            if (myrq[i]->s3856[j] != "") {
                myrq[i]->d2256[j] = myallbl.b[myallbl.nametoindex(myrq[i]->s3856[j])].value.toDouble();
                if (myrq[i]->d2256[j] < 0)
                    myrq[i]->d2256[j] = 0;
            }
            if (myrq[i]->s3456[j] != "") {
                int n = allyp_name_to_index(myrq[i]->yp_name[j], true);
                if (n == -1)
                    return;
                myrq[i]->d2256[j] = myallbl.b[myallbl.nametoindex(myrq[i]->s3456[j])].value.toDouble()
                                    / all_yp[n]->fenziliang;
                if (myrq[i]->d2256[j] < 0)
                    myrq[i]->d2256[j] = 0;
            }
        }
    }
    jisuan_zhiliang_tiji_in_myrq();
}

/* Sets the variables tied to the time and to reagent amounts. */
void read_bl()
{
    myallbl.b[0].value = QString::number(TTT);
    for (int i = 0; i < myrq_count; i++) {
        for (int j = 0; j < myrq[i]->yp_count; j++) {
            if (myrq[i]->s3856[j] != "") {
                double d = myrq[i]->d2256[j];
                myallbl.b[myallbl.nametoindex(myrq[i]->s3856[j])].value = QString::number(d);
                myallbl.b[myallbl.nametoindex(myrq[i]->s3856[j])].s64 = QString::number(d);
            }
            if (myrq[i]->s3456[j] != "") {
                double d = myrq[i]->d656[j];
                myallbl.b[myallbl.nametoindex(myrq[i]->s3456[j])].value = QString::number(d);
                myallbl.b[myallbl.nametoindex(myrq[i]->s3456[j])].s64 = QString::number(d);
            }
        }
    }
}

/* Follows the chain of tubes from end dk (1 or 2) of tube dg, where `name` hangs, to its last
 * tube. Returns the container there, 空 for an open end, 导管封闭 for a closed loop. */
QString find_dg_end(int dg, int dk, const QString& name)
{
    QString s;
    mydg[dg]->visited = 1;
    tmp_end_dg_no = dg;
    s = name;
    if (dk == 1) {
        if (mydg[dg]->key1 > 100 && mydg[dg]->key1 < 300) {
            tmp_end_dg_name = mydg[dg]->name;
            tmp_end_dg_dk = 1;
            return mydg[dg]->link1;
        }
        if (mydg[dg]->key1 == 0)
            return QObject::tr("\xbf\xd5");          /* 空 */
        if (mydg[mydg_name_to_index(s)]->visited == 1)
            return QObject::tr("\xb5\xbc\xb9\xdc\xb7\xe2\xb1\xd5");   /* 导管封闭 */
        if (mydg[dg]->key1 == 1001)
            s = find_dg_end(mydg_name_to_index(s), 2, mydg[mydg_name_to_index(s)]->link2);
        if (mydg[dg]->key1 == 1002)
            s = find_dg_end(mydg_name_to_index(s), 1, mydg[mydg_name_to_index(s)]->link1);
    } else if (dk == 2) {
        if (mydg[dg]->key2 > 100 && mydg[dg]->key2 < 300) {
            tmp_end_dg_name = mydg[dg]->name;
            tmp_end_dg_dk = 2;
            return s;
        }
        if (mydg[dg]->key2 == 0)
            return QObject::tr("\xbf\xd5");
        if (mydg[mydg_name_to_index(s)]->visited == 1)
            return QObject::tr("\xb5\xbc\xb9\xdc\xb7\xe2\xb1\xd5");
        if (mydg[dg]->key2 == 1001)
            s = find_dg_end(mydg_name_to_index(s), 2, mydg[mydg_name_to_index(s)]->link2);
        if (mydg[dg]->key2 == 1002)
            s = find_dg_end(mydg_name_to_index(s), 1, mydg[mydg_name_to_index(s)]->link1);
    }
    return s;
}

/* Adds reagent s to container rq with the amount 0. Returns its index in all_yp, or -1. */
static inline int add_yp(int rq, const QString& s)
{
    if (myrq[rq]->yp_count >= 100)
        return -1;
    myrq[rq]->yp_name[myrq[rq]->yp_count] = s;
    int n = allyp_name_to_index(s, true);
    if (n < 0)
        return -1;
    myrq[rq]->yp[myrq[rq]->yp_count] = all_yp[n];
    myrq[rq]->d656[myrq[rq]->yp_count] = 0;
    myrq[rq]->d2256[myrq[rq]->yp_count] = 0;
    myrq[rq]->d1456[myrq[rq]->yp_count] = 0;
    myrq[rq]->s3456[myrq[rq]->yp_count] = "";
    myrq[rq]->s3856[myrq[rq]->yp_count] = "";
    myrq[rq]->d16368[myrq[rq]->yp_count] = 0;
    myrq[rq]->d17168[myrq[rq]->yp_count] = 0;
    myrq[rq]->yp_count++;
    return n;
}

static inline void move_yp(int rq, const QString& from, const QString& to, double mol)
{
    myrq[rq]->d2256[ypname_to_index_in_myrq(rq, from)] -= mol;
    myrq[rq]->d2256[ypname_to_index_in_myrq(rq, to)] += mol;
}

/* Reagent from dissolves into to (entry n of all_yp) until max grams are in the water, at most
 * step_t * 0.1 mol per step. */
static inline void rongjie_yp(int rq, const QString& from, const QString& to, int n, double max)
{
    if (myrq[rq]->d2256[ypname_to_index_in_myrq(rq, to)] * all_yp[n]->fenziliang < max) {
        double mol = (max - myrq[rq]->d2256[ypname_to_index_in_myrq(rq, to)] * all_yp[n]->fenziliang)
                     / all_yp[n]->fenziliang;
        if (myrq[rq]->d2256[ypname_to_index_in_myrq(rq, from)] < mol)
            mol = myrq[rq]->d2256[ypname_to_index_in_myrq(rq, from)];
        double step = mol;
        if (step_t * 0.1 < mol)
            step = step_t * 0.1;
        move_yp(rq, from, to, step);
    }
}

/* Dissolving: moves reagents between their solid (or gas) and dissolved form until the water in
 * container rq holds rongjiedu grams per 100 g. What is over the limit falls out at once. */
void run_rongjie(int rq)
{
    QString yp;
    QString s;
    double water;
    if (ypname_to_index_in_myrq(rq, QObject::tr("H2O(\xd2\xba\xcc\xe5)")) != -1) {   /* H2O(液体) */
        int n = allyp_name_to_index(QObject::tr("H2O(\xd2\xba\xcc\xe5)"), false);
        if (n == -1)
            return;
        water = myrq[rq]->d2256[ypname_to_index_in_myrq(rq, QObject::tr("H2O(\xd2\xba\xcc\xe5)"))] * all_yp[n]->fenziliang;
    } else {
        water = 0;
    }
    for (int i = 0; i < myrq[rq]->yp_count; i++) {
        yp = myrq[rq]->yp_name[i];
        int n = allyp_name_to_index(yp, false);
        if (n == -1)
            break;
        double max = water * all_yp[n]->rongjiedu / 100;
        if (vlc_yp_biao_shi(yp) == QObject::tr("(\xc8\xdc\xbd\xe2)")) {              /* (溶解) */
            if (max < myrq[rq]->d2256[ypname_to_index_in_myrq(rq, yp)] * all_yp[n]->fenziliang) {
                double mol = (myrq[rq]->d2256[ypname_to_index_in_myrq(rq, yp)] * all_yp[n]->fenziliang - max) / all_yp[n]->fenziliang;
                s = yp_chem_sign(yp);
                s = s + QObject::tr("(\xb9\xcc\xcc\xe5)");                              /* (固体) */
                if (ypname_to_index_in_myrq(rq, s) != -1) {
                    move_yp(rq, yp, s, mol);
                } else if (allyp_name_to_index(s, false) != -1) {
                    if (add_yp(rq, s) >= 0)
                        move_yp(rq, yp, s, mol);
                } else {
                    s = yp_chem_sign(yp);
                    s = s + QObject::tr("(\xc6\xf8\xcc\xe5)");                          /* (气体) */
                    if (ypname_to_index_in_myrq(rq, s) != -1) {
                        move_yp(rq, yp, s, mol);
                    } else if (allyp_name_to_index(s, false) != -1) {
                        if (add_yp(rq, s) >= 0)
                            move_yp(rq, yp, s, mol);
                    }
                }
            }
        } else if (vlc_yp_biao_shi(yp) == QObject::tr("(\xb9\xcc\xcc\xe5)")
                   || vlc_yp_biao_shi(yp) == QObject::tr("(\xc6\xf8\xcc\xe5)")) {
            s = yp_chem_sign(yp);
            s = s + QObject::tr("(\xc8\xdc\xbd\xe2)");
            int k = allyp_name_to_index(s, false);
            if (ypname_to_index_in_myrq(rq, s) != -1) {
                rongjie_yp(rq, yp, s, k, max);
            } else if (k != -1) {
                k = add_yp(rq, s);
                if (k >= 0)
                    rongjie_yp(rq, yp, s, k, max);
            }
        }
    }
}

/* The same as add_yp_by_all_fcs for the equations every container has. */
void add_yp_by_fcs()
{
    QString s;
    for (int k = 0; k < myrq_count; k++) {
        for (int m = 0; m < myrq[k]->fcs_count; m++) {
            for (int i = 0; i < myrq[k]->fcs[m].source_count; i++) {
                s = myrq[k]->fcs[m].a_source[i];
                int j;
                for (j = 0; j < myrq[k]->yp_count; j++)
                    if (s == myrq[k]->yp_name[j])
                        break;
                if (myrq[k]->yp_count == j) {
                    int n = allyp_name_to_index(s, false);
                    if (n >= 0) {
                        myrq[k]->yp[myrq[k]->yp_count] = all_yp[n];
                        myrq[k]->yp_name[myrq[k]->yp_count] = s;
                        myrq[k]->d656[myrq[k]->yp_count] = 0;
                        myrq[k]->d2256[myrq[k]->yp_count] = 0;
                        myrq[k]->d1456[myrq[k]->yp_count] = 0;
                        myrq[k]->s3456[myrq[k]->yp_count] = "";
                        myrq[k]->s3856[myrq[k]->yp_count] = "";
                        myrq[k]->d16368[myrq[k]->yp_count] = 0;
                        myrq[k]->d17168[myrq[k]->yp_count] = 0;
                        myrq[k]->yp_count++;
                    }
                }
            }
            for (int i = 0; i < myrq[k]->fcs[m].target_count; i++) {
                s = myrq[k]->fcs[m].a_target[i];
                int j;
                for (j = 0; j < myrq[k]->yp_count; j++)
                    if (s == myrq[k]->yp_name[j])
                        break;
                if (myrq[k]->yp_count == j) {
                    int n = allyp_name_to_index(s, false);
                    if (n >= 0) {
                        myrq[k]->yp[myrq[k]->yp_count] = all_yp[n];
                        myrq[k]->yp_name[myrq[k]->yp_count] = s;
                        myrq[k]->d656[myrq[k]->yp_count] = 0;
                        myrq[k]->d2256[myrq[k]->yp_count] = 0;
                        myrq[k]->d1456[myrq[k]->yp_count] = 0;
                        myrq[k]->s3456[myrq[k]->yp_count] = "";
                        myrq[k]->s3856[myrq[k]->yp_count] = "";
                        myrq[k]->d16368[myrq[k]->yp_count] = 0;
                        myrq[k]->d17168[myrq[k]->yp_count] = 0;
                        myrq[k]->yp_count++;
                    }
                }
            }
        }
    }
}
