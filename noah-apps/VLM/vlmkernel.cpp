/* vlmkernel.cpp -- VLM's simulation kernel and model globals (vendor
 * unit @0x633950..0x6551c0: the force and collision code, the deal_*
 * table builders, kernel(), deal_new_all(), the static initialiser
 * @0x650b7c and the record constructors GU_DING_DIAN..OPERATE, which
 * gcc emitted as weak functions at the end).
 *
 * The globals are defined in the vendor's address order (= definition
 * order; the static initialiser constructs them in this order).
 * Initialised ones are in .data 0x6da580..0x6da644, the rest in .bss
 * 0x72aaa0..0x84dc64. The unit includes <iostream>: its initialiser
 * first constructs the ios_base::Init object, which sits after myallcx
 * (0x84dc64).
 *
 * Known layout difference: the vendor's .bss has 4-byte holes before
 * jian_qie (0x72aac0) and PHY_NO (0x72aac8) that nothing references;
 * here those are packed. */

#include <iostream>
#include <qstring.h>
#include <qstringlist.h>
#include "vlmkernel.h"
#include "vlmath.h"
#include <stdlib.h>          /* srand */
#include <time.h>
#include <math.h>

double LITTLE_RAD = 1e-08;               /* 0x6da580 */
double LITTLE_D = 1e-20;                 /* 0x6da588 */
int text_out_bit = 3;                    /* 0x6da590 */
double d_xiuzheng_sh = 1.00000000001;    /* 0x6da598 */
double G_N = 6.672e-11;                  /* 0x6da5a0 */
double E_K = 9000000000.0;               /* 0x6da5a8 */
double CEEC = 1.0;                       /* 0x6da5b0 */
double PHY_GG = 10.0;                    /* 0x6da5b8 */
double PHY_C = 300000000.0;              /* 0x6da5c0 */
int CENTRX = 200;                        /* 0x6da5c8 */
int CENTRY = 150;                        /* 0x6da5cc */
double ENLARGE = 100.0;                  /* 0x6da5d0 */
double vector_v_bili = 10.0;             /* 0x6da5d8 */
double vector_a_bili = 10.0;             /* 0x6da5e0 */
double vector_f_bili = 10.0;             /* 0x6da5e8 */
int vector_v_color = 0xffffff;           /* 0x6da5f0 */
int vector_a_color = 0xff0000;           /* 0x6da5f4 */
int vectot_f0_color = 0xffff00;          /* 0x6da5f8 */
int vectot_fh_color = 0xffff00;          /* 0x6da5fc */
int vectot_g_color = 0xffff00;           /* 0x6da600 */
int vectot_kulun_color = 0xffff00;       /* 0x6da604 */
int vectot_wanyouyinli_color = 0xffff00; /* 0x6da608 */
int vectot_luolunzi_color = 0xffff00;    /* 0x6da60c */
int vectot_zunili_color = 0xffff00;      /* 0x6da610 */
int vectot_tanli_color = 0xffff00;       /* 0x6da614 */
int vectot_zhichili_color = 0xffff00;    /* 0x6da618 */
int vectot_mocali_color = 0xffff00;      /* 0x6da61c */
int vectot_layali_color = 0xffff00;      /* 0x6da620 */
double PHY_S = 0.0005;                   /* 0x6da628 */
char draw_line = 1;                      /* 0x6da630 */
char draw_sub_line = 1;                  /* 0x6da631 */
int draw_line_color = 0xffffff;          /* 0x6da634 */
int draw_width = 1;                      /* 0x6da638 */
int pass_p = 100;                        /* 0x6da63c */
int DATA_OUT = -1;                       /* 0x6da640 */
QString str_show_message = "";                /* 0x72aaa0 */
QString bmp_file_name;                   /* 0x72aaa4 */
QString start_path;                      /* 0x72aaa8 */
char creating_key;                       /* 0x72aaac */
char start_key;                          /* 0x72aaad */
char bmp_have;                           /* 0x72aaae */
int creat_key;                           /* 0x72aab0 */
int adjust_key;                          /* 0x72aab4 */
int protect_key;                         /* 0x72aab8 */
int jian_qie;                            /* 0x72aac0 */
int PHY_NO;                              /* 0x72aac8 */
int temp_NO;                             /* 0x72aacc */
double PHY_t;                            /* 0x72aad0 */
double S_movin;                          /* 0x72aad8 */
double stop_t;                           /* 0x72aae0 */
double STOP_T;                           /* 0x72aae8 */
char draw_xi_sub_line;                   /* 0x72aaf0 */
unsigned int gndcolor;                   /* 0x72aaf4 */
int ding_zi_no;                          /* 0x72aaf8 */
DING_ZI ding_zi[20];                     /* 0x72ab00 */
int hua_lun_no;                          /* 0x72ad80 */
HUA_LUN hua_lun[20];                     /* 0x72ad88 */
SUB_STRUCT* sub_struct[1000];            /* 0x72b0a8 */
int sub_struct_count;                    /* 0x72c048 */
int deng_shi_mian[6];                    /* 0x72c04c */
int dian_li_xian[6];                     /* 0x72c064 */
DU_LIANG du_liang[100];                  /* 0x72c080 */
DU_LIANG tmp_du_liang[100];              /* 0x72e2e0 */
ZHU_SHI_S zhu_shi_s[100];                /* 0x730540 */
int zhu_shi_s_no;                        /* 0x731b20 */
int obj_type;                            /* 0x731b24 */
int s_obj_no;                            /* 0x731b28 */
int now_gif_frame[50];                   /* 0x731b2c */
int now_gif_clock[50];                   /* 0x731bf4 */
S_OBJ s_obj[50];                         /* 0x731cc0 */
S_OBJ_FORCE s_obj_force[50];              /* 0x737c10 */
int v_stopped;                           /* 0x750f30 */
GU_DING_DIAN gu_ding_dian[100];          /* 0x750f38 */
double gu_ding_dian_n_p[100];            /* 0x753af8 */
int gu_ding_dian_no;                     /* 0x753e18 */
char graph_obj[50];                      /* 0x753e1c */
GRAPH_SET graph_set;                     /* 0x753e50 */
FUN_GRAPH fun_graph[10];                 /* 0x753e98 */
ZHU_SHI zhu_shi[100];                    /* 0x754b68 */
int zhu_shi_no;                          /* 0x756148 */
ZZ_ROW ZZ[20];                           /* 0x756150 */
QString ZZ_name[20];                     /* 0x7565b0 */
int zz_no;                               /* 0x756600 */
MMM_ROW MMM[20];                         /* 0x756608 */
QString MMM_name[20];                    /* 0x7567e8 */
int MMM_no;                              /* 0x756838 */
EE_ROW EE[20];                           /* 0x756840 */
QString EE_name[20];                     /* 0x756a20 */
int ee_no;                               /* 0x756a70 */
EA_ROW EA[20];                           /* 0x756a78 */
QString EA_name[20];                     /* 0x756e38 */
int ea_no;                               /* 0x756e88 */
BA_ROW BA[20];                           /* 0x756e90 */
QString BA_name[20];                     /* 0x757250 */
int ba_no;                               /* 0x7572a0 */
TH_ROW TH[20];                           /* 0x7572a8 */
QString TH_name[20];                     /* 0x757668 */
int th_no;                               /* 0x7576b8 */
E_TH_ROW E_TH[20];                       /* 0x7576c0 */
QString E_TH_name[20];                   /* 0x7579e0 */
int e_th_no;                             /* 0x757a30 */
TB_ROW TB[20];                           /* 0x757a38 */
QString TB_name[20];                     /* 0x758118 */
int tb_no;                               /* 0x758168 */
CT_ROW CT[20];                           /* 0x758170 */
QString CT_name[20];                     /* 0x7585d0 */
int ct_no;                               /* 0x758620 */
SH_ROW SH[20];                           /* 0x758628 */
QString SH_name[20];                     /* 0x7589e8 */
int sh_no;                               /* 0x758a38 */
SH_DING sh_ding[20];                     /* 0x758a40 */
E_SH_ROW E_SH[20];                       /* 0x761be0 */
QString E_SH_name[20];                   /* 0x761f00 */
int e_sh_no;                             /* 0x761f50 */
E_SH_HUA_LUN e_sh_hua_lun[20];           /* 0x761f58 */
GAN_ROW GAN[20];                         /* 0x7628b8 */
QString GAN_name[20];                    /* 0x762c78 */
int gan_no;                              /* 0x762cc8 */
E_GAN_ROW E_GAN[20];                     /* 0x762cd0 */
QString E_GAN_name[20];                  /* 0x762ff0 */
int e_gan_no;                            /* 0x763040 */
char FORCE_Z;                            /* 0x763044 */
char EARTH_G;                            /* 0x763045 */
char EACH_NEWTON;                        /* 0x763046 */
char F_E;                                /* 0x763047 */
char F_EA;                               /* 0x763048 */
char F_NEWTON;                           /* 0x763049 */
char EACH_E;                             /* 0x76304a */
char F_BA;                               /* 0x76304b */
char F_TH;                               /* 0x76304c */
char EACH_TH;                            /* 0x76304d */
char F_SH;                               /* 0x76304e */
char EACH_SH;                            /* 0x76304f */
char F_GAN;                              /* 0x763050 */
char EACH_GAN;                           /* 0x763051 */
char RELATIVITY;                         /* 0x763052 */
char TB_FUN;                             /* 0x763053 */
char CT_FUN;                             /* 0x763054 */
char BUMP;                               /* 0x763055 */
PROTECT protect;                         /* 0x763058 */
OPERATE operate;                         /* 0x770e38 */
double mukuai_ya[50];                    /* 0x771508 */
double mukuai_moca[50];                  /* 0x771698 */
double mukuai_xiemian_fy[50];            /* 0x771828 */
int have_each_sh;                        /* 0x7719b8 */
int use_tb;                              /* 0x7719bc */
int use_ct;                              /* 0x7719c0 */
int ct_have_ddd;                         /* 0x7719c4 */
int tb_have;                             /* 0x7719c8 */
int tb_adj_n;                            /* 0x7719cc */
double ct_ddd;                           /* 0x7719d0 */
int ct_adj_n;                            /* 0x7719d8 */
allbl myallbl;                           /* 0x7719dc */
allcx myallcx;                           /* 0x817a20 */

/* ---- the kernel functions, in the vendor's order (@0x633950..) ----
 * Record fields used here (S_OBJ): d152/d160 position, d168/d176
 * velocity, d184/d192 acceleration, d200/d208 force, d216 mass (d264 the
 * rest mass), d224 charge, d288 radius, d296/d304 the position at the
 * step's start, d312/d320 the velocity at the step's start, i116 the
 * object takes part, d128 the restitution, d24 the friction factor. */

/* x squared; the exponent is unused. */
double pow2(double x, double)
{
    return x * x;
}

double pow3(double x, double)
{
    return x * x * x;
}

/* The centroid of the triangle (x1,y1) (x2,y2) (x3,y3). */
int sjx_zhongxin_x(double x1, double y1, double x2, double y2, double x3, double y3,
                   double* x, double* y)
{
    double mx = (x1 + x2) * 0.5;
    double my = (y1 + y2) * 0.5;
    *x = mx + (x3 - mx) / 3.0;
    *y = my + (y3 - my) / 3.0;
    return 0;
}

/* Ground friction on board or slope n: the blocks on it press it down.
 * Returns -1 when the net vertical force lifts it. A body that would
 * reverse within the step stops (v_stopped). */
int f_moca_with_ground(int n)
{
    if (s_obj[n].i0 == 1 || s_obj[n].i0 == 2)
        return 0;
    double v = s_obj[n].d168;
    double fy = 0.0;
    for (int i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 2 && s_obj[i].i72 == n && s_obj[i].i80 != -1) {
            if (s_obj[n].i0 == 3)
                fy = fy + s_obj[i].d208;
            else if (s_obj[n].i0 == 4)
                break;
        }
    }
    if (fy + s_obj[n].d208 > 0.0) {
        if (s_obj[n].i0 == 3)
            return -1;
        else if (s_obj[n].i0 == 4)
            return -1;
    }
    double f = fabs((fy + s_obj[n].d208) * s_obj[n].d24);
    if (fabs(s_obj[n].d168) < LITTLE_D) {
        /* at rest: friction cancels the force, up to its size */
        if (s_obj[n].d200 > 0.0) {
            if (s_obj[n].d200 - f <= 0.0)
                s_obj[n].d200 = 0;
            else
                s_obj[n].d200 -= f;
        } else {
            if (s_obj[n].d200 + f >= 0.0)
                s_obj[n].d200 = 0;
            else
                s_obj[n].d200 = s_obj[n].d200 + f;
        }
        return 0;
    }
    if (s_obj[n].d168 > 0.0)
        s_obj[n].d200 = s_obj[n].d200 - f;
    else if (s_obj[n].d168 < 0.0)
        s_obj[n].d200 = s_obj[n].d200 + f;
    if (v * (v + S_movin * (s_obj[n].d200 / s_obj[n].d216)) < -LITTLE_D) {
        s_obj[n].d200 = 0;
        s_obj[n].d168 = 0;
        v_stopped = 1;
        return 0;
    }
    return 0;
}

double powx(double x, double y)
{
    return pow(x, y);
}

/* Balls a and b touch: when they approach, the velocity components
 * along the line of centres are exchanged as in an inelastic collision
 * (restitution (1-a.d128)(1-b.d128)); else b is pushed out of a. */
void bump(int a, int b)
{
    double dx = s_obj[b].d152 - s_obj[a].d152;
    double ny, nx;
    double dy = s_obj[b].d160 - s_obj[a].d160;
    double d = sqrt(pow2(dx, 2) + pow2(dy, 2));
    if (fabs(d) > LITTLE_D) {
        ny = dy / d;
        nx = dx / d;
    } else {
        nx = 0.0;
        ny = 0.0;
    }
    double va = s_obj[a].d176 * ny + s_obj[a].d168 * nx;
    double vb = nx * s_obj[b].d168 + ny * s_obj[b].d176;
    if (va < vb) {
        s_obj[b].d152 = s_obj[a].d152 + 1.001 * (nx * (s_obj[b].d288 + s_obj[a].d288));
        s_obj[b].d160 = s_obj[a].d160 + ny * (s_obj[b].d288 + s_obj[a].d288) * 1.001;
        return;
    }
    double e = fabs((1.0 - s_obj[a].d128) * (1.0 - s_obj[b].d128));
    double ta = nx * s_obj[a].d176 - s_obj[a].d168 * ny;
    double tb = nx * s_obj[b].d176 - ny * s_obj[b].d168;
    double ub = (s_obj[b].d216 * vb + va * s_obj[a].d216 - s_obj[a].d216 * (vb * e) + e * va * s_obj[a].d216)
                / (s_obj[b].d216 + s_obj[a].d216);
    s_obj[b].d176 = nx * tb + ub * ny;
    s_obj[b].d168 = nx * ub - ny * tb;
    double ua = e * (vb - va) + ub;
    s_obj[a].d168 = ua * nx - ta * ny;
    s_obj[a].d176 = ta * nx + ny * ua;
}

/* The relativistic mass of n at its speed. */
int Relativity(int n)
{
    double v = sqrt(pow2(s_obj[n].d168, 2) + pow2(s_obj[n].d176, 2));
    s_obj[n].d216 = s_obj[n].d264 / sqrt(1.0 - v * v / (PHY_C * PHY_C));
    return 0;
}

/* The Coulomb forces of the other charged objects on n. */
int each_E(int n)
{
    for (int i = 0; s_obj[i].i0 != 0; i++) {
        if (n == i || s_obj[i].i116 == 0)
            continue;
        double dx = s_obj[i].d296 - s_obj[n].d296;
        double dy = s_obj[i].d304 - s_obj[n].d304;
        double r2 = pow2(dx, 2) + pow2(dy, 2);
        double r = sqrt(r2);
        if (r < LITTLE_D)
            continue;
        double f = ((s_obj[n].d224 * E_K * s_obj[i].d224) / r2) / CEEC;
        s_obj[n].d200 = s_obj[n].d200 - f * (dx / r);
        s_obj[n].d208 = s_obj[n].d208 - f * (dy / r);
    }
    return 0;
}

/* The gravitational pull of the other objects on n. */
int each_Newton(int n)
{
    for (int i = 0; s_obj[i].i0 != 0; i++) {
        if (n == i || s_obj[i].i116 == 0)
            continue;
        double dx = s_obj[i].d152 - s_obj[n].d152;
        double dy = s_obj[i].d160 - s_obj[n].d160;
        double r = sqrt(pow2(dx, 2) + pow2(dy, 2));
        if (r < LITTLE_D)
            continue;
        double f = s_obj[n].d216 * G_N * s_obj[i].d216;
        double r2 = pow2(r, 2);
        s_obj[n].d200 = s_obj[n].d200 + (f / r2) * (dx / r);
        s_obj[n].d208 = s_obj[n].d208 + (f / r2) * (dy / r);
    }
    return 0;
}

/* Whether object n is an end of a rod (E_GAN) or of a taut rope (E_SH:
 * its length, through its pulleys, has reached 98% of the rope's). */
int about_obj_lian_sheng_gan(int n)
{
    int i, k;
    for (i = 0; i < 20; i++) {
        if ((int)E_GAN[i][3] == 0)
            break;
        if (n == (int)E_GAN[i][0])
            return 1;
        if (n == (int)E_GAN[i][1])
            return 1;
    }
    for (i = 0; i < 20; i++) {
        if ((int)E_SH[i][3] == 0)
            return 0;
        int a = (int)E_SH[i][0];
        if (a != n && n != (int)E_SH[i][1])
            continue;
        double len;
        if (e_sh_hua_lun[i].i80 == 0) {
            int b = (int)E_SH[i][1];
            len = sqrt(pow2(s_obj[a].d152 - s_obj[b].d152, 2)
                       + pow2(s_obj[a].d160 - s_obj[b].d160, 2));
        } else
            len = 0.0;
        if (e_sh_hua_lun[i].i80 > 0) {
            int p = e_sh_hua_lun[i].i0[0];
            a = (int)E_SH[i][0];
            len += sqrt(pow2(s_obj[a].d152 - hua_lun[p].d8, 2)
                        + pow2(s_obj[a].d160 - hua_lun[p].d16, 2));
            for (k = 0; k < e_sh_hua_lun[i].i80 - 1; k++) {
                int p0 = e_sh_hua_lun[i].i0[k];
                int p1 = e_sh_hua_lun[i].i0[k + 1];
                len += sqrt(pow2(hua_lun[p0].d8 - hua_lun[p1].d8, 2)
                            + pow2(hua_lun[p0].d16 - hua_lun[p1].d16, 2));
            }
            int b = (int)E_SH[i][1];
            p = e_sh_hua_lun[i].i0[e_sh_hua_lun[i].i80 - 1];
            len += sqrt(pow2(s_obj[b].d152 - hua_lun[p].d8, 2)
                        + pow2(s_obj[b].d160 - hua_lun[p].d16, 2));
        }
        if (E_SH[i][2] * 0.98 < len)
            return 1;
    }
    return 0;
}

/* Hanging rope n (anchor SH[n][0..1], object SH[n][5]) and the nails
 * (ding_zi): the rope starts at the anchor or at the last nail it is
 * wound on (sh_ding[n].i0[i400-1]). A nail the rope swept across since
 * jisuan_sheng_ding_c (the sign of the angle between rope and nail
 * changed) is wound on; the last nail is unwound when the rope swings
 * back across it. The 270 is compared with radians (vendor). */
int set_sheng_ding_enable(int n)
{
    int k, o;
    double len, py, px;

    if (sh_ding[n].i400 == 0) {
        px = SH[n][0];
        o = (int)SH[n][5];
        py = SH[n][1];
    } else {
        o = (int)SH[n][5];
        DING_ZI* d = &ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 1]];
        px = d->d8;
        py = d->d16;
    }
    len = sqrt(pow2(s_obj[o].d152 - px, 2) + pow2(s_obj[o].d160 - py, 2));
    for (k = 0; ding_zi[k].i0 != 0; k++) {
        double a1, a2;
        if (!(sh_ding[n].i400 == 0)) {
            int last = sh_ding[n].i0[sh_ding[n].i400 - 1];
            if (last == k)
                continue;
            o = (int)SH[n][5];
            a1 = xy_to_rad(s_obj[o].d152 - ding_zi[last].d8, s_obj[o].d160 - ding_zi[last].d16);
        } else {
            o = (int)SH[n][5];
            a1 = xy_to_rad(s_obj[o].d152 - SH[n][0], s_obj[o].d160 - SH[n][1]);
        }
        if (sh_ding[n].i400 == 0)
            a2 = xy_to_rad(ding_zi[k].d8 - SH[n][0], ding_zi[k].d16 - SH[n][1]);
        else {
            int last = sh_ding[n].i0[sh_ding[n].i400 - 1];
            a2 = xy_to_rad(ding_zi[k].d8 - ding_zi[last].d8, ding_zi[k].d16 - ding_zi[last].d16);
        }
        o = (int)SH[n][5];
        double dpd;
        double dod = sqrt(pow2(s_obj[o].d152 - ding_zi[k].d8, 2)
                          + pow2(s_obj[o].d160 - ding_zi[k].d16, 2));
        if (sh_ding[n].i400 == 0)
            dpd = sqrt(pow2(ding_zi[k].d8 - SH[n][0], 2) + pow2(ding_zi[k].d16 - SH[n][1], 2));
        else {
            int last = sh_ding[n].i0[sh_ding[n].i400 - 1];
            dpd = sqrt(pow2(ding_zi[k].d8 - ding_zi[last].d8, 2)
                       + pow2(ding_zi[k].d16 - ding_zi[last].d16, 2));
        }
        if (len > dod && len > dpd) {
            double da = a1 - a2;
            if ((0.0 > sh_ding[n].d576[k] * da || fabs(da - sh_ding[n].d576[k]) > 270.0)
                && (fabs(da) < 0.02 || fabs(da) > 6.263185) && sh_ding[n].i400 < 100) {
                int c = sh_ding[n].i400 + 1;
                sh_ding[n].i0[c - 1] = k;
                sh_ding[n].d1064[c - 1] = da;
                sh_ding[n].i400 = c;
                return 0;
            }
        }
    }
    if (sh_ding[n].i400 != 0) {
        for (k = 0; ding_zi[k].i0 != 0; k++) {
            int last = sh_ding[n].i0[sh_ding[n].i400 - 1];
            if (last != k)
                continue;
            double qx, qy;
            o = (int)SH[n][5];
            if (!(sh_ding[n].i400 == 1)) {
                int prev = sh_ding[n].i0[sh_ding[n].i400 - 2];
                qx = ding_zi[prev].d8;
                qy = ding_zi[prev].d16;
            } else {
                qx = SH[n][0];
                qy = SH[n][1];
            }
            double l2 = sqrt(pow2(s_obj[o].d152 - qx, 2) + pow2(s_obj[o].d160 - qy, 2));
            double dpd;
            o = (int)SH[n][5];
            double dod = sqrt(pow2(s_obj[o].d152 - ding_zi[last].d8, 2)
                              + pow2(s_obj[o].d160 - ding_zi[last].d16, 2));
            if (sh_ding[n].i400 == 1)
                dpd = sqrt(pow2(ding_zi[last].d8 - SH[n][0], 2)
                           + pow2(ding_zi[last].d16 - SH[n][1], 2));
            else {
                int prev = sh_ding[n].i0[sh_ding[n].i400 - 2];
                dpd = sqrt(pow2(ding_zi[last].d8 - ding_zi[prev].d8, 2)
                           + pow2(ding_zi[last].d16 - ding_zi[prev].d16, 2));
            }
            if (!(l2 > dod && l2 > dpd))
                continue;
            double a1, a2;
            o = (int)SH[n][5];
            if (sh_ding[n].i400 == 1)
                a1 = xy_to_rad(s_obj[o].d152 - SH[n][0], s_obj[o].d160 - SH[n][1]);
            else {
                int prev = sh_ding[n].i0[sh_ding[n].i400 - 2];
                a1 = xy_to_rad(s_obj[o].d152 - ding_zi[prev].d8,
                               s_obj[o].d160 - ding_zi[prev].d16);
            }
            if (sh_ding[n].i400 == 1)
                a2 = xy_to_rad(ding_zi[last].d8 - SH[n][0], ding_zi[last].d16 - SH[n][1]);
            else {
                int prev = sh_ding[n].i0[sh_ding[n].i400 - 2];
                a2 = xy_to_rad(ding_zi[last].d8 - ding_zi[prev].d8,
                               ding_zi[last].d16 - ding_zi[prev].d16);
            }
            double da = a1 - a2;
            if ((da * sh_ding[n].d904[last] < 0.0 || fabs(da - sh_ding[n].d904[last]) > 270.0)
                && (fabs(da) < 0.02 || fabs(da) > 6.263185)) {
                if (0.0 > da * sh_ding[n].d1064[sh_ding[n].i400 - 1]
                    || fabs(da - sh_ding[n].d1064[sh_ding[n].i400 - 1]) > 270.0) {
                    sh_ding[n].i400 -= 1;
                    return 0;
                }
            }
        }
    }
    return 0;
}

/* The reference angles of rope n for set_sheng_ding_enable: from its
 * start (anchor or last nail) to the object (d408) and to every nail
 * (d416[]), their differences (d576[]); the same from the start before
 * the last nail (d736, d744[], d904[]). mode 0 also unwinds it. */
int jisuan_sheng_ding_c(int n, int mode)
{
    int k, o;
    double px, py;

    if (mode == 0)
        sh_ding[n].i400 = 0;
    for (k = 0; k < 20; k++) {
        sh_ding[n].d416[k] = 0;
        sh_ding[n].d576[k] = 0;
        sh_ding[n].d744[k] = 0;
        sh_ding[n].d904[k] = 0;
    }
    if (mode == 0) {
        for (k = 0; k < 100; k++) {
            sh_ding[n].i0[k] = 0;
            sh_ding[n].d1064[k] = 0;
        }
    }
    if (sh_ding[n].i400 == 0) {
        o = (int)SH[n][5];
        py = SH[n][1];
        px = SH[n][0];
    } else {
        o = (int)SH[n][5];
        py = ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 1]].d16;
        px = ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 1]].d8;
    }
    sh_ding[n].d408 = xy_to_rad(s_obj[o].d152 - px, s_obj[o].d160 - py);
    for (k = 0; ding_zi[k].i0 != 0; k++) {
        if (sh_ding[n].i400 == 0)
            sh_ding[n].d416[k] = xy_to_rad(ding_zi[k].d8 - SH[n][0], ding_zi[k].d16 - SH[n][1]);
        else
            sh_ding[n].d416[k] = xy_to_rad(ding_zi[k].d8 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 1]].d8,
                                   ding_zi[k].d16 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 1]].d16);
        sh_ding[n].d576[k] = sh_ding[n].d408 - sh_ding[n].d416[k];
    }
    int c = sh_ding[n].i400;
    if (c != 0) {
        if (c == 1) {
            px = SH[n][0];
            o = (int)SH[n][5];
            py = s_obj[o].d160 - SH[n][1];
        } else {
            o = (int)SH[n][5];
            py = s_obj[o].d160 - ding_zi[sh_ding[n].i0[c - 2]].d16;
            px = ding_zi[sh_ding[n].i0[c - 2]].d8;
        }
        sh_ding[n].d736 = xy_to_rad(s_obj[o].d152 - px, py);
        for (k = 0; ding_zi[k].i0 != 0; k++) {
            if (sh_ding[n].i400 == 1)
                sh_ding[n].d744[k] = xy_to_rad(ding_zi[k].d8 - SH[n][0], ding_zi[k].d16 - SH[n][1]);
            else
                sh_ding[n].d744[k] = xy_to_rad(ding_zi[k].d8 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 2]].d8,
                                       ding_zi[k].d16 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 2]].d16);
            sh_ding[n].d904[k] = sh_ding[n].d736 - sh_ding[n].d744[k];
        }
    }
    return 0;
}

/* Block n stays on its board or slope s_obj[i72]. mode 0 (setting up):
 * the edit position (d232/d240; d96/d104 relative to the base) is
 * clamped onto the base's top or face and copied to the position and
 * pixels. mode 1 (running): only the height is recomputed from x
 * (steep slopes, >= 45 degrees: x from the height), unless the block
 * has left the base (i80 == -1). Angles in degrees: d56 for a slope
 * rising to the right (i76 0), d64 for one rising to the left. */
void deal_mukuai_positoin(int n, int mode)
{
    int k;
    S_OBJ* o = &s_obj[n];
    double r, x;
    S_OBJ* p;

    if (mode != 0) {
        if (mode != 1)
            return;
        if (o->i0 != 2)
            return;
        p = &s_obj[o->i72];
        if (p->i0 == 3) {
            if (o->i80 == -1)
                return;
            o->d160 = p->d16 * 0.5 + p->d160 + 0.5 * o->d16;
            return;
        }
        if (p->i0 != 4)
            return;
        if (o->i80 == -1)
            return;
        double y0 = p->d16 / -3.0 + p->d160;
        if (o->i76 != 0) {
            if (o->i76 != 1)
                return;
            double a = o->d64;
            if (!(a < 45.0)) {
                r = (a / 180.0) * 3.141592653589793;
                double b = (p->d8 + p->d8) / 3.0 + p->d152;
                o->d152 = b - (o->d16 * -0.5 / cos(r) + (o->d160 - y0)) / tan(r);
                return;
            }
            double b = (p->d8 + p->d8) / 3.0 + p->d152;
            r = (a / 180.0) * 3.141592653589793;
            o->d160 = (b - o->d152) * tan(r) + y0 + o->d16 * 0.5 / cos(r);
        } else {
            double a = o->d56;
            if (!(a < 45.0)) {
                r = (a / 180.0) * 3.141592653589793;
                double b = (p->d8 + p->d8) / -3.0 + p->d152;
                o->d152 = b + ((o->d160 - y0) + o->d16 * -0.5 / cos(r)) / tan(r);
                return;
            }
            double b = (p->d8 + p->d8) / -3.0 + p->d152;
            r = (a / 180.0) * 3.141592653589793;
            o->d160 = (o->d152 - b) * tan(r) + y0 + o->d16 * 0.5 / cos(r);
        }
        return;
    }

    if (o->i0 != 2)
        return;
    k = o->i72;
    p = &s_obj[k];
    if (p->i0 == 3) {
        o->d240 = 0.5 * p->d16 + p->d240 + o->d16 * 0.5;
        if (adjust_key == 1 && PHY_NO == k)
            o->d232 = p->d232 + o->d96;
        else
            s_obj[n].d96 = s_obj[n].d232 - s_obj[s_obj[n].i72].d232;
        x = s_obj[n].d232;
        k = s_obj[n].i72;
        if (x < s_obj[k].d232 + s_obj[k].d8 * -0.5) {
            x = s_obj[k].d232 + s_obj[n].d8 / 50.0 + s_obj[k].d8 * -0.5;
            s_obj[n].d232 = x;
        }
        if (s_obj[k].d232 + s_obj[k].d8 * 0.5 < x) {
            x = s_obj[k].d8 * 0.5 + (s_obj[k].d232 + s_obj[n].d8 / -50.0);
            s_obj[n].d232 = x;
        }
        double y = s_obj[n].d240;
        s_obj[n].d160 = y;
        s_obj[n].d152 = x;
        s_obj[n].i348 = (int)(CENTRX + x / ENLARGE + 0.5);
        s_obj[n].i352 = (int)(CENTRY - y / ENLARGE + 0.5);
        return;
    }
    if (p->i0 != 4)
        return;
    if (adjust_key == 1 && PHY_NO == k) {
        o->d232 = p->d232 + o->d96;
        o->d240 = p->d240 + o->d104;
    } else
        s_obj[n].d96 = s_obj[n].d232 - s_obj[k].d232;
    if (s_obj[n].i76 == 0) {
        double h = s_obj[n].d16;
        r = (s_obj[n].d56 / 180.0) * 3.141592653589793;
        k = s_obj[n].i72;
        x = s_obj[n].d232;
        double lim = (s_obj[k].d8 + s_obj[k].d8) / -3.0;
        double hh = h * 0.5;
        if (x + hh * sin(r) < s_obj[k].d232 + lim) {
            x = lim + (s_obj[k].d232 + (s_obj[n].d8 / 100.0 + sin(r) * (h * -0.5)));
            s_obj[n].d232 = x;
        }
        if (s_obj[k].d232 + s_obj[k].d8 / 3.0 < hh * sin(r) + x)
            s_obj[n].d232 = s_obj[k].d8 / 3.0
                            + (s_obj[k].d232
                               + (sin(r) * (h * -0.5) + s_obj[n].d8 / -100.0));
    } else if (s_obj[n].i76 == 1) {
        x = s_obj[n].d232;
        r = 3.141592653589793 * (s_obj[n].d64 / 180.0);
        double h = s_obj[n].d16;
        k = s_obj[n].i72;
        if (sin(r) * (h * -0.5) + x < s_obj[k].d232 + s_obj[k].d8 / -3.0) {
            x = s_obj[k].d8 / -3.0
                + (s_obj[k].d232 + (s_obj[n].d8 / 100.0 + sin(r) * (h * 0.5)));
            s_obj[n].d232 = x;
        }
        double lim = (s_obj[k].d8 + s_obj[k].d8) / 3.0;
        if (s_obj[k].d232 + lim < h * -0.5 * sin(r) + x)
            s_obj[n].d232 = lim + (s_obj[k].d232
                                   + (s_obj[n].d8 / -100.0 + sin(r) * (h * 0.5)));
    } else
        goto pixels;
    k = s_obj[n].i72;
    if (s_obj[n].i76 == 0) {
        double y0 = s_obj[k].d16 / -3.0 + s_obj[k].d240;
        double b = s_obj[k].d232 + (s_obj[k].d8 + s_obj[k].d8) / -3.0;
        r = (s_obj[n].d56 / 180.0) * 3.141592653589793;
        s_obj[n].d240 = (s_obj[n].d232 - b) * tan(r) + y0 + s_obj[n].d16 * 0.5 / cos(r);
    } else if (s_obj[n].i76 == 1) {
        r = (s_obj[n].d64 / 180.0) * 3.141592653589793;
        double y0 = s_obj[k].d16 / -3.0 + s_obj[k].d240;
        double b = (s_obj[k].d8 + s_obj[k].d8) / 3.0 + s_obj[k].d232;
        s_obj[n].d240 = y0 + (b - s_obj[n].d232) * tan(r) + s_obj[n].d16 * 0.5 / cos(r);
    }
pixels:
    {
        double y = s_obj[n].d240;
        x = s_obj[n].d232;
        s_obj[n].i348 = (int)(x / ENLARGE + CENTRX + 0.5);
        s_obj[n].d160 = y;
        s_obj[n].d152 = x;
        s_obj[n].d104 = y - s_obj[s_obj[n].i72].d240;
        s_obj[n].i352 = (int)(CENTRY - y / ENLARGE + 0.5);
    }
}

/* Block n's velocity on its base: on a board it cannot move down; on a
 * slope a velocity into the face is projected onto it (mode 0 from the
 * initial velocity d248/d256, mode 1 the current one). mode 1: a block
 * moving off the face leaves the slope (i80 = -1); on a left-rising
 * slope it is projected as well (vendor). */
void deal_mukuai_sudu(int n, int mode)
{
    S_OBJ* p;
    double r, u;

    if (mode == 0) {
        if (s_obj[n].i0 != 2)
            return;
        p = &s_obj[s_obj[n].i72];
        if (p->i0 == 3) {
            if (!(s_obj[n].d176 < 0.0))
                return;
            s_obj[n].d176 = 0;
        }
        if (p->i0 != 4)
            return;
        if (p->i76 == 0) {
            double a = p->d56;
            r = (a / 180.0) * 3.141592653589793;
            if (!((p->d168 - s_obj[n].d168) * sin(r) + s_obj[n].d176 * cos(r) > LITTLE_D)) {
                double pv = p->d248;
                r = (a * 3.141592653589793) / 180.0;
                double c = cos(r);
                u = c * (s_obj[n].d248 - pv);
                u += s_obj[n].d256 * sin(r);
                s_obj[n].d168 = pv + u * c;
                s_obj[n].d176 = sin(r) * u;
            }
        } else if (p->i76 == 1) {
            double a = p->d64;
            r = 3.141592653589793 * (a / 180.0);
            if (!((s_obj[n].d168 - p->d168) * sin(r) + cos(r) * s_obj[n].d176 > LITTLE_D)) {
                r = (3.141592653589793 * a) / -180.0 + 3.141592653589793;
                double pv = p->d248;
                double c = cos(r);
                u = c * (s_obj[n].d248 - pv);
                u += sin(r) * s_obj[n].d256;
                s_obj[n].d168 = pv + c * u;
                s_obj[n].d176 = sin(r) * u;
            }
        }
        return;
    }
    if (mode != 1 || s_obj[n].i0 != 2)
        return;
    p = &s_obj[s_obj[n].i72];
    if (p->i0 == 3) {
        if (s_obj[n].i80 != -1 && s_obj[n].d176 < 0.0)
            s_obj[n].d176 = 0;
        return;
    }
    if (p->i0 != 4 || s_obj[n].i80 == -1)
        return;
    if (p->i76 == 0) {
        double v = s_obj[n].d168;
        double a = p->d56;
        r = (a / 180.0) * 3.141592653589793;
        double pv = p->d168;
        double vy = s_obj[n].d176;
        if (cos(r) * vy + sin(r) * (pv - v) > LITTLE_D) {
            s_obj[n].i80 = -1;
            return;
        }
        r = (3.141592653589793 * a) / 180.0;
        double c = cos(r);
        u = (v - pv) * c;
        u += vy * sin(r);
        s_obj[n].d168 = pv + c * u;
        s_obj[n].d176 = u * sin(r);
    } else if (p->i76 == 1) {
        double v = s_obj[n].d168;
        double pv = p->d168;
        double dv = v - pv;
        double a = p->d64;
        double vy = s_obj[n].d176;
        r = (a / 180.0) * 3.141592653589793;
        if (dv * sin(r) + vy * cos(r) > LITTLE_D) {
            r = (a * 3.141592653589793) / -180.0 + 3.141592653589793;
            double c = cos(r);
            u = c * dv + vy * sin(r);
            s_obj[n].d168 = pv + c * u;
            s_obj[n].d176 = u * sin(r);
            s_obj[n].i80 = -1;
        } else {
            r = (3.141592653589793 * a) / -180.0 + 3.141592653589793;
            double c = cos(r);
            u = vy * sin(r) + dv * c;
            s_obj[n].d168 = pv + c * u;
            s_obj[n].d176 = u * sin(r);
        }
    }
}

/* Friction of ball n on the track it touches (TB[tb_adj_n], found by
 * tb_get_no: a*x + b*y + c = 0, angle [4], ends [5..8], kinetic and
 * static friction [9], [10]); the normal and friction forces are noted
 * in s_obj_force[n] for the vectors. A ball that would reverse within
 * the step stops (v_stopped), unless it hangs on a rod or rope. */
int tb_moca_f(int n)
{
    double fx = s_obj[n].d200;
    double fy = s_obj[n].d208;
    double vx = s_obj[n].d168;
    double vy = s_obj[n].d176;
    double f, mu, fs;

    if (tb_have != 1)
        return 0;
    int k = tb_adj_n;
    double a = TB[k][4];
    S_OBJ_FORCE* F;
    if (fabs(a) < LITTLE_RAD || fabs(a - 3.141592653589793) < LITTLE_RAD) {
        /* horizontal */
        if (s_obj[n].d160 + s_obj[n].d288 * -0.99 > TB[k][6] && s_obj[n].d176 > 0.0)
            return 0;
        if (s_obj[n].d160 + s_obj[n].d288 * 0.99 < TB[k][6] && s_obj[n].d176 < 0.0)
            return 0;
        F = &s_obj_force[n];
        mu = TB[k][9];
        f = fabs(s_obj[n].d208 * mu);
        if (s_obj[n].d168 > 0.0)
            F->d1968 = -f;
        else if (s_obj[n].d168 < 0.0)
            F->d1968 = f;
        F->d848[k] = -fy;
        F->d8 = F->d8 - fy;
        F->d1976 = 0;
        F->d1984 = 0;
        F->i1992 = 1;
        if (fabs(vx) < LITTLE_D) {
            fs = fabs(fy * TB[k][10]);
            F->i1992 = 2;
            if (f < fs)
                f = fs;
            if (fx > 0.0) {
                f = fx - f;
                if (f <= 0.0) {
                    s_obj[n].d200 = 0;
                    return 0;
                }
            } else {
                f += fx;
                if (f >= 0.0) {
                    s_obj[n].d200 = 0;
                    return 0;
                }
            }
            s_obj[n].d200 = f;
            return 0;
        }
        if (vx > 0.0)
            s_obj[n].d200 = fx - f;
        else if (vx < 0.0)
            s_obj[n].d200 = fx + f;
        if ((vx + S_movin * (s_obj[n].d200 / s_obj[n].d216)) * vx < -LITTLE_D && mu > LITTLE_D) {
            if (about_obj_lian_sheng_gan(n) == 0) {
                v_stopped = 1;
                s_obj[n].d168 = 0;
                F->i1992 = 2;
                s_obj[n].d200 = 0;
            }
        }
        use_tb = 1;
        return 0;
    }
    if (fabs(fabs(a) - 1.5707963267948966) < LITTLE_RAD
        || fabs(fabs(a) - 4.71238898038469) < LITTLE_RAD) {
        /* vertical */
        if (TB[k][5] < s_obj[n].d152 + s_obj[n].d288 * -0.99 && s_obj[n].d168 > 0.0)
            return 0;
        if (s_obj[n].d152 + s_obj[n].d288 * 0.99 < TB[k][5] && s_obj[n].d168 < 0.0)
            return 0;
        mu = TB[k][9];
        F = &s_obj_force[n];
        f = fabs(s_obj[n].d200 * mu);
        if (s_obj[n].d176 > 0.0)
            F->d1976 = -f;
        else if (s_obj[n].d176 < 0.0)
            F->d1976 = f;
        F->d688[k] = -fx;
        F->d1984 = 1.5707963267948966;
        F->d0 = F->d0 - fx;
        F->d1968 = 0;
        F->i1992 = 1;
        if (fabs(vy) < LITTLE_D) {
            fs = fabs(fx * TB[k][10]);
            F->i1992 = 2;
            if (fs > f)
                f = fs;
            if (fy > 0.0) {
                f = fy - f;
                if (f <= 0.0) {
                    s_obj[n].d208 = 0;
                    return 0;
                }
            } else {
                f = f + fy;
                if (f >= 0.0) {
                    s_obj[n].d208 = 0;
                    return 0;
                }
            }
            s_obj[n].d208 = f;
            return 0;
        }
        if (vy > 0.0)
            s_obj[n].d208 = fy - f;
        else if (vy < 0.0)
            s_obj[n].d208 = fy + f;
        if (vy * ((s_obj[n].d208 / s_obj[n].d216) * S_movin + vy) < -LITTLE_D && mu > LITTLE_D) {
            if (about_obj_lian_sheng_gan(n) == 0) {
                v_stopped = 1;
                s_obj[n].d176 = 0;
                F->i1992 = 2;
                s_obj[n].d208 = 0;
            }
        }
        use_tb = 1;
        return 0;
    }
    /* sloping */
    double s = sin(a);
    mu = TB[k][9];
    double c = cos(a);
    double N = fy * c - fx * s;
    F = &s_obj_force[n];
    double fr = fabs(N * mu);
    F->d848[k] = c * -N;
    F->d0 = F->d0 + s * N;
    F->d8 += c * -N;
    F->d688[k] = s * N;
    double vt = vx * c + vy * s;
    double ft = fx * c + fy * s;
    fs = TB[k][10];
    double frx = fabs(c * fr);
    double fry = fabs(s * fr);
    if (vx > LITTLE_D)
        F->d1968 = -frx;
    else if (vx < -LITTLE_D)
        F->d1968 = frx;
    if (vy > LITTLE_D)
        F->d1976 = -fry;
    else if (vy < -LITTLE_D)
        F->d1976 = fry;
    F->d1984 = a;
    F->i1992 = 1;
    if (!(fabs(vt) < LITTLE_D)) {
        if (vx > 0.0)
            s_obj[n].d200 = fx - frx;
        else if (vx < 0.0)
            s_obj[n].d200 = fx + frx;
        if (s_obj[n].d176 > 0.0)
            s_obj[n].d208 = s_obj[n].d208 - fry;
        else if (s_obj[n].d176 < 0.0)
            s_obj[n].d208 = fry + s_obj[n].d208;
        if (vt * (vt + ((c * s_obj[n].d200 + s * s_obj[n].d208) / s_obj[n].d216) * S_movin) < -LITTLE_D
            && mu > LITTLE_D) {
            if (about_obj_lian_sheng_gan(n) == 0) {
                v_stopped = 1;
                F->i1992 = 2;
                s_obj[n].d200 = fx - c * ft;
                s_obj[n].d208 = fy - s * ft;
                s_obj[n].d176 = 0;
                s_obj[n].d168 = 0;
            }
        }
        use_tb = 1;
        return 0;
    }
    F->i1992 = 2;
    if (fabs(N * fs) > fr)
        fr = fabs(N * fs);
    if (ft > 0.0) {
        fr = ft - fr;
        if (fr <= 0.0)
            fr = 0.0;
    } else {
        fr = ft + fr;
        if (fr >= 0.0)
            fr = 0.0;
    }
    s_obj[n].d208 = fy - (ft - fr) * s;
    s_obj[n].d200 = fx - c * (ft - fr);
    return 0;
}

/* Friction between a block and its base, seen from either side.
 * n a slope: the reaction of its blocks (mukuai_ya normal, mukuai_moca
 * friction; a block stuck to it, i80 1, adds its mass and force).
 * n a board: the friction of its sliding blocks (coefficient d32) and
 * the stuck blocks' mass and force. n a block: whether it is still on
 * its base (else i80 = -1, returns -1), the normal force on it and the
 * base's friction; a block that would come to rest relative to its base
 * sticks (i80 1), unless it hangs on a rod or rope. Returns 3 when the
 * friction left it moving. */
int f_moca_with_mukuai(int n)
{
    double fx = s_obj[n].d200;
    double fy = s_obj[n].d208;
    double vy = s_obj[n].d176;
    double vx = s_obj[n].d168;
    double vn, s, r, fr, N, c;
    int i, k;
    S_OBJ_FORCE* F;

    if (s_obj[n].i0 == 4) {
        for (i = 0; i < 50; i++) {
            S_OBJ* b = &s_obj[i];
            if (b->i0 == 0)
                return 0;
            if (b->i0 != 2 || n != b->i72)
                continue;
            if (b->i80 == 0) {
                if (s_obj[n].i76 == 0) {
                    r = (s_obj[n].d56 / 180.0) * 3.141592653589793;
                    s = sin(r);
                    c = cos(r);
                    double ny = s_obj[n].d208 - c * mukuai_ya[n];
                    s_obj[n].d200 = fx + s * mukuai_ya[n] + c * mukuai_moca[n];
                    s_obj[n].d208 = ny + mukuai_moca[n] * s;
                } else {
                    if (s_obj[n].i76 != 1)
                        return 0;
                    r = (s_obj[n].d64 / 180.0) * 3.141592653589793;
                    c = cos(r);
                    s = sin(r);
                    s_obj[n].d200 = (fx - s * mukuai_ya[n]) - mukuai_moca[n] * c;
                    double ny = s_obj[n].d208 - c * mukuai_ya[n];
                    s_obj[n].d208 = ny + s * mukuai_moca[n];
                }
                return 0;
            }
            if (b->i80 == 1) {
                double bf = s_obj[i].d200;
                double m = s_obj[i].d216;
                s_obj[n].d208 = s_obj[n].d208 + s_obj[i].d208;
                s_obj[n].d216 += m;
                s_obj[n].d200 += bf;
                return 0;
            }
        }
        return 0;
    }
    if (s_obj[n].i0 == 3) {
        double sum = 0.0;
        /* vendor: the loop goes on while s_obj[n] (not s_obj[i]) exists */
        i = 0;
        do {
            S_OBJ* b = &s_obj[i];
            if (b->i0 == 2 && n == b->i72) {
                if (b->i80 == 0) {
                    if (b->d168 - s_obj[n].d168 > LITTLE_D)
                        sum = fabs(s_obj[n].d32 * b->d208) + sum;
                    else if (b->d168 - s_obj[n].d168 < -LITTLE_D)
                        sum = sum - fabs(b->d208 * s_obj[n].d32);
                } else if (b->i80 == 1) {
                    s_obj[n].d216 = s_obj[n].d216 + b->d216;
                    if (b->i92 == 1)
                        s_obj[n].d200 = s_obj[n].d200 + b->d200;
                    else
                        s_obj[n].d200 -= s_obj_force[i].d1968;
                }
            }
            if (i == 49)
                break;
            i++;
        } while (s_obj[n].i0 != 0);
        s_obj[n].d200 = sum + s_obj[n].d200;
        return 0;
    }
    if (s_obj[n].i0 != 2)
        return 0;

    k = s_obj[n].i72;
    S_OBJ* p = &s_obj[k];
    if (p->i0 == 4) {
        double vxx, xb, y, yf, xr, vy2, xl;
        double pa = p->d328;
        F = &s_obj_force[n];
        if (p->i76 == 0) {
            r = 3.141592653589793 * (p->d56 / 180.0);
            double h = s_obj[n].d16;
            s = sin(r);
            double pw = p->d8;
            c = cos(r);
            xl = p->d152 + (pw + pw) / -3.0;
            xb = s_obj[n].d152 + s * (0.5 * h);
            if (xl > xb)
                goto off;
            xr = p->d152 + pw / 3.0;
            if (xr < xb)
                goto off;
            y = s_obj[n].d160;
            yf = p->d160 + p->d16 / -3.0 + (s * (s_obj[n].d152 - xl)) / c + (h * 0.5) / c;
            if (yf + h / 20.0 < y || y < h / -20.0 + yf)
                goto off;
            if (LITTLE_D < vy * c + s * (p->d168 - vx))
                goto leave;
            double m = s_obj[n].d216;
            F->d1984 = r;
            N = fx * s - c * (fy + m * ((pa * s) / c));
            double nx = s * -N;
            double ny = c * N;
            F->d1648[k] = nx;
            F->d1808[k] = ny;
            F->d0 += nx;
            F->d8 += ny;
            if (N < 0.0) {
                F->d8 = F->d8 - ny;
                F->d1808[k] = 0;
                s_obj[n].i80 = -1;
                F->d0 = F->d0 - nx;
                F->d1648[k] = 0;
                return -1;
            }
            if (N > 0.0 && !(xb < xl) && !(xb > xr) && !(yf + s_obj[n].d8 / 20.0 < y)
                && !(y < yf + s_obj[n].d8 / -20.0) && s_obj[n].i80 == -1 && s_obj[n].i92 != 1)
                s_obj[n].i80 = 0;
            int k2 = s_obj[n].i72;
            double v = s_obj[n].d176;
            double f = s_obj[n].d200;
            ny = ny + s_obj[n].d208;
            mukuai_ya[k2] = N;
            s_obj[n].d200 = f - s * N;
            mukuai_xiemian_fy[n] = ny;
            s_obj[n].d208 = ny;
            if (fabs(v) < LITTLE_D) {
                fr = fabs(N * s_obj[k2].d32);
                if (fabs(ny) <= s * fr && about_obj_lian_sheng_gan(n) == 0)
                    goto stick;
            } else
                fr = 0.0;
            v = s_obj[n].d176;
            vn = vy + S_movin * (s_obj[n].d208 / s_obj[n].d216);
            if (v > 0.0 && vn < 0.0) {
                F->i1992 = 2;
                return 3;
            }
            if (v < 0.0 && vn > 0.0) {
                F->i1992 = 2;
                return 3;
            }
            if (v < 0.0)
                fr = fabs(N * s_obj[s_obj[n].i72].d32);
            else if (v > 0.0)
                fr = -fabs(N * s_obj[s_obj[n].i72].d32);
            m = s_obj[n].d216;
            double ny2 = s_obj[n].d208 + fr * s;
            mukuai_moca[s_obj[n].i72] = -fr;
            vxx = s_obj[n].d176;
            s_obj[n].d200 += fr * c;
            F->i1992 = 1;
            F->d1968 = fr * c;
            F->d1976 = fr * s;
            F->d1984 = r;
            s_obj[n].d208 = ny2;
            vy2 = S_movin * ((ny2 * 0.8) / m) + vy;
        } else {
            if (p->i76 != 1)
                return 0;
            r = (p->d64 / 180.0) * 3.141592653589793;
            c = cos(r);
            double pw = p->d8;
            s = sin(r);
            double h = s_obj[n].d16;
            xb = s_obj[n].d152 + s * (h * -0.5);
            xl = p->d152 + pw / -3.0;
            if (xb < xl)
                goto off;
            xr = p->d152 + (pw + pw) / 3.0;
            if (xb > xr)
                goto off;
            y = s_obj[n].d160;
            yf = p->d160 + p->d16 / -3.0 + (s * (xr - s_obj[n].d152)) / c + (h * 0.5) / c;
            double yhi = yf + h / 20.0;
            if (yhi < y || y < yf + h / -20.0)
                goto off;
            if (s * (vx - p->d168) + c * vy > LITTLE_D)
                goto leave;
            double m = s_obj[n].d216;
            F->d1984 = 3.141592653589793 - r;
            N = s * -fx - c * (fy + ((s * -pa) / c) * m);
            double ny = c * N;
            double nx = s * N;
            F->d1808[k] = ny;
            F->d1648[k] = nx;
            F->d0 = F->d0 + nx;
            F->d8 = F->d8 + ny;
            if (N < 0.0) {
                F->d8 -= ny;
                F->d1808[k] = 0;
                s_obj[n].i80 = -1;
                F->d0 = F->d0 - nx;
                F->d1648[k] = 0;
                return -1;
            }
            if (N > 0.0 && !(xb < xl) && !(xr < xb) && !(yhi < y) && s_obj[n].i80 == -1 && s_obj[n].i92 != 1)
                s_obj[n].i80 = 0;
            double v = s_obj[n].d176;
            double f = s_obj[n].d200;
            int k2 = s_obj[n].i72;
            ny = ny + s_obj[n].d208;
            mukuai_ya[k2] = N;
            s_obj[n].d200 = nx + f;
            mukuai_xiemian_fy[n] = ny;
            s_obj[n].d208 = ny;
            if (fabs(v) < LITTLE_D) {
                fr = fabs(N * s_obj[k2].d32);
                if (fabs(ny) <= s * fr && about_obj_lian_sheng_gan(n) == 0)
                    goto stick;
            } else
                fr = 0.0;
            vn = vy + (s_obj[n].d208 / s_obj[n].d216) * S_movin;
            v = s_obj[n].d176;
            if (v > 0.0 && vn < 0.0) {
                F->i1992 = 2;
                return 3;
            }
            if (v < 0.0 && vn > 0.0) {
                F->i1992 = 2;
                return 3;
            }
            if (v < 0.0)
                fr = fabs(N * s_obj[s_obj[n].i72].d32);
            else if (v > 0.0)
                fr = -fabs(s_obj[s_obj[n].i72].d32 * N);
            m = s_obj[n].d216;
            mukuai_moca[s_obj[n].i72] = -fr;
            double ny2 = s_obj[n].d208 + fr * s;
            s_obj[n].d200 -= fr * c;
            vxx = s_obj[n].d176;
            F->d1968 = c * -fr;
            F->d1976 = fr * s;
            F->d1984 = r;
            F->i1992 = 1;
            s_obj[n].d208 = ny2;
            vy2 = S_movin * ((ny2 * 0.8) / m) + vy;
        }
        if (vxx > 0.0) {
            if (!(vy2 < 0.0))
                goto moving;
        } else {
            if (!(vxx < 0.0))
                return 0;
            if (!(vy2 > 0.0))
                goto moving;
        }
        if (about_obj_lian_sheng_gan(n) == 0) {
            s_obj[n].i80 = 1;
            s_obj[n].d200 = fx;
            F->i1992 = 2;
            s_obj[n].d208 = fy;
            return 0;
        }
        goto moving;
    stick:
        F->i1992 = 2;
        s_obj[n].i80 = 1;
        s_obj[n].d200 = fx;
        s_obj[n].d208 = fy;
        return 0;
    off:
        s_obj[n].i80 = -1;
        return -1;
    leave:
        s_obj[n].i80 = -1;
        return -1;
    }
    if (p->i0 != 3)
        return 0;

    /* on a board */
    {
        double w = s_obj[n].d8;
        double px = p->d152;
        double pw = p->d8;
        double x = s_obj[n].d152;
        double xl = px + pw * -0.5 + w / -5.0;
        if (!(x < xl || px + pw * 0.5 + w / 5.0 < x)) {
            double h = s_obj[n].d16;
            double yb = h * -0.5 + s_obj[n].d160;
            double ytop = p->d16 * 0.5 + p->d160;
            if (ytop + h / 20.0 < yb || yb < ytop + h / -20.0) {
                if (s_obj[n].i92 != 1) {
                    s_obj[n].i80 = -1;
                    return -1;
                }
            }
        } else {
            if (s_obj[n].i92 != 1) {
                s_obj[n].i80 = -1;
                return -1;
            }
        }
        if (vy > LITTLE_D && s_obj[n].i92 != 1) {
            s_obj[n].i80 = -1;
            return -1;
        }
        if (s_obj[n].d208 > -1e-10)
            return 0;
        if (s_obj[n].d208 > 0.0 && s_obj[n].i92 != 1) {
            s_obj[n].i80 = -1;
            return -1;
        }
        if (s_obj[n].d208 <= 0.0 && !(x < xl) && !(px + pw * 0.5 + w / 5.0 < x)) {
            double ytop = s_obj[k].d16 * 0.5 + s_obj[k].d160;
            double h = s_obj[n].d16;
            double yb = h * -0.5 + s_obj[n].d160;
            if (!(ytop + h / 20.0 < yb) && !(ytop + h / -20.0 > yb) && s_obj[n].i80 == -1
                && s_obj[n].i92 != 1)
                s_obj[n].i80 = 0;
        }
        k = s_obj[n].i72;
        F = &s_obj_force[n];
        double f = s_obj[n].d208;
        double mu = s_obj[k].d32;
        F->d1488[k] = -f;
        F->d8 = F->d8 - f;
        if (mu < 1e-10)
            return 0;
        if (s_obj[n].i92 == 1) {
            s_obj[n].i80 = 1;
            s_obj[n].d200 = fx;
            return 0;
        }
        double pv = s_obj[k].d168;
        double v = s_obj[n].d168;
        fr = fabs(fy * mu);
        if (pv < v)
            F->d1968 = -fr;
        else if (v < pv)
            F->d1968 = fr;
        double dv = v - pv;
        F->d1976 = 0;
        F->d1984 = 0;
        F->i1992 = 1;
        if (fabs(dv) < LITTLE_D && mu > LITTLE_D) {
            if (fabs(s_obj[n].d200 / s_obj[n].d264) < LITTLE_D && about_obj_lian_sheng_gan(n) == 0) {
                s_obj[n].i80 = 1;
                F->d1968 = 0;
                F->i1992 = 1;
                return 0;
            }
            if (start_key == 0 && about_obj_lian_sheng_gan(n) == 0)
                s_obj[n].i80 = 1;
            f = s_obj[n].d200;
            if (f > 0.0) {
                if (!(f - fr <= 0.0)) {
                    s_obj[n].d200 = f - fr;
                    F->d1968 = -fr;
                    F->i1992 = 1;
                    return 3;
                }
            } else if (!(fr + f >= 0.0)) {
                s_obj[n].d200 = fr + f;
                F->d1968 = fr;
                F->i1992 = 1;
                return 3;
            }
            F->d1968 = -fx;
            s_obj[n].d200 = 0;
            if (about_obj_lian_sheng_gan(n) == 0)
                s_obj[n].i80 = 1;
            F->i1992 = 1;
            return 3;
        }
        vn = (s_obj[n].d200 / s_obj[n].d216) * S_movin + vx;
        if (!(dv > 0.0)) {
            if (dv < 0.0 && vn - pv > 0.0) {
                F->i1992 = 2;
                return 3;
            }
            if (!(dv < 0.0))
                fr = 0.0;
            else
                fr = fr + 0.0;
        } else {
            if (vn - pv < 0.0) {
                F->i1992 = 2;
                return 3;
            }
            fr = 0.0 - fr;
        }
        double pv2 = s_obj[s_obj[n].i72].d168;
        double v2 = s_obj[n].d168;
        f = fr + s_obj[n].d200;
        double m = s_obj[n].d216;
        F->d1968 = fr;
        F->i1992 = 1;
        s_obj[n].d200 = f;
        vn = vx + S_movin * ((f * 8.0) / m);
        F->d1976 = 0;
        F->d1984 = 0;
        if (!(v2 - pv2 > 0.0)) {
            if (!(v2 - pv2 < 0.0))
                return 0;
            if (!(vn - pv2 > 0.0))
                goto moving;
        } else {
            if (!(0.0 > vn - pv2))
                goto moving;
        }
        if (about_obj_lian_sheng_gan(n) == 0) {
            s_obj[n].i80 = 1;
            s_obj[n].d200 = fx;
            F->i1992 = 2;
            return 0;
        }
    }
moving:
    s_obj[n].i80 = 0;
    return 0;
}

/* Block n hits another block on the same board (sideways only): the
 * velocities along the line between them are exchanged as in bump();
 * a block stuck to a board (i92 1) moves with all of the board's load. */
int bump_mukuai(int n)
{
    if (s_obj[n].i116 == 0)
        return 0;
    if (s_obj[n].i0 != 2)
        return 0;
    int k = s_obj[n].i72;
    if (s_obj[k].i0 != 3)
        return 0;
    if (s_obj[n].i92 == 1)
        return 0;
    double m1 = s_obj[n].d264;
    double tp = 6.283185307179586;
    double h = 1.5707963267948966;
    for (int i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            return 0;
        if (i == n || s_obj[i].i116 == 0 || s_obj[i].i0 != 2 || k != s_obj[i].i72)
            continue;
        double m2;
        if (s_obj[i].i92 == 1) {
            m2 = s_obj[k].d264;
            for (int j = 0; j < 50; j++) {
                if (s_obj[j].i0 == 0)
                    break;
                if (s_obj[j].i92 == 1 && k == s_obj[j].i72)
                    m2 += s_obj[j].d264;
            }
        } else
            m2 = s_obj[i].d264;
        double dx = s_obj[i].d152 - s_obj[n].d152;
        double d = fabs(dx);
        if (!(d < s_obj[i].d8 * 0.5 + s_obj[n].d8 * 0.5) || !(d > LITTLE_D))
            continue;
        if (s_obj[n].i92 == 0)
            s_obj[n].i80 = 0;
        if (s_obj[i].i92 == 0)
            s_obj[i].i80 = 0;
        double a = asin(0.0 / d);
        if (dx < 0.0)
            a = 3.141592653589793 - a;
        if (a < 0.0)
            a = a + 6.283185307179586;
        double a2 = h + a;
        if (tp <= a2)
            a2 -= tp;
        double c2 = cos(a);
        double c1 = cos(a2);
        double c3 = cos(a2 - h);
        double c4 = cos(h - a);
        double wb = s_obj[i].d8;
        double vb = s_obj[i].d176 * c4 + c2 * s_obj[i].d168;
        double e = fabs((1.0 - s_obj[i].d128) * (1.0 - s_obj[n].d128));
        double va = c2 * s_obj[n].d168 + c4 * s_obj[n].d176;
        double xb0 = s_obj[i].d152;
        double u = (e * va * m1 + ((m2 * vb + m1 * va) - e * vb * m1)) / (m2 + m1);
        double xo = s_obj[n].d152;
        double va2 = c2 * (u + e * (vb - va)) + (c1 * s_obj[n].d168 + s_obj[n].d176 * c3) * c1;
        double wo = s_obj[n].d8;
        s_obj[i].d168 = c2 * u + (s_obj[i].d168 * c1 + s_obj[i].d176 * c3) * c1;
        s_obj[n].d168 = va2;
        double vbx = s_obj[i].d168;
        s_obj[i].d312 = vbx;
        double xb = xo + c2 * (0.5 * wo + 0.5 * wb) + vbx * S_movin;
        s_obj[n].d312 = va2;
        s_obj[i].d152 = xb;
        if (s_obj[i].i92 != 1)
            return 0;
        int k2 = s_obj[i].i72;
        s_obj[k2].d152 = xb - s_obj[i].d96;
        s_obj[k2].d168 = vbx;
        s_obj[k2].d312 = s_obj[i].d168;
        for (int j = 0; j < 50; j++) {
            if (s_obj[j].i0 == 0)
                return 0;
            if (i != j && s_obj[j].i92 == 1 && s_obj[j].i72 == s_obj[i].i72)
                s_obj[j].d152 += xb - xb0;
        }
        return 0;
    }
    return 0;
}

/* After a pulley is deleted (the first unused hua_lun entry): it is
 * taken out of the ropes' pulley lists, the higher indices renumbered,
 * and the table closed up. (vendor: the rope loop runs to 50, past
 * E_SH_name[20], until an empty name.) */
void deal_hua_lun_data()
{
    int idx, r, j, m, cnt;

    for (idx = 0; hua_lun[idx].i0 != 0; ) {
        idx++;
        if (idx == 19)
            return;
    }
    for (r = 0; r < 50; r++) {
        if (E_SH_name[r] == "")
            break;
        E_SH_HUA_LUN* h = &e_sh_hua_lun[r];
        cnt = h->i80;
        if (cnt <= 0)
            continue;
        for (j = 0; j < 19; j++) {
            if (h->i0[j] == idx) {
                m = j + 1;
                if (j < 19) {
                    h->i0[j] = h->i0[m];
                    while (m < cnt) {
                        if (m == 19)
                            break;
                        m++;
                        h->i0[m - 1] = h->i0[m];
                    }
                    h->i80 = cnt - 1;
                } else
                    h->i80 = cnt - 1;
                cnt--;
                if (cnt <= j + 1)
                    break;
            } else if (cnt <= j + 1)
                break;
        }
        for (m = 0; m < cnt; m++)
            if (idx < h->i0[m])
                h->i0[m]--;
    }
    for (; idx < 19; idx++) {
        hua_lun[idx].d8 = hua_lun[idx + 1].d8;
        hua_lun[idx].d16 = hua_lun[idx + 1].d16;
        hua_lun[idx].i24 = hua_lun[idx + 1].i24;
        hua_lun[idx].i0 = hua_lun[idx + 1].i0;
        hua_lun[idx].s28 = hua_lun[idx + 1].s28;
        hua_lun[idx].s32 = hua_lun[idx + 1].s32;
    }
}

/* Closes up the nail table at its first unused entry. */
void deal_ding_zi_data()
{
    for (int i = 0; i < 19; i++) {
        if (ding_zi[i].i0 != 0)
            continue;
        for (; i < 19; i++) {
            ding_zi[i].i0 = ding_zi[i + 1].i0;
            ding_zi[i].d8 = ding_zi[i + 1].d8;
            ding_zi[i].d16 = ding_zi[i + 1].d16;
            ding_zi[i].s24 = ding_zi[i + 1].s24;
        }
        return;
    }
}

/* Closes up the label table at every unused entry (i40 0). */
void deal_zhu_shi()
{
    for (int i = 0; i < 100; i++) {
        if (zhu_shi[i].i40 != 0 || i >= 99)
            continue;
        for (int j = i; j != 99; j++) {
            zhu_shi[j].i4 = zhu_shi[j + 1].i4;
            zhu_shi[j].i8 = zhu_shi[j + 1].i8;
            zhu_shi[j].i12 = zhu_shi[j + 1].i12;
            zhu_shi[j].i0 = zhu_shi[j + 1].i0;
            zhu_shi[j].s16 = zhu_shi[j + 1].s16;
            zhu_shi[j].i20 = zhu_shi[j + 1].i20;
            zhu_shi[j].i24 = zhu_shi[j + 1].i24;
            zhu_shi[j].s28 = zhu_shi[j + 1].s28;
            zhu_shi[j].i32 = zhu_shi[j + 1].i32;
            zhu_shi[j].s36 = zhu_shi[j + 1].s36;
            zhu_shi[j].i40 = zhu_shi[j + 1].i40;
            zhu_shi[j].s44 = zhu_shi[j + 1].s44;
            zhu_shi[j].s48 = zhu_shi[j + 1].s48;
            zhu_shi[j].s52 = zhu_shi[j + 1].s52;
        }
    }
}

/* The force-field tables: rows whose name is empty are closed up. */
void deal_zz_data()
{
    int i, j;
    for (i = 0; i < 20; i++) {
        if (ZZ_name[i] == "") {
            for (j = i; j < 19; j++) {
                ZZ[j][0] = ZZ[j + 1][0];
                ZZ[j][1] = ZZ[j + 1][1];
                ZZ[j][2] = ZZ[j + 1][2];
                ZZ[j][3] = ZZ[j + 1][3];
                ZZ[j][4] = ZZ[j + 1][4];
                ZZ[j][5] = ZZ[j + 1][5];
                ZZ[j][6] = ZZ[j + 1][6];
                ZZ_name[j] = ZZ_name[j + 1];
            }
        }
    }
}

void deal_ct_data()
{
    int i, j;
    for (i = 0; i < 20; i++) {
        if (CT_name[i] == "") {
            for (j = i; j < 19; j++) {
                CT[j][0] = CT[j + 1][0];
                CT[j][1] = CT[j + 1][1];
                CT[j][2] = CT[j + 1][2];
                CT[j][3] = CT[j + 1][3];
                CT[j][4] = CT[j + 1][4];
                CT[j][5] = CT[j + 1][5];
                CT[j][6] = CT[j + 1][6];
                CT_name[j] = CT_name[j + 1];
            }
        }
    }
}

void deal_tb_data()
{
    int i, j;
    for (i = 0; i < 20; i++) {
        if (TB_name[i] == "") {
            for (j = i; j < 19; j++) {
                TB[j][0] = TB[j + 1][0];
                TB[j][1] = TB[j + 1][1];
                TB[j][2] = TB[j + 1][2];
                TB[j][3] = TB[j + 1][3];
                TB[j][4] = TB[j + 1][4];
                TB[j][5] = TB[j + 1][5];
                TB[j][6] = TB[j + 1][6];
                TB[j][7] = TB[j + 1][7];
                TB[j][8] = TB[j + 1][8];
                TB[j][9] = TB[j + 1][9];
                TB[j][10] = TB[j + 1][10];
                TB_name[j] = TB_name[j + 1];
            }
        }
    }
}

void deal_ba_data()
{
    int i, j;
    for (i = 0; i < 20; i++) {
        if (BA_name[i] == "") {
            for (j = i; j < 19; j++) {
                BA[j][0] = BA[j + 1][0];
                BA[j][1] = BA[j + 1][1];
                BA[j][2] = BA[j + 1][2];
                BA[j][3] = BA[j + 1][3];
                BA[j][4] = BA[j + 1][4];
                BA[j][5] = BA[j + 1][5];
                BA_name[j] = BA_name[j + 1];
            }
        }
    }
}

void deal_ea_data()
{
    int i, j;
    for (i = 0; i < 20; i++) {
        if (EA_name[i] == "") {
            for (j = i; j < 19; j++) {
                EA[j][0] = EA[j + 1][0];
                EA[j][1] = EA[j + 1][1];
                EA[j][2] = EA[j + 1][2];
                EA[j][3] = EA[j + 1][3];
                EA[j][4] = EA[j + 1][4];
                EA[j][5] = EA[j + 1][5];
                EA_name[j] = EA_name[j + 1];
            }
        }
    }
}

void deal_MMM_data()
{
    int i, j;
    for (i = 0; i < 20; i++) {
        if (MMM_name[i] == "") {
            for (j = i; j < 19; j++) {
                MMM[j][0] = MMM[j + 1][0];
                MMM[j][1] = MMM[j + 1][1];
                MMM[j][2] = MMM[j + 1][2];
                MMM_name[j] = MMM_name[j + 1];
            }
        }
    }
}

void deal_ee_data()
{
    int i, j;
    for (i = 0; i < 20; i++) {
        if (EE_name[i] == "") {
            for (j = i; j < 19; j++) {
                EE[j][0] = EE[j + 1][0];
                EE[j][1] = EE[j + 1][1];
                EE[j][2] = EE[j + 1][2];
                EE_name[j] = EE_name[j + 1];
            }
        }
    }
}

/* Closes up the object table at its first unused entry (with the
 * pictures' animation state), renumbering the blocks' bases. */
void deal_obj_data()
{
    int i, j;
    for (i = 0; s_obj[i].i0 != 0; ) {
        i++;
        if (i == 49)
            return;
    }
    if (DATA_OUT == i)
        DATA_OUT = -1;
    for (j = i; ; ) {
        s_obj[j].i0 = s_obj[j + 1].i0;
        s_obj[j].d8 = s_obj[j + 1].d8;
        s_obj[j].d16 = s_obj[j + 1].d16;
        s_obj[j].d24 = s_obj[j + 1].d24;
        s_obj[j].d32 = s_obj[j + 1].d32;
        s_obj[j].d40 = s_obj[j + 1].d40;
        s_obj[j].d48 = s_obj[j + 1].d48;
        s_obj[j].d56 = s_obj[j + 1].d56;
        s_obj[j].d64 = s_obj[j + 1].d64;
        s_obj[j].i72 = s_obj[j + 1].i72;
        s_obj[j].i76 = s_obj[j + 1].i76;
        s_obj[j].i80 = s_obj[j + 1].i80;
        s_obj[j].i84 = s_obj[j + 1].i84;
        s_obj[j].i88 = s_obj[j + 1].i88;
        s_obj[j].i92 = s_obj[j + 1].i92;
        s_obj[j].d96 = s_obj[j + 1].d96;
        s_obj[j].d104 = s_obj[j + 1].d104;
        s_obj[j].i112 = s_obj[j + 1].i112;
        s_obj[j].i116 = s_obj[j + 1].i116;
        s_obj[j].i120 = s_obj[j + 1].i120;
        s_obj[j].d128 = s_obj[j + 1].d128;
        s_obj[j].d136 = s_obj[j + 1].d136;
        s_obj[j].d144 = s_obj[j + 1].d144;
        s_obj[j].d152 = s_obj[j + 1].d152;
        s_obj[j].d160 = s_obj[j + 1].d160;
        s_obj[j].d168 = s_obj[j + 1].d168;
        s_obj[j].d176 = s_obj[j + 1].d176;
        s_obj[j].d184 = s_obj[j + 1].d184;
        s_obj[j].d192 = s_obj[j + 1].d192;
        s_obj[j].d200 = s_obj[j + 1].d200;
        s_obj[j].d208 = s_obj[j + 1].d208;
        s_obj[j].d216 = s_obj[j + 1].d216;
        s_obj[j].d224 = s_obj[j + 1].d224;
        s_obj[j].d232 = s_obj[j + 1].d232;
        s_obj[j].d240 = s_obj[j + 1].d240;
        s_obj[j].d248 = s_obj[j + 1].d248;
        s_obj[j].d256 = s_obj[j + 1].d256;
        s_obj[j].d264 = s_obj[j + 1].d264;
        s_obj[j].d272 = s_obj[j + 1].d272;
        s_obj[j].d280 = s_obj[j + 1].d280;
        s_obj[j].d288 = s_obj[j + 1].d288;
        s_obj[j].d296 = s_obj[j + 1].d296;
        s_obj[j].d304 = s_obj[j + 1].d304;
        s_obj[j].d312 = s_obj[j + 1].d312;
        s_obj[j].d320 = s_obj[j + 1].d320;
        s_obj[j].d328 = s_obj[j + 1].d328;
        s_obj[j].d336 = s_obj[j + 1].d336;
        s_obj[j].c344 = s_obj[j + 1].c344;
        s_obj[j].i348 = s_obj[j + 1].i348;
        s_obj[j].i352 = s_obj[j + 1].i352;
        s_obj[j].i356 = s_obj[j + 1].i356;
        s_obj[j].i360 = s_obj[j + 1].i360;
        s_obj[j].i364[0] = s_obj[j + 1].i364[0];
        s_obj[j].i364[1] = s_obj[j + 1].i364[1];
        s_obj[j].i364[2] = s_obj[j + 1].i364[2];
        s_obj[j].i376 = s_obj[j + 1].i376;
        s_obj[j].i380 = s_obj[j + 1].i380;
        s_obj[j].i384 = s_obj[j + 1].i384;
        s_obj[j].i388 = s_obj[j + 1].i388;
        s_obj[j].i392 = s_obj[j + 1].i392;
        s_obj[j].i396 = s_obj[j + 1].i396;
        s_obj[j].i400 = s_obj[j + 1].i400;
        s_obj[j].i404 = s_obj[j + 1].i404;
        s_obj[j].i408 = s_obj[j + 1].i408;
        s_obj[j].c412 = s_obj[j + 1].c412;
        s_obj[j].d416 = s_obj[j + 1].d416;
        s_obj[j].d424 = s_obj[j + 1].d424;
        s_obj[j].c432 = s_obj[j + 1].c432;
        s_obj[j].c433 = s_obj[j + 1].c433;
        s_obj[j].c434 = s_obj[j + 1].c434;
        s_obj[j].c435 = s_obj[j + 1].c435;
        s_obj[j].c436 = s_obj[j + 1].c436;
        s_obj[j].c437 = s_obj[j + 1].c437;
        s_obj[j].c438 = s_obj[j + 1].c438;
        s_obj[j].c439 = s_obj[j + 1].c439;
        s_obj[j].c440 = s_obj[j + 1].c440;
        s_obj[j].c441 = s_obj[j + 1].c441;
        s_obj[j].c442 = s_obj[j + 1].c442;
        s_obj[j].c443 = s_obj[j + 1].c443;
        s_obj[j].c444 = s_obj[j + 1].c444;
        s_obj[j].c445 = s_obj[j + 1].c445;
        s_obj[j].c446 = s_obj[j + 1].c446;
        s_obj[j].c447 = s_obj[j + 1].c447;
        s_obj[j].c448 = s_obj[j + 1].c448;
        s_obj[j].c449 = s_obj[j + 1].c449;
        s_obj[j].c450 = s_obj[j + 1].c450;
        s_obj[j].c451 = s_obj[j + 1].c451;
        s_obj[j].c452 = s_obj[j + 1].c452;
        s_obj[j].c453 = s_obj[j + 1].c453;
        s_obj[j].c454 = s_obj[j + 1].c454;
        s_obj[j].c455 = s_obj[j + 1].c455;
        s_obj[j].c456 = s_obj[j + 1].c456;
        s_obj[j].c457 = s_obj[j + 1].c457;
        s_obj[j].c458 = s_obj[j + 1].c458;
        s_obj[j].c459 = s_obj[j + 1].c459;
        s_obj[j].c460 = s_obj[j + 1].c460;
        s_obj[j].c461 = s_obj[j + 1].c461;
        s_obj[j].c462 = s_obj[j + 1].c462;
        s_obj[j].c463 = s_obj[j + 1].c463;
        s_obj[j].c464 = s_obj[j + 1].c464;
        s_obj[j].c465 = s_obj[j + 1].c465;
        s_obj[j].c466 = s_obj[j + 1].c466;
        s_obj[j].c467 = s_obj[j + 1].c467;
        s_obj[j].c468 = s_obj[j + 1].c468;
        s_obj[j].c469 = s_obj[j + 1].c469;
        s_obj[j].c470 = s_obj[j + 1].c470;
        s_obj[j].c471 = s_obj[j + 1].c471;
        s_obj[j].c472 = s_obj[j + 1].c472;
        s_obj[j].c473 = s_obj[j + 1].c473;
        s_obj[j].c474 = s_obj[j + 1].c474;
        s_obj[j].c475 = s_obj[j + 1].c475;
        s_obj[j].c476 = s_obj[j + 1].c476;
        s_obj[j].s480 = s_obj[j + 1].s480;
        s_obj[j].s484 = s_obj[j + 1].s484;
        now_gif_frame[j] = now_gif_frame[j + 1];
        now_gif_clock[j] = now_gif_clock[j + 1];
        j++;
        if (j > 48)
            break;
    }
    for (j = 0; j < 50; j++) {
        if (s_obj[j].i0 == 0)
            return;
        if (s_obj[j].i0 == 2 && i <= s_obj[j].i72)
            s_obj[j].i72--;
    }
}

/* Closes up the fixed-point table at its first unused entry. */
void deal_gu_ding_dian()
{
    int i;
    for (i = 0; i < 100; i++) {
        if (gu_ding_dian[i].i0 != 0)
            continue;
        for (; i < 99; i++) {
            gu_ding_dian[i].i0 = gu_ding_dian[i + 1].i0;
            gu_ding_dian[i].d8 = gu_ding_dian[i + 1].d8;
            gu_ding_dian[i].d16 = gu_ding_dian[i + 1].d16;
            gu_ding_dian[i].i24 = gu_ding_dian[i + 1].i24;
            gu_ding_dian[i].i28 = gu_ding_dian[i + 1].i28;
            gu_ding_dian[i].d32 = gu_ding_dian[i + 1].d32;
            gu_ding_dian[i].i40 = gu_ding_dian[i + 1].i40;
            gu_ding_dian[i].i44 = gu_ding_dian[i + 1].i44;
            gu_ding_dian[i].i48 = gu_ding_dian[i + 1].i48;
            gu_ding_dian[i].i52 = gu_ding_dian[i + 1].i52;
            gu_ding_dian[i].i56 = gu_ding_dian[i + 1].i56;
            gu_ding_dian[i].s60 = gu_ding_dian[i + 1].s60;
            gu_ding_dian[i].i64 = gu_ding_dian[i + 1].i64;
            gu_ding_dian[i].i68 = gu_ding_dian[i + 1].i68;
            gu_ding_dian[i].s72 = gu_ding_dian[i + 1].s72;
            gu_ding_dian[i].i76 = gu_ding_dian[i + 1].i76;
            gu_ding_dian[i].s80 = gu_ding_dian[i + 1].s80;
            gu_ding_dian[i].c84 = gu_ding_dian[i + 1].c84;
            gu_ding_dian[i].c85 = gu_ding_dian[i + 1].c85;
            gu_ding_dian[i].s88 = gu_ding_dian[i + 1].s88;
            gu_ding_dian[i].s92 = gu_ding_dian[i + 1].s92;
            gu_ding_dian[i].s96 = gu_ding_dian[i + 1].s96;
            gu_ding_dian[i].s100 = gu_ding_dian[i + 1].s100;
            gu_ding_dian[i].s104 = gu_ding_dian[i + 1].s104;
        }
        return;
    }
}

/* The index of the object (kind 1) or fixed point (kind 2) named name;
 * -1 if none. */
int obj_name_to_index(int kind, QString name)
{
    if (kind == 1) {
        for (int i = 0; i < 50; i++) {
            if (s_obj[i].i0 == 0)
                break;
            if (name == s_obj[i].s480)
                return i;
        }
    } else if (kind == 2) {
        for (int i = 0; i < 100; i++) {
            if (gu_ding_dian[i].i0 == 0)
                break;
            if (name == gu_ding_dian[i].s88)
                return i;
        }
    }
    return -1;
}

/* Renames an object in the measurements that refer to it. */
void chang_du_liang_name(QString from, QString to)
{
    for (int i = 0; i < 100; i++) {
        if (du_liang[i].i0 == 0)
            return;
        if (du_liang[i].s76 == from)
            du_liang[i].s76 = to;
        if (du_liang[i].s80 == from)
            du_liang[i].s80 = to;
        if (du_liang[i].s84 == from)
            du_liang[i].s84 = to;
    }
}

/* Renames a variable in the fixed points' coordinates. */
void change_gudingdian_bl_name(QString from, QString to)
{
    for (int i = 0; i < 100; i++) {
        if (gu_ding_dian[i].i0 == 0)
            return;
        if (gu_ding_dian[i].s92 == from)
            gu_ding_dian[i].s92 = to;
        if (gu_ding_dian[i].s96 == from)
            gu_ding_dian[i].s96 = to;
    }
}

/* Renames a measurement's variable. */
void chang_duliang_bl_name(QString from, QString to)
{
    for (int i = 0; i < 100; i++) {
        if (du_liang[i].i0 == 0)
            return;
        if (du_liang[i].s64 == from)
            du_liang[i].s64 = to;
    }
}

/* Renames a sub-structure. */
int change_name_in_sub_struct(QString from, QString to)
{
    for (int i = 0; i < sub_struct_count; i++)
        if (sub_struct[i]->s124 == from)
            sub_struct[i]->s124 = to;
    return 0;
}

/* The index of the sub-structure named name; -1 if none. */
int sub_struct_name_to_index(QString name)
{
    for (int i = 0; i < sub_struct_count; i++)
        if (sub_struct[i]->s124 == name)
            return i;
    return -1;
}

/* The ropes' and rods' lengths from the objects' edit positions (a rope
 * through pulleys: from the positions, d152/d160). Ropes get 0.99999999
 * of it, so that they start taut. */
void set_sh_e_sh()
{
    double len;
    int k, i;

    for (i = 0; i < 20; i++) {
        if (SH[i][3] == 0.0)
            break;
        int o = (int)SH[i][5];
        len = vlsqrt(pow2(SH[i][0] - s_obj[o].d232, 2) + pow2(SH[i][1] - s_obj[o].d240, 2));
        SH[i][3] = 1.0;
        SH[i][2] = len * 0.99999999;
    }
    for (i = 0; i < 20; i++) {
        if (E_SH[i][3] == 0.0)
            break;
        if (!(e_sh_hua_lun[i].i80 == 0)) {
            int a = (int)E_SH[i][0];
            int p = e_sh_hua_lun[i].i0[0];
            len = 0.0 + vlsqrt(pow2(s_obj[a].d152 - hua_lun[p].d8, 2)
                         + pow2(s_obj[a].d160 - hua_lun[p].d16, 2));
            for (k = 0; k < e_sh_hua_lun[i].i80 - 1; k++) {
                int p1 = e_sh_hua_lun[i].i0[k + 1];
                int p0 = e_sh_hua_lun[i].i0[k];
                len += vlsqrt(pow2(hua_lun[p0].d8 - hua_lun[p1].d8, 2)
                                   + pow2(hua_lun[p0].d16 - hua_lun[p1].d16, 2));
            }
            p = e_sh_hua_lun[i].i0[e_sh_hua_lun[i].i80 - 1];
            int b = (int)E_SH[i][1];
            len += vlsqrt(pow2(s_obj[b].d152 - hua_lun[p].d8, 2)
                         + pow2(s_obj[b].d160 - hua_lun[p].d16, 2));
        } else {
            int a = (int)E_SH[i][0];
            int b = (int)E_SH[i][1];
            len = vlsqrt(pow2(s_obj[a].d232 - s_obj[b].d232, 2)
                         + pow2(s_obj[a].d240 - s_obj[b].d240, 2));
        }
        E_SH[i][3] = 1.0;
        E_SH[i][2] = len * 0.99999999;
    }
    for (i = 0; i < 20; i++) {
        if (GAN[i][3] == 0.0)
            break;
        int o = (int)GAN[i][5];
        len = vlsqrt(pow2(GAN[i][0] - s_obj[o].d232, 2) + pow2(GAN[i][1] - s_obj[o].d240, 2));
        GAN[i][2] = len;
        GAN[i][3] = 1.0;
    }
    for (i = 0; i < 20; i++) {
        if ((int)E_GAN[i][3] == 0)
            break;
        int a = (int)E_GAN[i][0];
        int b = (int)E_GAN[i][1];
        len = vlsqrt(pow2(s_obj[a].d232 - s_obj[b].d232, 2)
                     + pow2(s_obj[a].d240 - s_obj[b].d240, 2));
        E_GAN[i][2] = len;
        E_GAN[i][3] = 1.0;
    }
}

/* Ball n on the circular track CT[ct_adj_n] (centre [0..1]): its
 * velocity is turned along the tangent (keeping its speed when it
 * already points along it or against it). */
int Ct_fun_in(int n)
{
    if (ct_have_ddd != 1)
        return 0;
    int k = ct_adj_n;
    double dx = s_obj[n].d152 - CT[k][0];
    double dy = s_obj[n].d160 - CT[k][1];
    double d = vlsqrt(pow2(dx, 2) + pow2(dy, 2));
    double a = asin(dy / d);
    double c;
    if (dx < 0.0)
        a = 3.141592653589793 - a;
    if (a < 0.0)
        a += 6.283185307179586;
    a = a + 1.5707963267948966;
    if (a >= 6.283185307179586)
        a -= 6.283185307179586;
    if (fabs(d) > LITTLE_D)
        c = dx / d;
    else
        c = 0.0;
    if (fabs(a) < LITTLE_RAD || fabs(a - 3.141592653589793) < LITTLE_RAD) {
        use_ct = 1;
        s_obj[n].d176 = 0;
        return 0;
    }
    if (fabs(a - 1.5707963267948966) < LITTLE_RAD || fabs(a - 4.71238898038469) < LITTLE_RAD) {
        s_obj[n].d168 = 0;
        use_ct = 1;
        return 0;
    }
    double s = -dy / d;
    double v = vlsqrt(pow2(s_obj[n].d168, 2) + pow2(s_obj[n].d176, 2));
    double da = fabs(xy_to_rad(s_obj[n].d168, s_obj[n].d176) - a);
    if (da < 1.8e-06 || fabs(da - 6.283185307179586) < 1.8e-06) {
        s_obj[n].d168 = v * s;
        s_obj[n].d176 = c * v;
    } else if (fabs(da - 3.141592653589793) < 1.8e-06) {
        s_obj[n].d168 = s * -v;
        s_obj[n].d176 = -v * c;
    } else {
        double t = s_obj[n].d168 * s + c * s_obj[n].d176;
        s_obj[n].d168 = s * t;
        s_obj[n].d176 = c * t;
    }
    use_ct = 1;
    return 0;
}

/* Friction of ball n on the circular track CT[ct_adj_n] (radius [4],
 * kinetic and static friction [5], [6]), with the centripetal force in
 * the normal force. The vendor picks the quadrant formula from dx*dx
 * instead of an angle, then reuses that variable for the normal force
 * (without the centripetal part), so this is what d1984, the friction
 * vector's angle, gets. */
int ct_moca_f(int n)
{
    double fx = s_obj[n].d200;
    double fy = s_obj[n].d208;
    if (ct_have_ddd != 1)
        return 0;
    int k = ct_adj_n;
    double dy = s_obj[n].d160 - CT[k][1];
    double c, s, ns;
    double dx = s_obj[n].d152 - CT[k][0];
    double q = pow2(dx, 2);
    double d = vlsqrt(q + pow2(dy, 2));
    if (fabs(d) > LITTLE_D) {
        c = dx / d;
        s = dy / d;
        ns = -s;
    } else {
        ns = 0.0;
        c = 0.0;
        s = 0.0;
    }
    double vy = s_obj[n].d176;
    double vx = s_obj[n].d168;
    double vt = c * vy + ns * s_obj[n].d168;
    double oy = s_obj[n].d208;
    double ox = s_obj[n].d200;
    double ft = oy * c + ns * s_obj[n].d200;
    double t, N;
    if (q >= 0.0 && q < 1.5707963267948966) {
        t = c * ox;
        q = oy * ns - t;
    } else if (q >= 1.5707963267948966 && q < 3.141592653589793) {
        t = (dy * oy) / d;
        q = (dx * -ox) / d - t;
    } else if (q >= 3.141592653589793 && q < 4.71238898038469) {
        t = ox * c;
        q = oy * ns - t;
    } else {
        t = c * -ox;
        q = t - oy * s;
    }
    double fs = CT[k][6];
    double v2 = pow2(vt, 2);
    N = q - (s_obj[n].d216 * v2) / CT[k][4];
    s_obj_force[n].d1168[k] = s * N;
    s_obj_force[n].d1008[k] = N * c;
    s_obj_force[n].d0 += c * N;
    s_obj_force[n].d8 += s * N;
    double fr = fabs(fabs(N) * CT[k][5]);
    if (fabs(vt) < LITTLE_D) {
        double f2 = fabs(fabs(N) * fs);
        s_obj_force[n].i1992 = 2;
        if (fr < f2)
            fr = f2;
        if (fr >= fabs(ft))
            fr = 0.0;
        else if (ft > 0.0)
            fr = ft - fr;
        else
            fr = ft + fr;
        s_obj[n].d200 = fx - (ft - fr) * ns;
        s_obj[n].d208 = fy - c * (ft - fr);
        return 0;
    }
    double fry = fabs(ns * fr);
    double frx = fabs(c * fr);
    if (vx > LITTLE_D)
        s_obj_force[n].d1968 = -fry;
    else if (vx < -LITTLE_D)
        s_obj_force[n].d1968 = fry;
    if (vy > LITTLE_D)
        s_obj_force[n].d1976 = -frx;
    else if (vy < -LITTLE_D)
        s_obj_force[n].d1976 = frx;
    s_obj_force[n].i1992 = 1;
    s_obj_force[n].d1984 = q;
    if (vx > 0.0)
        s_obj[n].d200 = ox - fry;
    else if (vx < 0.0)
        s_obj[n].d200 = ox + fry;
    if (s_obj[n].d176 > 0.0)
        s_obj[n].d208 -= frx;
    else if (s_obj[n].d176 < 0.0)
        s_obj[n].d208 = s_obj[n].d208 + frx;
    if (-LITTLE_D > (vt + (s_obj[n].d200 * ns + s_obj[n].d208 * c) / s_obj[n].d216 * S_movin) * vt) {
        if (about_obj_lian_sheng_gan(n) == 0) {
            double f = fx - ns * ft;
            s_obj_force[n].i1992 = 2;
            s_obj[n].d200 = f;
            s_obj[n].d208 = fy - c * ft;
            s_obj[n].d168 = 0;
            v_stopped = 1;
            s_obj[n].d176 = 0;
        }
    }
    use_ct = 1;
    return 0;
}

/* Ball n bounces off the nails it overlaps (restitution 1 - d128). */
void bump_ding(int n)
{
    for (int k = 0; ding_zi[k].i0 != 0; k++) {
        double dx = ding_zi[k].d8 - s_obj[n].d152;
        double r = s_obj[n].d288;
        if (fabs(dx) > r)
            continue;
        double dy = ding_zi[k].d16 - s_obj[n].d160;
        if (r < fabs(dy))
            continue;
        double d2 = pow2(dx, 2) + pow2(dy, 2);
        if (pow2(r, 2) < d2)
            continue;
        double ny = 0.0;
        double d = vlsqrt(d2);
        double nx = 0.0;
        if (fabs(d) > LITTLE_D) {
            ny = dy / d;
            nx = dx / d;
        }
        double vn = nx * s_obj[n].d168 + ny * s_obj[n].d176;
        if (vn < 0.0)
            return;
        vn *= -fabs(1.0 - s_obj[n].d128);
        double vt = s_obj[n].d176 * nx - ny * s_obj[n].d168;
        s_obj[n].d168 = nx * vn - ny * vt;
        s_obj[n].d176 = nx * vt + vn * ny;
    }
}

/* The rope/rod/spring tables after an object is deleted: rows whose
 * name is empty are closed up (with their pulley or nail lists), and
 * the object indices at or past the (new) object count are decreased.
 * (vendor: the last loop runs until an empty name, with no bound.) */
void deal_e_gan_data()
{
    int i, j, n;
    for (i = 0; i < 20; i++) {
        if (E_GAN_name[i] == "") {
            for (j = i; j < 19; j++) {
                E_GAN[j][0] = E_GAN[j + 1][0];
                E_GAN[j][1] = E_GAN[j + 1][1];
                E_GAN[j][2] = E_GAN[j + 1][2];
                E_GAN[j][3] = E_GAN[j + 1][3];
                E_GAN[j][4] = E_GAN[j + 1][4];
                E_GAN_name[j] = E_GAN_name[j + 1];
            }
        }
    }
    n = 0;
    for (i = 0; s_obj[i].i0 != 0; i++)
        n++;
    for (i = 0; E_GAN_name[i] != ""; i++) {
        if (E_GAN[i][0] >= n)
            E_GAN[i][0] = E_GAN[i][0] - 1;
        if (E_GAN[i][1] >= n)
            E_GAN[i][1] = E_GAN[i][1] - 1;
    }
}

void deal_gan_data()
{
    int i, j, n;
    for (i = 0; i < 20; i++) {
        if (GAN_name[i] == "") {
            for (j = i; j < 19; j++) {
                GAN[j][0] = GAN[j + 1][0];
                GAN[j][1] = GAN[j + 1][1];
                GAN[j][2] = GAN[j + 1][2];
                GAN[j][3] = GAN[j + 1][3];
                GAN[j][4] = GAN[j + 1][4];
                GAN[j][5] = GAN[j + 1][5];
                GAN_name[j] = GAN_name[j + 1];
            }
        }
    }
    n = 0;
    for (i = 0; s_obj[i].i0 != 0; i++)
        n++;
    for (i = 0; GAN_name[i] != ""; i++) {
        if (GAN[i][5] >= n)
            GAN[i][5] = GAN[i][5] - 1;
    }
}

void deal_e_sh_data()
{
    int i, j, n;
    for (i = 0; i < 20; i++) {
        if (E_SH_name[i] == "") {
            for (j = i; j < 19; j++) {
                E_SH[j][0] = E_SH[j + 1][0];
                E_SH[j][1] = E_SH[j + 1][1];
                E_SH[j][2] = E_SH[j + 1][2];
                E_SH[j][3] = E_SH[j + 1][3];
                E_SH[j][4] = E_SH[j + 1][4];
                E_SH_name[j] = E_SH_name[j + 1];
                e_sh_hua_lun[j] = e_sh_hua_lun[j + 1];
            }
        }
    }
    n = 0;
    for (i = 0; s_obj[i].i0 != 0; i++)
        n++;
    for (i = 0; E_SH_name[i] != ""; i++) {
        if (E_SH[i][0] >= n)
            E_SH[i][0] = E_SH[i][0] - 1;
        if (E_SH[i][1] >= n)
            E_SH[i][1] = E_SH[i][1] - 1;
    }
}

void deal_sh_data()
{
    int i, j, n;
    for (i = 0; i < 20; i++) {
        if (SH_name[i] == "") {
            for (j = i; j < 19; j++) {
                SH[j][0] = SH[j + 1][0];
                SH[j][1] = SH[j + 1][1];
                SH[j][2] = SH[j + 1][2];
                SH[j][3] = SH[j + 1][3];
                SH[j][4] = SH[j + 1][4];
                SH[j][5] = SH[j + 1][5];
                SH_name[j] = SH_name[j + 1];
                sh_ding[j] = sh_ding[j + 1];
            }
        }
    }
    n = 0;
    for (i = 0; s_obj[i].i0 != 0; i++)
        n++;
    for (i = 0; SH_name[i] != ""; i++) {
        if (SH[i][5] >= n)
            SH[i][5] = SH[i][5] - 1;
    }
}

void deal_e_th_data()
{
    int i, j, n;
    for (i = 0; i < 20; i++) {
        if (E_TH_name[i] == "") {
            for (j = i; j < 19; j++) {
                E_TH[j][0] = E_TH[j + 1][0];
                E_TH[j][1] = E_TH[j + 1][1];
                E_TH[j][2] = E_TH[j + 1][2];
                E_TH[j][3] = E_TH[j + 1][3];
                E_TH[j][4] = E_TH[j + 1][4];
                E_TH_name[j] = E_TH_name[j + 1];
            }
        }
    }
    n = 0;
    for (i = 0; s_obj[i].i0 != 0; i++)
        n++;
    for (i = 0; E_TH_name[i] != ""; i++) {
        if (E_TH[i][0] >= n)
            E_TH[i][0] = E_TH[i][0] - 1;
        if (E_TH[i][1] >= n)
            E_TH[i][1] = E_TH[i][1] - 1;
    }
}

void deal_th_data()
{
    int i, j, n;
    for (i = 0; i < 20; i++) {
        if (TH_name[i] == "") {
            for (j = i; j < 19; j++) {
                TH[j][0] = TH[j + 1][0];
                TH[j][1] = TH[j + 1][1];
                TH[j][2] = TH[j + 1][2];
                TH[j][3] = TH[j + 1][3];
                TH[j][4] = TH[j + 1][4];
                TH[j][5] = TH[j + 1][5];
                TH_name[j] = TH_name[j + 1];
            }
        }
    }
    n = 0;
    for (i = 0; s_obj[i].i0 != 0; i++)
        n++;
    for (i = 0; TH_name[i] != ""; i++) {
        if (TH[i][5] >= n)
            TH[i][5] = TH[i][5] - 1;
    }
}

/* The upper edge of the board or slope b, from (x1, y1) to (x2, y2):
 * a board's top, a slope's hypotenuse (i76 picks its direction).
 * (vendor: for any other kind the four values are left uninitialised;
 * here they are 0.) */
#define VLM_TB_BASE_LINE(b, x1, y1, x2, y2) \
    if ((b)->i0 == 3) { \
        y1 = (b)->d16 * 0.5 + (b)->d160; \
        x1 = (b)->d152 + (b)->d8 * 0.5; \
        x2 = (b)->d152 + (b)->d8 * -0.5; \
        y2 = y1; \
    } else if ((b)->i0 == 4) { \
        if ((b)->i76 == 0) { \
            double w3 = (b)->d8 / 3.0; \
            double h3 = (b)->d16 / 3.0; \
            x1 = (b)->d152 + w3; \
            x2 = (b)->d152 + w3 * -2.0; \
            y1 = (b)->d160 + (h3 + h3); \
            y2 = (b)->d160 + (b)->d16 / -3.0; \
        } else if ((b)->i76 == 1) { \
            double w3 = (b)->d8 / 3.0; \
            double h3 = (b)->d16 / 3.0; \
            x1 = (b)->d152 + (w3 + w3); \
            y1 = (b)->d160 + (b)->d16 / -3.0; \
            x2 = (b)->d152 + (b)->d8 / -3.0; \
            y2 = (b)->d160 + (h3 + h3); \
        } \
    }

/* Puts object n back on the track it rides (tb_have 1: the board track
 * TB[tb_adj_n]; 3, 4: the top of the board or slope s_obj[tb_adj_n]):
 * its velocity is turned along the track and, when its step-start
 * position (d296/d304) is off the line by more than 0.0001 of its
 * radius, its position is moved to that distance from the line.
 * Level and vertical tracks only reset the one coordinate.
 * (vendor: on a board or slope the velocity is turned by the angle
 * TB[tb_adj_n][4], indexing the track table with an object index.) */
int Tb_fun_in_position(int n)
{
    S_OBJ* o;
    double x1 = 0, y1 = 0, x2 = 0, y2 = 0;

    if (tb_have == 1) {
        double* t = TB[tb_adj_n];
        double a = t[4];
        double aa = fabs(a);
        if (aa < LITTLE_RAD || fabs(a - 3.141592653589793) < LITTLE_RAD) {
            o = &s_obj[n];
            if (t[6] < -0.99 * o->d288 + o->d160 && o->d176 > 0.0)
                return 0;
            if (t[6] > o->d160 + 0.99 * o->d288 && o->d176 < 0.0)
                return 0;
            use_tb = 1;
            o->d160 = o->d304;
            return 0;
        }
        o = &s_obj[n];
        if (fabs(aa - 1.5707963267948966) < LITTLE_RAD || fabs(aa - 4.71238898038469) < LITTLE_RAD) {
            if (o->d288 * -0.99 + o->d152 > t[5] && o->d168 > 0.0)
                return 0;
            if (t[5] > o->d288 * 0.99 + o->d152 && o->d168 < 0.0)
                return 0;
            use_tb = 1;
            o->d152 = o->d296;
            return 0;
        }
        double A = t[0];
        double c = cos(a);
        double B = t[1];
        double s = sin(a);
        double v = c * o->d168 + s * o->d176;
        o->d168 = v * c;
        o->d176 = s * v;
        double e = t[2] + (A * o->d296 + B * o->d304);
        t = TB[tb_adj_n];
        double l = vlsqrt(A * A + B * B);
        double dist = fabs(e) / l;
        double ba = (t[1] * t[1]) / t[0];
        double px = ((ba * o->d152 - o->d160 * t[1]) - t[2]) / (ba + t[0]);
        double py = o->d160 + t[1] / t[0] * (px - o->d152);
        if (o->d288 * 0.0001 > dist) {
            o->d160 = py;
            o->d152 = px;
        } else {
            double d = vlsqrt(pow2(o->d160 - py, 2) + pow2(o->d152 - px, 2));
            o->d152 = dist * ((o->d152 - px) / d) + px;
            o->d160 = (o->d160 - py) / d * dist + py;
        }
        use_tb = 1;
    }
    if (2 > (unsigned)(tb_have - 3)) {
        VLM_TB_BASE_LINE((&s_obj[tb_adj_n]), x1, y1, x2, y2)
        double dx = x2 - x1;
        double ndx = -dx;
        if (fabs(dx) < LITTLE_D) {
            ndx = -1e-70;
            dx = 1e-70;
        }
        double dy = y2 - y1;
        double dd = dy;
        if (fabs(dy) < LITTLE_D)
            dd = 1e-70;
        double k = ndx / dd;
        double k2 = k * k;
        double q = k2 + 1.0;
        double a = atan(-1.0 / k);
        vlsqrt(q);      /* vendor: the result is not used */
        double aa = fabs(a);
        o = &s_obj[n];
        if (aa < LITTLE_RAD || fabs(a - 3.141592653589793) < LITTLE_RAD) {
            if (y2 < -0.99 * o->d288 + o->d160 && o->d176 > 0.0)
                return 0;
            if (y2 > o->d288 * 0.99 + o->d160 && o->d176 < 0.0)
                return 0;
            o->d160 = o->d304;
            use_tb = tb_have;
        } else if (!(fabs(aa - 1.5707963267948966) < LITTLE_RAD || fabs(aa - 4.71238898038469) < LITTLE_RAD)) {
            double ta = TB[tb_adj_n][4];
            double m = x2 * (dy / dx);
            double s = sin(ta);
            double c = cos(ta);
            double v = o->d168 * c + o->d176 * s;
            o->d176 = v * s;
            o->d168 = c * v;
            double C = (m - y2) * k;
            double e = o->d296 + o->d304 * k;
            double l = vlsqrt(q);
            double y = o->d160;
            double x = o->d152;
            double px = ((x * k2 - k * y) - C) / q;
            double dist = fabs(C + e) / l;
            double py = (px - x) * k + y;
            if (!(dist < o->d288 * 0.0001)) {
                double d = vlsqrt(pow2(x - px, 2) + pow2(y - py, 2));
                o->d152 = (o->d152 - px) / d * dist + px;
                o->d160 = py + (o->d160 - py) / d * dist;
            } else {
                o->d160 = py;
                o->d152 = px;
            }
            use_tb = tb_have;
        } else {
            if (-0.99 * o->d288 + o->d152 > x2 && o->d168 > 0.0)
                return 0;
            if (o->d152 + o->d288 * 0.99 < x2 && o->d168 < 0.0)
                return 0;
            o->d152 = o->d296;
            use_tb = tb_have;
        }
    }
    return 0;
}

/* Turns object n's velocity along the track it rides (see
 * Tb_fun_in_position); on a level or vertical track the velocity
 * component across it is zeroed. */
int Tb_fun_in(int n)
{
    S_OBJ* o;
    double x1 = 0, y1 = 0, x2 = 0, y2 = 0;

    if (tb_have == 1) {
        int k = tb_adj_n;
        double a = TB[k][4];
        double aa = fabs(a);
        double c = cos(a);
        o = &s_obj[n];
        double s = sin(a);
        if (aa < LITTLE_RAD || fabs(a - 3.141592653589793) < LITTLE_RAD) {
            double y = TB[k][6];
            if (y < o->d160 + -0.99 * o->d288 && o->d176 > 0.0)
                return 0;
            if (0.99 * o->d288 + o->d160 < y && o->d176 < 0.0)
                return 0;
            o->d176 = 0;
            use_tb = 1;
            return 0;
        }
        if (fabs(aa - 1.5707963267948966) < LITTLE_RAD || fabs(aa - 4.71238898038469) < LITTLE_RAD) {
            double x = TB[k][5];
            if (x < o->d152 + o->d288 * -0.99 && o->d168 > 0.0)
                return 0;
            if (0.99 * o->d288 + o->d152 < x && o->d168 < 0.0)
                return 0;
            o->d168 = 0;
            use_tb = 1;
            return 0;
        }
        double v = o->d176 * s + c * o->d168;
        use_tb = 1;
        o->d176 = v * s;
        o->d168 = v * c;
        return 0;
    }
    if ((unsigned)(tb_have - 3) < 2) {
        VLM_TB_BASE_LINE((&s_obj[tb_adj_n]), x1, y1, x2, y2)
        double ndx = -(x2 - x1);
        if (fabs(x2 - x1) < LITTLE_D)
            ndx = -1e-70;
        double dy = y2 - y1;
        if (fabs(dy) < LITTLE_D)
            dy = 1e-70;
        double k = ndx / dy;
        double a = atan(-1.0 / k);
        vlsqrt(k * k + 1.0);    /* vendor: the result is not used */
        o = &s_obj[n];
        double aa = fabs(a);
        if (aa < LITTLE_RAD || fabs(a - 3.141592653589793) < LITTLE_RAD) {
            if (y2 < o->d160 + -0.99 * o->d288 && o->d176 > 0.0)
                return 0;
            if (y2 > o->d160 + o->d288 * 0.99 && o->d176 < 0.0)
                return 0;
            use_tb = 1;
            o->d176 = 0;
        } else if (!(fabs(aa - 1.5707963267948966) < LITTLE_RAD || fabs(aa - 4.71238898038469) < LITTLE_RAD)) {
            double s = sin(a);
            double c = cos(a);
            use_tb = 1;
            double v = o->d168 * c + s * o->d176;
            o->d176 = s * v;
            o->d168 = c * v;
        } else {
            if (x2 < o->d152 + o->d288 * -0.99 && o->d168 > 0.0)
                return 0;
            if (o->d152 + o->d288 * 0.99 < x2 && o->d168 < 0.0)
                return 0;
            use_tb = 1;
            o->d168 = 0;
        }
    }
    return 0;
}

/* The board track n's line A x + B y + C = 0 (A 1) through its ends
 * [5..8], with [3] = sqrt(A*A + B*B) and the angle [4]. */
void ji_suan_abc(int n)
{
    double x1 = TB[n][5];
    double y1 = TB[n][6];
    double x2 = TB[n][7];
    double y2 = TB[n][8];
    double dx = x1 - x2;
    if (fabs(dx) < LITTLE_D)
        dx = LITTLE_D;
    double dy = y1 - y2;
    double d;
    if (fabs(dy) < LITTLE_D)
        d = LITTLE_D;
    else
        d = dy;
    double k = -dx / d;
    TB[n][0] = 1.0;
    TB[n][1] = k;
    TB[n][2] = k * (x1 * (dy / dx) - y1);
    TB[n][3] = sqrt(k * k + 1.0);
    TB[n][4] = atan(-1.0 / k);
}

/* The Coulomb force of the point charges EE (position [0..1], charge
 * [2]) of the enabled sub-structures on object n. */
void f_E(int n)
{
    for (int i = 0; EE_name[i] != ""; i++) {
        int k = sub_struct_name_to_index(EE_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        double dx = EE[i][0] - s_obj[n].d152;
        double dy = EE[i][1] - s_obj[n].d160;
        double q = pow2(dx, 2) + pow2(dy, 2);
        double r = sqrt(q);
        if (!(r < LITTLE_D)) {
            double f = ((s_obj[n].d224 * E_K * EE[i][2]) / q) / CEEC;
            s_obj[n].d200 = s_obj[n].d200 - f * (dx / r);
            s_obj[n].d208 -= dy / r * f;
        }
    }
}

/* The gravitation of the point masses MMM (position [0..1], mass [2])
 * of the enabled sub-structures on object n. */
void f_Newton(int n)
{
    for (int i = 0; MMM_name[i] != ""; i++) {
        int k = sub_struct_name_to_index(MMM_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        double dx = MMM[i][0] - s_obj[n].d152;
        double dy = MMM[i][1] - s_obj[n].d160;
        double r = sqrt(pow2(dx, 2) + pow2(dy, 2));
        if (!(r < LITTLE_D)) {
            double f = MMM[i][2] * (G_N * s_obj[n].d216);
            double q = pow2(r, 2);
            s_obj[n].d200 = s_obj[n].d200 + f / q * (dx / r);
            s_obj[n].d208 += f / q * (dy / r);
        }
    }
}

/* The drag of the resisting areas ZZ (rectangle [0..3], factor [4],
 * velocity exponent [5], kind [6]: 0 plain, 1 times the mass, 2 times
 * the ball's volume) of the enabled sub-structures on object n inside
 * them. At rest only an exponent 0 acts, as static resistance that at
 * most cancels the force. A step that would reverse both velocity
 * components stops the object (vendor: only its y velocity and force
 * are zeroed). (vendor: f carries over from the previous area for
 * other kinds; the loop ends at an empty name only.) */
int force_z(int n)
{
    double f = 0.0;
    double vx0 = s_obj[n].d168;
    double vy0 = s_obj[n].d176;
    for (int i = 0; ZZ_name[i] != ""; i++) {
        int k = sub_struct_name_to_index(ZZ_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        if (!(ZZ[i][0] <= s_obj[n].d152 && ZZ[i][2] >= s_obj[n].d152 && ZZ[i][1] <= s_obj[n].d160 && s_obj[n].d160 <= ZZ[i][3]))
            continue;
        double F = sqrt(pow2(s_obj[n].d200, 2) + pow2(s_obj[n].d208, 2));
        double v = sqrt(pow2(s_obj[n].d168, 2) + pow2(s_obj[n].d176, 2));
        if (fabs(v) < LITTLE_D) {
            if (ZZ[i][5] != 0.0)
                return 0;
            int t = (int)ZZ[i][6];
            if (t == 0)
                f = -ZZ[i][4];
            else if (t == 1)
                f = s_obj[n].d216 * -ZZ[i][4];
            else if (t == 2)
                f = ((ZZ[i][4] * -4.0) / 3.0) * 3.141592653589793 * pow3(s_obj[n].d288, 3);
            double ap, a, aa;
            if (F < LITTLE_D) {
                a = 0.0;
                aa = 0.0;
                ap = 3.1415926;
            } else {
                a = asin(s_obj[n].d208 / F);
                if (s_obj[n].d200 < 0.0)
                    a = 3.141592653589793 - a;
                aa = fabs(a);
                ap = fabs(aa - 3.1415926);
            }
            double fy, fx;
            if (ap < LITTLE_RAD || aa < LITTLE_RAD) {
                fy = 0.0;
                fx = cos(a) * f;
            } else if (fabs(aa - 1.5707963) < LITTLE_RAD || fabs(aa - 4.7123889000000005) < LITTLE_RAD) {
                fy = f * sin(a);
                fx = 0.0;
            } else {
                fx = f * cos(a);
                fy = f * sin(a);
            }
            double g = s_obj[n].d200;
            if (g > 0.0) {
                if (!(fx + g <= 0.0))
                    s_obj[n].d200 = g + fx;
                else
                    s_obj[n].d200 = 0;
            } else if (g + fx >= 0.0)
                s_obj[n].d200 = 0;
            else
                s_obj[n].d200 = g + fx;
            g = s_obj[n].d208;
            if (!(g > 0.0)) {
                if (!(fy + g >= 0.0))
                    s_obj[n].d208 = fy + g;
                else
                    s_obj[n].d208 = 0;
                return 0;
            }
            if (g + fy <= 0.0)
                s_obj[n].d208 = 0;
            else
                s_obj[n].d208 = fy + g;
            return 0;
        }
        double c = ZZ[i][6];
        if (c == 0.0) {
            f = -ZZ[i][4] * powx(fabs(v), ZZ[i][5]);
            c = ZZ[i][6];
        }
        if (c == 1.0)
            f = -ZZ[i][4] * pow2(v, ZZ[i][5]) * s_obj[n].d216;
        else if (c == 2.0)
            f = ((-ZZ[i][4] * powx(v, ZZ[i][5]) * 4.0) / 3.0) * 3.141592653589793 * pow3(s_obj[n].d288, 3);
        double aa, d;
        if (v < LITTLE_D) {
            aa = 0.0;
            d = 1.5707963;
        } else {
            double a = asin(s_obj[n].d176 / v);
            if (s_obj[n].d168 < 0.0)
                a = 3.141592653589793 - a;
            aa = fabs(a);
            if (fabs(aa - 3.1415926) < 1e-07 || aa < 1e-07 || v < LITTLE_D)
                d = fabs(aa - 1.5707963);
            else {
                d = fabs(aa - 1.5707963);
                s_obj[n].d208 += (s_obj[n].d176 * f) / v;
            }
        }
        if (!(d < LITTLE_RAD) && !(fabs(aa - 4.7123889000000005) < LITTLE_RAD) && !(v < LITTLE_D))
            s_obj[n].d200 += (s_obj[n].d168 * f) / v;
        if (vx0 * (vx0 + (s_obj[n].d200 / s_obj[n].d216) * S_movin) < -LITTLE_D
            && -LITTLE_D > vy0 * ((s_obj[n].d208 / s_obj[n].d216) * S_movin + vy0)) {
            s_obj[n].d208 = 0;
            v_stopped = 1;
            s_obj[n].d176 = 0;
        }
    }
    return 0;
}

/* Deletes the sub-structures that are switched off (i0 0) or have no
 * name, closing up the table. */
void deal_sub_struct_data()
{
    for (int i = 0; i < sub_struct_count; i++) {
        if (sub_struct[i]->i0 != 0 && !(sub_struct[i]->s124 == ""))
            continue;
        delete sub_struct[i];
        int last = sub_struct_count - 1;
        sub_struct[i] = 0;
        for (int j = i; j < last; j++)
            sub_struct[j] = sub_struct[j + 1];
        sub_struct_count = last;
        i--;
    }
}

/* Closes up the text-label table at its first unused entry. */
void deal_zhu_shi_s_data()
{
    for (int i = 0; i < 100; i++) {
        if (zhu_shi_s[i].i0 != 0)
            continue;
        for (; i < 99; i++)
            zhu_shi_s[i] = zhu_shi_s[i + 1];
        return;
    }
}

/* The static tensions: for each shown object (with one of its force
 * vectors displayed) held by up to two taut ropes or rods of enabled
 * sub-structures, or resting on a track (S_OBJ_FORCE i1992 2), the
 * force they must supply (mass * acceleration - the other forces) is
 * split along their directions (d2016, d2048 -> d2000/d2008,
 * d2032/d2040). A rope found pushing (its tension pointing away from
 * its anchor) is dropped and the split redone. The track's share
 * becomes its normal force d1968/d1976 (i1992 1).
 * (vendor: a rope over nails measures its length from the anchor to
 * the last nail, not the first.) */
void ji_suan_jing_ding()
{
    int dis[20];
    int kind[20];
    int i, mode, j, k;
    double a, dx, L, dy;

    for (i = 0; i < 50; i++) {
        S_OBJ_FORCE* F = &s_obj_force[i];
        if (s_obj[i].i0 == 0)
            return;
        if (s_obj[i].i116 == 0)
            continue;
        if (s_obj[i].c457 == 0 && s_obj[i].c458 == 0 && s_obj[i].c459 == 0
            && s_obj[i].c474 == 0 && s_obj[i].c475 == 0 && s_obj[i].c476 == 0)
            continue;
        for (j = 0; j < 20; j++) {
            dis[j] = 0;
            kind[j] = 0;
        }
restart:
        F->i2024 = 0;
        F->d2016 = 0;
        F->d2000 = 0;
        F->d2008 = 0;
        F->i2056 = 0;
        F->d2048 = 0;
        F->d2032 = 0;
        F->d2040 = 0;
        for (j = 0; j < 20; j++)
            kind[j] = 0;
        for (j = 0; j < 20; j++) {
            if ("" == SH_name[j])
                break;
            if (dis[j] == 1)
                continue;
            k = sub_struct_name_to_index(SH_name[j]);
            if (SH[j][5] != (double)i || sub_struct[k]->i4 != 1)
                continue;
            double len = 0;
            int cnt = sh_ding[j].i400;
            if (cnt == 0) {
                dy = s_obj[i].d160 - SH[j][1];
                dx = s_obj[i].d152 - SH[j][0];
                L = sqrt(pow2(dx, 2) + pow2(dy, 2));
            } else {
                int p = sh_ding[j].i0[cnt - 1];
                dy = s_obj[i].d160 - ding_zi[p].d16;
                dx = s_obj[i].d152 - ding_zi[p].d8;
                p = sh_ding[j].i0[sh_ding[j].i400 - 1];
                L = sqrt(pow2(dy, 2) + pow2(dx, 2));
                len = sqrt(pow2(SH[j][0] - ding_zi[p].d8, 2) + pow2(SH[j][1] - ding_zi[p].d16, 2)) + L;
                for (int m = 0; m < sh_ding[j].i400 - 1; m++) {
                    int p0 = sh_ding[j].i0[m];
                    int p1 = sh_ding[j].i0[m + 1];
                    len = len + sqrt(pow2(ding_zi[p0].d8 - ding_zi[p1].d8, 2)
                                     + pow2(ding_zi[p0].d16 - ding_zi[p1].d16, 2));
                }
            }
            double r = SH[j][2];
            if (r * -0.0001 < L - r && sh_ding[j].i400 == 0)
                ;
            else if (len - r > -0.0001 * r && sh_ding[j].i400 != 0)
                ;
            else
                continue;
            if (!(fabs(dy) < LITTLE_D)) {
                a = asin(dy / L);
                if (dx < 0.0)
                    a = 3.141592653589793 - a;
                if (a < 0.0)
                    a = 6.283185307179586 + a;
            } else {
                if (dx >= 0.0)
                    a = 0.0;
                else
                    a = 3.141592653589793;
            }
            if (F->i2024 != 0) {
                if (F->i2056 == 0) {
                    kind[j] = 2;
                    F->d2048 = a;
                    F->i2056 = 1;
                }
                continue;
            }
            F->i2024 = 1;
            kind[j] = 1;
            F->d2016 = a;
        }
        for (j = 0; j < 20; j++) {
            if (GAN_name[j] == "")
                break;
            k = sub_struct_name_to_index(GAN_name[j]);
            if ((double)i != GAN[j][5] || sub_struct[k]->i4 != 1)
                continue;
            dx = s_obj[i].d152 - GAN[j][0];
            dy = s_obj[i].d160 - GAN[j][1];
            L = sqrt(pow2(dy, 2) + pow2(dx, 2));
            if (!(fabs(dy) < LITTLE_D)) {
                a = asin(dy / L);
                if (dx < 0.0)
                    a = 3.141592653589793 - a;
                if (a < 0.0)
                    a = 6.283185307179586 + a;
            } else {
                if (dx >= 0.0)
                    a = 0.0;
                else
                    a = 3.141592653589793;
            }
            if (F->i2024 == 0) {
                F->d2016 = a;
                F->i2024 = 1;
            } else if (F->i2056 == 0) {
                F->d2048 = a;
                F->i2056 = 1;
            }
        }
        mode = 0;
        if (F->i1992 == 2) {
            if (F->i2024 == 0) {
                mode = 1;
                F->i2024 = 1;
                F->d2016 = F->d1984;
            } else if (F->i2056 == 0) {
                mode = 2;
                F->d2048 = F->d1984;
                F->i2056 = 1;
            }
        }
        {
            double fx = s_obj[i].d184 * s_obj[i].d216 - F->d0;
            double fy = s_obj[i].d216 * s_obj[i].d192 - F->d8;
            sqrt(pow2(fx, 2) + pow2(fy, 2));    /* vendor: not used */
            xy_to_rad(fx, fy);          /* vendor: not used */
            if (F->i2024 == 1) {
                if (F->i2056 == 1) {
                    double t1 = tan(F->d2016);
                    double t2 = tan(F->d2048);
                    double x = (fy - fx * t2) / (t1 - t2);
                    double x2 = fx - x;
                    F->d2000 = x;
                    F->d2032 = x2;
                    F->d2040 = t2 * x2;
                    F->d2008 = t1 * x;
                    double r1 = xy_to_rad(x, t1 * x);
                    double r2 = xy_to_rad(F->d2032, F->d2040);
                    for (j = 0; j < 20; j++) {
                        if (kind[j] == 1) {
                            if (fabs(r1 - F->d2016) < 1.0) {
                                dis[j] = 1;
                                goto restart;
                            }
                        } else if (kind[j] == 2 && fabs(r2 - F->d2048) < 1.0) {
                            dis[j] = 1;
                            goto restart;
                        }
                    }
                } else if (F->i2056 == 0) {
                    F->d2008 = fy;
                    F->d2000 = fx;
                    double t = F->d2016;
                    double b = xy_to_rad(F->d2000, F->d2008);
                    double T = sqrt(pow2(F->d2008, 2) + pow2(F->d2000, 2));
                    double T1 = cos(t - b) * T;
                    F->d2000 = cos(t) * T1;
                    F->d2008 = T1 * sin(t);
                    double r1 = xy_to_rad(F->d2000, F->d2008);
                    for (j = 0; j < 20; j++) {
                        if (kind[j] == 1 && fabs(r1 - F->d2016) < 1.0) {
                            dis[j] = kind[j];
                            goto restart;
                        }
                    }
                }
            }
        }
        if (mode == 1) {
            F->d1968 = F->d2000;
            F->d1976 = F->d2008;
            F->i1992 = 1;
            F->d2000 = 0;
            F->d2008 = 0;
            F->i2024 = 0;
        } else if (mode == 2) {
            F->d1968 = F->d2032;
            F->d1976 = F->d2040;
            F->i1992 = 1;
            F->d2032 = 0;
            F->d2040 = 0;
            F->i2056 = 0;
        }
    }
}

/* After a measurement is deleted (the first unused du_liang entry): its
 * program variable (s64) is deleted and the table closed up; then every
 * measurement whose objects (s76/s80/s84, kinds i40/i48/i56) no longer
 * exist is deleted the same way. Fixed-point coordinates naming a
 * variable that no longer exists become "0". */
void deal_du_liang_data()
{
    int i, j;

restart:
    for (i = 0; i < 100; i++) {
        if (du_liang[i].i0 != 0)
            continue;
        if (du_liang[i].s64 != "") {
            QString name = du_liang[i].s64;
            for (j = 0; j < myallbl.num; j++) {
                if (myallbl.b[j].name == "")
                    break;
                if (myallbl.b[j].name == name) {
                    if (j != -1) {
                        for (; j < 9999; j++)
                            myallbl.b[j] = myallbl.b[j + 1];
                        myallbl.num--;
                    }
                    break;
                }
            }
        }
        for (; i < 99; i++) {
            du_liang[i].i0 = du_liang[i + 1].i0;
            du_liang[i].i4 = du_liang[i + 1].i4;
            du_liang[i].i8 = du_liang[i + 1].i8;
            du_liang[i].i12 = du_liang[i + 1].i12;
            du_liang[i].i16 = du_liang[i + 1].i16;
            du_liang[i].i20 = du_liang[i + 1].i20;
            du_liang[i].i24 = du_liang[i + 1].i24;
            du_liang[i].d32 = du_liang[i + 1].d32;
            du_liang[i].i40 = du_liang[i + 1].i40;
            du_liang[i].i44 = du_liang[i + 1].i44;
            du_liang[i].i48 = du_liang[i + 1].i48;
            du_liang[i].i52 = du_liang[i + 1].i52;
            du_liang[i].i56 = du_liang[i + 1].i56;
            du_liang[i].i60 = du_liang[i + 1].i60;
            du_liang[i].s64 = du_liang[i + 1].s64;
            du_liang[i].s68 = du_liang[i + 1].s68;
            du_liang[i].s72 = du_liang[i + 1].s72;
            du_liang[i].s76 = du_liang[i + 1].s76;
            du_liang[i].s80 = du_liang[i + 1].s80;
            du_liang[i].s84 = du_liang[i + 1].s84;
        }
        break;
    }
    for (i = 0; i < 100; i++) {
        if (du_liang[i].i0 == 0)
            break;
        if ((du_liang[i].s76 != "" && obj_name_to_index(du_liang[i].i40, du_liang[i].s76) == -1)
            || (du_liang[i].s80 != "" && obj_name_to_index(du_liang[i].i48, du_liang[i].s80) == -1)
            || (du_liang[i].s84 != "" && obj_name_to_index(du_liang[i].i56, du_liang[i].s84) == -1)) {
            du_liang[i].i0 = 0;
            goto restart;
        }
    }
    for (i = 0; i < 100; i++) {
        if (gu_ding_dian[i].i0 == 0)
            return;
        QString x = gu_ding_dian[i].s92;
        for (j = 0; j < myallbl.num; j++) {
            if (myallbl.b[j].name == "")
                break;
            if (myallbl.b[j].name == x)
                goto found_x;
        }
        j = -1;
found_x:
        if (j == -1)
            gu_ding_dian[i].s92 = "0";
        QString y = gu_ding_dian[i].s96;
        for (j = 0; j < myallbl.num; j++) {
            if (myallbl.b[j].name == "")
                break;
            if (myallbl.b[j].name == y)
                goto found_y;
        }
        j = -1;
found_y:
        if (j == -1)
            gu_ding_dian[i].s96 = "0";
    }
}

/* Deletes the measurements whose variable is name. (vendor: the entry
 * moved into a deleted one's place is skipped.) */
void deal_bl_du_liang_data(QString name)
{
    for (int i = 0; i < 100; i++) {
        if (du_liang[i].i0 == 0)
            return;
        if (du_liang[i].s64 == name) {
            du_liang[i].i0 = 0;
            deal_du_liang_data();
        }
    }
}

/* Keeps ball n on the circular track CT[ct_adj_n] it rides: when it
 * overlaps the track line, it is put at the distance ct_ddd from the
 * centre along its direction. (vendor: offsets over 1e70 count as 0.) */
int f_CT_position(int n)
{
    if (ct_have_ddd == 0)
        return 0;
    for (int i = 0; ; i++) {
        if (CT[i][4] == 0.0)
            break;
        int k = sub_struct_name_to_index(CT_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        k = ct_adj_n;
        if (k != i)
            continue;
        double dx = s_obj[n].d152 - CT[i][0];
        double dy = s_obj[n].d160 - CT[i][1];
        if (dx > 1e+70)
            dx = 0.0;
        if (dy > 1e+70)
            dy = 0.0;
        double d = vlsqrt(pow2(dx, 2) + pow2(dy, 2));
        double e = CT[i][4] - d;
        if (e > 0.0) {
            if (e - s_obj[n].d288 > 0.0)
                return 0;
        } else {
            if (e + s_obj[n].d288 < 0.0)
                return 0;
        }
        double nx, ny;
        if (fabs(d) > LITTLE_D) {
            nx = dx / d;
            ny = dy / d;
        } else {
            nx = 0.0;
            ny = 0.0;
        }
        if (fabs(nx) < LITTLE_D) {
            s_obj[n].d160 = CT[k][1] + ny * ct_ddd;
            return 0;
        }
        if (fabs(ny) < LITTLE_D) {
            s_obj[n].d152 = CT[k][0] + nx * ct_ddd;
            return 0;
        }
        s_obj[n].d152 = CT[k][0] + nx * ct_ddd;
        s_obj[n].d160 = CT[k][1] + ny * ct_ddd;
        return 0;
    }
    return 0;
}

/* Ball n hitting a circular track (other than the one it rides) within
 * its arc [2]..[3]: it bounces off (restitution 1 - d128), from its
 * step-start velocity d312/d320, and is stepped back. */
int Ct_fun(int n)
{
    for (int i = 0; ; i++) {
        if (CT[i][4] == 0.0)
            break;
        int k = sub_struct_name_to_index(CT_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        if (ct_have_ddd == 1 && ct_adj_n == i)
            continue;
        double dy = s_obj[n].d160 - CT[i][1];
        double dx = s_obj[n].d152 - CT[i][0];
        double d = vlsqrt(pow2(dx, 2) + pow2(dy, 2));
        double e = CT[i][4] - d;
        if (e > 0.0) {
            if (e - s_obj[n].d288 > 0.0)
                continue;
        } else {
            if (0.0 > s_obj[n].d288 + e)
                continue;
        }
        vlsqrt(pow2(s_obj[n].d168, 2) + pow2(s_obj[n].d176, 2));     /* vendor: not used */
        double a = asin(dy / d);
        if (dx < 0.0)
            a = 3.141592653589793 - a;
        if (a < 0.0)
            a += 6.283185307179586;
        double t = 1.5707963267948966 + a;
        if (t >= 6.283185307179586)
            t -= 6.283185307179586;
        if ((a >= CT[i][2] && a <= CT[i][3])
            || (CT[i][2] + 6.283185307179586 <= a && CT[i][3] + 6.283185307179586 >= a)) {
            if (fabs(t) < LITTLE_RAD || fabs(t - 3.141592653589793) < LITTLE_RAD) {
                double vy = s_obj[n].d176;
                use_ct = 1;
                s_obj[n].d160 -= vy * S_movin;
                s_obj[n].d176 = -s_obj[n].d320;
            } else if (fabs(t - 1.5707963267948966) < LITTLE_RAD
                       || fabs(t - 4.71238898038469) < LITTLE_RAD) {
                use_ct = 1;
                double vx = s_obj[n].d168;
                s_obj[n].d168 = -s_obj[n].d312;
                s_obj[n].d152 -= S_movin * vx;
            } else {
                double s, c;
                if (fabs(d) > LITTLE_D) {
                    c = dx / d;
                    s = -dy / d;
                } else {
                    c = 0.0;
                    s = 0.0;
                }
                double w = (1.0 - s_obj[n].d128) * -(s * s_obj[n].d320 - s_obj[n].d312 * c);
                double z = s_obj[n].d312 * s + c * s_obj[n].d320;
                double u = -(s_obj[n].d176 * s - c * s_obj[n].d168);
                s_obj[n].d168 = z * s - c * w;
                use_ct = 1;
                s_obj[n].d176 = c * z + s * w;
                s_obj[n].d152 -= S_movin * (u * c);
                s_obj[n].d160 += S_movin * (s * u);
            }
        }
    }
    return 0;
}

/* 1 if ball n touches an enabled circular track within its arc. */
int ct_get_no_n(int n)
{
    for (int i = 0; ; i++) {
        if (CT[i][4] == 0.0)
            break;
        int k = sub_struct_name_to_index(CT_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        double dx = s_obj[n].d152 - CT[i][0];
        double dy = s_obj[n].d160 - CT[i][1];
        double d = vlsqrt(pow2(dx, 2) + pow2(dy, 2));
        double e = CT[i][4] - d;
        if (e > 0.0) {
            if (e - s_obj[n].d288 > 0.0)
                continue;
        } else {
            if (e + s_obj[n].d288 < 0.0)
                continue;
        }
        double a = asin(dy / d);
        if (dx < 0.0)
            a = 3.141592653589793 - a;
        if (a < 0.0)
            a = a + 6.283185307179586;
        if ((CT[i][2] <= a && a <= CT[i][3])
            || (CT[i][2] + 6.283185307179586 <= a && a <= CT[i][3] + 6.283185307179586))
            return 1;
    }
    return 0;
}

/* Finds the circular track ball n rides (ct_have_ddd 1, ct_adj_n, at
 * the distance ct_ddd from its centre); use_ct is reset. */
int ct_get_ddd(int n)
{
    use_ct = 0;
    ct_have_ddd = 0;
    for (int i = 0; ; i++) {
        if (CT[i][4] == 0.0)
            break;
        int k = sub_struct_name_to_index(CT_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        double dx = s_obj[n].d152 - CT[i][0];
        double dy = s_obj[n].d160 - CT[i][1];
        double d = vlsqrt(pow2(dx, 2) + pow2(dy, 2));
        double e = CT[i][4] - d;
        if (e > 0.0) {
            if (e - s_obj[n].d288 > 0.0)
                continue;
        } else {
            if (e + s_obj[n].d288 < 0.0)
                continue;
        }
        double a = asin(dy / d);
        if (dx < 0.0)
            a = 3.141592653589793 - a;
        if (a < 0.0)
            a = a + 6.283185307179586;
        if ((CT[i][2] <= a && a <= CT[i][3])
            || (CT[i][2] + 6.283185307179586 <= a && a <= CT[i][3] + 6.283185307179586)) {
            ct_ddd = d;
            ct_have_ddd = 1;
            ct_adj_n = i;
            return 0;
        }
    }
    return 0;
}

/* Object n overlapping a board track (other than the one it rides) or
 * the top of a board or slope (other than its base): its last step is
 * moved back along the track direction (along x on a vertical track,
 * y on a level one). use_tb becomes 1, or the board's kind 3/4.
 * (vendor: the level/vertical test on the tracks mixes in the angle
 * TB[tb_adj_n][4] of the ridden track.) */
int Tb_fun_position(int n)
{
    S_OBJ* o;
    int i;
    double x1 = 0, y1 = 0, x2 = 0, y2 = 0;

    for (i = 0; !(TB[i][0] == 0.0 && TB[i][1] == 0.0); i++) {
        int k = sub_struct_name_to_index(TB_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        if (tb_have == 1 && tb_adj_n == i)
            continue;
        o = &s_obj[n];
        double x = o->d152;
        if ((TB[i][5] < x && TB[i][7] < x) || (TB[i][5] > x && x < TB[i][7])) {
            double y = o->d160;
            if ((TB[i][6] < y && TB[i][8] < y) || (y < TB[i][6] && y < TB[i][8]))
                continue;
        }
        if (TB[i][8] < TB[i][6] && (TB[i][6] < o->d160 - o->d288 || o->d288 + o->d160 < TB[i][8]))
            continue;
        if (TB[i][6] < TB[i][8] && (TB[i][8] < o->d160 - o->d288 || o->d160 + o->d288 < TB[i][6]))
            continue;
        if (TB[i][7] < TB[i][5] && (TB[i][5] < x - o->d288 || x + o->d288 < TB[i][7]))
            continue;
        if (TB[i][5] < TB[i][7] && (TB[i][7] < x - o->d288 || x + o->d288 < TB[i][5]))
            continue;
        double y = o->d160;
        double d = (x * TB[i][0] + y * TB[i][1] + TB[i][2]) / TB[i][3];
        if (d > 0.0) {
            if (d - o->d288 > 0.0)
                continue;
        } else if (d + o->d288 < 0.0)
            continue;
        double a = TB[i][4];
        double aa = fabs(a);
        double ta = TB[tb_adj_n][4];
        if (aa < LITTLE_RAD || fabs(ta - 3.141592653589793) < LITTLE_RAD) {
            use_tb = 1;
            o->d160 = y + o->d176 * S_movin;
        } else if (fabs(aa - 1.5707963267948966) < LITTLE_RAD
                   || fabs(fabs(ta) - 4.71238898038469) < LITTLE_RAD) {
            use_tb = 1;
            o->d152 = o->d168 * S_movin + x;
        } else {
            double s = sin(a);
            double c = cos(a);
            double u = -(c * o->d176 - s * o->d168);
            use_tb = 1;
            o->d160 -= S_movin * (c * u);
            o->d152 = x + s * u * S_movin;
        }
    }
    for (i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if ((tb_have == 3 || tb_have == 4) && i == tb_adj_n && s_obj[i].i0 == tb_have)
            continue;
        if ((unsigned)(s_obj[i].i0 - 3) >= 2)
            continue;
        VLM_TB_BASE_LINE((&s_obj[i]), x1, y1, x2, y2)
        double dx = x2 - x1;
        if (fabs(dx) < LITTLE_D)
            dx = LITTLE_D;
        double dy = y2 - y1;
        double dd = LITTLE_D;
        if (!(fabs(dy) < LITTLE_D))
            dd = dy;
        double k = -dx / dd;
        double a = atan(-1.0 / k);
        o = &s_obj[n];
        double l = vlsqrt(k * k + 1.0);
        double x = o->d152;
        if ((x2 < x && x1 < x) || (x < x2 && x < x1)) {
            double y = o->d160;
            if ((y2 < y && y1 < y) || (y < y2 && y < y1))
                continue;
        }
        if (y2 > y1 && (y2 < o->d160 - o->d288 || o->d160 + o->d288 < y1))
            continue;
        if (y2 < y1 && (y1 < o->d160 - o->d288 || y2 > o->d160 + o->d288))
            continue;
        if (x1 < x2 && (x2 < x - o->d288 || x + o->d288 < x1))
            continue;
        if (x2 < x1 && (x1 < x - o->d288 || x + o->d288 < x2))
            continue;
        double y = o->d160;
        double d = (k * ((dy / dx) * x2 - y2) + (x + k * y)) / l;
        if (d > 0.0) {
            if (d - o->d288 > 0.0)
                continue;
        } else if (d + o->d288 < 0.0)
            continue;
        double aa = fabs(a);
        if (aa < LITTLE_RAD || fabs(a - 3.141592653589793) < LITTLE_RAD) {
            use_tb = s_obj[i].i0;
            o->d160 = y + o->d176 * S_movin;
        } else if (fabs(aa - 1.5707963267948966) < LITTLE_RAD
                   || fabs(aa - 4.71238898038469) < LITTLE_RAD) {
            use_tb = s_obj[i].i0;
            o->d152 = x + o->d168 * S_movin;
        } else {
            double s = sin(a);
            double c = cos(a);
            use_tb = s_obj[i].i0;
            double u = -(c * o->d176 - s * o->d168);
            o->d160 -= S_movin * (c * u);
            o->d152 = s * u * S_movin + x;
        }
    }
    return 0;
}

/* Object n hitting a board track (other than the one it rides) or the
 * top of a board or slope (other than its base): its velocity normal to
 * the track is reflected from the step-start velocity d312/d320 with
 * restitution 1 - d128, the tangential part kept, and its last step is
 * undone. use_tb becomes 1, or the board's kind 3/4.
 * (vendor: only the first 20 tracks are looked at; the level/vertical
 * test mixes in TB[tb_adj_n][4]; on a board or slope the tangential
 * step uses the angle TB[i][4], indexing the track table with the
 * object index.) */
int Tb_fun(int n)
{
    int i;
    S_OBJ* o;
    double x1 = 0, y1 = 0, x2 = 0, y2 = 0;

    for (i = 0; !(TB[i][0] == 0.0 && TB[i][1] == 0.0); ) {
        int k = sub_struct_name_to_index(TB_name[i]);
        if (sub_struct[k]->i4 != 0 && (tb_have != 1 || i != tb_adj_n)) {
            o = &s_obj[n];
            double x = o->d152;
            if ((TB[i][5] < x && TB[i][7] < x) || (x < TB[i][5] && x < TB[i][7])) {
                double y = o->d160;
                if ((TB[i][6] < y && TB[i][8] < y) || (y < TB[i][6] && y < TB[i][8]))
                    goto next;
            }
            if (TB[i][8] < TB[i][6] && (TB[i][6] < o->d160 - o->d288 || o->d160 + o->d288 < TB[i][8]))
                goto next;
            if (TB[i][6] < TB[i][8] && (TB[i][8] < o->d160 - o->d288 || TB[i][6] > o->d160 + o->d288))
                goto next;
            if (TB[i][7] < TB[i][5] && (TB[i][5] < x - o->d288 || x + o->d288 < TB[i][7]))
                goto next;
            if (TB[i][5] < TB[i][7] && (TB[i][7] < x - o->d288 || x + o->d288 < TB[i][5]))
                goto next;
            {
                double d = (x * TB[i][0] + o->d160 * TB[i][1] + TB[i][2]) / TB[i][3];
                if (d > 0.0) {
                    if (d - o->d288 > 0.0)
                        goto next;
                } else if (0.0 > d + o->d288)
                    goto next;
                double a = TB[i][4];
                double ta = TB[tb_adj_n][4];
                double aa = fabs(a);
                if (aa < LITTLE_RAD || fabs(ta - 3.141592653589793) < LITTLE_RAD) {
                    o->d160 -= o->d176 * S_movin;
                    o->d176 = -o->d320 * (1.0 - o->d128);
                    use_tb = 1;
                } else if (fabs(aa - 1.5707963267948966) < LITTLE_RAD
                           || fabs(fabs(ta) - 4.71238898038469) < LITTLE_RAD) {
                    double vx = o->d168;
                    use_tb = 1;
                    o->d152 = x - vx * S_movin;
                    o->d168 = -o->d312 * (1.0 - o->d128);
                } else {
                    double c = cos(a);
                    double s = sin(a);
                    double u = -(c * o->d176 - o->d168 * s);
                    double w = -(c * o->d320 - o->d312 * s) * (1.0 - o->d128);
                    double z = c * o->d312 + s * o->d320;
                    o->d176 = s * z + c * w;
                    o->d152 = x - s * u * S_movin;
                    o->d160 = o->d160 + S_movin * (c * u);
                    o->d168 = c * z - s * w;
                    use_tb = 1;
                }
            }
        }
next:
        i++;
        if (i == 20)
            break;
    }
    for (i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if ((tb_have == 3 || tb_have == 4) && i == tb_adj_n && s_obj[i].i0 == tb_have)
            continue;
        if ((unsigned)(s_obj[i].i0 - 3) >= 2)
            continue;
        VLM_TB_BASE_LINE((&s_obj[i]), x1, y1, x2, y2)
        double dx = x2 - x1;
        double ndx = -dx;
        if (fabs(dx) < LITTLE_D) {
            dx = 1e-70;
            ndx = -1e-70;
        }
        double dd = LITTLE_D;
        double dy = y2 - y1;
        if (!(fabs(dy) < LITTLE_D))
            dd = dy;
        double k = ndx / dd;
        double a = atan(-1.0 / k);
        o = &s_obj[n];
        double l = vlsqrt(1.0 + k * k);
        double x = o->d152;
        if ((x > x2 && x1 < x) || (x < x2 && x < x1)) {
            double y = o->d160;
            if ((y2 < y && y1 < y) || (y < y2 && y1 > y))
                continue;
        }
        if (y2 > y1 && (y2 < o->d160 - o->d288 || o->d160 + o->d288 < y1))
            continue;
        if (y2 < y1 && (y1 < o->d160 - o->d288 || o->d160 + o->d288 < y2))
            continue;
        if (x1 < x2 && (x2 < x - o->d288 || x + o->d288 < x1))
            continue;
        if (x2 < x1 && (x1 < x - o->d288 || x + o->d288 < x2))
            continue;
        double y = o->d160;
        double d = (k * ((dy / dx) * x2 - y2) + (x + k * y)) / l;
        if (d > 0.0) {
            if (0.0 < d - o->d288)
                continue;
        } else if (o->d288 + d < 0.0)
            continue;
        double aa = fabs(a);
        if (aa < LITTLE_RAD || fabs(a - 3.141592653589793) < LITTLE_RAD) {
            use_tb = s_obj[i].i0;
            o->d160 = y - o->d176 * S_movin;
            o->d176 = -o->d320 * (1.0 - o->d128);
        } else if (fabs(aa - 1.5707963267948966) < LITTLE_RAD
                   || fabs(aa - 4.71238898038469) < LITTLE_RAD) {
            o->d152 = x - o->d168 * S_movin;
            use_tb = s_obj[i].i0;
            o->d168 = -o->d312 * (1.0 - o->d128);
        } else {
            double ta = TB[i][4];
            double s1 = sin(ta);
            double c1 = cos(ta);
            double c2 = cos(a);
            double s2 = sin(a);
            double u = -(c1 * o->d176 - o->d168 * s1);
            double w = -(c2 * o->d320 - o->d312 * s2) * (1.0 - o->d128);
            double z = s2 * o->d320 + c2 * o->d312;
            o->d176 = s2 * z + c2 * w;
            o->d152 = x - s1 * u * S_movin;
            o->d160 += S_movin * (c1 * u);
            o->d168 = c2 * z - s2 * w;
            use_tb = s_obj[i].i0;
        }
    }
    return 0;
}

/* 1 if object n touches an enabled board track. */
int tb_get_no_n(int n)
{
    for (int i = 0; !(TB[i][0] == 0.0 && TB[i][1] == 0.0); i++) {
        int k = sub_struct_name_to_index(TB_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        if ((TB[i][5] < s_obj[n].d152 && TB[i][7] < s_obj[n].d152) || (s_obj[n].d152 < TB[i][5] && s_obj[n].d152 < TB[i][7])) {
            double y = s_obj[n].d160;
            if ((TB[i][6] < y && TB[i][8] < y) || (y < TB[i][6] && y < TB[i][8]))
                continue;
        }
        if (TB[i][8] < TB[i][6] && (TB[i][6] < s_obj[n].d160 - s_obj[n].d288 || s_obj[n].d160 + s_obj[n].d288 < TB[i][8]))
            continue;
        if (TB[i][6] < TB[i][8] && (TB[i][8] < s_obj[n].d160 - s_obj[n].d288 || s_obj[n].d160 + s_obj[n].d288 < TB[i][6]))
            continue;
        if (TB[i][7] < TB[i][5] && (TB[i][5] < s_obj[n].d152 - s_obj[n].d288 || s_obj[n].d152 + s_obj[n].d288 < TB[i][7]))
            continue;
        if (TB[i][5] < TB[i][7] && (TB[i][7] < s_obj[n].d152 - s_obj[n].d288 || s_obj[n].d152 + s_obj[n].d288 < TB[i][5]))
            continue;
        double d = (s_obj[n].d152 * TB[i][0] + TB[i][1] * s_obj[n].d160 + TB[i][2]) / TB[i][3];
        if (d > 0.0) {
            if (!(d - s_obj[n].d288 > 0.0))
                return 1;
        } else if (!(d + s_obj[n].d288 < 0.0))
            return 1;
    }
    return 0;
}

/* A block stuck to a board (i80 1, not glued: i92 != 1) that a rope
 * moves starts sliding. */
#define VLM_UNSTICK(p) \
    if ((p)->i0 == 2 && (p)->i80 == 1 && (p)->i92 != 1) \
        (p)->i80 = 0;

/* Ropes between two objects (E_SH, through the pulleys e_sh_hua_lun)
 * that are longer than their length [2] (by over 1/1000 of it) pull
 * their ends back together, each end by the other's share of the mass;
 * an end on a track (tb_get_no_n, ct_get_no_n) is not moved by the
 * rope over pulleys, and a plain rope only moves object n. */
int each_sh_position(int n)
{
    for (int i = 0; i < 20; i++) {
        if (E_SH[i][3] < 0.1)
            return 0;
        int k = sub_struct_name_to_index(E_SH_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        int a = (int)E_SH[i][0];
        int b;
        if (n == a)
            b = (int)E_SH[i][1];
        else {
            b = a;
            if (n != (int)E_SH[i][1])
                continue;
        }
        if (e_sh_hua_lun[i].i80 == 0) {
            double dx = s_obj[b].d152 - s_obj[n].d152;
            double dy = s_obj[b].d160 - s_obj[n].d160;
            double L = sqrt(pow2(dx, 2) + pow2(dy, 2));
            double r = E_SH[i][2];
            if (L <= r)
                continue;
            if (L - r > r / 1000.0) {
                double m = s_obj[b].d216;
                if (fabs(L) > LITTLE_D) {
                    double e = m / (m + s_obj[n].d216) * (L - r);
                    s_obj[n].d152 += (dx * e) / L;
                    s_obj[n].d160 = s_obj[n].d160 + (e * dy) / L;
                }
                VLM_UNSTICK((&s_obj[n]))
                if (tb_get_no_n(b) == 0)
                    ct_get_no_n(b);
            }
            continue;
        }
        int p = e_sh_hua_lun[i].i0[0];
        double len = 0.0 + sqrt(pow2(s_obj[a].d152 - hua_lun[p].d8, 2)
                          + pow2(s_obj[a].d160 - hua_lun[p].d16, 2));
        int m;
        for (m = 0; m < e_sh_hua_lun[i].i80 - 1; m++) {
            int p0 = e_sh_hua_lun[i].i0[m];
            int p1 = e_sh_hua_lun[i].i0[1 + m];
            len += sqrt(pow2(hua_lun[p0].d8 - hua_lun[p1].d8, 2)
                             + pow2(hua_lun[p0].d16 - hua_lun[p1].d16, 2));
        }
        p = e_sh_hua_lun[i].i0[e_sh_hua_lun[i].i80 - 1];
        int ob = (int)E_SH[i][1];
        double len2 = sqrt(pow2(s_obj[ob].d152 - hua_lun[p].d8, 2)
                           + pow2(s_obj[ob].d160 - hua_lun[p].d16, 2));
        if (len + len2 <= E_SH[i][2])
            continue;
        p = e_sh_hua_lun[i].i0[0];
        int oa = (int)E_SH[i][0];
        double dya = hua_lun[p].d16 - s_obj[oa].d160;
        double e = (len2 + len) - E_SH[i][2];
        double dxa = hua_lun[p].d8 - s_obj[oa].d152;
        double da = sqrt(pow2(dxa, 2) + pow2(dya, 2));
        double uax, uay;
        if (!(fabs(da) > LITTLE_D)) {
            uay = 0.0;
            uax = 0.0;
        } else {
            uay = dya / da;
            uax = dxa / da;
        }
        ob = (int)E_SH[i][1];
        p = e_sh_hua_lun[i].i0[e_sh_hua_lun[i].i80 - 1];
        double dyb = hua_lun[p].d16 - s_obj[ob].d160;
        double dxb = hua_lun[p].d8 - s_obj[ob].d152;
        double db = sqrt(pow2(dxb, 2) + pow2(dyb, 2));
        double ubx, uby;
        if (!(fabs(db) > LITTLE_D)) {
            uby = 0.0;
            ubx = 0.0;
        } else {
            uby = dyb / db;
            ubx = dxb / db;
        }
        if (!(e > E_SH[i][2] / 1000.0))
            continue;
        oa = (int)E_SH[i][0];
        ob = (int)E_SH[i][1];
        S_OBJ* A = &s_obj[oa];
        double M = A->d216 + s_obj[ob].d216;
        double ea = s_obj[ob].d216 / M * e;
        double eb = e * (A->d216 / M);
        if (n == oa) {
            A->d152 = ea * uax + A->d152;
            A->d160 = ea * uay + A->d160;
            VLM_UNSTICK(A)
            if (tb_get_no_n(ob) == 0 && ct_get_no_n((int)E_SH[i][1]) == 0) {
                S_OBJ* B = &s_obj[(int)E_SH[i][1]];
                B->d152 += ubx * eb;
                B->d160 += uby * eb;
                VLM_UNSTICK(B)
            }
        }
        if (n == (int)E_SH[i][1]) {
            s_obj[n].d152 += ubx * eb;
            s_obj[n].d160 += eb * uby;
            if (tb_get_no_n((int)E_SH[i][0]) == 0 && ct_get_no_n((int)E_SH[i][0]) == 0) {
                S_OBJ* C = &s_obj[(int)E_SH[i][0]];
                C->d160 = C->d160 + uay * ea;
                C->d152 = C->d152 + ea * uax;
            }
        }
    }
    return 0;
}

/* Taut ropes between two objects (E_SH) moving apart: the velocity
 * components along the rope become their common momentum-weighted
 * value (a plain rope; over pulleys the components along each end's
 * last segment), the components across are kept. have_each_sh notes
 * that one acted. (vendor: some angles, asin of the velocity and of
 * the segment, are computed and not used.) */
int each_Sh(int n)
{
    have_each_sh = 0;
    for (int i = 0; i < 20; i++) {
        if (E_SH_name[i] == "")
            return 0;
        int k = sub_struct_name_to_index(E_SH_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        int b;
        int a = (int)E_SH[i][0];
        if (a == n)
            b = (int)E_SH[i][1];
        else {
            b = a;
            if ((int)E_SH[i][1] != n)
                continue;
        }
        if (e_sh_hua_lun[i].i80 == 0) {
            double dx = s_obj[b].d152 - s_obj[n].d152;
            double dy = s_obj[b].d160 - s_obj[n].d160;
            double L = sqrt(pow2(dx, 2) + pow2(dy, 2));
            if (L < E_SH[i][2])
                continue;
            double vx = s_obj[n].d168;
            double vy = s_obj[n].d176;
            double v = sqrt(pow2(vx, 2) + pow2(vy, 2));
            double va, ra;
            if (fabs(vy) < LITTLE_D) {
                if (vx >= 0.0)
                    va = 0.0;
                else
                    va = 3.141592653589793;
            } else {
                va = asin(vy / v);
                if (vx < 0.0)
                    va = 3.141592653589793 - va;
                if (va < 0.0)
                    va = 6.283185307179586 + va;
            }
            if (!(fabs(dy) < LITTLE_D)) {
                ra = asin(dy / L);
                if (dx < 0.0)
                    ra = 3.141592653589793 - ra;
                ra += 3.141592653589793;
                if (ra < 0.0)
                    ra += 6.283185307179586;
            } else {
                if (dx >= 0.0)
                    ra = 3.141592653589793;
                else
                    ra = 6.283185307179586;
            }
            if (ra >= 6.283185307179586)
                ra -= 6.283185307179586;
            ra -= 3.141592653589793;
            if (ra < 0.0)
                ra += 6.283185307179586;
            if (!(fabs(ra - va) < 1.5707963267948966)
                && !(fabs((6.283185307179586 + ra) - va) < 1.5707963267948966)
                && !(fabs((ra - 6.283185307179586) - va) < 1.5707963267948966)) {
                if (L != 0.0) {
                    double ux = dx / L;
                    double uy = dy / L;
                    double nuy = -uy;
                    double vn = ((uy * s_obj[n].d176 + ux * s_obj[n].d168) * s_obj[n].d216
                                 + (ux * s_obj[b].d168 + s_obj[b].d176 * uy) * s_obj[b].d216)
                                / (s_obj[n].d216 + s_obj[b].d216);
                    double to = s_obj[n].d176 * ux + nuy * s_obj[n].d168;
                    double tb = s_obj[b].d168 * nuy + s_obj[b].d176 * ux;
                    s_obj[n].d168 = vn * ux + nuy * to;
                    s_obj[b].d168 = vn * ux + nuy * tb;
                    s_obj[n].d176 = uy * vn + ux * to;
                    s_obj[b].d176 = uy * vn + ux * tb;
                }
                have_each_sh = 1;
            }
            continue;
        }
        int p = e_sh_hua_lun[i].i0[0];
        double len = sqrt(pow2(s_obj[a].d152 - hua_lun[p].d8, 2)
                          + pow2(s_obj[a].d160 - hua_lun[p].d16, 2)) + 0.0;
        int m;
        for (m = 0; m < e_sh_hua_lun[i].i80 - 1; m++) {
            int p0 = e_sh_hua_lun[i].i0[m];
            int p1 = e_sh_hua_lun[i].i0[m + 1];
            len = sqrt(pow2(hua_lun[p0].d8 - hua_lun[p1].d8, 2)
                             + pow2(hua_lun[p0].d16 - hua_lun[p1].d16, 2)) + len;
        }
        int ob = (int)E_SH[i][1];
        p = e_sh_hua_lun[i].i0[e_sh_hua_lun[i].i80 - 1];
        double len2 = sqrt(pow2(s_obj[ob].d152 - hua_lun[p].d8, 2)
                           + pow2(s_obj[ob].d160 - hua_lun[p].d16, 2));
        if (len2 + len < E_SH[i][2])
            continue;
        int oa = (int)E_SH[i][0];
        double vy = s_obj[oa].d176;
        double v = sqrt(pow2(s_obj[oa].d168, 2) + pow2(vy, 2));
        if (!(fabs(vy) < LITTLE_D))
            asin(vy / v);
        p = e_sh_hua_lun[i].i0[0];
        oa = (int)E_SH[i][0];
        double uay;
        double dxa = hua_lun[p].d8 - s_obj[oa].d152;
        double dya = hua_lun[p].d16 - s_obj[oa].d160;
        double da = sqrt(pow2(dxa, 2) + pow2(dya, 2));
        if (fabs(dya) < LITTLE_D)
            uay = dya / da;
        else {
            uay = dya / da;
            asin(uay);
        }
        double uax = dxa / da;
        ob = (int)E_SH[i][1];
        oa = (int)E_SH[i][0];
        double avx = s_obj[oa].d168;
        double avy = s_obj[oa].d176;
        double an = uax * avx + s_obj[oa].d176 * uay;
        vy = s_obj[ob].d176;
        double vb = sqrt(pow2(s_obj[ob].d168, 2) + pow2(vy, 2));
        if (!(fabs(vy) < LITTLE_D))
            asin(vy / vb);
        ob = (int)E_SH[i][1];
        p = e_sh_hua_lun[i].i0[e_sh_hua_lun[i].i80 - 1];
        double dxb = hua_lun[p].d8 - s_obj[ob].d152;
        double dyb = hua_lun[p].d16 - s_obj[ob].d160;
        double db = sqrt(pow2(dxb, 2) + pow2(dyb, 2));
        double ubx = dxb / db;
        ob = (int)E_SH[i][1];
        double bvx = s_obj[ob].d168;
        double bvy = s_obj[ob].d176;
        double bn = (dyb / db) * bvy + bvx * ubx;
        if (!(bn + an > 0.0)) {
            oa = (int)E_SH[i][0];
            double vn = (s_obj[oa].d216 * an - bn * s_obj[ob].d216)
                        / (s_obj[oa].d216 + s_obj[ob].d216);
            double ta = (-dya / da) * avx + uax * avy;
            have_each_sh = 1;
            double tb = (-dyb / db) * bvx + ubx * bvy;
            s_obj[oa].d168 = (-dya / da) * ta + uax * vn;
            s_obj[oa].d176 = ta * uax + uay * vn;
            s_obj[ob].d168 = ubx * -vn + (-dyb / db) * tb;
            s_obj[ob].d176 = ubx * tb + (dyb / db) * -vn;
        }
    }
    return 0;
}

/* Ropes from a fixed point (SH [0..1], over the nails sh_ding) to
 * object n, stretched past their length [2]: the object is put back at
 * the rope's length (times 1.000000000000001) from the anchor or the
 * last nail. (vendor: offsets over 1e70 count as 0; the loop ends at
 * an empty name only.) */
void f_Sh_position(int n)
{
    for (int i = 0; SH_name[i] != ""; i++) {
        int k = sub_struct_name_to_index(SH_name[i]);
        if (sub_struct[k]->i4 == 0 || (int)SH[i][5] != n)
            continue;
        double dx, dy, len, r;
        if (sh_ding[i].i400 == 0) {
            dx = s_obj[n].d152 - SH[i][0];
            dy = s_obj[n].d160 - SH[i][1];
        } else {
            dx = s_obj[n].d152 - ding_zi[sh_ding[i].i0[sh_ding[i].i400 - 1]].d8;
            dy = s_obj[n].d160 - ding_zi[sh_ding[i].i0[sh_ding[i].i400 - 1]].d16;
        }
        if (dx > 1e+70)
            dx = 0.0;
        if (dy > 1e+70)
            dy = 0.0;
        double L = sqrt(pow2(dx, 2) + pow2(dy, 2));
        if (sh_ding[i].i400 == 0) {
            len = SH[i][2];
        } else {
            len = sqrt(pow2(SH[i][0] - ding_zi[sh_ding[i].i0[0]].d8, 2) + pow2(SH[i][1] - ding_zi[sh_ding[i].i0[0]].d16, 2)) + 0.0;
            for (int m = 0; m < sh_ding[i].i400 - 1; m++) {
                int p0 = sh_ding[i].i0[m];
                int p1 = sh_ding[i].i0[m + 1];
                len += sqrt(pow2(ding_zi[p0].d8 - ding_zi[p1].d8, 2)
                                 + pow2(ding_zi[p0].d16 - ding_zi[p1].d16, 2));
            }
        }
        if (L <= s_obj[n].d288)
            continue;
        if (sh_ding[i].i400 == 0) {
            r = SH[i][2];
            if (L < r)
                continue;
            if (fabs(L) > LITTLE_D) {
                s_obj[n].d152 = SH[i][0] + ((dx * r) / L) * 1.000000000000001;
                s_obj[n].d160 = SH[i][1] + ((dy * r) / L) * 1.000000000000001;
            }
        } else {
            r = SH[i][2] - len;
            if (L < r)
                continue;
            if (fabs(L) > LITTLE_D) {
                s_obj[n].d152 = ding_zi[sh_ding[i].i0[sh_ding[i].i400 - 1]].d8 + ((dx * r) / L) * 1.000000000000001;
                s_obj[n].d160 = ding_zi[sh_ding[i].i0[sh_ding[i].i400 - 1]].d16 + ((dy * r) / L) * 1.000000000000001;
            }
        }
        VLM_UNSTICK((&s_obj[n]))
    }
}

/* Ropes from a fixed point to object n, taut, with the object moving
 * away from the anchor: its velocity is turned along the tangent
 * (keeping the component across the rope). */
int f_Sh(int n)
{
    if (SH[0][3] == 0.0)
        return 0;
    int i = 0;
    do {
        int k = sub_struct_name_to_index(SH_name[i]);
        if (sub_struct[k]->i4 != 0 && SH[i][5] == (double)n) {
            double dx, dy, len;
            if (sh_ding[i].i400 == 0) {
                dx = s_obj[n].d152 - SH[i][0];
                dy = s_obj[n].d160 - SH[i][1];
            } else {
                dx = s_obj[n].d152 - ding_zi[sh_ding[i].i0[sh_ding[i].i400 - 1]].d8;
                dy = s_obj[n].d160 - ding_zi[sh_ding[i].i0[sh_ding[i].i400 - 1]].d16;
            }
            if (dx > 1e+70)
                dx = 0.0;
            if (dy > 1e+70)
                dy = 0.0;
            double L = sqrt(pow2(dx, 2) + pow2(dy, 2));
            if (sh_ding[i].i400 == 0) {
                len = SH[i][2];
            } else {
                int p = sh_ding[i].i0[0];
                len = sqrt(pow2(SH[i][0] - ding_zi[p].d8, 2) + pow2(SH[i][1] - ding_zi[p].d16, 2)) + 0.0;
                for (int m = 0; m < sh_ding[i].i400 - 1; m++) {
                    int p0 = sh_ding[i].i0[m];
                    int p1 = sh_ding[i].i0[m + 1];
                    len += sqrt(pow2(ding_zi[p0].d8 - ding_zi[p1].d8, 2)
                                     + pow2(ding_zi[p0].d16 - ding_zi[p1].d16, 2));
                }
            }
            if (!(L <= s_obj[n].d288)) {
                double r;
                if (sh_ding[i].i400 == 0)
                    r = SH[i][2];
                else
                    r = SH[i][2] - len;
                if (!(L < r)) {
                    double vx = s_obj[n].d168;
                    double vy = s_obj[n].d176;
                    double v = sqrt(pow2(vx, 2) + pow2(vy, 2));
                    if (!(fabs(v) <= LITTLE_D)) {
                        double ra, rb, va;
                        if (fabs(vy) < LITTLE_D) {
                            if (vx >= 0.0)
                                va = 0.0;
                            else
                                va = 3.141592653589793;
                        } else {
                            va = asin(vy / v);
                            if (vx < 0.0)
                                va = 3.141592653589793 - va;
                            if (va < 0.0)
                                va += 6.283185307179586;
                        }
                        if (fabs(dy) < LITTLE_D) {
                            if (dx >= 0.0) {
                                rb = -3.141592653589793;
                                ra = 0.0;
                            } else {
                                ra = 3.141592653589793;
                                rb = 0.0;
                            }
                        } else {
                            ra = asin(dy / L);
                            if (dx < 0.0)
                                ra = 3.141592653589793 - ra;
                            if (ra < 0.0)
                                ra += 6.283185307179586;
                            rb = ra - 3.141592653589793;
                        }
                        if (rb < 0.0)
                            rb += 6.283185307179586;
                        if (!(fabs(rb - va) < 1.5707963267948966)
                            && !(fabs((6.283185307179586 + rb) - va) < 1.5707963267948966)
                            && !(fabs((rb - 6.283185307179586) - va) < 1.5707963267948966)) {
                            double c = cos(va - (ra + 1.5707963267948966));
                            s_obj[n].d176 = (dx * (v * c)) / L;
                            s_obj[n].d168 = (dy * -(v * c)) / L;
                        }
                    }
                }
            }
        }
        i++;
    } while (SH[i][3] != 0.0);
    return 0;
}

/* Springs between two objects (E_TH: rest length [2], stiffness [3],
 * kind [4]: 1 pulls only, 2 pushes only) on object n; the force is
 * noted in S_OBJ_FORCE d336/d496. (vendor: offsets over 1e70 count as
 * 0; the loop ends at an empty name only.) */
void each_Th(int n)
{
    for (int i = 0; E_TH_name[i] != ""; i++) {
        int k = sub_struct_name_to_index(E_TH_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        int b;
        if ((int)E_TH[i][0] == n)
            b = (int)E_TH[i][1];
        else if ((int)E_TH[i][1] == n)
            b = (int)E_TH[i][0];
        else
            continue;
        double dy = s_obj[n].d160 - s_obj[b].d160;
        double dx = s_obj[n].d152 - s_obj[b].d152;
        if (dx > 1e+70)
            dx = 0.0;
        if (dy > 1e+70)
            dy = 0.0;
        double L = sqrt(pow2(dx, 2) + pow2(dy, 2));
        double e = E_TH[i][2] - L;
        if (fabs(e) < LITTLE_D)
            continue;
        if ((e <= 0.0 && (int)E_TH[i][4] == 2) || (e >= 0.0 && (int)E_TH[i][4] == 1))
            continue;
        double f = e * E_TH[i][3];
        if (L < LITTLE_D) {
            s_obj_force[n].d336[i] = 0;
            s_obj_force[n].d496[i] = 0;
        } else {
            s_obj_force[n].d336[i] = dx * f / L;
            s_obj_force[n].d496[i] = dy * f / L;
        }
        s_obj[n].d200 += s_obj_force[n].d336[i];
        s_obj[n].d208 += s_obj_force[n].d496[i];
    }
}

/* Springs from a fixed point (TH [0..1], rest length [2], stiffness
 * [3], kind [4] as in each_Th) to object n, unless it covers the
 * anchor; the force is noted in S_OBJ_FORCE d16/d176. */
void f_Th(int n)
{
    for (int i = 0; TH_name[i] != ""; i++) {
        int k = sub_struct_name_to_index(TH_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        if ((int)TH[i][5] != n)
            continue;
        double dy = s_obj[n].d160 - TH[i][1];
        double dx = s_obj[n].d152 - TH[i][0];
        if (dx > 1e+70)
            dx = 0.0;
        if (dy > 1e+70)
            dy = 0.0;
        double L = sqrt(pow2(dx, 2) + pow2(dy, 2));
        if (L <= s_obj[n].d288)
            continue;
        double e = TH[i][2] - L;
        if (fabs(e) < LITTLE_D)
            continue;
        if ((e <= 0.0 && (int)TH[i][4] == 2) || (e >= 0.0 && (int)TH[i][4] == 1))
            continue;
        double f = e * TH[i][3];
        if (L < LITTLE_D) {
            s_obj_force[n].d16[i] = 0;
            s_obj_force[n].d176[i] = 0;
        } else {
            s_obj_force[n].d16[i] = dx * f / L;
            s_obj_force[n].d176[i] = dy * f / L;
        }
        s_obj[n].d200 += s_obj_force[n].d16[i];
        s_obj[n].d208 += s_obj_force[n].d176[i];
    }
}

/* The Lorentz force of the magnetic fields BA (strength [4]: under 5 a
 * rectangle [0..3], over 5 a circle in that box; factor [5]) of the
 * enabled sub-structures on object n, at right angles to its velocity.
 * A resting object gets nothing. (vendor: with no field rows the speed
 * divided by is uninitialised; here it is 1, and 0 is added.) */
int f_BA(int n)
{
    double v;                    /* (vendor: not set when there is no field) */
    double s = 0.0;
    for (int i = 0; BA_name[i] != ""; i++) {
        v = sqrt(pow2(s_obj[n].d168, 2) + pow2(s_obj[n].d176, 2));
        if (v < LITTLE_D)
            return 0;
        int k = sub_struct_name_to_index(BA_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        if (fabs(BA[i][4]) < 5.0) {
            if (s_obj[n].d152 >= BA[i][0] && s_obj[n].d152 <= BA[i][2] && s_obj[n].d160 >= BA[i][1] && s_obj[n].d160 <= BA[i][3])
                s = s - v * (BA[i][4] * s_obj[n].d224 / fabs(BA[i][4]) * BA[i][5]);
        } else if (fabs(BA[i][4]) > 5.0) {
            double d = sqrt(pow2(s_obj[n].d152 - (BA[i][0] + BA[i][2]) * 0.5, 2) + pow2(s_obj[n].d160 - (BA[i][1] + BA[i][3]) * 0.5, 2));
            if (d < (BA[i][2] - BA[i][0]) * 0.5)
                s = s - v * (BA[i][4] * s_obj[n].d224 / fabs(BA[i][4]) * BA[i][5]);
        }
    }
    s_obj[n].d200 = s_obj[n].d200 - s * s_obj[n].d176 / v;
    s_obj[n].d208 = s_obj[n].d208 + s * s_obj[n].d168 / v;
    return 0;
}

/* The uniform electric fields EA (rectangle [0..3], direction [4],
 * strength [5]) of the enabled sub-structures on object n. */
void f_EA(int n)
{
    for (int i = 0; EA_name[i] != ""; i++) {
        int k = sub_struct_name_to_index(EA_name[i]);
        S_OBJ* o = &s_obj[n];
        if (sub_struct[k]->i4 != 0 && EA[i][0] <= o->d152 && o->d152 <= EA[i][2]
            && EA[i][1] <= o->d160 && o->d160 <= EA[i][3]) {
            double f = EA[i][5] * o->d224;
            double a = EA[i][4];
            o->d200 = o->d200 + f * cos(a);
            o->d208 = o->d208 + f * sin(a);
        }
    }
}

/* Rods between two objects (E_GAN): the velocity components along the
 * rod become their common momentum-weighted value, the components
 * across are kept. */
int each_gan(int n)
{
    for (int i = 0; i < 20; i++) {
        if (E_GAN[i][3] == 0.0)
            return 0;
        int k = sub_struct_name_to_index(E_GAN_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        int b;
        if ((int)E_GAN[i][0] == n)
            b = (int)E_GAN[i][1];
        else if ((int)E_GAN[i][1] == n)
            b = (int)E_GAN[i][0];
        else
            continue;
        double dx = s_obj[b].d152 - s_obj[n].d152;
        double dy = s_obj[b].d160 - s_obj[n].d160;
        double L = sqrt(pow2(dx, 2) + pow2(dy, 2));
        if (fabs(L) > LITTLE_D) {
            double c = dx / L;
            double s = dy / L;
            double ta = -s * s_obj[n].d168 + c * s_obj[n].d176;
            double va = c * s_obj[n].d168 + s * s_obj[n].d176;
            double tb = -s * s_obj[b].d168 + c * s_obj[b].d176;
            double vb = c * s_obj[b].d168 + s * s_obj[b].d176;
            double vn = (va * s_obj[n].d216 + vb * s_obj[b].d216) / (s_obj[n].d216 + s_obj[b].d216);
            s_obj[n].d168 = c * vn + -s * ta;
            s_obj[n].d176 = s * vn + c * ta;
            s_obj[b].d168 = c * vn + -s * tb;
            s_obj[b].d176 = s * vn + c * tb;
        }
    }
    return 0;
}

/* Rods from a fixed point (GAN [0..1], length [2]) to object n: it is
 * put at the rod's length from the anchor. (vendor: offsets over 1e70
 * count as 0; at the anchor itself only y is set, dividing by ~0.) */
int f_GAN_position(int n)
{
    for (int i = 0; ; i++) {
        if (GAN[i][3] == 0.0)
            break;
        int k = sub_struct_name_to_index(GAN_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        if (GAN[i][5] != n)
            continue;
        double dx = s_obj[n].d152 - GAN[i][0];
        double dy = s_obj[n].d160 - GAN[i][1];
        if (dx > 1e+70)
            dx = 0.0;
        if (dy > 1e+70)
            dy = 0.0;
        double L = sqrt(pow2(dx, 2) + pow2(dy, 2));
        if (fabs(L) > LITTLE_D)
            s_obj[n].d152 = GAN[i][0] + dx * GAN[i][2] / L;
        s_obj[n].d160 = GAN[i][1] + dy * GAN[i][2] / L;
        VLM_UNSTICK((&s_obj[n]))
    }
    return 0;
}

/* Rods from a fixed point to object n: its velocity is turned along
 * the tangent (keeping its component along it). (vendor: offsets over
 * 1e100 count as 0.) */
int f_gan(int n)
{
    for (int i = 0; ; i++) {
        if (GAN[i][3] == 0.0)
            break;
        int k = sub_struct_name_to_index(GAN_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        if (GAN[i][5] != n)
            continue;
        double dx = s_obj[n].d152 - GAN[i][0];
        double dy = s_obj[n].d160 - GAN[i][1];
        if (dx > 1e+100)
            dx = 0.0;
        double ady = fabs(dy);
        if (dy > 1e+100) {
            ady = 0.0;
            dy = 0.0;
        }
        double ta;
        double L = sqrt(pow2(dx, 2) + pow2(dy, 2));
        if (ady < LITTLE_D) {
            if (dx >= 0.0)
                ta = 1.5707963267948966;
            else
                ta = 4.71238898038469;
        } else {
            double a = asin(dy / L);
            if (dx < 0.0)
                a = 3.141592653589793 - a;
            ta = a + 1.5707963267948966;
        }
        double vy = s_obj[n].d176;
        double vx = s_obj[n].d168;
        double v = sqrt(pow2(vx, 2) + pow2(vy, 2));
        if (!(fabs(v) <= LITTLE_D)) {
            double va;
            if (fabs(vy) < LITTLE_D) {
                if (vx >= 0.0)
                    va = 0.0;
                else
                    va = 3.141592653589793;
            } else {
                va = asin(vy / v);
                if (vx < 0.0)
                    va = 3.141592653589793 - va;
            }
            double c = cos(va - ta);
            if (fabs(L) > LITTLE_D) {
                s_obj[n].d176 = (v * c * dx) / L;
                s_obj[n].d168 = (dy * -(v * c)) / L;
            }
        }
    }
    return 0;
}

/* As each_sh_position, without the 1/1000 slack, and a plain rope
 * also moves its other end (unless that is on a track). */
int need_each_sh_position(int n)
{
    S_OBJ* o = &s_obj[n];
    for (int i = 0; i < 20; i++) {
        if (E_SH[i][3] < 0.1)
            return 0;
        int k = sub_struct_name_to_index(E_SH_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        int a = (int)E_SH[i][0];
        int b;
        if (a == n)
            b = (int)E_SH[i][1];
        else {
            b = a;
            if (n != (int)E_SH[i][1])
                continue;
        }
        if (e_sh_hua_lun[i].i80 == 0) {
            S_OBJ* B = &s_obj[b];
            double dy = B->d160 - o->d160;
            double dx = B->d152 - o->d152;
            double L = sqrt(pow2(dy, 2) + pow2(dx, 2));
            if (L <= E_SH[i][2])
                continue;
            double e = L - E_SH[i][2];
            double mb = B->d216;
            double aL = fabs(L);
            double mo = o->d216;
            double M = mo + mb;
            if (aL > LITTLE_D) {
                double d = mb / M * e;
                o->d160 = (dy * d) / L + o->d160;
                o->d152 = o->d152 + (dx * d) / L;
            }
            VLM_UNSTICK(o)
            if (tb_get_no_n(b) == 0 && ct_get_no_n(b) == 0) {
                if (aL > LITTLE_D) {
                    double d = mo / M * e;
                    B->d160 -= (dy * d) / L;
                    B->d152 -= (dx * d) / L;
                }
                VLM_UNSTICK(B)
            }
            continue;
        }
        int m;
        int p = e_sh_hua_lun[i].i0[0];
        double len = 0.0 + sqrt(pow2(s_obj[a].d152 - hua_lun[p].d8, 2)
                          + pow2(s_obj[a].d160 - hua_lun[p].d16, 2));
        for (m = 0; m < e_sh_hua_lun[i].i80 - 1; m++) {
            int p0 = e_sh_hua_lun[i].i0[m];
            int p1 = e_sh_hua_lun[i].i0[1 + m];
            len = len + sqrt(pow2(hua_lun[p0].d8 - hua_lun[p1].d8, 2)
                             + pow2(hua_lun[p0].d16 - hua_lun[p1].d16, 2));
        }
        p = e_sh_hua_lun[i].i0[e_sh_hua_lun[i].i80 - 1];
        int ob = (int)E_SH[i][1];
        double len2 = sqrt(pow2(s_obj[ob].d152 - hua_lun[p].d8, 2)
                           + pow2(s_obj[ob].d160 - hua_lun[p].d16, 2));
        if (E_SH[i][2] >= len2 + len)
            continue;
        p = e_sh_hua_lun[i].i0[0];
        int oa = (int)E_SH[i][0];
        double dya = hua_lun[p].d16 - s_obj[oa].d160;
        double e = (len + len2) - E_SH[i][2];
        double dxa = hua_lun[p].d8 - s_obj[oa].d152;
        double uay, uax;
        double da = sqrt(pow2(dxa, 2) + pow2(dya, 2));
        if (!(fabs(da) > LITTLE_D)) {
            uax = 0.0;
            uay = 0.0;
        } else {
            uax = dxa / da;
            uay = dya / da;
        }
        p = e_sh_hua_lun[i].i0[e_sh_hua_lun[i].i80 - 1];
        ob = (int)E_SH[i][1];
        double uby, ubx;
        double dyb = hua_lun[p].d16 - s_obj[ob].d160;
        double dxb = hua_lun[p].d8 - s_obj[ob].d152;
        double db = sqrt(pow2(dxb, 2) + pow2(dyb, 2));
        if (fabs(db) > LITTLE_D) {
            uby = dyb / db;
            ubx = dxb / db;
        } else {
            uby = 0.0;
            ubx = 0.0;
        }
        oa = (int)E_SH[i][0];
        ob = (int)E_SH[i][1];
        double M = s_obj[oa].d216 + s_obj[ob].d216;
        double ea = e * (s_obj[ob].d216 / M);
        double eb = e * (s_obj[oa].d216 / M);
        if (oa == n) {
            s_obj[oa].d152 = s_obj[oa].d152 + uax * ea;
            s_obj[oa].d160 += uay * ea;
            VLM_UNSTICK((&s_obj[oa]))
            if (tb_get_no_n(ob) == 0 && ct_get_no_n((int)E_SH[i][1]) == 0) {
                S_OBJ* B = &s_obj[(int)E_SH[i][1]];
                B->d152 += ubx * eb;
                B->d160 += uby * eb;
                VLM_UNSTICK(B)
            }
        }
        if (n == (int)E_SH[i][1]) {
            o->d160 = eb * uby + o->d160;
            o->d152 += ubx * eb;
            if (tb_get_no_n((int)E_SH[i][0]) == 0 && ct_get_no_n((int)E_SH[i][0]) == 0) {
                S_OBJ* C = &s_obj[(int)E_SH[i][0]];
                C->d160 = uay * ea + C->d160;
                C->d152 += uax * ea;
            }
        }
    }
    return 0;
}

/* Finds the track object n rides: an enabled board track it touches
 * (tb_have 1, tb_adj_n the track) or else the top of a board or slope
 * (tb_have its kind 3/4, tb_adj_n the object); use_tb is reset. */
int tb_get_no(int n)
{
    int i;
    double x1 = 0, y1 = 0, x2 = 0, y2 = 0;

    tb_have = 0;
    use_tb = 0;
    for (i = 0; !(TB[i][0] == 0.0 && TB[i][1] == 0.0); i++) {
        int k = sub_struct_name_to_index(TB_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        S_OBJ* o = &s_obj[n];
        double x = o->d152;
        if ((x > TB[i][5] && TB[i][7] < x) || (TB[i][5] > x && x < TB[i][7])) {
            double y = o->d160;
            if ((y > TB[i][6] && TB[i][8] < y) || (y < TB[i][6] && TB[i][8] > y))
                continue;
        }
        if (TB[i][8] < TB[i][6] && (TB[i][6] < o->d160 - o->d288 || TB[i][8] > o->d160 + o->d288))
            continue;
        if (TB[i][6] < TB[i][8] && (o->d160 - o->d288 > TB[i][8] || o->d160 + o->d288 < TB[i][6]))
            continue;
        if (TB[i][5] > TB[i][7] && (x - o->d288 > TB[i][5] || TB[i][7] > x + o->d288))
            continue;
        if (TB[i][5] < TB[i][7] && (TB[i][7] < x - o->d288 || TB[i][5] > x + o->d288))
            continue;
        double d = (TB[i][0] * x + TB[i][1] * o->d160 + TB[i][2]) / TB[i][3];
        if (d > 0.0) {
            if (!(0.0 < d - o->d288)) {
                tb_adj_n = i;
                tb_have = 1;
                return 0;
            }
        } else if (!(d + o->d288 < 0.0)) {
            tb_adj_n = i;
            tb_have = 1;
            return 0;
        }
    }
    for (i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            return 0;
        if ((unsigned)(s_obj[i].i0 - 3) >= 2)
            continue;
        VLM_TB_BASE_LINE((&s_obj[i]), x1, y1, x2, y2)
        double dx = x2 - x1;
        double ndx = -dx;
        if (fabs(dx) < LITTLE_D) {
            ndx = -1e-70;
            dx = 1e-70;
        }
        double dy = y2 - y1;
        double dd = LITTLE_D;
        if (!(fabs(dy) < LITTLE_D))
            dd = dy;
        double k = ndx / dd;
        double l = vlsqrt(k * k + 1.0);
        S_OBJ* o = &s_obj[n];
        double x = o->d152;
        if ((x > x2 && x1 < x) || (x < x2 && x < x1)) {
            double y = o->d160;
            if ((y2 < y && y1 < y) || (y < y2 && y1 > y))
                continue;
        }
        if (y1 < y2 && (o->d160 - o->d288 > y2 || o->d288 + o->d160 < y1))
            continue;
        if (y2 < y1 && (o->d160 - o->d288 > y1 || y2 > o->d160 + o->d288))
            continue;
        if (x1 < x2 && (x - o->d288 > x2 || x1 > o->d288 + x))
            continue;
        if (x2 < x1 && (x - o->d288 > x1 || x2 > x + o->d288))
            continue;
        double d = (k * (dy / dx * x2 - y2) + (x + k * o->d160)) / l;
        if (d > 0.0) {
            if (!(0.0 < d - o->d288)) {
                tb_have = s_obj[i].i0;
                tb_adj_n = i;
                return 0;
            }
        } else if (!(0.0 > o->d288 + d)) {
            tb_adj_n = i;
            tb_have = s_obj[i].i0;
            return 0;
        }
    }
    return 0;
}
#undef VLM_TB_BASE_LINE

/* Rods between two objects (E_GAN, length [2]): both ends are moved
 * back to the rod's length, each by the other's share of the mass (the
 * other end not if it is on a track). */
int f_each_gan_position(int n)
{
    for (int i = 0; i < 20; i++) {
        if (E_GAN[i][3] == 0.0)
            return 0;
        int k = sub_struct_name_to_index(E_GAN_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        int b;
        if ((int)E_GAN[i][0] == n)
            b = (int)E_GAN[i][1];
        else if ((int)E_GAN[i][1] == n)
            b = (int)E_GAN[i][0];
        else
            continue;
        double dx = s_obj[b].d152 - s_obj[n].d152;
        double dy = s_obj[b].d160 - s_obj[n].d160;
        double L = sqrt(pow2(dx, 2) + pow2(dy, 2));
        double ux, uy;
        if (!(fabs(L) > LITTLE_D)) {
            ux = 0.0;
            uy = 0.0;
        } else {
            ux = dx / L;
            uy = dy / L;
        }
        double e = L - E_GAN[i][2];
        if (!(fabs(e) > LITTLE_D))
            continue;
        double mo = s_obj[n].d216;
        double M = s_obj[b].d216 + mo;
        double d = s_obj[b].d216 / M * e;
        s_obj[n].d152 += d * ux;
        s_obj[n].d160 += uy * d;
        VLM_UNSTICK((&s_obj[n]))
        if (tb_get_no_n(b) == 0 && ct_get_no_n(b) == 0) {
            double d2 = mo / M * e;
            s_obj[b].d152 = s_obj[b].d152 - ux * d2;
            s_obj[b].d160 = s_obj[b].d160 - uy * d2;
            VLM_UNSTICK((&s_obj[b]))
        }
    }
    return 0;
}
#undef VLM_UNSTICK

/* One time step S_movin = PHY_S of the whole experiment.
 *
 * The forces are cleared; the objects are taken in the order: movable
 * ones other than boards and slopes, blocks glued to a board (i92 1),
 * then boards and slopes (vendor: kinds other than 1..4 come twice).
 * The ropes' nails are worked out. Each active object then takes a
 * Heun (RK2) step: a provisional step with the forces at the start,
 * then, unless it is a block stuck to its base (i80 1), the forces at
 * the provisional position and the averaged acceleration from the
 * start state; the rope/rod/bump velocity constraints; the position
 * step from the averaged velocity (straight along a ridden track or
 * after a stop); the rope/rod/track position constraints; the
 * acceleration from the velocity change and the pixel position.
 * Then the blocks on boards and slopes follow their base, the
 * accelerations come from the step-start velocities, the static
 * tensions are worked out, and (running) a stuck block on a board or
 * slope rides along with it, starting to slide when the force exceeds
 * static friction; inactive objects go back to their edit state.
 * (vendor: the slope's static friction uses mukuai_ya of the slope's
 * index, not the block's.) */
int kernel()
{
    int order[50];
    int i, j, cnt, at;
    S_OBJ* o;

    double inv_s = 1.0 / PHY_S;
    double inv_e = 1.0 / ENLARGE;
    S_movin = PHY_S;
    for (i = 0; i < 50; i++) {
        o = &s_obj[i];
        if (o->i0 == 0)
            break;
        S_OBJ_FORCE* F = &s_obj_force[i];
        mukuai_ya[i] = 0;
        mukuai_moca[i] = 0;
        mukuai_xiemian_fy[i] = 0;
        if (o->c473 == 1) {
            for (j = 0; j < 20; j++) {
                F->d16[j] = 0;
                F->d176[j] = 0;
                F->d336[j] = 0;
                F->d496[j] = 0;
            }
        }
        if (o->c474 == 1) {
            for (j = 0; j < 20; j++) {
                F->d688[j] = 0;
                F->d848[j] = 0;
                F->d1008[j] = 0;
                F->d1168[j] = 0;
                F->d1328[j] = 0;
                F->d1488[j] = 0;
                F->d1648[j] = 0;
                F->d1808[j] = 0;
            }
        }
        F->d0 = 0;
        F->d8 = 0;
        F->i1992 = 0;
        F->d2000 = 0;
        F->d2008 = 0;
        F->i2024 = 0;
        F->d2032 = 0;
        F->d2040 = 0;
        F->i2056 = 0;
        F->d656 = 0;
        F->d664 = 0;
        F->d672 = 0;
        F->d680 = 0;
    }
    cnt = 0;
    for (i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if ((unsigned)(s_obj[i].i0 - 3) > 1 && s_obj[i].i92 != 1)
            order[cnt++] = i;
    }
    for (i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if (s_obj[i].i0 == 2 && s_obj[i].i92 == 1)
            order[cnt++] = i;
    }
    for (i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if ((unsigned)(s_obj[i].i0 - 1) > 1)
            order[cnt++] = i;
    }
    if ((int)SH[0][3] != 0) {
        i = 0;
        do
            set_sheng_ding_enable(i++);
        while ((int)SH[i][3] != 0);
        if ((int)SH[0][3] != 0) {
            i = 0;
            do
                jisuan_sheng_ding_c(i++, 1);
            while ((int)SH[i][3] != 0);
        }
    }
    for (at = 0; at < cnt; at++) {
        i = order[at];
        o = &s_obj[i];
        if (o->i116 == 0)
            continue;
        S_OBJ_FORCE* F = &s_obj_force[i];
        double fy0 = o->d280;
        double invm = 1.0 / o->d216;
        double m0 = o->d264;
        double x0 = o->d152;
        double y0 = o->d160;
        double vx0 = o->d168;
        double vy0 = o->d176;
        double a, b;
        int stopped;

        /* the provisional step */
        o->d200 = o->d272 + 0.0;
        v_stopped = 0;
        o->d216 = m0;
        o->d208 = fy0 + 0.0;
        if (EARTH_G)
            o->d208 = (fy0 + 0.0) - m0 * PHY_GG;
        F->d0 = o->d200;
        F->d8 = o->d208;
        if ((unsigned)(o->i0 - 1) < 2) {
            if (F_NEWTON)
                f_Newton(i);
            if (EACH_NEWTON)
                each_Newton(i);
            a = o->d200;
            b = o->d208;
            if (F_E)
                f_E(i);
            if (F_EA)
                f_EA(i);
            if (EACH_E)
                each_E(i);
            F->d656 = o->d200 - a;
            F->d664 = o->d208 - b;
            a = o->d200;
            b = o->d208;
            if (F_BA)
                f_BA(i);
            F->d672 = o->d200 - a;
            F->d680 = o->d208 - b;
            if (EACH_TH)
                each_Th(i);
            if (F_TH)
                f_Th(i);
            if (FORCE_Z)
                force_z(i);
            F->d8 = o->d208;
            F->d0 = o->d200;
            if (CT_FUN && o->i0 == 1) {
                ct_get_ddd(i);
                ct_moca_f(i);
            }
            if (o->i0 == 1) {
                tb_get_no(i);
                tb_moca_f(i);
            }
            if (RELATIVITY)
                Relativity(i);
        }
        o = &s_obj[i];
        if ((unsigned)(o->i0 - 2) < 3) {
            f_moca_with_mukuai(i);
            f_moca_with_ground(i);
        }
        o->d184 = invm * o->d200;
        o->d192 = invm * o->d208;
        o->d168 = o->d168 + S_movin * (invm * o->d200);
        o->d176 += S_movin * (invm * o->d208);
        stopped = v_stopped == 1;
        if (stopped) {
            o->d176 = 0;
            o->d168 = 0;
        }
        if ((unsigned)(o->i0 - 1) < 2) {
            if (F_SH)
                f_Sh(i);
            if (F_GAN)
                f_gan(i);
        }
        if (o->i0 == 1) {
            if (CT_FUN)
                Ct_fun_in(i);
            Tb_fun_in(i);
        }
        o = &s_obj[i];
        if ((unsigned)(o->i0 - 3) < 2)
            o->d176 = 0;

        if (!(o->i0 == 2 && o->i80 == 1)) {
            /* the corrector: forces at the provisional position */
            deal_mukuai_sudu(i, 1);
            if ((ct_have_ddd == 1 && CT_FUN == 1) || (tb_have == 1 && TB_FUN == 1)) {
                o->d152 = o->d152 + S_movin * o->d168;
                o->d160 = o->d160 + S_movin * o->d176;
            } else {
                o->d160 = o->d160 + S_movin * (o->d320 + o->d176) * 0.5;
                o->d152 = o->d152 + (o->d312 + o->d168) * S_movin * 0.5;
            }
            o = &s_obj[i];
            if ((unsigned)(o->i0 - 1) < 2) {
                if (F_SH)
                    f_Sh_position(i);
                if (F_GAN)
                    f_GAN_position(i);
                if (o->i0 == 1) {
                    Tb_fun(i);
                    Tb_fun_position(i);
                    if (CT_FUN) {
                        Ct_fun(i);
                        f_CT_position(i);
                    }
                }
            }
            o = &s_obj[i];
            o->d216 = o->d264;
            double ax1 = o->d184;
            double ay1 = o->d192;
            if (!start_key) {
                o->d152 = o->d232;
                o->d160 = o->d240;
                o->d168 = o->d248;
                o->d176 = o->d256;
            }
            o->d200 = o->d272 + 0.0;
            o->d208 = o->d280 + 0.0;
            if (EARTH_G)
                o->d208 = (o->d280 + 0.0) - o->d216 * PHY_GG;
            F->d0 = o->d200;
            F->d8 = o->d208;
            if ((unsigned)(o->i0 - 1) < 2) {
                if (F_NEWTON)
                    f_Newton(i);
                if (EACH_NEWTON)
                    each_Newton(i);
                if (F_E)
                    f_E(i);
                if (F_EA)
                    f_EA(i);
                if (EACH_E)
                    each_E(i);
                if (F_BA)
                    f_BA(i);
                if (EACH_TH)
                    each_Th(i);
                if (F_TH)
                    f_Th(i);
                if (FORCE_Z)
                    force_z(i);
                F->d8 = o->d208;
                F->d0 = o->d200;
                if (CT_FUN && o->i0 == 1) {
                    ct_get_ddd(i);
                    ct_moca_f(i);
                }
                if (o->i0 == 1) {
                    tb_get_no(i);
                    tb_moca_f(i);
                }
                if (RELATIVITY)
                    Relativity(i);
            }
            o = &s_obj[i];
            if ((unsigned)(o->i0 - 2) < 3) {
                f_moca_with_mukuai(i);
                f_moca_with_ground(i);
            }
            double ax = (ax1 + invm * o->d200) * 0.5;
            double ay = (ay1 + invm * o->d208) * 0.5;
            o->d152 = x0;
            o->d160 = y0;
            o->d184 = ax;
            o->d192 = ay;
            o->d168 = vx0 + S_movin * ax;
            o->d176 = vy0 + S_movin * ay;
            if (v_stopped == 1 || stopped == 1) {
                o->d176 = 0;
                o->d168 = 0;
            }
            if ((unsigned)(s_obj[i].i0 - 1) >= 2)
                goto tail;
        }
        /* the velocity constraints */
        if (F_SH)
            f_Sh(i);
        if (F_GAN)
            f_gan(i);
        if (EACH_SH)
            each_Sh(i);
        if (EACH_GAN)
            each_gan(i);
        if (BUMP)
            bump_mukuai(i);
        o = &s_obj[i];
        if (o->i0 == 1) {
            bump_ding(i);
            if (BUMP && o->i0 == 1 && o->i116 != 0) {
                for (j = 0; s_obj[j].i0 != 0; j++) {
                    if (i == j || s_obj[j].i116 == 0 || s_obj[j].i0 != 1)
                        continue;
                    double r = s_obj[j].d288 + o->d288;
                    if (fabs(s_obj[j].d152 - o->d152) > r)
                        continue;
                    double dy = s_obj[j].d160 - o->d160;
                    if (fabs(dy) > r)
                        continue;
                    double dy2 = dy * dy;
                    double r2 = r * r;
                    if (!(r2 < pow2(s_obj[j].d152 - o->d152, 2) + dy2))
                        bump(i, j);
                }
            }
            if (CT_FUN)
                Ct_fun_in(i);
            Tb_fun_in(i);
        }
tail:
        o = &s_obj[i];
        if ((unsigned)(o->i0 - 3) < 2)
            o->d176 = 0;
        deal_mukuai_sudu(i, 1);
        if ((ct_have_ddd == 1 && CT_FUN == 1) || (tb_have == 1 && TB_FUN == 1)
            || v_stopped == 1 || stopped == 1) {
            o->d152 = o->d152 + S_movin * o->d168;
            o->d160 = o->d160 + S_movin * o->d176;
        } else {
            o->d160 = o->d160 + S_movin * (o->d320 + o->d176) * 0.5;
            o->d152 = o->d152 + (o->d312 + o->d168) * S_movin * 0.5;
        }
        o = &s_obj[i];
        if ((unsigned)(o->i0 - 1) < 2) {
            if (F_SH)
                f_Sh_position(i);
            if (F_GAN)
                f_GAN_position(i);
            if (EACH_SH) {
                each_sh_position(i);
                if (EACH_SH && have_each_sh == 1) {
                    bool ball = false;
                    if (o->i0 == 1) {
                        for (int r = 0; r < 20; r++) {
                            if ((int)E_SH[r][3] == 0)
                                break;
                            if (i == (int)E_SH[r][0] && s_obj[(int)E_SH[r][1]].i0 == 1) {
                                ball = true;
                                break;
                            }
                            if (i == (int)E_SH[r][1] && s_obj[(int)E_SH[r][0]].i0 == 1) {
                                ball = true;
                                break;
                            }
                        }
                    }
                    if (!ball)
                        need_each_sh_position(i);
                    if (ball || s_obj[i].i0 == 1) {
                        if (tb_get_no_n(i) != 0 || ct_get_no_n(i) != 0)
                            need_each_sh_position(i);
                    }
                }
            }
            if (EACH_GAN)
                f_each_gan_position(i);
            if (s_obj[i].i0 == 1) {
                Tb_fun(i);
                Tb_fun_position(i);
                Tb_fun_in_position(i);
                if (CT_FUN) {
                    Ct_fun(i);
                    f_CT_position(i);
                }
            }
        }
        o = &s_obj[i];
        o->d184 = inv_s * (o->d168 - vx0);
        o->d192 = inv_s * (o->d176 - vy0);
        if (start_key != 1)
            continue;
        o->i352 = (int)(((double)CENTRY - inv_e * o->d160) + 0.5);
        o->i348 = (int)((double)CENTRX + inv_e * o->d152 + 0.5);
    }
    for (i = 0; i < 50; i++) {
        o = &s_obj[i];
        if (o->i0 == 2 && o->i80 != -1) {
            deal_mukuai_sudu(i, 1);
            deal_mukuai_positoin(i, 1);
            if (start_key == 1) {
                o->i348 = (int)((double)CENTRX + o->d152 / ENLARGE + 0.5);
                o->i352 = (int)(((double)CENTRY - o->d160 / ENLARGE) + 0.5);
            }
        }
    }
    for (i = 0; i < 50; i++) {
        o = &s_obj[i];
        if (o->i0 == 0)
            break;
        o->d184 = (o->d168 - o->d312) / S_movin;
        o->d192 = (o->d176 - o->d320) / S_movin;
    }
    ji_suan_jing_ding();
    if (!start_key)
        return 0;
    for (i = 0; i < 50; i++) {
        o = &s_obj[i];
        if (o->i0 == 0)
            break;
        if (o->i0 != 2 || o->i80 != 1)
            continue;
        int k = o->i72;
        if (s_obj[k].i0 == 3) {
            double bvx = s_obj[k].d168;
            double bvy = s_obj[k].d176;
            double bsx = s_obj[k].d312;
            double bsy = s_obj[k].d320;
            o->d184 = s_obj[k].d184;
            o->d192 = s_obj[k].d192;
            o->d152 = o->d296 + S_movin * (bsx + bvx) * 0.5;
            o->d160 = o->d304 + S_movin * (bsy + bvy) * 0.5;
            o->d168 = bvx;
            o->d176 = bvy;
            o->d312 = bsx;
            o->d320 = bsy;
            if (o->i92 == 1) {
                o->d152 = s_obj[k].d152 + o->d96;
                o->d160 = s_obj[k].d160 + o->d104;
            }
            o->i348 = (int)((double)CENTRX + o->d152 / ENLARGE + 0.5);
            o->i352 = (int)(((double)CENTRY - o->d160 / ENLARGE) + 0.5);
            if (o->i92 != 1 && !(o->d208 > -1e-10) && !(s_obj[k].d32 < 1e-10))
                o->i80 = 0;
        } else if (s_obj[k].i0 == 4) {
            double bsx = s_obj[k].d312;
            double bsy = s_obj[k].d320;
            double x = o->d296 + (bsx + s_obj[k].d168) * S_movin * 0.5;
            double y = o->d304 + S_movin * (bsy + s_obj[k].d176) * 0.5;
            o->d184 = s_obj[k].d184;
            o->d192 = s_obj[k].d192;
            o->d168 = s_obj[k].d168;
            o->d176 = s_obj[k].d176;
            o->d312 = bsx;
            int px = (int)((double)CENTRX + x / ENLARGE + 0.5);
            int py = (int)(((double)CENTRY - y / ENLARGE) + 0.5);
            o->d320 = bsy;
            o->d152 = x;
            o->d160 = y;
            o->i348 = px;
            o->i352 = py;
            double f;
            if (s_obj[k].i76 == 0)
                f = mukuai_ya[k] * s_obj[k].d32 * sin((s_obj[k].d56 / 180.0) * 3.141592653589793);
            else if (s_obj[k].i76 == 1)
                f = mukuai_ya[k] * s_obj[k].d32 * sin((s_obj[k].d64 / 180.0) * 3.141592653589793);
            else
                continue;
            if (fabs(f) < fabs(mukuai_xiemian_fy[i]))
                o->i80 = 0;
            else
                s_obj_force[i].i1992 = 2;
        }
    }
    for (i = 0; i < 50; i++) {
        o = &s_obj[i];
        if (o->i0 == 0)
            return 0;
        if (o->i116 == 0) {
            o->d184 = 0;
            o->d192 = 0;
            o->d152 = o->d232;
            o->d160 = o->d240;
            o->d168 = o->d248;
            o->d176 = o->d256;
        }
    }
    return 0;
}

/* @0x6520f4: an empty experiment -- the physical constants, the default
 * view and step, every force field, object, link, measurement, label and
 * curve cleared, the variable table back to t (时间变量) and the programs
 * back to the clock event; then the random generator is reseeded.
 * F_SH, EACH_SH, F_GAN and EACH_GAN are left alone (prepar_obj sets them). */
void deal_new_all()
{
    int i, j;

    G_N = 6.672e-11;
    E_K = 9000000000.0;
    PHY_GG = 9.8;
    PHY_C = 300000000.0;
    DATA_OUT = -1;
    PHY_S = 0.0005;
    pass_p = 100;
    CENTRX = 200;
    CENTRY = 150;
    jian_qie = 0;
    EARTH_G = 0;
    FORCE_Z = 0;
    F_NEWTON = 0;
    EACH_NEWTON = 0;
    EACH_E = 0;
    F_E = 0;
    F_EA = 0;
    F_BA = 0;
    F_TH = 0;
    EACH_TH = 0;
    TB_FUN = 0;
    RELATIVITY = 0;
    BUMP = 0;
    CT_FUN = 0;
    STOP_T = 0;
    stop_t = 0;
    PHY_t = 0;
    ENLARGE = 0.1;
    text_out_bit = 3;
    draw_line = 1;
    bmp_file_name = "";
    draw_line_color = 0xffffff;
    draw_width = 1;
    bmp_have = 0;
    gndcolor = 0;
    creat_key = 0;
    creating_key = 0;
    adjust_key = 0;
    operate.i4 = 0;
    operate.i0 = 0;

    for (i = 0; i < 10000; i++) {
        myallbl.b[i].name = "";
        myallbl.b[i].value = "0";
        myallbl.b[i].s64 = "0";
        myallbl.b[i].text = "";
        myallbl.b[i].i16 = 0;
        myallbl.b[i].i20 = 0;
        myallbl.b[i].i24 = 0;
        myallbl.b[i].i28 = 0;
        myallbl.b[i].i32 = 0;
        myallbl.b[i].i36 = 0;
        myallbl.b[i].s40 = "";
        myallbl.b[i].s44 = "";
        myallbl.b[i].s48 = "";
    }
    myallbl.b[0].name = "t";
    myallbl.b[0].text = "\xca\xb1\xbc\xe4\xb1\xe4\xc1\xbf";  /* GBK "时间变量" */
    myallcx.num = 1;
    myallbl.num = 1;
    for (i = 0; i < 110; i++)
        myallcx.c[i].n = 0;
    myallcx.c[0].i4 = 3;

    deng_shi_mian[0] = 0;
    dian_li_xian[0] = 0;
    for (i = 0; i < 100; i++) {
        du_liang[i].i0 = 0;
        du_liang[i].i4 = 1;
        du_liang[i].s72 = "";
        du_liang[i].d32 = 0;
    }
    for (i = 0; i < 100; i++) {
        zhu_shi_s[i].i0 = 0;
        zhu_shi_s[i].l48.clear();
    }
    zhu_shi_s_no = 0;
    for (i = 0; i < 100; i++) {
        gu_ding_dian[i].i0 = 0;
        gu_ding_dian[i].s88 = "";
        gu_ding_dian[i].d32 = 1.0;
        gu_ding_dian[i].i40 = 0xffff;
        gu_ding_dian[i].s92 = "";
        gu_ding_dian[i].s96 = "";
        gu_ding_dian[i].i44 = 0;
        gu_ding_dian[i].i48 = 0;
        gu_ding_dian[i].s100 = "";
    }
    for (i = 0; i < 100; i++)
        gu_ding_dian_n_p[i] = 0;
    gu_ding_dian_no = 0;

    for (i = 0; i < 50; i++) {
        S_OBJ* o = &s_obj[i];
        o->d136 = 10.0;
        o->i0 = 0;
        o->d8 = 0;
        o->d16 = 0;
        o->d24 = 0;
        o->d32 = 0;
        o->d40 = 0;
        o->d48 = 0;
        o->d56 = 0;
        o->d64 = 0;
        o->i72 = 0;
        o->i76 = 0;
        o->i80 = 0;
        o->i84 = 0;
        o->i88 = 0;
        o->i92 = 0;
        o->i112 = 0;
        o->i116 = 0;
        o->i120 = 0;
        o->d128 = 0;
        o->d144 = 0;
        o->s480 = "";
        o->c344 = 0;
        o->d232 = 0;
        o->d240 = 0;
        o->d248 = 0;
        o->d256 = 0;
        o->d272 = 0;
        o->d280 = 0;
        o->d296 = 0;
        o->d304 = 0;
        o->d312 = 0;
        o->d320 = 0;
        o->d328 = 0;
        o->d336 = 0;
        o->i348 = 0;
        o->i352 = 0;
        o->d264 = 0;
        o->d216 = 0;
        o->d224 = 0;
        o->d288 = 0;
        o->i360 = 0;
        o->i376 = 0;
        o->i356 = 0;
        o->i364[0] = 0;
        o->i364[1] = 0;
        o->i364[2] = 0;
        o->i380 = 0;
        o->s484 = "";
        o->d416 = 1.0;
        o->i384 = 0;
        o->i408 = 0;
        o->c412 = 0;
        o->d424 = 0;
        o->c432 = 0;
        o->c433 = 0;
        o->c435 = 0;
        o->c439 = 0;
        o->c443 = 0;
        o->c446 = 0;
        o->c460 = 0;
        o->c463 = 0;
        o->c466 = 0;
        o->c467 = 0;
        o->c468 = 0;
        o->c469 = 0;
        o->c470 = 0;
        o->c471 = 0;
        o->c472 = 0;
        o->c473 = 0;
        o->c474 = 0;
        o->c475 = 0;
        o->c476 = 0;
    }
    for (i = 0; i < 50; i++) {
        S_OBJ_FORCE* f = &s_obj_force[i];
        f->d0 = 0;
        f->d8 = 0;
        for (j = 0; j < 20; j++) {
            f->d16[j] = 0;
            f->d176[j] = 0;
            f->d336[j] = 0;
            f->d496[j] = 0;
            f->d688[j] = 0;
            f->d848[j] = 0;
            f->d1008[j] = 0;
            f->d1168[j] = 0;
            f->d1328[j] = 0;
            f->d1488[j] = 0;
            f->d1648[j] = 0;
            f->d1808[j] = 0;
        }
        f->d1968 = 0;
        f->d1976 = 0;
        f->d1984 = 0;
        f->i1992 = 0;
        f->d2000 = 0;
        f->d2008 = 0;
        f->i2024 = 0;
        f->d2032 = 0;
        f->d2040 = 0;
        f->i2056 = 0;
    }
    s_obj_no = 0;

    for (i = 0; i < 20; i++) {
        for (j = 0; j < 3; j++)
            MMM[i][j] = 0;
        MMM_name[i] = "";
    }
    MMM_no = 0;
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 7; j++)
            ZZ[i][j] = 0;
        ZZ_name[i] = "";
    }
    zz_no = 0;
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 3; j++)
            EE[i][j] = 0;
        EE_name[i] = "";
    }
    ee_no = 0;
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 6; j++)
            EA[i][j] = 0;
        EA_name[i] = "";
    }
    ea_no = 0;
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 6; j++)
            BA[i][j] = 0;
        BA_name[i] = "";
    }
    ba_no = 0;
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 11; j++)
            TB[i][j] = 0;
        TB_name[i] = "";
    }
    tb_no = 0;
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 7; j++)
            CT[i][j] = 0;
        CT_name[i] = "";
    }
    ct_no = 0;
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 6; j++)
            TH[i][j] = 0;
        TH_name[i] = "";
    }
    th_no = 0;
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 5; j++)
            E_TH[i][j] = 0;
        E_TH_name[i] = "";
    }
    e_th_no = 0;
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 6; j++)
            SH[i][j] = 0;
        SH_name[i] = "";
        sh_ding[i].i400 = 0;
        for (j = 0; j < 100; j++) {
            sh_ding[i].i0[j] = 0;
            sh_ding[i].d1064[j] = 0;
        }
        sh_ding[i].d736 = 0;
        sh_ding[i].d408 = 0;
        for (j = 0; j < 20; j++) {
            sh_ding[i].d416[j] = 0;
            sh_ding[i].d576[j] = 0;
        }
        for (j = 0; j < 20; j++) {
            sh_ding[i].d744[j] = 0;
            sh_ding[i].d904[j] = 0;
        }
    }
    sh_no = 0;
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 5; j++)
            E_SH[i][j] = 0;
        E_SH_name[i] = "";
        for (j = 0; j < 20; j++)
            e_sh_hua_lun[i].i0[j] = 0;
        e_sh_hua_lun[i].i80 = 0;
        e_sh_hua_lun[i].i84 = 0;
        e_sh_hua_lun[i].i88 = 0;
        e_sh_hua_lun[i].i92 = 0;
        e_sh_hua_lun[i].d96 = 0;
        e_sh_hua_lun[i].d104 = 0;
        e_sh_hua_lun[i].d112 = 0;
    }
    e_sh_no = 0;
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 6; j++)
            GAN[i][j] = 0;
        GAN_name[i] = "";
    }
    gan_no = 0;
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 5; j++)
            E_GAN[i][j] = 0;
        E_GAN_name[i] = "";
    }
    e_gan_no = 0;
    for (i = 0; i < 20; i++) {
        ding_zi[i].i0 = 0;
        ding_zi[i].d8 = 0;
        ding_zi[i].d16 = 0;
        ding_zi[i].s24 = "";
    }
    ding_zi_no = 0;
    for (i = 0; i < 20; i++) {
        hua_lun[i].i0 = 0;
        hua_lun[i].d8 = 0;
        hua_lun[i].d16 = 0;
        hua_lun[i].s28 = "";
        hua_lun[i].s32 = "";
        hua_lun[i].i24 = 0;
    }
    hua_lun_no = 0;
    for (i = 0; i < sub_struct_count; i++) {
        delete sub_struct[i];
        sub_struct[i] = 0;
    }
    sub_struct_count = 0;

    graph_set.s0 = "\xce\xb4\xc3\xfc\xc3\xfb\xc7\xfa\xcf\xdf";   /* GBK "未命名曲线" */
    graph_set.c48 = 1;
    graph_set.c24 = 0;
    graph_set.d16 = 10.0;
    graph_set.d64 = 1.0;
    graph_set.d8 = 0;
    graph_set.d32 = 0;
    graph_set.d40 = 1.0;
    graph_set.d56 = 0;
    for (i = 0; i < 10; i++) {
        fun_graph[i].i0 = 0;
        fun_graph[i].d16 = 1.0;
        fun_graph[i].d24 = 1.0;
        fun_graph[i].d32 = 120.0;
        fun_graph[i].d40 = 120.0;
        fun_graph[i].i48 = 0xffffff;
        fun_graph[i].i52 = 0;
        for (j = 0; j < 5; j++) {
            fun_graph[i].i60[j] = 128;
            fun_graph[i].i80[j] = 0;
            fun_graph[i].s288[j] = "";
            fun_graph[i].d104[j] = 0;
            fun_graph[i].d144[j] = 0;
            fun_graph[i].i184[j] = 0;
            fun_graph[i].s308[j] = "";
            fun_graph[i].d208[j] = 0;
            fun_graph[i].d248[j] = 0;
        }
    }
    for (i = 0; i < 100; i++) {
        zhu_shi[i].s52 = "";
        zhu_shi[i].s44 = "";
        zhu_shi[i].i40 = 0;
    }
    zhu_shi_no = 0;
    srand(time(0));
}
