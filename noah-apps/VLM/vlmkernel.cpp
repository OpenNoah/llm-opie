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
#include <qtextcodec.h>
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
#ifdef NOAH_HOST_PORT
VlSafePtrArray<SUB_STRUCT, 1000> sub_struct;
#else
SUB_STRUCT* sub_struct[1000];            /* 0x72b0a8 */
#endif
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
ZZ_ROW ZZ[VLM_TABLE];                           /* 0x756150 */
QString ZZ_name[VLM_TABLE];                     /* 0x7565b0 */
int zz_no;                               /* 0x756600 */
MMM_ROW MMM[VLM_TABLE];                         /* 0x756608 */
QString MMM_name[VLM_TABLE];                    /* 0x7567e8 */
int MMM_no;                              /* 0x756838 */
EE_ROW EE[VLM_TABLE];                           /* 0x756840 */
QString EE_name[VLM_TABLE];                     /* 0x756a20 */
int ee_no;                               /* 0x756a70 */
EA_ROW EA[VLM_TABLE];                           /* 0x756a78 */
QString EA_name[VLM_TABLE];                     /* 0x756e38 */
int ea_no;                               /* 0x756e88 */
BA_ROW BA[VLM_TABLE];                           /* 0x756e90 */
QString BA_name[VLM_TABLE];                     /* 0x757250 */
int ba_no;                               /* 0x7572a0 */
TH_ROW TH[VLM_TABLE];                           /* 0x7572a8 */
QString TH_name[VLM_TABLE];                     /* 0x757668 */
int th_no;                               /* 0x7576b8 */
E_TH_ROW E_TH[VLM_TABLE];                       /* 0x7576c0 */
QString E_TH_name[VLM_TABLE];                   /* 0x7579e0 */
int e_th_no;                             /* 0x757a30 */
TB_ROW TB[VLM_TABLE];                           /* 0x757a38 */
QString TB_name[VLM_TABLE];                     /* 0x758118 */
int tb_no;                               /* 0x758168 */
CT_ROW CT[VLM_TABLE];                           /* 0x758170 */
QString CT_name[VLM_TABLE];                     /* 0x7585d0 */
int ct_no;                               /* 0x758620 */
SH_ROW SH[VLM_TABLE];                           /* 0x758628 */
QString SH_name[VLM_TABLE];                     /* 0x7589e8 */
int sh_no;                               /* 0x758a38 */
SH_DING sh_ding[VLM_TABLE];                     /* 0x758a40 */
E_SH_ROW E_SH[VLM_TABLE];                       /* 0x761be0 */
QString E_SH_name[VLM_TABLE];                   /* 0x761f00 */
int e_sh_no;                             /* 0x761f50 */
E_SH_HUA_LUN e_sh_hua_lun[VLM_TABLE];           /* 0x761f58 */
GAN_ROW GAN[VLM_TABLE];                         /* 0x7628b8 */
QString GAN_name[VLM_TABLE];                    /* 0x762c78 */
int gan_no;                              /* 0x762cc8 */
E_GAN_ROW E_GAN[VLM_TABLE];                     /* 0x762cd0 */
QString E_GAN_name[VLM_TABLE];                  /* 0x762ff0 */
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

/* 1 when object n hangs on a rope or a rod. Nobody calls it, the name is
 * ours. */
int has_sheng_gan(int n)
{
    int i;

    for (i = 0; i < 20; i++) {
        if ((int)SH[i][3] == 0)
            break;
        if ((int)SH[i][5] == n)
            return 1;
    }
    for (i = 0; i < 20; i++) {
        if ((int)GAN[i][3] == 0)
            break;
        if ((int)GAN[i][5] == n)
            return 1;
    }
    return 0;
}

/* The force flags from the first row of each table, and the objects back
 * to their start values: an older deal_new_all/prepar_obj. Nobody calls
 * it, the name is ours. */
void init_fun_data()
{
    if (MMM[0][2] != 0)
        F_NEWTON = 1;
    else
        F_NEWTON = 0;
    if (EE[0][2] != 0)
        F_E = 1;
    else
        F_E = 0;
    if (EA[0][5] != 0)
        F_EA = 1;
    else
        F_EA = 0;
    if (BA[0][5] != 0)
        F_BA = 1;
    else
        F_BA = 0;
    if (TB[0][0] != 0 || TB[0][1] != 0)
        TB_FUN = 1;
    else
        TB_FUN = 0;
    if (CT[0][4] != 0)
        CT_FUN = 1;
    else
        CT_FUN = 0;
    for (int i = 0; s_obj[i].i0 != 0; i++) {
        s_obj[i].d152 = s_obj[i].d232;
        s_obj[i].d160 = s_obj[i].d240;
        s_obj[i].d168 = s_obj[i].d248;
        s_obj[i].d176 = s_obj[i].d256;
        s_obj[i].d216 = s_obj[i].d264;
        s_obj[i].i356 = (int)(s_obj[i].d288 / ENLARGE + 0.5);
        s_obj[i].i348 = (int)(CENTRX + s_obj[i].d232 / ENLARGE + 0.5);
        s_obj[i].i352 = (int)(CENTRY - s_obj[i].d240 / ENLARGE + 0.5);
        if (s_obj[i].i356 < 3)
            s_obj[i].i356 = 3;
    }
    if (TH[0][3] != 0)
        F_TH = 1;
    else
        F_TH = 0;
    if (E_TH[0][3] != 0)
        EACH_TH = 1;
    else
        EACH_TH = 0;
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
    double dy = s_obj[b].d160 - s_obj[a].d160;
    double dx = s_obj[b].d152 - s_obj[a].d152;
    double d = sqrt(pow2(dx, 2) + pow2(dy, 2));
    double nx, ny;
    if (fabs(d) > LITTLE_D) {
        ny = dy / d;
        nx = dx / d;
    } else {
        nx = 0.0;
        ny = 0.0;
    }
    double va = nx * s_obj[a].d168 + ny * s_obj[a].d176;
    double vb = nx * s_obj[b].d168 + ny * s_obj[b].d176;
    if (va < vb) {
        s_obj[b].d152 = s_obj[a].d152 + nx * (s_obj[b].d288 + s_obj[a].d288) * 1.001;
        s_obj[b].d160 = s_obj[a].d160 + ny * (s_obj[b].d288 + s_obj[a].d288) * 1.001;
        return;
    }
    double e = fabs((1.0 - s_obj[a].d128) * (1.0 - s_obj[b].d128));
    double ub = (vb * s_obj[b].d216 + va * s_obj[a].d216 - vb * e * s_obj[a].d216 + e * va * s_obj[a].d216)
                / (s_obj[a].d216 + s_obj[b].d216);
    double ua = ub + (vb - va) * e;
    double tb = s_obj[b].d176 * nx - s_obj[b].d168 * ny;
    double ta = s_obj[a].d176 * nx - ny * s_obj[a].d168;
    s_obj[b].d168 = nx * ub - ny * tb;
    s_obj[b].d176 = ny * ub + tb * nx;
    s_obj[a].d176 = ta * nx + ua * ny;
    s_obj[a].d168 = nx * ua - ta * ny;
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
    double len;
    if (sh_ding[n].i400 == 0)
        len = sqrt(pow2(s_obj[(int)SH[n][5]].d152 - SH[n][0], 2) + pow2(s_obj[(int)SH[n][5]].d160 - SH[n][1], 2));
    else
        len = sqrt(pow2(s_obj[(int)SH[n][5]].d152 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 1]].d8, 2) + pow2(s_obj[(int)SH[n][5]].d160 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 1]].d16, 2));
    for (int k = 0; ding_zi[k].i0 != 0; k++) {
        if (sh_ding[n].i400 != 0 && sh_ding[n].i0[sh_ding[n].i400 - 1] == k)
            continue;
        double a1, a2, l1, l2;
        if (sh_ding[n].i400 == 0)
            a1 = xy_to_rad(s_obj[(int)SH[n][5]].d152 - SH[n][0], s_obj[(int)SH[n][5]].d160 - SH[n][1]);
        else
            a1 = xy_to_rad(s_obj[(int)SH[n][5]].d152 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 1]].d8, s_obj[(int)SH[n][5]].d160 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 1]].d16);
        if (sh_ding[n].i400 == 0)
            a2 = xy_to_rad(ding_zi[k].d8 - SH[n][0], ding_zi[k].d16 - SH[n][1]);
        else
            a2 = xy_to_rad(ding_zi[k].d8 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 1]].d8, ding_zi[k].d16 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 1]].d16);
        l1 = sqrt(pow2(s_obj[(int)SH[n][5]].d152 - ding_zi[k].d8, 2) + pow2(s_obj[(int)SH[n][5]].d160 - ding_zi[k].d16, 2));
        if (sh_ding[n].i400 == 0)
            l2 = sqrt(pow2(ding_zi[k].d8 - SH[n][0], 2) + pow2(ding_zi[k].d16 - SH[n][1], 2));
        else
            l2 = sqrt(pow2(ding_zi[k].d8 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 1]].d8, 2) + pow2(ding_zi[k].d16 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 1]].d16, 2));
        if (len > l1 && len > l2) {
            double da = a1 - a2;
            if ((da * sh_ding[n].d576[k] < 0.0 || fabs(da - sh_ding[n].d576[k]) > 270.0)
                && (fabs(da) < 0.02 || fabs(da) > 6.263185) && sh_ding[n].i400 < 100) {
                sh_ding[n].i400 = sh_ding[n].i400 + 1;
                sh_ding[n].i0[sh_ding[n].i400 - 1] = k;
                sh_ding[n].d1064[sh_ding[n].i400 - 1] = da;
                return 0;
            }
        }
    }
    if (sh_ding[n].i400 == 0)
        return 0;
    for (int k = 0; ding_zi[k].i0 != 0; k++) {
        if (sh_ding[n].i0[sh_ding[n].i400 - 1] != k)
            continue;
        double a1, a2, l1, l2;
        double len;
        if (sh_ding[n].i400 == 1)
            len = sqrt(pow2(s_obj[(int)SH[n][5]].d152 - SH[n][0], 2) + pow2(s_obj[(int)SH[n][5]].d160 - SH[n][1], 2));
        else
            len = sqrt(pow2(s_obj[(int)SH[n][5]].d152 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 2]].d8, 2) + pow2(s_obj[(int)SH[n][5]].d160 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 2]].d16, 2));
        l1 = sqrt(pow2(s_obj[(int)SH[n][5]].d152 - ding_zi[k].d8, 2) + pow2(s_obj[(int)SH[n][5]].d160 - ding_zi[k].d16, 2));
        if (sh_ding[n].i400 == 1)
            l2 = sqrt(pow2(ding_zi[k].d8 - SH[n][0], 2) + pow2(ding_zi[k].d16 - SH[n][1], 2));
        else
            l2 = sqrt(pow2(ding_zi[k].d8 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 2]].d8, 2) + pow2(ding_zi[k].d16 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 2]].d16, 2));
        if (len > l1 && len > l2) {
            if (sh_ding[n].i400 == 1)
                a1 = xy_to_rad(s_obj[(int)SH[n][5]].d152 - SH[n][0], s_obj[(int)SH[n][5]].d160 - SH[n][1]);
            else
                a1 = xy_to_rad(s_obj[(int)SH[n][5]].d152 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 2]].d8, s_obj[(int)SH[n][5]].d160 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 2]].d16);
            if (sh_ding[n].i400 == 1)
                a2 = xy_to_rad(ding_zi[k].d8 - SH[n][0], ding_zi[k].d16 - SH[n][1]);
            else
                a2 = xy_to_rad(ding_zi[k].d8 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 2]].d8, ding_zi[k].d16 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 2]].d16);
            double da = a1 - a2;
            if ((da * sh_ding[n].d904[k] < 0.0 || fabs(da - sh_ding[n].d904[k]) > 270.0)
                && (fabs(da) < 0.02 || fabs(da) > 6.263185)) {
                if (da * sh_ding[n].d1064[sh_ding[n].i400 - 1] < 0.0 || fabs(da - sh_ding[n].d1064[sh_ding[n].i400 - 1]) > 270.0) {
                    sh_ding[n].i400 = sh_ding[n].i400 - 1;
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
    if (mode == 0)
        sh_ding[n].i400 = 0;
    for (int i = 0; i < 20; i++) {
        sh_ding[n].d416[i] = 0;
        sh_ding[n].d576[i] = 0;
        sh_ding[n].d744[i] = 0;
        sh_ding[n].d904[i] = 0;
    }
    if (mode == 0) {
        for (int i = 0; i < 100; i++) {
            sh_ding[n].i0[i] = 0;
            sh_ding[n].d1064[i] = 0;
        }
    }
    if (sh_ding[n].i400 == 0)
        sh_ding[n].d408 = xy_to_rad(s_obj[(int)SH[n][5]].d152 - SH[n][0], s_obj[(int)SH[n][5]].d160 - SH[n][1]);
    else
        sh_ding[n].d408 = xy_to_rad(s_obj[(int)SH[n][5]].d152 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 1]].d8, s_obj[(int)SH[n][5]].d160 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 1]].d16);
    for (int k = 0; ding_zi[k].i0 != 0; k++) {
        if (sh_ding[n].i400 == 0)
            sh_ding[n].d416[k] = xy_to_rad(ding_zi[k].d8 - SH[n][0], ding_zi[k].d16 - SH[n][1]);
        else
            sh_ding[n].d416[k] = xy_to_rad(ding_zi[k].d8 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 1]].d8, ding_zi[k].d16 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 1]].d16);
        sh_ding[n].d576[k] = sh_ding[n].d408 - sh_ding[n].d416[k];
    }
    if (sh_ding[n].i400 == 0)
        return 0;
    if (sh_ding[n].i400 == 1)
        sh_ding[n].d736 = xy_to_rad(s_obj[(int)SH[n][5]].d152 - SH[n][0], s_obj[(int)SH[n][5]].d160 - SH[n][1]);
    else
        sh_ding[n].d736 = xy_to_rad(s_obj[(int)SH[n][5]].d152 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 2]].d8, s_obj[(int)SH[n][5]].d160 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 2]].d16);
    for (int k = 0; ding_zi[k].i0 != 0; k++) {
        if (sh_ding[n].i400 == 1)
            sh_ding[n].d744[k] = xy_to_rad(ding_zi[k].d8 - SH[n][0], ding_zi[k].d16 - SH[n][1]);
        else
            sh_ding[n].d744[k] = xy_to_rad(ding_zi[k].d8 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 2]].d8, ding_zi[k].d16 - ding_zi[sh_ding[n].i0[sh_ding[n].i400 - 2]].d16);
        sh_ding[n].d904[k] = sh_ding[n].d736 - sh_ding[n].d744[k];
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
    if (mode == 0) {
        if (s_obj[n].i0 == 2) {
            if (s_obj[s_obj[n].i72].i0 == 3) {
                s_obj[n].d240 = s_obj[s_obj[n].i72].d240 + s_obj[s_obj[n].i72].d16 / 2.0 + s_obj[n].d16 / 2.0;
                if (adjust_key == 1 && PHY_NO == s_obj[n].i72)
                    s_obj[n].d232 = s_obj[s_obj[n].i72].d232 + s_obj[n].d96;
                else
                    s_obj[n].d96 = s_obj[n].d232 - s_obj[s_obj[n].i72].d232;
                if (s_obj[n].d232 < s_obj[s_obj[n].i72].d232 - s_obj[s_obj[n].i72].d8 / 2.0)
                    s_obj[n].d232 = s_obj[n].d8 / 50.0 + s_obj[s_obj[n].i72].d232 - s_obj[s_obj[n].i72].d8 / 2.0;
                if (s_obj[n].d232 > s_obj[s_obj[n].i72].d232 + s_obj[s_obj[n].i72].d8 / 2.0)
                    s_obj[n].d232 = -s_obj[n].d8 / 50.0 + s_obj[s_obj[n].i72].d232 + s_obj[s_obj[n].i72].d8 / 2.0;
                s_obj[n].i348 = (int)(CENTRX + s_obj[n].d232 / ENLARGE + 0.5);
                s_obj[n].i352 = (int)(CENTRY - s_obj[n].d240 / ENLARGE + 0.5);
                s_obj[n].d152 = s_obj[n].d232;
                s_obj[n].d160 = s_obj[n].d240;
            } else if (s_obj[s_obj[n].i72].i0 == 4) {
                if (adjust_key == 1 && s_obj[n].i72 == PHY_NO) {
                    s_obj[n].d232 = s_obj[s_obj[n].i72].d232 + s_obj[n].d96;
                    s_obj[n].d240 = s_obj[s_obj[n].i72].d240 + s_obj[n].d104;
                } else
                    s_obj[n].d96 = s_obj[n].d232 - s_obj[s_obj[n].i72].d232;
                if (s_obj[n].i76 == 0) {
                    double r = s_obj[n].d56 / 180.0 * 3.141592653589793;
                    if (s_obj[n].d232 + s_obj[n].d16 / 2.0 * sin(r) < s_obj[s_obj[n].i72].d232 - s_obj[s_obj[n].i72].d8 * 2.0 / 3.0)
                        s_obj[n].d232 = s_obj[n].d8 / 100.0 - s_obj[n].d16 / 2.0 * sin(r) + s_obj[s_obj[n].i72].d232 - s_obj[s_obj[n].i72].d8 * 2.0 / 3.0;
                    if (s_obj[n].d232 + s_obj[n].d16 / 2.0 * sin(r) > s_obj[s_obj[n].i72].d232 + s_obj[s_obj[n].i72].d8 / 3.0)
                        s_obj[n].d232 = -s_obj[n].d8 / 100.0 - s_obj[n].d16 / 2.0 * sin(r) + s_obj[s_obj[n].i72].d232 + s_obj[s_obj[n].i72].d8 / 3.0;
                } else if (s_obj[n].i76 == 1) {
                    double r = s_obj[n].d64 / 180.0 * 3.141592653589793;
                    if (s_obj[n].d232 - s_obj[n].d16 / 2.0 * sin(r) < s_obj[s_obj[n].i72].d232 - s_obj[s_obj[n].i72].d8 / 3.0)
                        s_obj[n].d232 = s_obj[n].d8 / 100.0 + s_obj[n].d16 / 2.0 * sin(r) + s_obj[s_obj[n].i72].d232 - s_obj[s_obj[n].i72].d8 / 3.0;
                    if (s_obj[n].d232 - s_obj[n].d16 / 2.0 * sin(r) > s_obj[s_obj[n].i72].d232 + s_obj[s_obj[n].i72].d8 * 2.0 / 3.0)
                        s_obj[n].d232 = -s_obj[n].d8 / 100.0 + s_obj[n].d16 / 2.0 * sin(r) + s_obj[s_obj[n].i72].d232 + s_obj[s_obj[n].i72].d8 * 2.0 / 3.0;
                }
                double y0 = s_obj[s_obj[n].i72].d240 - s_obj[s_obj[n].i72].d16 / 3.0;
                if (s_obj[n].i76 == 0) {
                    double x0 = s_obj[s_obj[n].i72].d232 - s_obj[s_obj[n].i72].d8 * 2.0 / 3.0;
                    double r = s_obj[n].d56 / 180.0 * 3.141592653589793;
                    s_obj[n].d240 = y0 + (s_obj[n].d232 - x0) * tan(r) + s_obj[n].d16 / 2.0 / cos(r);
                } else if (s_obj[n].i76 == 1) {
                    double x0 = s_obj[s_obj[n].i72].d232 + s_obj[s_obj[n].i72].d8 * 2.0 / 3.0;
                    double r = s_obj[n].d64 / 180.0 * 3.141592653589793;
                    s_obj[n].d240 = y0 + (x0 - s_obj[n].d232) * tan(r) + s_obj[n].d16 / 2.0 / cos(r);
                }
                s_obj[n].d104 = s_obj[n].d240 - s_obj[s_obj[n].i72].d240;
                s_obj[n].i348 = (int)(CENTRX + s_obj[n].d232 / ENLARGE + 0.5);
                s_obj[n].i352 = (int)(CENTRY - s_obj[n].d240 / ENLARGE + 0.5);
                s_obj[n].d152 = s_obj[n].d232;
                s_obj[n].d160 = s_obj[n].d240;
            }
        }
    }
    if (mode == 1) {
        if (s_obj[n].i0 == 2) {
            if (s_obj[s_obj[n].i72].i0 == 3) {
                if (s_obj[n].i80 == -1)
                    return;
                s_obj[n].d160 = s_obj[s_obj[n].i72].d160 + s_obj[s_obj[n].i72].d16 / 2.0 + s_obj[n].d16 / 2.0;
            } else if (s_obj[s_obj[n].i72].i0 == 4) {
                if (s_obj[n].i80 == -1)
                    return;
                double y0 = s_obj[s_obj[n].i72].d160 - s_obj[s_obj[n].i72].d16 / 3.0;
                if (s_obj[n].i76 == 0) {
                    if (s_obj[n].d56 < 45.0) {
                        double x0 = s_obj[s_obj[n].i72].d152 - s_obj[s_obj[n].i72].d8 * 2.0 / 3.0;
                        double r = s_obj[n].d56 / 180.0 * 3.141592653589793;
                        s_obj[n].d160 = y0 + (s_obj[n].d152 - x0) * tan(r) + s_obj[n].d16 / 2.0 / cos(r);
                    } else {
                        double x0 = s_obj[s_obj[n].i72].d152 - s_obj[s_obj[n].i72].d8 * 2.0 / 3.0;
                        double r = s_obj[n].d56 / 180.0 * 3.141592653589793;
                        s_obj[n].d152 = x0 + (s_obj[n].d160 - y0 - s_obj[n].d16 / 2.0 / cos(r)) / tan(r);
                    }
                } else if (s_obj[n].i76 == 1) {
                    if (s_obj[n].d64 < 45.0) {
                        double x0 = s_obj[s_obj[n].i72].d152 + s_obj[s_obj[n].i72].d8 * 2.0 / 3.0;
                        double r = s_obj[n].d64 / 180.0 * 3.141592653589793;
                        s_obj[n].d160 = y0 + (x0 - s_obj[n].d152) * tan(r) + s_obj[n].d16 / 2.0 / cos(r);
                    } else {
                        double x0 = s_obj[s_obj[n].i72].d152 + s_obj[s_obj[n].i72].d8 * 2.0 / 3.0;
                        double r = s_obj[n].d64 / 180.0 * 3.141592653589793;
                        s_obj[n].d152 = x0 - (s_obj[n].d160 - y0 - s_obj[n].d16 / 2.0 / cos(r)) / tan(r);
                    }
                }
            }
        }
    }
}

/* Block n's velocity on its base: on a board it cannot move down; on a
 * slope a velocity into the face is projected onto it (mode 0 from the
 * initial velocity d248/d256, mode 1 the current one). mode 1: a block
 * moving off the face leaves the slope (i80 = -1); on a left-rising
 * slope it is projected as well (vendor). */
void deal_mukuai_sudu(int n, int mode)
{
    double r, u;

    if (mode == 0) {
        if (s_obj[n].i0 != 2)
            return;
        if (s_obj[s_obj[n].i72].i0 == 3) {
            if (!(s_obj[n].d176 < 0.0))
                return;
            s_obj[n].d176 = 0;
        }
        if (s_obj[s_obj[n].i72].i0 != 4)
            return;
        if (s_obj[s_obj[n].i72].i76 == 0) {
            double a = s_obj[s_obj[n].i72].d56;
            r = (a / 180.0) * 3.141592653589793;
            if (!((s_obj[s_obj[n].i72].d168 - s_obj[n].d168) * sin(r) + s_obj[n].d176 * cos(r) > LITTLE_D)) {
                double pv = s_obj[s_obj[n].i72].d248;
                r = (a * 3.141592653589793) / 180.0;
                double c = cos(r);
                u = c * (s_obj[n].d248 - pv);
                u += s_obj[n].d256 * sin(r);
                s_obj[n].d168 = pv + u * c;
                s_obj[n].d176 = sin(r) * u;
            }
        } else if (s_obj[s_obj[n].i72].i76 == 1) {
            double a = s_obj[s_obj[n].i72].d64;
            r = 3.141592653589793 * (a / 180.0);
            if (!((s_obj[n].d168 - s_obj[s_obj[n].i72].d168) * sin(r) + cos(r) * s_obj[n].d176 > LITTLE_D)) {
                r = (3.141592653589793 * a) / -180.0 + 3.141592653589793;
                double pv = s_obj[s_obj[n].i72].d248;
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
    if (s_obj[s_obj[n].i72].i0 == 3) {
        if (s_obj[n].i80 != -1 && s_obj[n].d176 < 0.0)
            s_obj[n].d176 = 0;
        return;
    }
    if (s_obj[s_obj[n].i72].i0 != 4 || s_obj[n].i80 == -1)
        return;
    if (s_obj[s_obj[n].i72].i76 == 0) {
        double v = s_obj[n].d168;
        double a = s_obj[s_obj[n].i72].d56;
        r = (a / 180.0) * 3.141592653589793;
        double pv = s_obj[s_obj[n].i72].d168;
        double vy = s_obj[n].d176;
        if ((pv - v) * sin(r) + vy * cos(r) > LITTLE_D) {
            s_obj[n].i80 = -1;
            return;
        }
        r = (3.141592653589793 * a) / 180.0;
        double c = cos(r);
        u = (v - pv) * c;
        u += vy * sin(r);
        s_obj[n].d168 = pv + c * u;
        s_obj[n].d176 = u * sin(r);
    } else if (s_obj[s_obj[n].i72].i76 == 1) {
        double v = s_obj[n].d168;
        double pv = s_obj[s_obj[n].i72].d168;
        double dv = v - pv;
        double a = s_obj[s_obj[n].i72].d64;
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
    if (tb_have != 1)
        return 0;
    /* level track */
    if (fabs(TB[tb_adj_n][4]) < LITTLE_RAD || fabs(TB[tb_adj_n][4] - 3.141592653589793) < LITTLE_RAD) {
        if (s_obj[n].d160 - s_obj[n].d288 * 0.99 > TB[tb_adj_n][6] && s_obj[n].d176 > 0.0)
            return 0;
        if (s_obj[n].d160 + s_obj[n].d288 * 0.99 < TB[tb_adj_n][6] && s_obj[n].d176 < 0.0)
            return 0;
        double mu = TB[tb_adj_n][9];
        double f = fabs(fy * mu);
        if (vx > 0.0)
            s_obj_force[n].d1968 = -f;
        else if (vx < 0.0)
            s_obj_force[n].d1968 = f;
        s_obj_force[n].i1992 = 1;
        s_obj_force[n].d1976 = 0;
        s_obj_force[n].d848[tb_adj_n] = -fy;
        s_obj_force[n].d1984 = 0;
        double mus = TB[tb_adj_n][10];
        s_obj_force[n].d8 -= fy;
        if (fabs(vx) < LITTLE_D) {
            s_obj_force[n].i1992 = 2;
            double q = fabs(mus * fy);
            if (f < q)
                f = q;
            if (fx > 0.0) {
                if (fx - f <= 0.0)
                    s_obj[n].d200 = 0.0;
                else
                    s_obj[n].d200 = fx - f;
            } else {
                if (fx + f >= 0.0)
                    s_obj[n].d200 = 0.0;
                else
                    s_obj[n].d200 = fx + f;
            }
            return 0;
        }
        if (vx > 0.0)
            s_obj[n].d200 = fx - f;
        else if (vx < 0.0)
            s_obj[n].d200 = fx + f;
        if (vx * (vx + S_movin * (s_obj[n].d200 / s_obj[n].d216)) < -LITTLE_D && mu > LITTLE_D) {
            if (about_obj_lian_sheng_gan(n) == 0) {
                s_obj[n].d200 = 0;
                s_obj[n].d168 = 0;
                v_stopped = 1;
                s_obj_force[n].i1992 = 2;
            }
        }
        use_tb = 1;
        return 0;
    }
    /* vertical track */
    if (fabs(fabs(TB[tb_adj_n][4]) - 1.5707963267948966) < LITTLE_RAD || fabs(fabs(TB[tb_adj_n][4]) - 4.71238898038469) < LITTLE_RAD) {
        if (s_obj[n].d152 - s_obj[n].d288 * 0.99 > TB[tb_adj_n][5] && s_obj[n].d168 > 0.0)
            return 0;
        if (s_obj[n].d152 + s_obj[n].d288 * 0.99 < TB[tb_adj_n][5] && s_obj[n].d168 < 0.0)
            return 0;
        double mu = TB[tb_adj_n][9];
        double f = fabs(mu * fx);
        if (vy > 0.0)
            s_obj_force[n].d1976 = -f;
        else if (vy < 0.0)
            s_obj_force[n].d1976 = f;
        s_obj_force[n].d1984 = 1.5707963267948966;
        s_obj_force[n].i1992 = 1;
        s_obj_force[n].d688[tb_adj_n] = -fx;
        s_obj_force[n].d1968 = 0;
        s_obj_force[n].d0 -= fx;
        double mus = TB[tb_adj_n][10];
        if (!(fabs(vy) < LITTLE_D)) {
            if (vy > 0.0)
                s_obj[n].d208 = fy - f;
            else if (vy < 0.0)
                s_obj[n].d208 = f + fy;
            if (vy * (S_movin * (s_obj[n].d208 / s_obj[n].d216) + vy) < -LITTLE_D && mu > LITTLE_D) {
                if (about_obj_lian_sheng_gan(n) == 0) {
                    v_stopped = 1;
                    s_obj[n].d176 = 0;
                    s_obj_force[n].i1992 = 2;
                    s_obj[n].d208 = 0;
                }
            }
            use_tb = 1;
        } else {
            s_obj_force[n].i1992 = 2;
            double q = fabs(mus * fx);
            if (f < q)
                f = q;
            if (fy > 0.0) {
                if (fy - f <= 0.0)
                    s_obj[n].d208 = 0.0;
                else
                    s_obj[n].d208 = fy - f;
            } else {
                if (fy + f >= 0.0)
                    s_obj[n].d208 = 0.0;
                else
                    s_obj[n].d208 = fy + f;
            }
        }
        return 0;
    }
    /* sloping track */
    double s = sin(TB[tb_adj_n][4]);
    double c = cos(TB[tb_adj_n][4]);
    double N = fy * c - fx * s;
    double vt = vy * s + vx * c;
    double ft = fx * c + s * fy;
    double mu = TB[tb_adj_n][9];
    double f = fabs(N * mu);
    s_obj_force[n].d688[tb_adj_n] = s * N;
    s_obj_force[n].d848[tb_adj_n] = c * -N;
    s_obj_force[n].d0 = s_obj_force[n].d0 + N * s;
    double gx = fabs(f * c);
    s_obj_force[n].d8 = c * -N + s_obj_force[n].d8;
    double gy = fabs(f * s);
    if (vx > LITTLE_D)
        s_obj_force[n].d1968 = -gx;
    else if (vx < -LITTLE_D)
        s_obj_force[n].d1968 = gx;
    if (vy > LITTLE_D)
        s_obj_force[n].d1976 = -gy;
    else if (vy < -LITTLE_D)
        s_obj_force[n].d1976 = gy;
    s_obj_force[n].d1984 = TB[tb_adj_n][4];
    s_obj_force[n].i1992 = 1;
    double mus = TB[tb_adj_n][10];
    if (fabs(vt) < LITTLE_D) {
        s_obj_force[n].i1992 = 2;
        double q = fabs(mus * N);
        if (f < q)
            f = q;
        double r;
        if (ft > 0.0) {
            if (ft - f <= 0.0)
                r = 0.0;
            else
                r = ft - f;
        } else {
            if (ft + f >= 0.0)
                r = 0.0;
            else
                r = f + ft;
        }
        s_obj[n].d208 = fy - (ft - r) * s;
        s_obj[n].d200 = fx - c * (ft - r);
        return 0;
    }
    if (vx > 0.0)
        s_obj[n].d200 = fx - gx;
    else if (vx < 0.0)
        s_obj[n].d200 = fx + gx;
    if (s_obj[n].d176 > 0.0)
        s_obj[n].d208 -= gy;
    else if (s_obj[n].d176 < 0.0)
        s_obj[n].d208 += gy;
    if (vt * (S_movin * ((s_obj[n].d200 * c + s * s_obj[n].d208) / s_obj[n].d216) + vt) < -LITTLE_D && mu > LITTLE_D) {
        if (about_obj_lian_sheng_gan(n) == 0) {
            v_stopped = 1;
            s_obj_force[n].i1992 = 2;
            s_obj[n].d168 = 0;
            s_obj[n].d208 = fy - ft * s;
            s_obj[n].d200 = fx - c * ft;
            s_obj[n].d176 = 0;
        }
    }
    use_tb = 1;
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
    double vx = s_obj[n].d168;
    double vy = s_obj[n].d176;
    if (s_obj[n].i0 == 2) {
        if (s_obj[s_obj[n].i72].i0 == 3) {
            if (s_obj[s_obj[n].i72].d152 - s_obj[s_obj[n].i72].d8 / 2.0 - s_obj[n].d8 / 5.0 > s_obj[n].d152 || s_obj[n].d8 / 5.0 + (s_obj[s_obj[n].i72].d152 + s_obj[s_obj[n].i72].d8 / 2.0) < s_obj[n].d152
                || s_obj[n].d160 - s_obj[n].d16 / 2.0 > s_obj[s_obj[n].i72].d160 + s_obj[s_obj[n].i72].d16 / 2.0 + s_obj[n].d16 / 20.0 || s_obj[n].d160 - s_obj[n].d16 / 2.0 < s_obj[s_obj[n].i72].d160 + s_obj[s_obj[n].i72].d16 / 2.0 - s_obj[n].d16 / 20.0) {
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
            if (s_obj[n].d208 <= 0.0) {
                if (!(s_obj[s_obj[n].i72].d152 - s_obj[s_obj[n].i72].d8 / 2.0 - s_obj[n].d8 / 5.0 > s_obj[n].d152 || s_obj[n].d152 > s_obj[s_obj[n].i72].d152 + s_obj[s_obj[n].i72].d8 / 2.0 + s_obj[n].d8 / 5.0
                    || s_obj[n].d160 - s_obj[n].d16 / 2.0 > s_obj[s_obj[n].i72].d160 + s_obj[s_obj[n].i72].d16 / 2.0 + s_obj[n].d16 / 20.0 || s_obj[n].d160 - s_obj[n].d16 / 2.0 < s_obj[s_obj[n].i72].d160 + s_obj[s_obj[n].i72].d16 / 2.0 - s_obj[n].d16 / 20.0)) {
                    if (s_obj[n].i80 == -1 && s_obj[n].i92 != 1)
                        s_obj[n].i80 = 0;
                }
            }
            s_obj_force[n].d1488[s_obj[n].i72] = -s_obj[n].d208;
            s_obj_force[n].d8 -= s_obj[n].d208;
            if (s_obj[s_obj[n].i72].d32 < 1e-10)
                return 0;
            if (s_obj[n].i92 == 1) {
                s_obj[n].d200 = fx;
                s_obj[n].i80 = 1;
                return 0;
            }
            double f = fabs(s_obj[s_obj[n].i72].d32 * fy);
            if (s_obj[n].d168 > s_obj[s_obj[n].i72].d168)
                s_obj_force[n].d1968 = -f;
            else if (s_obj[n].d168 < s_obj[s_obj[n].i72].d168)
                s_obj_force[n].d1968 = f;
            s_obj_force[n].d1976 = 0;
            s_obj_force[n].d1984 = 0;
            s_obj_force[n].i1992 = 1;
            if (fabs(s_obj[n].d168 - s_obj[s_obj[n].i72].d168) < LITTLE_D && s_obj[s_obj[n].i72].d32 > LITTLE_D) {
                if (fabs(s_obj[n].d200 / s_obj[n].d264) < LITTLE_D && about_obj_lian_sheng_gan(n) == 0) {
                    s_obj_force[n].d1968 = 0;
                    s_obj_force[n].i1992 = 1;
                    s_obj[n].i80 = 1;
                    return 0;
                }
                if (start_key == 0 && about_obj_lian_sheng_gan(n) == 0)
                    s_obj[n].i80 = 1;
                if (s_obj[n].d200 > 0.0) {
                    if (s_obj[n].d200 - f <= 0.0) {
                        s_obj[n].d200 = 0;
                        s_obj_force[n].d1968 = -fx;
                        if (about_obj_lian_sheng_gan(n) == 0)
                            s_obj[n].i80 = 1;
                    } else {
                        s_obj[n].d200 = s_obj[n].d200 - f;
                        s_obj_force[n].d1968 = -f;
                    }
                } else {
                    if (s_obj[n].d200 + f >= 0.0) {
                        s_obj_force[n].d1968 = -fx;
                        s_obj[n].d200 = 0;
                        if (about_obj_lian_sheng_gan(n) == 0)
                            s_obj[n].i80 = 1;
                    } else {
                        s_obj[n].d200 += f;
                        s_obj_force[n].d1968 = f;
                    }
                }
                s_obj_force[n].i1992 = 1;
                return 3;
            }
            double vn = s_obj[n].d200 / s_obj[n].d216 * S_movin + vx;
            if (s_obj[n].d168 - s_obj[s_obj[n].i72].d168 > 0.0 && vn - s_obj[s_obj[n].i72].d168 < 0.0) {
                s_obj_force[n].i1992 = 2;
                return 3;
            }
            if (s_obj[n].d168 - s_obj[s_obj[n].i72].d168 < 0.0 && vn - s_obj[s_obj[n].i72].d168 > 0.0) {
                s_obj_force[n].i1992 = 2;
                return 3;
            }
            double g = 0.0;
            if (s_obj[n].d168 - s_obj[s_obj[n].i72].d168 > 0.0)
                g = g - f;
            else if (s_obj[n].d168 - s_obj[s_obj[n].i72].d168 < 0.0)
                g = f + g;
            s_obj_force[n].d1968 = g;
            s_obj[n].d200 += g;
            s_obj_force[n].d1976 = 0;
            s_obj_force[n].d1984 = 0;
            s_obj_force[n].i1992 = 1;
            vn = vx + S_movin * (s_obj[n].d200 * 8.0 / s_obj[n].d216);
            if (s_obj[n].d168 - s_obj[s_obj[n].i72].d168 > 0.0) {
                if (vn - s_obj[s_obj[n].i72].d168 < 0.0) {
                    if (about_obj_lian_sheng_gan(n) == 0) {
                        s_obj[n].d200 = fx;
                        s_obj_force[n].i1992 = 2;
                        s_obj[n].i80 = 1;
                        return 0;
                    }
                }
                s_obj[n].i80 = 0;
                return 0;
            }
            if (s_obj[n].d168 - s_obj[s_obj[n].i72].d168 < 0.0) {
                if (vn - s_obj[s_obj[n].i72].d168 > 0.0) {
                    if (about_obj_lian_sheng_gan(n) == 0) {
                        s_obj_force[n].i1992 = 2;
                        s_obj[n].d200 = fx;
                        s_obj[n].i80 = 1;
                        return 0;
                    }
                }
                s_obj[n].i80 = 0;
                return 0;
            }
            return 0;
        }
        if (s_obj[s_obj[n].i72].i0 == 4) {
            double pa = s_obj[s_obj[n].i72].d328;
            if (s_obj[s_obj[n].i72].i76 == 0) {
                double r = s_obj[s_obj[n].i72].d56 / 180.0 * 3.141592653589793;
                double s = sin(r);
                double x = s_obj[n].d152 + s_obj[n].d16 / 2.0 * s;
                double c = cos(r);
                double xr = s_obj[s_obj[n].i72].d152 + s_obj[s_obj[n].i72].d8 / 3.0;
                double xl = s_obj[s_obj[n].i72].d152 - s_obj[s_obj[n].i72].d8 * 2.0 / 3.0;
                double y = s_obj[s_obj[n].i72].d160 - s_obj[s_obj[n].i72].d16 / 3.0 + s * (s_obj[n].d152 - xl) / c + s_obj[n].d16 / 2.0 / c;
                if (x < xl || x > xr
                    || s_obj[n].d160 > y + s_obj[n].d16 / 20.0 || s_obj[n].d160 < y - s_obj[n].d16 / 20.0) {
                    s_obj[n].i80 = -1;
                    return -1;
                }
                if (s * (s_obj[s_obj[n].i72].d168 - vx) + c * vy > LITTLE_D) {
                    s_obj[n].i80 = -1;
                    return -1;
                }
                double N = s * fx - c * (fy + pa * s / c * s_obj[n].d216);
                double ny = N * c;
                double nx = -N * s;
                s_obj_force[n].d1984 = r;
                s_obj_force[n].d1648[s_obj[n].i72] = nx;
                s_obj_force[n].d1808[s_obj[n].i72] = ny;
                s_obj_force[n].d0 = s_obj_force[n].d0 + nx;
                s_obj_force[n].d8 += ny;
                if (N < 0.0) {
                    s_obj_force[n].d0 -= nx;
                    s_obj_force[n].d8 -= ny;
                    s_obj_force[n].d1648[s_obj[n].i72] = 0;
                    s_obj[n].i80 = -1;
                    s_obj_force[n].d1808[s_obj[n].i72] = 0;
                    return -1;
                }
                if (N > 0.0 && !(x < xl || x > xr || s_obj[n].d160 > y + s_obj[n].d8 / 20.0 || y - s_obj[n].d8 / 20.0 > s_obj[n].d160)) {
                    if (s_obj[n].i80 == -1 && s_obj[n].i92 != 1)
                        s_obj[n].i80 = 0;
                }
                mukuai_ya[s_obj[n].i72] = N;
                s_obj[n].d200 = s_obj[n].d200 - s * N;
                s_obj[n].d208 = s_obj[n].d208 + ny;
                mukuai_xiemian_fy[n] = s_obj[n].d208;
                double f = 0.0;
                if (fabs(s_obj[n].d176) < LITTLE_D) {
                    f = fabs(s_obj[s_obj[n].i72].d32 * N);
                    if (fabs(s_obj[n].d208) <= s * f && about_obj_lian_sheng_gan(n) == 0) {
                        s_obj[n].i80 = 1;
                        s_obj[n].d200 = fx;
                        s_obj[n].d208 = fy;
                        s_obj_force[n].i1992 = 2;
                        return 0;
                    }
                }
                double vn = s_obj[n].d208 / s_obj[n].d216 * S_movin + vy;
                if (s_obj[n].d176 > 0.0) {
                    if (vn < 0.0) {
                        s_obj_force[n].i1992 = 2;
                        return 3;
                    }
                } else if (s_obj[n].d176 < 0.0) {
                    if (vn > 0.0) {
                        s_obj_force[n].i1992 = 2;
                        return 3;
                    }
                }
                if (s_obj[n].d176 < 0.0)
                    f = fabs(s_obj[s_obj[n].i72].d32 * N);
                else if (s_obj[n].d176 > 0.0)
                    f = -fabs(s_obj[s_obj[n].i72].d32 * N);
                s_obj[n].d200 = s_obj[n].d200 + f * c;
                s_obj[n].d208 = s_obj[n].d208 + f * s;
                s_obj_force[n].d1968 = f * c;
                mukuai_moca[s_obj[n].i72] = -f;
                s_obj_force[n].d1984 = r;
                s_obj_force[n].d1976 = f * s;
                vn = s_obj[n].d208 * 0.8 / s_obj[n].d216 * S_movin + vy;
                s_obj_force[n].i1992 = 1;
                if (s_obj[n].d176 > 0.0) {
                    if (vn < 0.0) {
                        if (about_obj_lian_sheng_gan(n) == 0) {
                            s_obj[n].i80 = 1;
                            s_obj_force[n].i1992 = 2;
                            s_obj[n].d200 = fx;
                            s_obj[n].d208 = fy;
                            return 0;
                        }
                    }
                    s_obj[n].i80 = 0;
                    return 0;
                }
                if (s_obj[n].d176 < 0.0) {
                    if (vn > 0.0) {
                        if (about_obj_lian_sheng_gan(n) == 0) {
                            s_obj[n].i80 = 1;
                            s_obj[n].d200 = fx;
                            s_obj_force[n].i1992 = 2;
                            s_obj[n].d208 = fy;
                            return 0;
                        }
                    }
                    s_obj[n].i80 = 0;
                    return 0;
                }
                return 0;
            }
            if (s_obj[s_obj[n].i72].i76 == 1) {
                double r = s_obj[s_obj[n].i72].d64 / 180.0 * 3.141592653589793;
                double s = sin(r);
                double c = cos(r);
                double x = s_obj[n].d152 - s_obj[n].d16 / 2.0 * s;
                double xl = s_obj[s_obj[n].i72].d152 - s_obj[s_obj[n].i72].d8 / 3.0;
                double xr = s_obj[s_obj[n].i72].d152 + s_obj[s_obj[n].i72].d8 * 2.0 / 3.0;
                double y = s_obj[s_obj[n].i72].d160 - s_obj[s_obj[n].i72].d16 / 3.0 + s * (xr - s_obj[n].d152) / c + s_obj[n].d16 / 2.0 / c;
                if (x < xl || x > xr
                    || y + s_obj[n].d16 / 20.0 < s_obj[n].d160 || s_obj[n].d160 < y - s_obj[n].d16 / 20.0) {
                    s_obj[n].i80 = -1;
                    return -1;
                }
                if (s * (vx - s_obj[s_obj[n].i72].d168) + vy * c > LITTLE_D) {
                    s_obj[n].i80 = -1;
                    return -1;
                }
                double N = s * -fx - c * (fy + -pa * s / c * s_obj[n].d216);
                s_obj_force[n].d1984 = 3.141592653589793 - r;
                double nx = s * N;
                s_obj_force[n].d1648[s_obj[n].i72] = nx;
                double ny = c * N;
                s_obj_force[n].d1808[s_obj[n].i72] = ny;
                s_obj_force[n].d0 = s_obj_force[n].d0 + nx;
                s_obj_force[n].d8 += ny;
                if (N < 0.0) {
                    s_obj[n].i80 = -1;
                    s_obj_force[n].d0 = s_obj_force[n].d0 - nx;
                    s_obj_force[n].d8 = s_obj_force[n].d8 - ny;
                    s_obj_force[n].d1648[s_obj[n].i72] = 0;
                    s_obj_force[n].d1808[s_obj[n].i72] = 0;
                    return -1;
                }
                if (N > 0.0 && !(x < xl || x > xr || y + s_obj[n].d16 / 20.0 < s_obj[n].d160)) {
                    if (s_obj[n].i80 == -1 && s_obj[n].i92 != 1)
                        s_obj[n].i80 = 0;
                }
                mukuai_ya[s_obj[n].i72] = N;
                s_obj[n].d200 = s_obj[n].d200 + nx;
                s_obj[n].d208 = s_obj[n].d208 + ny;
                mukuai_xiemian_fy[n] = s_obj[n].d208;
                double f = 0.0;
                if (fabs(s_obj[n].d176) < LITTLE_D) {
                    f = fabs(N * s_obj[s_obj[n].i72].d32);
                    if (fabs(s_obj[n].d208) <= f * s && about_obj_lian_sheng_gan(n) == 0) {
                        s_obj[n].i80 = 1;
                        s_obj[n].d200 = fx;
                        s_obj[n].d208 = fy;
                        s_obj_force[n].i1992 = 2;
                        return 0;
                    }
                }
                double vn = vy + s_obj[n].d208 / s_obj[n].d216 * S_movin;
                if (s_obj[n].d176 > 0.0) {
                    if (vn < 0.0) {
                        s_obj_force[n].i1992 = 2;
                        return 3;
                    }
                } else if (s_obj[n].d176 < 0.0) {
                    if (vn > 0.0) {
                        s_obj_force[n].i1992 = 2;
                        return 3;
                    }
                }
                if (s_obj[n].d176 < 0.0)
                    f = fabs(N * s_obj[s_obj[n].i72].d32);
                else if (s_obj[n].d176 > 0.0)
                    f = -fabs(N * s_obj[s_obj[n].i72].d32);
                mukuai_moca[s_obj[n].i72] = -f;
                s_obj[n].d200 = s_obj[n].d200 - c * f;
                s_obj[n].d208 += s * f;
                s_obj_force[n].d1968 = c * -f;
                s_obj_force[n].d1976 = f * s;
                s_obj_force[n].i1992 = 1;
                vn = vy + S_movin * (s_obj[n].d208 * 0.8 / s_obj[n].d216);
                s_obj_force[n].d1984 = r;
                if (s_obj[n].d176 > 0.0) {
                    if (vn < 0.0) {
                        if (about_obj_lian_sheng_gan(n) == 0) {
                            s_obj_force[n].i1992 = 2;
                            s_obj[n].d200 = fx;
                            s_obj[n].d208 = fy;
                            s_obj[n].i80 = 1;
                            return 0;
                        }
                    }
                    s_obj[n].i80 = 0;
                    return 0;
                }
                if (s_obj[n].d176 < 0.0) {
                    if (vn > 0.0) {
                        if (about_obj_lian_sheng_gan(n) == 0) {
                            s_obj_force[n].i1992 = 2;
                            s_obj[n].i80 = 1;
                            s_obj[n].d200 = fx;
                            s_obj[n].d208 = fy;
                            return 0;
                        }
                    }
                    s_obj[n].i80 = 0;
                    return 0;
                }
                return 0;
            }
        }
        return 0;
    }
    if (s_obj[n].i0 == 3) {
        double sum = 0.0;
        for (int i = 0; i < 50; i++) {
            /* vendor: ends when s_obj[n], not s_obj[i], is empty */
            if (s_obj[n].i0 == 0)
                break;
            if (s_obj[i].i0 == 2 && s_obj[i].i72 == n) {
                if (s_obj[i].i80 == 0) {
                    if (s_obj[i].d168 - s_obj[n].d168 > LITTLE_D)
                        sum = sum + fabs(s_obj[i].d208 * s_obj[n].d32);
                    else if (s_obj[i].d168 - s_obj[n].d168 < -LITTLE_D)
                        sum = sum - fabs(s_obj[n].d32 * s_obj[i].d208);
                } else if (s_obj[i].i80 == 1) {
                    s_obj[n].d216 = s_obj[n].d216 + s_obj[i].d216;
                    if (s_obj[i].i92 == 1)
                        s_obj[n].d200 = s_obj[n].d200 + s_obj[i].d200;
                    else
                        s_obj[n].d200 = s_obj[n].d200 - s_obj_force[i].d1968;
                }
            }
        }
        s_obj[n].d200 = s_obj[n].d200 + sum;
        return 0;
    }
    if (s_obj[n].i0 == 4) {
        for (int i = 0; i < 50; i++) {
            if (s_obj[i].i0 == 0)
                return 0;
            if (s_obj[i].i0 == 2 && s_obj[i].i72 == n) {
                if (s_obj[i].i80 == 0) {
                    if (s_obj[n].i76 == 0) {
                        double r = 3.141592653589793 * (s_obj[n].d56 / 180.0);
                        double s = sin(r);
                        double c = cos(r);
                        s_obj[n].d200 = mukuai_ya[n] * s + fx + c * mukuai_moca[n];
                        s_obj[n].d208 = s_obj[n].d208 - mukuai_ya[n] * c + s * mukuai_moca[n];
                    } else if (s_obj[n].i76 == 1) {
                        double r = s_obj[n].d64 / 180.0 * 3.141592653589793;
                        double s = sin(r);
                        double c = cos(r);
                        s_obj[n].d200 = fx - mukuai_ya[n] * s - mukuai_moca[n] * c;
                        s_obj[n].d208 = s_obj[n].d208 - c * mukuai_ya[n] + s * mukuai_moca[n];
                    }
                    return 0;
                }
                if (s_obj[i].i80 == 1) {
                    s_obj[n].d216 += s_obj[i].d216;
                    s_obj[n].d200 += s_obj[i].d200;
                    s_obj[n].d208 += s_obj[i].d208;
                    return 0;
                }
            }
        }
        return 0;
    }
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
    for (int i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            return 0;
        if (i == n)
            continue;
        if (s_obj[i].i116 == 0)
            continue;
        if (s_obj[i].i0 != 2)
            continue;
        if (s_obj[i].i72 != k)
            continue;
        double m2;
        if (!(s_obj[i].i92 == 1)) {
            m2 = s_obj[i].d264;
        } else {
            m2 = s_obj[k].d264;
            for (int j = 0; j < 50; j++) {
                if (s_obj[j].i0 == 0)
                    break;
                if (s_obj[j].i92 == 1 && s_obj[j].i72 == k)
                    m2 = m2 + s_obj[j].d264;
            }
        }
        double dx = s_obj[i].d152 - s_obj[n].d152;
        double d = fabs(dx);
        if (d < s_obj[i].d8 / 2.0 + s_obj[n].d8 / 2.0 && d > LITTLE_D) {
            if (s_obj[n].i92 == 0)
                s_obj[n].i80 = 0;
            if (s_obj[i].i92 == 0)
                s_obj[i].i80 = 0;
            double a = asin(0.0 / d);
            if (dx < 0.0)
                a = 3.141592653589793 - a;
            if (a < 0.0)
                a = a + 6.283185307179586;
            double b = 1.5707963267948966 + a;
            if (b >= 6.283185307179586)
                b = b - 6.283185307179586;
            double c1 = cos(b);
            double c2 = cos(a);
            double c3 = cos(b - 1.5707963267948966);
            double c4 = cos(1.5707963267948966 - a);
            double x0 = s_obj[i].d152;
            double v1 = s_obj[n].d168 * c2 + c4 * s_obj[n].d176;
            double t2 = c1 * s_obj[i].d168 + c3 * s_obj[i].d176;
            double v2 = s_obj[i].d168 * c2 + c4 * s_obj[i].d176;
            double e = fabs((1.0 - s_obj[n].d128) * (1.0 - s_obj[i].d128));
            double t1 = c1 * s_obj[n].d168 + s_obj[n].d176 * c3;
            double u2 = (v2 * m2 + m1 * v1 - m1 * (v2 * e) + m1 * (v1 * e)) / (m2 + m1);
            s_obj[i].d168 = c1 * t2 + u2 * c2;
            double u1 = u2 + (v2 - v1) * e;
            s_obj[n].d168 = c1 * t1 + c2 * u1;
            s_obj[i].d312 = s_obj[i].d168;
            s_obj[n].d312 = s_obj[n].d168;
            s_obj[i].d152 = s_obj[n].d152 + c2 * (s_obj[i].d8 / 2.0 + s_obj[n].d8 / 2.0) + s_obj[i].d168 * S_movin;
            double dd = s_obj[i].d152 - x0;
            if (s_obj[i].i92 == 1) {
                int q = s_obj[i].i72;
                s_obj[q].d168 = s_obj[i].d168;
                s_obj[q].d312 = s_obj[i].d168;
                s_obj[q].d152 = s_obj[i].d152 - s_obj[i].d96;
                for (int j = 0; j < 50; j++) {
                    if (s_obj[j].i0 == 0)
                        return 0;
                    if (j == i)
                        continue;
                    if (s_obj[j].i92 == 1 && s_obj[j].i72 == s_obj[i].i72)
                        s_obj[j].d152 = s_obj[j].d152 + dd;
                }
            }
            return 0;
        }
    }
    return 0;
}

/* After a pulley is deleted (the first unused hua_lun entry): it is
 * taken out of the ropes' pulley lists, the higher indices renumbered,
 * and the table closed up. (vendor: the rope loop runs to 50, past
 * E_SH_name[20], until an empty name.) */
void deal_hua_lun_data()
{
    for (int i = 0; i < 19; i++) {
        if (hua_lun[i].i0 == 0) {
            for (int k = 0; k < 50; k++) {
                if (E_SH_name[k] == "")
                    break;
                for (int m = 0; m < e_sh_hua_lun[k].i80 && m < 19; m++) {
                    if (e_sh_hua_lun[k].i0[m] == i) {
                        for (int l = m; l < e_sh_hua_lun[k].i80 && l < 19; l++)
                            e_sh_hua_lun[k].i0[l] = e_sh_hua_lun[k].i0[l + 1];
                        e_sh_hua_lun[k].i80 = e_sh_hua_lun[k].i80 - 1;
                    }
                }
                for (int m = 0; m < e_sh_hua_lun[k].i80; m++) {
                    if (e_sh_hua_lun[k].i0[m] > i)
                        e_sh_hua_lun[k].i0[m] = e_sh_hua_lun[k].i0[m] - 1;
                }
            }
            for (int j = i; j < 19; j++) {
                hua_lun[j] = hua_lun[j + 1];
            }
            return;
        }
    }
}

/* Closes up the nail table at its first unused entry. */
void deal_ding_zi_data()
{
    for (int i = 0; i < 19; i++) {
        if (ding_zi[i].i0 == 0) {
            for (int j = i; j < 19; j++) {
                ding_zi[j] = ding_zi[j + 1];
            }
            return;
        }
    }
}

/* Closes up the label table at every unused entry (i40 0). */
void deal_zhu_shi()
{
    for (int i = 0; i < 100; i++) {
        if (zhu_shi[i].i40 == 0) {
            for (int j = i; j < 99; j++) {
                zhu_shi[j] = zhu_shi[j + 1];
            }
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
    for (i = 0; i < 49; i++) {
        if (s_obj[i].i0 == 0) {
            if (DATA_OUT == i)
                DATA_OUT = -1;
            for (j = i; j < 49; j++) {
                s_obj[j] = s_obj[j + 1];
                now_gif_frame[j] = now_gif_frame[j + 1];
                now_gif_clock[j] = now_gif_clock[j + 1];
            }
            for (j = 0; j < 50; j++) {
                if (s_obj[j].i0 == 0)
                    break;
                if (s_obj[j].i0 == 2 && s_obj[j].i72 >= i)
                    s_obj[j].i72 = s_obj[j].i72 - 1;
            }
            return;
        }
    }
}

/* Closes up the fixed-point table at its first unused entry. */
void deal_gu_ding_dian()
{
    for (int i = 0; i < 100; i++) {
        if (gu_ding_dian[i].i0 == 0) {
            for (int j = i; j < 99; j++) {
                gu_ding_dian[j] = gu_ding_dian[j + 1];
            }
            return;
        }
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
    int i, k;

    for (i = 0; i < 20; i++) {
        if (SH[i][3] == 0.0)
            break;
        int o = (int)SH[i][5];
        double len = vlsqrt(pow2(SH[i][0] - s_obj[o].d232, 2) + pow2(SH[i][1] - s_obj[o].d240, 2));
        SH[i][2] = len * 0.99999999;
        SH[i][3] = 1.0;
    }
    for (i = 0; i < 20; i++) {
        if (E_SH[i][3] == 0.0)
            break;
        double len;
        if (e_sh_hua_lun[i].i80 == 0) {
            int a = (int)E_SH[i][0];
            int b = (int)E_SH[i][1];
            len = vlsqrt(pow2(s_obj[a].d232 - s_obj[b].d232, 2) + pow2(s_obj[a].d240 - s_obj[b].d240, 2));
        }
        if (e_sh_hua_lun[i].i80 != 0) {
            len = 0.0;
            int a = (int)E_SH[i][0];
            int p = e_sh_hua_lun[i].i0[0];
            len = len + vlsqrt(pow2(s_obj[a].d152 - hua_lun[p].d8, 2)
                         + pow2(s_obj[a].d160 - hua_lun[p].d16, 2));
            for (k = 0; k < e_sh_hua_lun[i].i80 - 1; k++) {
                int p0 = e_sh_hua_lun[i].i0[k];
                int p1 = e_sh_hua_lun[i].i0[k + 1];
                len = len + vlsqrt(pow2(hua_lun[p0].d8 - hua_lun[p1].d8, 2)
                             + pow2(hua_lun[p0].d16 - hua_lun[p1].d16, 2));
            }
            p = e_sh_hua_lun[i].i0[e_sh_hua_lun[i].i80 - 1];
            int b = (int)E_SH[i][1];
            len = vlsqrt(pow2(s_obj[b].d152 - hua_lun[p].d8, 2)
                         + pow2(s_obj[b].d160 - hua_lun[p].d16, 2)) + len;
        }
        E_SH[i][2] = len * 0.99999999;
        E_SH[i][3] = 1.0;
    }
    for (i = 0; i < 20; i++) {
        if (GAN[i][3] == 0.0)
            break;
        int o = (int)GAN[i][5];
        double len = vlsqrt(pow2(GAN[i][0] - s_obj[o].d232, 2) + pow2(GAN[i][1] - s_obj[o].d240, 2));
        GAN[i][2] = len;
        GAN[i][3] = 1.0;
    }
    for (i = 0; i < 20; i++) {
        if ((int)E_GAN[i][3] == 0)
            break;
        int a = (int)E_GAN[i][0];
        int b = (int)E_GAN[i][1];
        double len = vlsqrt(pow2(s_obj[a].d232 - s_obj[b].d232, 2) + pow2(s_obj[a].d240 - s_obj[b].d240, 2));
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
    double vx, vy, vt, ft, fx, fy, ty, tx, ny, nx;
    fx = s_obj[n].d200;
    fy = s_obj[n].d208;
    if (ct_have_ddd != 1)
        return 0;
    int k = ct_adj_n;
    double dy = s_obj[n].d160 - CT[k][1];
    double dx = s_obj[n].d152 - CT[k][0];
    double q = pow2(dx, 2);
    double d = vlsqrt(q + pow2(dy, 2));
    if (fabs(d) > LITTLE_D) {
        nx = dx / d;
        ny = dy / d;
        tx = -ny;
        ty = nx;
    } else {
        nx = 0.0;
        ny = 0.0;
        tx = 0.0;
        ty = 0.0;
    }
    vx = s_obj[n].d168;
    vy = s_obj[n].d176;
    vt = tx * vx + ty * vy;
    double ox = s_obj[n].d200;
    double oy = s_obj[n].d208;
    ft = tx * ox + ty * oy;
    double N;
    if (q >= 0.0 && q < 1.5707963267948966) {
        q = oy * tx - ty * ox;
    } else if (q >= 1.5707963267948966 && q < 3.141592653589793) {
        q = (dx * -ox) / d - (dy * oy) / d;
    } else if (q >= 3.141592653589793 && q < 4.71238898038469) {
        q = oy * tx - ox * ty;
    } else {
        q = nx * -ox - oy * ny;
    }
    double fs = CT[k][6];
    double v2 = pow2(vt, 2);
    N = q - (s_obj[n].d216 * v2) / CT[k][4];
    s_obj_force[n].d1008[k] = N * nx;
    s_obj_force[n].d1168[k] = ny * N;
    s_obj_force[n].d0 += nx * N;
    s_obj_force[n].d8 += ny * N;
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
        s_obj[n].d200 = fx - (ft - fr) * tx;
        s_obj[n].d208 = fy - ty * (ft - fr);
        return 0;
    }
    double fry = fabs(tx * fr);
    double frx = fabs(ty * fr);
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
    if (-LITTLE_D > (vt + (s_obj[n].d200 * tx + s_obj[n].d208 * ty) / s_obj[n].d216 * S_movin) * vt) {
        if (about_obj_lian_sheng_gan(n) == 0) {
            double f = fx - tx * ft;
            s_obj_force[n].i1992 = 2;
            s_obj[n].d200 = f;
            s_obj[n].d208 = fy - ty * ft;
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
#ifdef __mips__
    for (i = 0; E_GAN_name[i] != ""; i++) {
#else
    for (i = 0; i < 20 && E_GAN_name[i] != ""; i++) {
#endif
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
#ifdef __mips__
    for (i = 0; GAN_name[i] != ""; i++) {
#else
    for (i = 0; i < 20 && GAN_name[i] != ""; i++) {
#endif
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
#ifdef __mips__
    for (i = 0; E_SH_name[i] != ""; i++) {
#else
    for (i = 0; i < 20 && E_SH_name[i] != ""; i++) {
#endif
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
#ifdef __mips__
    for (i = 0; SH_name[i] != ""; i++) {
#else
    for (i = 0; i < 20 && SH_name[i] != ""; i++) {
#endif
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
#ifdef __mips__
    for (i = 0; E_TH_name[i] != ""; i++) {
#else
    for (i = 0; i < 20 && E_TH_name[i] != ""; i++) {
#endif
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
#ifdef __mips__
    for (i = 0; TH_name[i] != ""; i++) {
#else
    for (i = 0; i < 20 && TH_name[i] != ""; i++) {
#endif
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
    if (tb_have == 1) {
        if (fabs(TB[tb_adj_n][4]) < LITTLE_RAD || fabs(TB[tb_adj_n][4] - 3.141592653589793) < LITTLE_RAD) {
            if (s_obj[n].d160 - s_obj[n].d288 * 0.99 > TB[tb_adj_n][6] && s_obj[n].d176 > 0.0)
                return 0;
            if (s_obj[n].d160 + s_obj[n].d288 * 0.99 < TB[tb_adj_n][6] && s_obj[n].d176 < 0.0)
                return 0;
            s_obj[n].d160 = s_obj[n].d304;
            use_tb = tb_have;
            return 0;
        }
        if (fabs(fabs(TB[tb_adj_n][4]) - 1.5707963267948966) < LITTLE_RAD || fabs(fabs(TB[tb_adj_n][4]) - 4.71238898038469) < LITTLE_RAD) {
            if (s_obj[n].d152 - s_obj[n].d288 * 0.99 > TB[tb_adj_n][5] && s_obj[n].d168 > 0.0)
                return 0;
            if (s_obj[n].d152 + s_obj[n].d288 * 0.99 < TB[tb_adj_n][5] && s_obj[n].d168 < 0.0)
                return 0;
            s_obj[n].d152 = s_obj[n].d296;
            use_tb = tb_have;
            return 0;
        }
        double s = sin(TB[tb_adj_n][4]);
        double c = cos(TB[tb_adj_n][4]);
        double v = c * s_obj[n].d168 + s * s_obj[n].d176;
        s_obj[n].d168 = c * v;
        s_obj[n].d176 = s * v;
        double d = fabs(TB[tb_adj_n][0] * s_obj[n].d296 + TB[tb_adj_n][1] * s_obj[n].d304 + TB[tb_adj_n][2]) / vlsqrt(TB[tb_adj_n][0] * TB[tb_adj_n][0] + TB[tb_adj_n][1] * TB[tb_adj_n][1]);
        double px = (TB[tb_adj_n][1] * TB[tb_adj_n][1] / TB[tb_adj_n][0] * s_obj[n].d152 - TB[tb_adj_n][1] * s_obj[n].d160 - TB[tb_adj_n][2]) / (TB[tb_adj_n][0] + TB[tb_adj_n][1] * TB[tb_adj_n][1] / TB[tb_adj_n][0]);
        double py = s_obj[n].d160 + TB[tb_adj_n][1] / TB[tb_adj_n][0] * (px - s_obj[n].d152);
        if (d < s_obj[n].d288 * 0.0001) {
            s_obj[n].d152 = px;
            s_obj[n].d160 = py;
        } else {
            double L = vlsqrt(pow2(s_obj[n].d152 - px, 2) + pow2(s_obj[n].d160 - py, 2));
            s_obj[n].d152 = px + d * ((s_obj[n].d152 - px) / L);
            s_obj[n].d160 = py + d * ((s_obj[n].d160 - py) / L);
        }
        use_tb = 1;
    }
    if (tb_have == 3 || tb_have == 4) {
        double x1, y1, x2, y2;
        if (s_obj[tb_adj_n].i0 == 3) {
            x2 = s_obj[tb_adj_n].d152 - s_obj[tb_adj_n].d8 / 2.0;
            y2 = s_obj[tb_adj_n].d160 + s_obj[tb_adj_n].d16 / 2.0;
            x1 = s_obj[tb_adj_n].d152 + s_obj[tb_adj_n].d8 / 2.0;
            y1 = s_obj[tb_adj_n].d160 + s_obj[tb_adj_n].d16 / 2.0;
        }
        if (s_obj[tb_adj_n].i0 == 4) {
            if (s_obj[tb_adj_n].i76 == 0) {
                x2 = s_obj[tb_adj_n].d152 - s_obj[tb_adj_n].d8 / 3.0 * 2.0;
                y2 = s_obj[tb_adj_n].d160 - s_obj[tb_adj_n].d16 / 3.0;
                x1 = s_obj[tb_adj_n].d152 + s_obj[tb_adj_n].d8 / 3.0;
                y1 = s_obj[tb_adj_n].d160 + s_obj[tb_adj_n].d16 / 3.0 * 2.0;
            }
            if (s_obj[tb_adj_n].i76 == 1) {
                x2 = s_obj[tb_adj_n].d152 - s_obj[tb_adj_n].d8 / 3.0;
                y2 = s_obj[tb_adj_n].d160 + s_obj[tb_adj_n].d16 / 3.0 * 2.0;
                x1 = s_obj[tb_adj_n].d152 + s_obj[tb_adj_n].d8 / 3.0 * 2.0;
                y1 = s_obj[tb_adj_n].d160 - s_obj[tb_adj_n].d16 / 3.0;
            }
        }
        double dx = x2 - x1;
        if (fabs(dx) < LITTLE_D)
            dx = 1e-70;
        double dy = y2 - y1;
        /* vendor: dy too small becomes 1e-70 here, LITTLE_D in the other track functions */
        double B = -dx / (fabs(dy) < LITTLE_D ? 1e-70 : dy);
        double C = B * ((y2 - y1) / dx * x2 - y2);
        double a = atan(-1.0 / B);
        double L = vlsqrt(1.0 + B * B);
        if (fabs(a) < LITTLE_RAD || fabs(a - 3.141592653589793) < LITTLE_RAD) {
            if (s_obj[n].d160 - s_obj[n].d288 * 0.99 > y2 && s_obj[n].d176 > 0.0)
                return 0;
            if (s_obj[n].d160 + s_obj[n].d288 * 0.99 < y2 && s_obj[n].d176 < 0.0)
                return 0;
            s_obj[n].d160 = s_obj[n].d304;
            use_tb = tb_have;
            return 0;
        }
        if (fabs(fabs(a) - 1.5707963267948966) < LITTLE_RAD || fabs(fabs(a) - 4.71238898038469) < LITTLE_RAD) {
            if (s_obj[n].d152 - s_obj[n].d288 * 0.99 > x2 && s_obj[n].d168 > 0.0)
                return 0;
            if (s_obj[n].d152 + s_obj[n].d288 * 0.99 < x2 && s_obj[n].d168 < 0.0)
                return 0;
            s_obj[n].d152 = s_obj[n].d296;
            use_tb = tb_have;
            return 0;
        }
#ifdef NOAH_HOST_PORT
        double s = sin(a);
        double c = cos(a);
#else
        double s = sin(TB[tb_adj_n][4]);
        double c = cos(TB[tb_adj_n][4]);
#endif
        double v = c * s_obj[n].d168 + s * s_obj[n].d176;
        s_obj[n].d168 = c * v;
        s_obj[n].d176 = s * v;
        double d = fabs(s_obj[n].d296 + B * s_obj[n].d304 + C) / vlsqrt(1.0 + B * B);
        double px = (B * B * s_obj[n].d152 - B * s_obj[n].d160 - C) / (1.0 + B * B);
        double py = s_obj[n].d160 + B * (px - s_obj[n].d152);
        if (d < s_obj[n].d288 * 0.0001) {
            s_obj[n].d152 = px;
            s_obj[n].d160 = py;
        } else {
            double L = vlsqrt(pow2(s_obj[n].d152 - px, 2) + pow2(s_obj[n].d160 - py, 2));
            s_obj[n].d152 = px + d * ((s_obj[n].d152 - px) / L);
            s_obj[n].d160 = py + d * ((s_obj[n].d160 - py) / L);
        }
        use_tb = tb_have;
    }
    return 0;
}

/* Turns object n's velocity along the track it rides (see
 * Tb_fun_in_position); on a level or vertical track the velocity
 * component across it is zeroed. */
int Tb_fun_in(int n)
{
    if (tb_have == 1) {
        double s = sin(TB[tb_adj_n][4]);
        double c = cos(TB[tb_adj_n][4]);
        if (fabs(TB[tb_adj_n][4]) < LITTLE_RAD || fabs(TB[tb_adj_n][4] - 3.141592653589793) < LITTLE_RAD) {
            if (s_obj[n].d160 - s_obj[n].d288 * 0.99 > TB[tb_adj_n][6] && s_obj[n].d176 > 0.0)
                return 0;
            if (s_obj[n].d160 + s_obj[n].d288 * 0.99 < TB[tb_adj_n][6] && s_obj[n].d176 < 0.0)
                return 0;
            s_obj[n].d176 = 0;
            use_tb = 1;
            return 0;
        }
        if (fabs(fabs(TB[tb_adj_n][4]) - 1.5707963267948966) < LITTLE_RAD || fabs(fabs(TB[tb_adj_n][4]) - 4.71238898038469) < LITTLE_RAD) {
            if (s_obj[n].d152 - s_obj[n].d288 * 0.99 > TB[tb_adj_n][5] && s_obj[n].d168 > 0.0)
                return 0;
            if (s_obj[n].d152 + s_obj[n].d288 * 0.99 < TB[tb_adj_n][5] && s_obj[n].d168 < 0.0)
                return 0;
            s_obj[n].d168 = 0;
            use_tb = 1;
            return 0;
        }
        double v = c * s_obj[n].d168 + s * s_obj[n].d176;
        s_obj[n].d168 = c * v;
        s_obj[n].d176 = s * v;
        use_tb = 1;
    }
    if (tb_have == 3 || tb_have == 4) {
        double x1, y1, x2, y2;
        if (s_obj[tb_adj_n].i0 == 3) {
            x2 = s_obj[tb_adj_n].d152 - s_obj[tb_adj_n].d8 / 2.0;
            y2 = s_obj[tb_adj_n].d160 + s_obj[tb_adj_n].d16 / 2.0;
            x1 = s_obj[tb_adj_n].d152 + s_obj[tb_adj_n].d8 / 2.0;
            y1 = s_obj[tb_adj_n].d160 + s_obj[tb_adj_n].d16 / 2.0;
        }
        if (s_obj[tb_adj_n].i0 == 4) {
            if (s_obj[tb_adj_n].i76 == 0) {
                x2 = s_obj[tb_adj_n].d152 - s_obj[tb_adj_n].d8 / 3.0 * 2.0;
                y2 = s_obj[tb_adj_n].d160 - s_obj[tb_adj_n].d16 / 3.0;
                x1 = s_obj[tb_adj_n].d152 + s_obj[tb_adj_n].d8 / 3.0;
                y1 = s_obj[tb_adj_n].d160 + s_obj[tb_adj_n].d16 / 3.0 * 2.0;
            }
            if (s_obj[tb_adj_n].i76 == 1) {
                x2 = s_obj[tb_adj_n].d152 - s_obj[tb_adj_n].d8 / 3.0;
                y2 = s_obj[tb_adj_n].d160 + s_obj[tb_adj_n].d16 / 3.0 * 2.0;
                x1 = s_obj[tb_adj_n].d152 + s_obj[tb_adj_n].d8 / 3.0 * 2.0;
                y1 = s_obj[tb_adj_n].d160 - s_obj[tb_adj_n].d16 / 3.0;
            }
        }
        double dx = x2 - x1;
        if (fabs(dx) < LITTLE_D)
            dx = 1e-70;
        double dy = y2 - y1;
        if (fabs(dy) < LITTLE_D)
            dy = 1e-70;
        double B = -dx / dy;
        double a = atan(-1.0 / B);
        double L = vlsqrt(B * B + 1.0);
        if (fabs(a) < LITTLE_RAD || fabs(a - 3.141592653589793) < LITTLE_RAD) {
            if (s_obj[n].d160 - s_obj[n].d288 * 0.99 > y2 && s_obj[n].d176 > 0.0)
                return 0;
            if (s_obj[n].d160 + s_obj[n].d288 * 0.99 < y2 && s_obj[n].d176 < 0.0)
                return 0;
            s_obj[n].d176 = 0;
            use_tb = 1;
            return 0;
        }
        if (fabs(fabs(a) - 1.5707963267948966) < LITTLE_RAD || fabs(fabs(a) - 4.71238898038469) < LITTLE_RAD) {
            if (s_obj[n].d152 - s_obj[n].d288 * 0.99 > x2 && s_obj[n].d168 > 0.0)
                return 0;
            if (s_obj[n].d152 + s_obj[n].d288 * 0.99 < x2 && s_obj[n].d168 < 0.0)
                return 0;
            s_obj[n].d168 = 0;
            use_tb = 1;
            return 0;
        }
        double s = sin(a);
        double c = cos(a);
        double v = c * s_obj[n].d168 + s * s_obj[n].d176;
        s_obj[n].d168 = c * v;
        s_obj[n].d176 = s * v;
        use_tb = 1;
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

/* The picture format, guessed from the last letter of a file name. Nobody
 * calls it, the name is ours. */
QString picture_format(QString name)
{
    char buf[1000];
    int i;

    strcpy(buf, QTextCodec::codecForName("GBK")->fromUnicode(name).data());
    for (i = 0; i < 1000; i++) {
        if (buf[i] == 0)
            break;
    }
    if (buf[i - 1] == 'p' || buf[i - 1] == 'P')
        return "bmp";
    if (buf[i - 1] == 'g' || buf[i - 1] == 'G')
        return "jpg";
    if (buf[i - 1] == 'f' || buf[i - 1] == 'F')
        return "gif";
    return "";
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
    double vx0 = s_obj[n].d168;
    double vy0 = s_obj[n].d176;
    double f = 0.0;
    double a, fx, fy;
    for (int i = 0; ZZ_name[i] != ""; i++) {
        int k = sub_struct_name_to_index(ZZ_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        if (s_obj[n].d152 >= ZZ[i][0] && s_obj[n].d152 <= ZZ[i][2] && s_obj[n].d160 >= ZZ[i][1] && s_obj[n].d160 <= ZZ[i][3]) {
            double v = sqrt(pow2(s_obj[n].d168, 2) + pow2(s_obj[n].d176, 2));
            double F = sqrt(pow2(s_obj[n].d200, 2) + pow2(s_obj[n].d208, 2));
            if (fabs(v) < LITTLE_D) {
                if (ZZ[i][5] != 0.0)
                    return 0;
                if ((int)ZZ[i][6] == 0)
                    f = -ZZ[i][4];
                else if ((int)ZZ[i][6] == 1)
                    f = -ZZ[i][4] * s_obj[n].d216;
                else if ((int)ZZ[i][6] == 2)
                    f = -ZZ[i][4] * 4.0 / 3.0 * 3.141592653589793 * pow3(s_obj[n].d288, 3);
                if (F < LITTLE_D) {
                    a = 0.0;
                } else {
                    a = asin(s_obj[n].d208 / F);
                    if (s_obj[n].d200 < 0.0)
                        a = 3.141592653589793 - a;
                }
                if (fabs(fabs(a) - 3.1415926) < LITTLE_RAD || fabs(a) < LITTLE_RAD) {
                    fx = f * cos(a);
                    fy = 0.0;
                } else if (fabs(fabs(a) - 1.5707963) < LITTLE_RAD || fabs(fabs(a) - 4.7123889000000005) < LITTLE_RAD) {
                    fx = 0.0;
                    fy = f * sin(a);
                } else {
                    fx = f * cos(a);
                    fy = f * sin(a);
                }
                if (s_obj[n].d200 > 0.0) {
                    if (s_obj[n].d200 + fx <= 0.0)
                        s_obj[n].d200 = 0;
                    else
                        s_obj[n].d200 = s_obj[n].d200 + fx;
                } else {
                    if (s_obj[n].d200 + fx >= 0.0)
                        s_obj[n].d200 = 0;
                    else
                        s_obj[n].d200 = s_obj[n].d200 + fx;
                }
                if (s_obj[n].d208 > 0.0) {
                    if (s_obj[n].d208 + fy <= 0.0)
                        s_obj[n].d208 = 0;
                    else
                        s_obj[n].d208 = s_obj[n].d208 + fy;
                } else {
                    if (s_obj[n].d208 + fy >= 0.0)
                        s_obj[n].d208 = 0;
                    else
                        s_obj[n].d208 = s_obj[n].d208 + fy;
                }
                return 0;
            }
            if (ZZ[i][6] == 0.0)
                f = -ZZ[i][4] * powx(fabs(v), ZZ[i][5]);
            if (ZZ[i][6] == 1.0)
                f = -ZZ[i][4] * pow2(v, ZZ[i][5]) * s_obj[n].d216;
            if (ZZ[i][6] == 2.0)
                f = -ZZ[i][4] * powx(v, ZZ[i][5]) * 4.0 / 3.0 * 3.141592653589793 * pow3(s_obj[n].d288, 3);
            if (v < LITTLE_D) {
                a = 0.0;
            } else {
                a = asin(s_obj[n].d176 / v);
                if (s_obj[n].d168 < 0.0)
                    a = 3.141592653589793 - a;
            }
            if (!(fabs(fabs(a) - 3.1415926) < 1e-07 || fabs(a) < 1e-07 || v < LITTLE_D))
                s_obj[n].d208 = s_obj[n].d208 + f * s_obj[n].d176 / v;
            if (!(fabs(fabs(a) - 1.5707963) < LITTLE_RAD || fabs(fabs(a) - 4.7123889000000005) < LITTLE_RAD || v < LITTLE_D))
                s_obj[n].d200 = s_obj[n].d200 + f * s_obj[n].d168 / v;
            double ax = s_obj[n].d200 / s_obj[n].d216;
            double ay = s_obj[n].d208 / s_obj[n].d216;
            if (vx0 * (vx0 + ax * S_movin) < -LITTLE_D
                && vy0 * (vy0 + ay * S_movin) < -LITTLE_D) {
                s_obj[n].d208 = 0;
                s_obj[n].d176 = 0;
#ifdef NOAH_HOST_PORT
                s_obj[n].d200 = 0;
                s_obj[n].d168 = 0;
#endif
                v_stopped = 1;
            }
        }
    }
    return 0;
}

/* Deletes the sub-structures that are switched off (i0 0) or have no
 * name, closing up the table. */
void deal_sub_struct_data()
{
    for (int i = 0; i < sub_struct_count; i++) {
        if (sub_struct[i]->i0 == 0 || sub_struct[i]->s124 == "") {
            delete sub_struct[i];
            sub_struct[i] = 0;
            for (int j = i; j < sub_struct_count - 1; j++)
                sub_struct[j] = sub_struct[j + 1];
            sub_struct_count--;
            i--;
        }
    }
}

/* Closes up the text-label table at its first unused entry. */
void deal_zhu_shi_s_data()
{
    for (int i = 0; i < 100; i++) {
        if (zhu_shi_s[i].i0 == 0) {
            for (int j = i; j < 99; j++) {
                zhu_shi_s[j] = zhu_shi_s[j + 1];
            }
            return;
        }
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
    int kind[20];
    int dis[20];
    for (int i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            return;
        if (s_obj[i].i116 == 0)
            continue;
        if (s_obj[i].c457 == 0 && s_obj[i].c458 == 0 && s_obj[i].c459 == 0 && s_obj[i].c474 == 0 && s_obj[i].c475 == 0 && s_obj[i].c476 == 0)
            continue;
        for (int j = 0; j < 20; j++) {
            dis[j] = 0;
            kind[j] = 0;
        }
restart:
        s_obj_force[i].i2024 = 0;
        s_obj_force[i].d2016 = 0;
        s_obj_force[i].d2000 = 0;
        s_obj_force[i].d2008 = 0;
        s_obj_force[i].i2056 = 0;
        s_obj_force[i].d2048 = 0;
        s_obj_force[i].d2032 = 0;
        s_obj_force[i].d2040 = 0;
        for (int j = 0; j < 20; j++)
            kind[j] = 0;
        for (int j = 0; j < 20 && !(SH_name[j] == ""); j++) {
            if (dis[j] == 1)
                continue;
            int k = sub_struct_name_to_index(SH_name[j]);
            if (SH[j][5] == i && sub_struct[k]->i4 == 1) {
                double dx, dy, L, a;
                double len;
                if (sh_ding[j].i400 == 0) {
                    dx = s_obj[i].d152 - SH[j][0];
                    dy = s_obj[i].d160 - SH[j][1];
                    L = sqrt(pow2(dx, 2) + pow2(dy, 2));
                } else {
                    dx = s_obj[i].d152 - ding_zi[sh_ding[j].i0[sh_ding[j].i400 - 1]].d8;
                    dy = s_obj[i].d160 - ding_zi[sh_ding[j].i0[sh_ding[j].i400 - 1]].d16;
                    L = sqrt(pow2(dx, 2) + pow2(dy, 2));
                    len = L + sqrt(pow2(SH[j][0] - ding_zi[sh_ding[j].i0[sh_ding[j].i400 - 1]].d8, 2) + pow2(SH[j][1] - ding_zi[sh_ding[j].i0[sh_ding[j].i400 - 1]].d16, 2));
                    for (int m = 0; m < sh_ding[j].i400 - 1; m++)
                        len = len + sqrt(pow2(ding_zi[sh_ding[j].i0[m]].d8 - ding_zi[sh_ding[j].i0[m + 1]].d8, 2) + pow2(ding_zi[sh_ding[j].i0[m]].d16 - ding_zi[sh_ding[j].i0[m + 1]].d16, 2));
                }
                if ((L - SH[j][2] > -0.0001 * SH[j][2] && sh_ding[j].i400 == 0) || (len - SH[j][2] > -0.0001 * SH[j][2] && sh_ding[j].i400 != 0)) {
                    if (fabs(dy) < LITTLE_D) {
                        if (dx >= 0.0)
                            a = 0.0;
                        else
                            a = 3.141592653589793;
                    } else {
                        a = asin(dy / L);
                        if (dx < 0.0)
                            a = 3.141592653589793 - a;
                        if (a < 0.0)
                            a = 6.283185307179586 + a;
                    }
                    if (s_obj_force[i].i2024 == 0) {
                        s_obj_force[i].i2024 = 1;
                        kind[j] = 1;
                        s_obj_force[i].d2016 = a;
                    } else if (s_obj_force[i].i2056 == 0) {
                        s_obj_force[i].i2056 = 1;
                        kind[j] = 2;
                        s_obj_force[i].d2048 = a;
                    }
                }
            }
        }
        for (int j = 0; j < 20 && !(GAN_name[j] == ""); j++) {
            int k = sub_struct_name_to_index(GAN_name[j]);
            if (GAN[j][5] == i && sub_struct[k]->i4 == 1) {
                double a;
                double dx = s_obj[i].d152 - GAN[j][0];
                double dy = s_obj[i].d160 - GAN[j][1];
                double L = sqrt(pow2(dx, 2) + pow2(dy, 2));
                if (fabs(dy) < LITTLE_D) {
                    if (dx >= 0.0)
                        a = 0.0;
                    else
                        a = 3.141592653589793;
                } else {
                    a = asin(dy / L);
                    if (dx < 0.0)
                        a = 3.141592653589793 - a;
                    if (a < 0.0)
                        a = 6.283185307179586 + a;
                }
                if (s_obj_force[i].i2024 == 0) {
                    s_obj_force[i].d2016 = a;
                    s_obj_force[i].i2024 = 1;
                } else if (s_obj_force[i].i2056 == 0) {
                    s_obj_force[i].d2048 = a;
                    s_obj_force[i].i2056 = 1;
                }
            }
        }
        int mode = 0;
        if (s_obj_force[i].i1992 == 2) {
            if (s_obj_force[i].i2024 == 0) {
                s_obj_force[i].d2016 = s_obj_force[i].d1984;
                s_obj_force[i].i2024 = 1;
                mode = 1;
            } else if (s_obj_force[i].i2056 == 0) {
                s_obj_force[i].d2048 = s_obj_force[i].d1984;
                s_obj_force[i].i2056 = 1;
                mode = 2;
            }
        }
        double fx = s_obj[i].d216 * s_obj[i].d184 - s_obj_force[i].d0;
        double fy = s_obj[i].d216 * s_obj[i].d192 - s_obj_force[i].d8;
        double T = sqrt(pow2(fx, 2) + pow2(fy, 2));     /* vendor: not used */
        double b = xy_to_rad(fx, fy);                   /* vendor: not used */
        if (s_obj_force[i].i2024 == 1 && s_obj_force[i].i2056 == s_obj_force[i].i2024) {
            double t1 = tan(s_obj_force[i].d2016);
            double t2 = tan(s_obj_force[i].d2048);
            s_obj_force[i].d2000 = (fy - fx * t2) / (t1 - t2);
            s_obj_force[i].d2008 = t1 * s_obj_force[i].d2000;
            s_obj_force[i].d2032 = fx - s_obj_force[i].d2000;
            s_obj_force[i].d2040 = t2 * s_obj_force[i].d2032;
            double r1 = xy_to_rad(s_obj_force[i].d2000, s_obj_force[i].d2008);
            double r2 = xy_to_rad(s_obj_force[i].d2032, s_obj_force[i].d2040);
            for (int j = 0; j < 20; j++) {
                if (kind[j] == 1) {
                    if (fabs(r1 - s_obj_force[i].d2016) < 1.0) {
                        dis[j] = 1;
                        goto restart;
                    }
                } else if (kind[j] == 2) {
                    if (fabs(r2 - s_obj_force[i].d2048) < 1.0) {
                        dis[j] = 1;
                        goto restart;
                    }
                }
            }
        } else if (s_obj_force[i].i2024 == 1 && s_obj_force[i].i2056 == 0) {
            s_obj_force[i].d2000 = fx;
            s_obj_force[i].d2008 = fy;
            double T = sqrt(pow2(s_obj_force[i].d2000, 2) + pow2(s_obj_force[i].d2008, 2));
            double b = xy_to_rad(s_obj_force[i].d2000, s_obj_force[i].d2008);
            T = T * cos(s_obj_force[i].d2016 - b);
            s_obj_force[i].d2000 = T * cos(s_obj_force[i].d2016);
            s_obj_force[i].d2008 = T * sin(s_obj_force[i].d2016);
            double r1 = xy_to_rad(s_obj_force[i].d2000, s_obj_force[i].d2008);
            for (int j = 0; j < 20; j++) {
                if (kind[j] == 1) {
                    if (fabs(r1 - s_obj_force[i].d2016) < 1.0) {
                        dis[j] = 1;
                        goto restart;
                    }
                }
            }
        }
        if (mode == 1) {
            s_obj_force[i].d1968 = s_obj_force[i].d2000;
            s_obj_force[i].d1976 = s_obj_force[i].d2008;
            s_obj_force[i].i1992 = 1;
            s_obj_force[i].d2000 = 0;
            s_obj_force[i].d2008 = 0;
            s_obj_force[i].i2024 = 0;
        } else if (mode == 2) {
            s_obj_force[i].d1968 = s_obj_force[i].d2032;
            s_obj_force[i].d1976 = s_obj_force[i].d2040;
            s_obj_force[i].i1992 = 1;
            s_obj_force[i].d2032 = 0;
            s_obj_force[i].d2040 = 0;
            s_obj_force[i].i2056 = 0;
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
    int i;

restart:
    for (i = 0; i < 100; i++) {
        if (du_liang[i].i0 == 0) {
            if (du_liang[i].s64 != "")
                myallbl.deletebl(myallbl.nametoindex(du_liang[i].s64));
            for (int j = i; j < 99; j++)
                du_liang[j] = du_liang[j + 1];
            break;
        }
    }
    for (i = 0; i < 100; i++) {
        if (du_liang[i].i0 == 0)
            break;
        int k = 0;
        if (du_liang[i].s76 != "")
            k = obj_name_to_index(du_liang[i].i40, du_liang[i].s76);
        if (k == -1) {
            du_liang[i].i0 = 0;
            goto restart;
        }
        if (du_liang[i].s80 != "")
            k = obj_name_to_index(du_liang[i].i48, du_liang[i].s80);
        if (k == -1) {
            du_liang[i].i0 = 0;
            goto restart;
        }
        if (du_liang[i].s84 != "")
            k = obj_name_to_index(du_liang[i].i56, du_liang[i].s84);
        if (k == -1) {
            du_liang[i].i0 = 0;
            goto restart;
        }
    }
    for (i = 0; i < 100; i++) {
        if (gu_ding_dian[i].i0 == 0)
            return;
        if (myallbl.nametoindex(gu_ding_dian[i].s92) == -1)
            gu_ding_dian[i].s92 = "0";
        if (myallbl.nametoindex(gu_ding_dian[i].s96) == -1)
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
#ifdef NOAH_HOST_PORT
            i--;        /* the next one has moved here */
#endif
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
    for (int i = 0;; i++) {
        if (0.0 == TB[i][0] && 0.0 == TB[i][1])
            break;
        int k = sub_struct_name_to_index(TB_name[i]);
        if (0 == sub_struct[k]->i4)
            continue;
        if (tb_have == 1 && i == tb_adj_n)
            continue;
        if (((s_obj[n].d152 > TB[i][5] && s_obj[n].d152 > TB[i][7]) || (TB[i][5] > s_obj[n].d152 && s_obj[n].d152 < TB[i][7]))
            && ((s_obj[n].d160 > TB[i][6] && s_obj[n].d160 > TB[i][8]) || (s_obj[n].d160 < TB[i][6] && s_obj[n].d160 < TB[i][8])))
            continue;
        if (TB[i][8] < TB[i][6] && (TB[i][6] < s_obj[n].d160 - s_obj[n].d288 || s_obj[n].d160 + s_obj[n].d288 < TB[i][8]))
            continue;
        if (TB[i][8] > TB[i][6] && (TB[i][8] < s_obj[n].d160 - s_obj[n].d288 || s_obj[n].d160 + s_obj[n].d288 < TB[i][6]))
            continue;
        if (TB[i][5] > TB[i][7] && (s_obj[n].d152 - s_obj[n].d288 > TB[i][5] || s_obj[n].d288 + s_obj[n].d152 < TB[i][7]))
            continue;
        if (TB[i][7] > TB[i][5] && (s_obj[n].d152 - s_obj[n].d288 > TB[i][7] || s_obj[n].d288 + s_obj[n].d152 < TB[i][5]))
            continue;
        double d = (s_obj[n].d152 * TB[i][0] + s_obj[n].d160 * TB[i][1] + TB[i][2]) / TB[i][3];
        if (d > 0.0) {
            if (d - s_obj[n].d288 > 0.0)
                continue;
        } else {
            if (d + s_obj[n].d288 < 0.0)
                continue;
        }
        if (fabs(TB[i][4]) < LITTLE_RAD || fabs(TB[tb_adj_n][4] - 3.141592653589793) < LITTLE_RAD) {
            s_obj[n].d160 += s_obj[n].d176 * S_movin;
            use_tb = 1;
            continue;
        }
        if (fabs(fabs(TB[i][4]) - 1.5707963267948966) < LITTLE_RAD || fabs(fabs(TB[tb_adj_n][4]) - 4.71238898038469) < LITTLE_RAD) {
            use_tb = 1;
            s_obj[n].d152 += S_movin * s_obj[n].d168;
            continue;
        }
        double s = sin(TB[i][4]);
        double c = cos(TB[i][4]);
        double vn = -(-s_obj[n].d168 * s + c * s_obj[n].d176);
        s_obj[n].d152 += s * vn * S_movin;
        use_tb = 1;
        s_obj[n].d160 -= c * vn * S_movin;
    }
    for (int i = 0; i < 50; i++) {
        if (0 == s_obj[i].i0)
            break;
        if (tb_have == 3 && i == tb_adj_n && tb_have == s_obj[i].i0)
            continue;
        if (tb_have == 4 && tb_adj_n == i && s_obj[i].i0 == tb_have)
            continue;
        if (3 != s_obj[i].i0 && s_obj[i].i0 != 4)
            continue;
        double x2, x1, y1, y2;
        if (s_obj[i].i0 == 3) {
            y1 = s_obj[i].d160 + s_obj[i].d16 / 2.0;
            x2 = s_obj[i].d152 - s_obj[i].d8 / 2.0;
            x1 = s_obj[i].d152 + s_obj[i].d8 / 2.0;
            y2 = s_obj[i].d160 + s_obj[i].d16 / 2.0;
        }
        if (s_obj[i].i0 == 4) {
            if (s_obj[i].i76 == 0) {
                x2 = s_obj[i].d152 - s_obj[i].d8 / 3.0 * 2.0;
                y1 = 2.0 * (s_obj[i].d16 / 3.0) + s_obj[i].d160;
                x1 = s_obj[i].d8 / 3.0 + s_obj[i].d152;
                y2 = s_obj[i].d160 - s_obj[i].d16 / 3.0;
            }
            if (s_obj[i].i76 == 1) {
                x2 = s_obj[i].d152 - s_obj[i].d8 / 3.0;
                x1 = s_obj[i].d152 + s_obj[i].d8 / 3.0 * 2.0;
                y2 = s_obj[i].d160 + 2.0 * (s_obj[i].d16 / 3.0);
                y1 = s_obj[i].d160 - s_obj[i].d16 / 3.0;
            }
        }
        double dx = x2 - x1;
        if (fabs(dx) < LITTLE_D)
            dx = LITTLE_D;
        double dy = y2 - y1;
        if (fabs(dy) < LITTLE_D)
            dy = LITTLE_D;
        double B = -dx / dy;
        double C = B * ((y2 - y1) / dx * x2 - y2);
        double a = atan(-1.0 / B);
        double L = vlsqrt(1.0 + B * B);
        if (((s_obj[n].d152 > x1 && x2 < s_obj[n].d152) || (s_obj[n].d152 < x1 && s_obj[n].d152 < x2))
            && ((s_obj[n].d160 > y1 && s_obj[n].d160 > y2) || (s_obj[n].d160 < y1 && s_obj[n].d160 < y2)))
            continue;
        if (y2 > y1 && (s_obj[n].d160 - s_obj[n].d288 > y2 || s_obj[n].d160 + s_obj[n].d288 < y1))
            continue;
        if (y2 < y1 && (s_obj[n].d160 - s_obj[n].d288 > y1 || s_obj[n].d160 + s_obj[n].d288 < y2))
            continue;
        if (x2 > x1 && (s_obj[n].d152 - s_obj[n].d288 > x2 || s_obj[n].d288 + s_obj[n].d152 < x1))
            continue;
        if (x1 > x2 && (s_obj[n].d152 - s_obj[n].d288 > x1 || s_obj[n].d152 + s_obj[n].d288 < x2))
            continue;
        double d = (s_obj[n].d152 + B * s_obj[n].d160 + C) / L;
        if (d > 0.0) {
            if (d - s_obj[n].d288 > 0.0)
                continue;
        } else {
            if (0.0 > d + s_obj[n].d288)
                continue;
        }
        if (fabs(a) < LITTLE_RAD || LITTLE_RAD > fabs(a - 3.141592653589793)) {
            s_obj[n].d160 = s_obj[n].d160 + s_obj[n].d176 * S_movin;
            use_tb = s_obj[i].i0;
            continue;
        }
        if (fabs(fabs(a) - 1.5707963267948966) < LITTLE_RAD || LITTLE_RAD > fabs(fabs(a) - 4.71238898038469)) {
            use_tb = s_obj[i].i0;
            s_obj[n].d152 += S_movin * s_obj[n].d168;
            continue;
        }
        double s = sin(a);
        double c = cos(a);
        use_tb = s_obj[i].i0;
        double vn = -(s * -s_obj[n].d168 + c * s_obj[n].d176);
        s_obj[n].d152 += s * vn * S_movin;
        s_obj[n].d160 -= c * vn * S_movin;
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
    for (int i = 0; i < 20; i++) {
        if (TB[i][0] == 0.0 && TB[i][1] == 0.0)
            break;
        int k = sub_struct_name_to_index(TB_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        if (tb_have == 1 && i == tb_adj_n)
            continue;
        if (((s_obj[n].d152 > TB[i][5] && s_obj[n].d152 > TB[i][7]) || (s_obj[n].d152 < TB[i][5] && s_obj[n].d152 < TB[i][7]))
            && ((s_obj[n].d160 > TB[i][6] && s_obj[n].d160 > TB[i][8]) || (s_obj[n].d160 < TB[i][6] && TB[i][8] > s_obj[n].d160)))
            continue;
        if (TB[i][8] < TB[i][6] && (TB[i][6] < s_obj[n].d160 - s_obj[n].d288 || TB[i][8] > s_obj[n].d160 + s_obj[n].d288))
            continue;
        if (TB[i][6] < TB[i][8] && (s_obj[n].d160 - s_obj[n].d288 > TB[i][8] || s_obj[n].d160 + s_obj[n].d288 < TB[i][6]))
            continue;
        if (TB[i][5] > TB[i][7] && (s_obj[n].d152 - s_obj[n].d288 > TB[i][5] || s_obj[n].d152 + s_obj[n].d288 < TB[i][7]))
            continue;
        if (TB[i][5] < TB[i][7] && (s_obj[n].d152 - s_obj[n].d288 > TB[i][7] || s_obj[n].d152 + s_obj[n].d288 < TB[i][5]))
            continue;
        double d = (TB[i][2] + (s_obj[n].d152 * TB[i][0] + s_obj[n].d160 * TB[i][1])) / TB[i][3];
        if (d > 0.0) {
            if (d - s_obj[n].d288 > 0.0)
                continue;
        } else {
            if (d + s_obj[n].d288 < 0.0)
                continue;
        }
        if (fabs(TB[i][4]) < LITTLE_RAD || fabs(TB[tb_adj_n][4] - 3.141592653589793) < LITTLE_RAD) {
            s_obj[n].d160 -= S_movin * s_obj[n].d176;
            s_obj[n].d176 = -s_obj[n].d320 * (1.0 - s_obj[n].d128);
            use_tb = 1;
            continue;
        }
        if (fabs(fabs(TB[i][4]) - 1.5707963267948966) < LITTLE_RAD || fabs(fabs(TB[tb_adj_n][4]) - 4.71238898038469) < LITTLE_RAD) {
            s_obj[n].d152 -= s_obj[n].d168 * S_movin;
            use_tb = 1;
            s_obj[n].d168 = -s_obj[n].d312 * (1.0 - s_obj[n].d128);
            continue;
        }
        double c = cos(TB[i][4]);
        double s = sin(TB[i][4]);
        double vn = -(-s_obj[n].d168 * s + c * s_obj[n].d176);
        s_obj[n].d152 -= s * vn * S_movin;
        double wt = c * s_obj[n].d312 + s * s_obj[n].d320;
        double wn = -(c * s_obj[n].d320 - s_obj[n].d312 * s) * (1.0 - s_obj[n].d128);
        s_obj[n].d160 += c * vn * S_movin;
        s_obj[n].d168 = c * wt - s * wn;
        s_obj[n].d176 = wt * s + wn * c;
        use_tb = 1;
    }
    for (int i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if (tb_have == 3 && i == tb_adj_n && s_obj[i].i0 == tb_have)
            continue;
        if (tb_have == 4 && i == tb_adj_n && s_obj[i].i0 == tb_have)
            continue;
        if (s_obj[i].i0 != 3 && s_obj[i].i0 != 4)
            continue;
        double y1, x2, x1, y2;
        if (s_obj[i].i0 == 3) {
            x1 = s_obj[i].d152 + s_obj[i].d8 / 2.0;
            y1 = s_obj[i].d16 / 2.0 + s_obj[i].d160;
            x2 = s_obj[i].d152 - s_obj[i].d8 / 2.0;
            y2 = s_obj[i].d160 + s_obj[i].d16 / 2.0;
        }
        if (s_obj[i].i0 == 4) {
            if (s_obj[i].i76 == 0) {
                x2 = s_obj[i].d152 - s_obj[i].d8 / 3.0 * 2.0;
                x1 = s_obj[i].d152 + s_obj[i].d8 / 3.0;
                y1 = s_obj[i].d160 + 2.0 * (s_obj[i].d16 / 3.0);
                y2 = s_obj[i].d160 - s_obj[i].d16 / 3.0;
            }
            if (s_obj[i].i76 == 1) {
                x2 = s_obj[i].d152 - s_obj[i].d8 / 3.0;
                y1 = s_obj[i].d160 - s_obj[i].d16 / 3.0;
                x1 = s_obj[i].d152 + s_obj[i].d8 / 3.0 * 2.0;
                y2 = s_obj[i].d160 + s_obj[i].d16 / 3.0 * 2.0;
            }
        }
        double dx = x2 - x1;
        if (fabs(dx) < LITTLE_D)
            dx = 1e-70;
        double dy = y2 - y1;
        if (fabs(dy) < LITTLE_D)
            dy = LITTLE_D;
        double B = -dx / dy;
        double C = ((y2 - y1) / dx * x2 - y2) * B;
        double a = atan(-1.0 / B);
        double L = vlsqrt(B * B + 1.0);
        if (((x1 < s_obj[n].d152 && s_obj[n].d152 > x2) || (s_obj[n].d152 < x1 && s_obj[n].d152 < x2))
            && ((y1 < s_obj[n].d160 && s_obj[n].d160 > y2) || (s_obj[n].d160 < y1 && y2 > s_obj[n].d160)))
            continue;
        if (y2 > y1 && (s_obj[n].d160 - s_obj[n].d288 > y2 || s_obj[n].d160 + s_obj[n].d288 < y1))
            continue;
        if (y1 > y2 && (s_obj[n].d160 - s_obj[n].d288 > y1 || s_obj[n].d160 + s_obj[n].d288 < y2))
            continue;
        if (x1 < x2 && (s_obj[n].d152 - s_obj[n].d288 > x2 || s_obj[n].d152 + s_obj[n].d288 < x1))
            continue;
        if (x1 > x2 && (s_obj[n].d152 - s_obj[n].d288 > x1 || s_obj[n].d288 + s_obj[n].d152 < x2))
            continue;
        double d = (s_obj[n].d160 * B + s_obj[n].d152 + C) / L;
        if (d > 0.0) {
            if (d - s_obj[n].d288 > 0.0)
                continue;
        } else {
            if (s_obj[n].d288 + d < 0.0)
                continue;
        }
        if (fabs(a) < LITTLE_RAD || fabs(a - 3.141592653589793) < LITTLE_RAD) {
            s_obj[n].d160 -= s_obj[n].d176 * S_movin;
            use_tb = s_obj[i].i0;
            s_obj[n].d176 = -s_obj[n].d320 * (1.0 - s_obj[n].d128);
            continue;
        }
        if (fabs(fabs(a) - 1.5707963267948966) < LITTLE_RAD || fabs(fabs(a) - 4.71238898038469) < LITTLE_RAD) {
            s_obj[n].d152 -= s_obj[n].d168 * S_movin;
            s_obj[n].d168 = -s_obj[n].d312 * (1.0 - s_obj[n].d128);
            use_tb = s_obj[i].i0;
            continue;
        }
        double s1 = sin(TB[i][4]);
        double c1 = cos(TB[i][4]);
        double s = sin(a);
        double c = cos(a);
        double vn = -(-s_obj[n].d168 * s1 + c1 * s_obj[n].d176);
        double wt = s_obj[n].d312 * c + s * s_obj[n].d320;
        double wn = -(c * s_obj[n].d320 - s_obj[n].d312 * s) * (1.0 - s_obj[n].d128);
        s_obj[n].d152 = s_obj[n].d152 - s1 * vn * S_movin;
        s_obj[n].d160 += S_movin * (c1 * vn);
        s_obj[n].d168 = c * wt - wn * s;
        use_tb = s_obj[i].i0;
        s_obj[n].d176 = s * wt + c * wn;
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
            double r = E_SH[i][2];
            if (L <= r)
                continue;
            if (r / 1000.0 < L - r) {
                double m1 = s_obj[n].d216;
                double m2 = s_obj[b].d216;
                if (fabs(L) > LITTLE_D) {
                    double e = m2 / (m2 + m1) * (L - r);
                    s_obj[n].d152 += e * dx / L;
                    s_obj[n].d160 += e * dy / L;
                }
                VLM_UNSTICK((&s_obj[n]))
                if (tb_get_no_n(b) == 0)
                    ct_get_no_n(b);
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
        double e = len + len2 - E_SH[i][2];
        double dxa = hua_lun[p].d8 - s_obj[oa].d152;
        double uay, uax;
        double da = sqrt(pow2(dxa, 2) + pow2(dya, 2));
        if (!(fabs(da) > LITTLE_D)) {
            uax = 0.0;
            uay = 0.0;
        } else {
            uay = dya / da;
            uax = dxa / da;
        }
        p = e_sh_hua_lun[i].i0[e_sh_hua_lun[i].i80 - 1];
        ob = (int)E_SH[i][1];
        double uby, ubx;
        double dyb = hua_lun[p].d16 - s_obj[ob].d160;
        double dxb = hua_lun[p].d8 - s_obj[ob].d152;
        double db = sqrt(pow2(dxb, 2) + pow2(dyb, 2));
        if (!(fabs(db) > LITTLE_D)) {
            uby = 0.0;
            ubx = 0.0;
        } else {
            uby = dyb / db;
            ubx = dxb / db;
        }
        if (!(E_SH[i][2] / 1000.0 < e))
            continue;
        oa = (int)E_SH[i][0];
        ob = (int)E_SH[i][1];
        S_OBJ* A = &s_obj[oa];
        double M = A->d216 + s_obj[ob].d216;
        double ea = e * (s_obj[ob].d216 / M);
        double eb = e * (A->d216 / M);
        if (oa == n) {
            A->d152 = ea * uax + A->d152;
            A->d160 = uay * ea + A->d160;
            VLM_UNSTICK(A)
            if (tb_get_no_n(ob) == 0 && ct_get_no_n((int)E_SH[i][1]) == 0) {
                S_OBJ* B = &s_obj[(int)E_SH[i][1]];
                B->d152 += ubx * eb;
                B->d160 += uby * eb;
                VLM_UNSTICK(B)
            }
        }
        if ((int)E_SH[i][1] == n) {
            s_obj[n].d152 = s_obj[n].d152 + ubx * eb;
            s_obj[n].d160 = s_obj[n].d160 + eb * uby;
            if (tb_get_no_n((int)E_SH[i][0]) == 0 && ct_get_no_n((int)E_SH[i][0]) == 0) {
                S_OBJ* C = &s_obj[(int)E_SH[i][0]];
                C->d152 = C->d152 + uax * ea;
                C->d160 = ea * uay + C->d160;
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
        double ra, rb, va;
        if (e_sh_hua_lun[i].i80 == 0) {
            double dy = s_obj[b].d160 - s_obj[n].d160;
            double dx = s_obj[b].d152 - s_obj[n].d152;
            double L = sqrt(pow2(dx, 2) + pow2(dy, 2));
            if (E_SH[i][2] > L)
                continue;
            double vx = s_obj[n].d168;
            double vy = s_obj[n].d176;
            double v = sqrt(pow2(vx, 2) + pow2(vy, 2));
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
            if (fabs(dy) < LITTLE_D) {
                if (dx >= 0.0)
                    ra = 0.0;
                else
                    ra = 3.141592653589793;
            } else {
                ra = asin(dy / L);
                if (dx < 0.0)
                    ra = 3.141592653589793 - ra;
            }
            ra += 3.141592653589793;
            if (ra < 0.0)
                ra += 6.283185307179586;
            if (ra >= 6.283185307179586)
                ra -= 6.283185307179586;
            rb = ra - 3.141592653589793;
            if (rb < 0.0)
                rb = 6.283185307179586 + rb;
            if (fabs(rb - va) < 1.5707963267948966)
                continue;
            if (fabs(6.283185307179586 + rb - va) < 1.5707963267948966)
                continue;
            if (fabs(rb - 6.283185307179586 - va) < 1.5707963267948966)
                continue;
            if (L != 0.0) {
                double ux = dx / L;
                double uy = dy / L;
                double t1 = -uy * s_obj[n].d168 + s_obj[n].d176 * ux;
                double v2 = ux * s_obj[b].d168 + uy * s_obj[b].d176;
                double t2 = -uy * s_obj[b].d168 + s_obj[b].d176 * ux;
                double v1 = ux * s_obj[n].d168 + uy * s_obj[n].d176;
                double vn = (v1 * s_obj[n].d216 + s_obj[b].d216 * v2) / (s_obj[b].d216 + s_obj[n].d216);
                s_obj[n].d168 = vn * ux + -uy * t1;
                s_obj[n].d176 = uy * vn + ux * t1;
                s_obj[b].d168 = t2 * -uy + ux * vn;
                s_obj[b].d176 = uy * vn + ux * t2;
            }
            have_each_sh = 1;
            continue;
        }
        int p = e_sh_hua_lun[i].i0[0];
        int m;
        double len = sqrt(pow2(s_obj[a].d152 - hua_lun[p].d8, 2)
                          + pow2(s_obj[a].d160 - hua_lun[p].d16, 2)) + 0.0;
        for (m = 0; m < e_sh_hua_lun[i].i80 - 1; m++) {
            int p0 = e_sh_hua_lun[i].i0[m];
            int p1 = e_sh_hua_lun[i].i0[1 + m];
            len = sqrt(pow2(hua_lun[p0].d8 - hua_lun[p1].d8, 2)
                             + pow2(hua_lun[p0].d16 - hua_lun[p1].d16, 2)) + len;
        }
        p = e_sh_hua_lun[i].i0[e_sh_hua_lun[i].i80 - 1];
        int ob = (int)E_SH[i][1];
        double len2 = sqrt(pow2(s_obj[ob].d152 - hua_lun[p].d8, 2)
                           + pow2(s_obj[ob].d160 - hua_lun[p].d16, 2));
        if (len2 + len < E_SH[i][2])
            continue;
        int oa = (int)E_SH[i][0];
        double wxa = s_obj[oa].d168;
        double wya = s_obj[oa].d176;
        double sa = sqrt(pow2(wxa, 2) + pow2(wya, 2));
        if (fabs(wya) < LITTLE_D) {
            if (wxa >= 0.0)
                va = 0.0;
            else
                va = 3.141592653589793;
        } else {
            va = asin(wya / sa);
            if (wxa < 0.0)
                va = 3.141592653589793 - va;
            if (va < 0.0)
                va = va + 6.283185307179586;
        }
        p = e_sh_hua_lun[i].i0[0];
        oa = (int)E_SH[i][0];
        double dxa = hua_lun[p].d8 - s_obj[oa].d152;
        double dya = hua_lun[p].d16 - s_obj[oa].d160;
        double da = sqrt(pow2(dxa, 2) + pow2(dya, 2));
        if (fabs(dya) < LITTLE_D) {
            if (dxa >= 0.0)
                ra = 0.0;
            else
                ra = 3.141592653589793;
        } else {
            ra = asin(dya / da);
            if (dxa < 0.0)
                ra = 3.141592653589793 - ra;
            if (ra < 0.0)
                ra += 6.283185307179586;
        }
        oa = (int)E_SH[i][0];
        double vxa = s_obj[oa].d168;
        ob = (int)E_SH[i][1];
        double uxa = dxa / da;
        double vya = s_obj[oa].d176;
        double uya = dya / da;
        double wyb = s_obj[ob].d176;
        double na = vxa * uxa + uya * vya;
        double wxb = s_obj[ob].d168;
        double sb = sqrt(pow2(wxb, 2) + pow2(wyb, 2));
        if (fabs(wyb) < LITTLE_D) {
            if (wxb >= 0.0)
                va = 0.0;
            else
                va = 3.141592653589793;
        } else {
            va = asin(wyb / sb);
            if (wxb < 0.0)
                va = 3.141592653589793 - va;
            if (va < 0.0)
                va += 6.283185307179586;
        }
        ob = (int)E_SH[i][1];
        p = e_sh_hua_lun[i].i0[e_sh_hua_lun[i].i80 - 1];
        double dyb = hua_lun[p].d16 - s_obj[ob].d160;
        double dxb = hua_lun[p].d8 - s_obj[ob].d152;
        double db = sqrt(pow2(dxb, 2) + pow2(dyb, 2));
        ob = (int)E_SH[i][1];
        double uxb = dxb / db;
        double uyb = dyb / db;
        double vxb = s_obj[ob].d168;
        double vyb = s_obj[ob].d176;
        double nb = uxb * vxb + vyb * uyb;
        if (na + nb > 0.0)
            continue;
        double ta = -dya / da * vxa + vya * uxa;
        double tb = -dyb / db * vxb + uxb * vyb;
        oa = (int)E_SH[i][0];
        double vn = (s_obj[oa].d216 * na - s_obj[ob].d216 * nb) / (s_obj[oa].d216 + s_obj[ob].d216);
        have_each_sh = 1;
        s_obj[oa].d168 = vn * uxa + ta * (-dya / da);
        s_obj[oa].d176 = uya * vn + uxa * ta;
        s_obj[ob].d168 = uxb * -vn + -dyb / db * tb;
        s_obj[ob].d176 = -vn * uyb + uxb * tb;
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
        if (sub_struct[k]->i4 == 0)
            continue;
        if ((int)SH[i][5] != n)
            continue;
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
            len = 0.0;
            int p = sh_ding[i].i0[0];
            len += sqrt(pow2(SH[i][0] - ding_zi[p].d8, 2) + pow2(SH[i][1] - ding_zi[p].d16, 2));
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
            if (L < SH[i][2])
                continue;
        } else {
            if (L < SH[i][2] - len)
                continue;
        }
        if (sh_ding[i].i400 == 0) {
            if (fabs(L) > LITTLE_D) {
                s_obj[n].d152 = SH[i][0] + SH[i][2] * dx / L * 1.000000000000001;
                s_obj[n].d160 = SH[i][1] + dy * SH[i][2] / L * 1.000000000000001;
            }
        } else {
            if (fabs(L) > LITTLE_D) {
                s_obj[n].d152 = ding_zi[sh_ding[i].i0[sh_ding[i].i400 - 1]].d8 + dx * (SH[i][2] - len) / L * 1.000000000000001;
                s_obj[n].d160 = ding_zi[sh_ding[i].i0[sh_ding[i].i400 - 1]].d16 + dy * (SH[i][2] - len) / L * 1.000000000000001;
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
    for (int i = 0; ; i++) {
        if (SH[i][3] == 0.0)
            break;
        int k = sub_struct_name_to_index(SH_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        if (SH[i][5] != n)
            continue;
        double len, dy, dx;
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
            len = 0.0;
            int p = sh_ding[i].i0[0];
            len = len + sqrt(pow2(SH[i][0] - ding_zi[p].d8, 2) + pow2(SH[i][1] - ding_zi[p].d16, 2));
            for (int m = 0; m < sh_ding[i].i400 - 1; m++) {
                int p0 = sh_ding[i].i0[m];
                int p1 = sh_ding[i].i0[m + 1];
                len += sqrt(pow2(ding_zi[p0].d8 - ding_zi[p1].d8, 2)
                                 + pow2(ding_zi[p0].d16 - ding_zi[p1].d16, 2));
            }
        }
        if (s_obj[n].d288 >= L)
            continue;
        if (sh_ding[i].i400 == 0) {
            if (L < SH[i][2])
                continue;
        } else {
            if (SH[i][2] - len > L)
                continue;
        }
        double vx = s_obj[n].d168;
        double vy = s_obj[n].d176;
        double v = sqrt(pow2(vx, 2) + pow2(vy, 2));
        if (fabs(v) <= LITTLE_D)
            continue;
        double va, ra, rb;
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
        if (!(fabs(dy) < LITTLE_D)) {
            ra = asin(dy / L);
            if (dx < 0.0)
                ra = 3.141592653589793 - ra;
            if (ra < 0.0)
                ra += 6.283185307179586;
        } else {
            if (dx >= 0.0)
                ra = 0.0;
            else
                ra = 3.141592653589793;
        }
        rb = ra - 3.141592653589793;
        if (rb < 0.0)
            rb = 6.283185307179586 + rb;
        if (fabs(rb - va) < 1.5707963267948966)
            continue;
        if (fabs(rb + 6.283185307179586 - va) < 1.5707963267948966)
            continue;
        if (fabs(rb - 6.283185307179586 - va) < 1.5707963267948966)
            continue;
        double t = cos(va - (1.5707963267948966 + ra)) * v;
        s_obj[n].d176 = t * dx / L;
        s_obj[n].d168 = dy * -t / L;
    }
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
    for (int i = 0; i < 20; i++) {
        if (E_SH[i][3] < 0.1)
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
            if (L <= E_SH[i][2])
                continue;
            double e = L - E_SH[i][2];
            double m1 = s_obj[n].d216;
            double m2 = s_obj[b].d216;
            double M = m1 + m2;
            if (fabs(L) > LITTLE_D) {
                s_obj[n].d152 = s_obj[n].d152 + dx * (m2 / M * e) / L;
                s_obj[n].d160 = s_obj[n].d160 + dy * (m2 / M * e) / L;
            }
            VLM_UNSTICK((&s_obj[n]))
            if (tb_get_no_n(b) == 0 && ct_get_no_n(b) == 0) {
                if (fabs(L) > LITTLE_D) {
                s_obj[b].d152 = s_obj[b].d152 - dx * (m1 / M * e) / L;
                s_obj[b].d160 = s_obj[b].d160 - dy * (m1 / M * e) / L;
            }
                VLM_UNSTICK((&s_obj[b]))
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
        double e = len + len2 - E_SH[i][2];
        double dxa = hua_lun[p].d8 - s_obj[oa].d152;
        double uay, uax;
        double da = sqrt(pow2(dxa, 2) + pow2(dya, 2));
        if (!(fabs(da) > LITTLE_D)) {
            uax = 0.0;
            uay = 0.0;
        } else {
            uay = dya / da;
            uax = dxa / da;
        }
        p = e_sh_hua_lun[i].i0[e_sh_hua_lun[i].i80 - 1];
        ob = (int)E_SH[i][1];
        double uby, ubx;
        double dyb = hua_lun[p].d16 - s_obj[ob].d160;
        double dxb = hua_lun[p].d8 - s_obj[ob].d152;
        double db = sqrt(pow2(dxb, 2) + pow2(dyb, 2));
        if (!(fabs(db) > LITTLE_D)) {
            uby = 0.0;
            ubx = 0.0;
        } else {
            uby = dyb / db;
            ubx = dxb / db;
        }
        oa = (int)E_SH[i][0];
        ob = (int)E_SH[i][1];
        S_OBJ* A = &s_obj[oa];
        double M = A->d216 + s_obj[ob].d216;
        double ea = e * (s_obj[ob].d216 / M);
        double eb = e * (A->d216 / M);
        if (oa == n) {
            A->d152 = ea * uax + A->d152;
            A->d160 = uay * ea + A->d160;
            VLM_UNSTICK(A)
            if (tb_get_no_n(ob) == 0 && ct_get_no_n((int)E_SH[i][1]) == 0) {
                S_OBJ* B = &s_obj[(int)E_SH[i][1]];
                B->d152 += ubx * eb;
                B->d160 += uby * eb;
                VLM_UNSTICK(B)
            }
        }
        if ((int)E_SH[i][1] == n) {
            s_obj[n].d152 = s_obj[n].d152 + ubx * eb;
            s_obj[n].d160 = s_obj[n].d160 + eb * uby;
            if (tb_get_no_n((int)E_SH[i][0]) == 0 && ct_get_no_n((int)E_SH[i][0]) == 0) {
                S_OBJ* C = &s_obj[(int)E_SH[i][0]];
                C->d152 = C->d152 + uax * ea;
                C->d160 = ea * uay + C->d160;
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
    use_tb = 0;
    tb_have = 0;
    for (int i = 0;; i++) {
        if (TB[i][0] == 0.0 && TB[i][1] == 0.0)
            break;
        int k = sub_struct_name_to_index(TB_name[i]);
        if (sub_struct[k]->i4 == 0)
            continue;
        if (((s_obj[n].d152 > TB[i][5] && s_obj[n].d152 > TB[i][7]) || (TB[i][5] > s_obj[n].d152 && TB[i][7] > s_obj[n].d152))
            && ((s_obj[n].d160 > TB[i][6] && TB[i][8] < s_obj[n].d160) || (TB[i][6] > s_obj[n].d160 && TB[i][8] > s_obj[n].d160)))
            continue;
        if (TB[i][8] < TB[i][6] && (s_obj[n].d160 - s_obj[n].d288 > TB[i][6] || TB[i][8] > s_obj[n].d288 + s_obj[n].d160))
            continue;
        if (TB[i][6] < TB[i][8] && (TB[i][8] < s_obj[n].d160 - s_obj[n].d288 || TB[i][6] > s_obj[n].d288 + s_obj[n].d160))
            continue;
        if (TB[i][5] > TB[i][7] && (s_obj[n].d152 - s_obj[n].d288 > TB[i][5] || s_obj[n].d152 + s_obj[n].d288 < TB[i][7]))
            continue;
        if (TB[i][7] > TB[i][5] && (s_obj[n].d152 - s_obj[n].d288 > TB[i][7] || s_obj[n].d152 + s_obj[n].d288 < TB[i][5]))
            continue;
        double d = (TB[i][2] + (TB[i][0] * s_obj[n].d152 + TB[i][1] * s_obj[n].d160)) / TB[i][3];
        if (d > 0.0) {
            if (d - s_obj[n].d288 > 0.0)
                continue;
        } else {
            if (s_obj[n].d288 + d < 0.0)
                continue;
        }
        tb_have = 1;
        tb_adj_n = i;
        return 0;
    }
    for (int i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            return 0;
        if (s_obj[i].i0 != 3 && s_obj[i].i0 != 4)
            continue;
        double y1, y2, x1, x2;
        if (s_obj[i].i0 == 3) {
            x1 = s_obj[i].d152 + s_obj[i].d8 / 2.0;
            y1 = s_obj[i].d160 + s_obj[i].d16 / 2.0;
            y2 = s_obj[i].d16 / 2.0 + s_obj[i].d160;
            x2 = s_obj[i].d152 - s_obj[i].d8 / 2.0;
        }
        if (s_obj[i].i0 == 4) {
            if (s_obj[i].i76 == 0) {
                x2 = s_obj[i].d152 - s_obj[i].d8 / 3.0 * 2.0;
                y1 = s_obj[i].d16 / 3.0 * 2.0 + s_obj[i].d160;
                x1 = s_obj[i].d152 + s_obj[i].d8 / 3.0;
                y2 = s_obj[i].d160 - s_obj[i].d16 / 3.0;
            }
            if (s_obj[i].i76 == 1) {
                x2 = s_obj[i].d152 - s_obj[i].d8 / 3.0;
                y2 = s_obj[i].d160 + s_obj[i].d16 / 3.0 * 2.0;
                x1 = s_obj[i].d8 / 3.0 * 2.0 + s_obj[i].d152;
                y1 = s_obj[i].d160 - s_obj[i].d16 / 3.0;
            }
        }
        double dx = x2 - x1;
        if (fabs(dx) < LITTLE_D)
            dx = 1e-70;
        double dy = y2 - y1;
        if (fabs(dy) < LITTLE_D)
            dy = LITTLE_D;
        double B = -dx / dy;
        double L = vlsqrt(B * B + 1.0);
        double C = ((y2 - y1) / dx * x2 - y2) * B;
        if (((s_obj[n].d152 > x1 && s_obj[n].d152 > x2) || (x1 > s_obj[n].d152 && x2 > s_obj[n].d152))
            && ((s_obj[n].d160 > y1 && s_obj[n].d160 > y2) || (s_obj[n].d160 < y1 && s_obj[n].d160 < y2)))
            continue;
        if (y2 > y1 && (s_obj[n].d160 - s_obj[n].d288 > y2 || y1 > s_obj[n].d288 + s_obj[n].d160))
            continue;
        if (y1 > y2 && (s_obj[n].d160 - s_obj[n].d288 > y1 || y2 > s_obj[n].d288 + s_obj[n].d160))
            continue;
        if (x1 < x2 && (s_obj[n].d152 - s_obj[n].d288 > x2 || s_obj[n].d288 + s_obj[n].d152 < x1))
            continue;
        if (x1 > x2 && (s_obj[n].d152 - s_obj[n].d288 > x1 || x2 > s_obj[n].d152 + s_obj[n].d288))
            continue;
        double d = (B * s_obj[n].d160 + s_obj[n].d152 + C) / L;
        if (d > 0.0) {
            if (d - s_obj[n].d288 > 0.0)
                continue;
        } else {
            if (s_obj[n].d288 + d < 0.0)
                continue;
        }
        tb_adj_n = i;
        tb_have = s_obj[i].i0;
        return 0;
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
    int cnt = 0;
    int i;
    double inv_s, inv_e;
    inv_s = 1.0 / PHY_S;
    inv_e = 1.0 / ENLARGE;
    S_movin = PHY_S;
    for (int i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        mukuai_ya[i] = 0;
        mukuai_moca[i] = 0;
        mukuai_xiemian_fy[i] = 0;
        if (s_obj[i].c473 == 1) {
            for (int j = 0; j < 20; j++) {
                s_obj_force[i].d16[j] = 0;
                s_obj_force[i].d176[j] = 0;
                s_obj_force[i].d336[j] = 0;
                s_obj_force[i].d496[j] = 0;
            }
        }
        if (s_obj[i].c474 == 1) {
            for (int j = 0; j < 20; j++) {
                s_obj_force[i].d688[j] = 0;
                s_obj_force[i].d848[j] = 0;
                s_obj_force[i].d1008[j] = 0;
                s_obj_force[i].d1168[j] = 0;
                s_obj_force[i].d1328[j] = 0;
                s_obj_force[i].d1488[j] = 0;
                s_obj_force[i].d1648[j] = 0;
                s_obj_force[i].d1808[j] = 0;
            }
        }
        s_obj_force[i].d0 = 0;
        s_obj_force[i].d8 = 0;
        s_obj_force[i].i1992 = 0;
        s_obj_force[i].d2000 = 0;
        s_obj_force[i].d2008 = 0;
        s_obj_force[i].i2024 = 0;
        s_obj_force[i].d2032 = 0;
        s_obj_force[i].d2040 = 0;
        s_obj_force[i].i2056 = 0;
        s_obj_force[i].d656 = 0;
        s_obj_force[i].d664 = 0;
        s_obj_force[i].d672 = 0;
        s_obj_force[i].d680 = 0;
    }
    for (int i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if (s_obj[i].i0 != 3 && s_obj[i].i0 != 4 && s_obj[i].i92 != 1) {
            order[cnt] = i;
            cnt++;
        }
    }
    for (int i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if (s_obj[i].i0 == 2 && s_obj[i].i92 == 1) {
            order[cnt] = i;
            cnt++;
        }
    }
    for (int i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if (s_obj[i].i0 != 1 && s_obj[i].i0 != 2) {
            order[cnt] = i;
            cnt++;
        }
    }
    for (int i = 0;; i++) {
        if ((int)SH[i][3] == 0)
            break;
        set_sheng_ding_enable(i);
    }
    for (int i = 0;; i++) {
        if ((int)SH[i][3] == 0)
            break;
        jisuan_sheng_ding_c(i, 1);
    }
    for (i = 0; i < cnt; i++) {
        int n = order[i];
        if (s_obj[n].i116 == 0)
            continue;
        int stopped = 0;
        double invm = 1.0 / s_obj[n].d216;
        double x0 = s_obj[n].d152;
        double y0 = s_obj[n].d160;
        double vx0 = s_obj[n].d168;
        double vy0 = s_obj[n].d176;
        /* the provisional step */
        v_stopped = 0;
        s_obj[n].d216 = s_obj[n].d264;
        s_obj[n].d200 = 0;
        s_obj[n].d208 = 0;
        s_obj[n].d200 = s_obj[n].d200 + s_obj[n].d272;
        s_obj[n].d208 = s_obj[n].d208 + s_obj[n].d280;
        if (EARTH_G)
            s_obj[n].d208 = s_obj[n].d208 - s_obj[n].d216 * PHY_GG;
        s_obj_force[n].d0 = s_obj[n].d200;
        s_obj_force[n].d8 = s_obj[n].d208;
        if (s_obj[n].i0 == 1 || s_obj[n].i0 == 2) {
            if (F_NEWTON)
                f_Newton(n);
            if (EACH_NEWTON)
                each_Newton(n);
            double ax = s_obj[n].d200;
            double ay = s_obj[n].d208;
            if (F_E)
                f_E(n);
            if (F_EA)
                f_EA(n);
            if (EACH_E)
                each_E(n);
            s_obj_force[n].d656 = s_obj[n].d200 - ax;
            s_obj_force[n].d664 = s_obj[n].d208 - ay;
            ax = s_obj[n].d200;
            ay = s_obj[n].d208;
            if (F_BA)
                f_BA(n);
            s_obj_force[n].d672 = s_obj[n].d200 - ax;
            s_obj_force[n].d680 = s_obj[n].d208 - ay;
            if (EACH_TH)
                each_Th(n);
            if (F_TH)
                f_Th(n);
            if (FORCE_Z)
                force_z(n);
            s_obj_force[n].d0 = s_obj[n].d200;
            s_obj_force[n].d8 = s_obj[n].d208;
            if (CT_FUN && s_obj[n].i0 == 1) {
                ct_get_ddd(n);
                ct_moca_f(n);
            }
            if (s_obj[n].i0 == 1) {
                tb_get_no(n);
                tb_moca_f(n);
            }
            if (RELATIVITY)
                Relativity(n);
        }
        if (s_obj[n].i0 == 2 || s_obj[n].i0 == 3 || s_obj[n].i0 == 4) {
            f_moca_with_mukuai(n);
            f_moca_with_ground(n);
        }
        s_obj[n].d184 = invm * s_obj[n].d200;
        s_obj[n].d192 = invm * s_obj[n].d208;
        s_obj[n].d168 = s_obj[n].d168 + S_movin * s_obj[n].d184;
        s_obj[n].d176 = s_obj[n].d176 + S_movin * s_obj[n].d192;
        if (v_stopped == 1) {
            s_obj[n].d168 = 0;
            s_obj[n].d176 = 0;
            stopped = 1;
        }
        if (s_obj[n].i0 == 1 || s_obj[n].i0 == 2) {
            if (F_SH)
                f_Sh(n);
            if (F_GAN)
                f_gan(n);
        }
        if (s_obj[n].i0 == 1) {
            if (CT_FUN)
                Ct_fun_in(n);
            Tb_fun_in(n);
        }
        if (s_obj[n].i0 == 3 || s_obj[n].i0 == 4)
            s_obj[n].d176 = 0;
        /* the corrector: the forces at the provisional position */
        if (!(s_obj[n].i0 == 2 && s_obj[n].i80 == 1)) {
            deal_mukuai_sudu(n, 1);
            if ((ct_have_ddd == 1 && CT_FUN == 1) || (tb_have == 1 && TB_FUN == 1)) {
                s_obj[n].d152 = s_obj[n].d152 + S_movin * s_obj[n].d168;
                s_obj[n].d160 = s_obj[n].d160 + S_movin * s_obj[n].d176;
            } else {
                s_obj[n].d152 = s_obj[n].d152 + (s_obj[n].d312 + s_obj[n].d168) * S_movin / 2.0;
                s_obj[n].d160 = s_obj[n].d160 + S_movin * (s_obj[n].d320 + s_obj[n].d176) / 2.0;
            }
            if (s_obj[n].i0 == 1 || s_obj[n].i0 == 2) {
                if (F_SH)
                    f_Sh_position(n);
                if (F_GAN)
                    f_GAN_position(n);
                if (s_obj[n].i0 == 1) {
                    Tb_fun(n);
                    Tb_fun_position(n);
                    if (CT_FUN) {
                        Ct_fun(n);
                        f_CT_position(n);
                    }
                }
            }
            s_obj[n].d216 = s_obj[n].d264;
            double ax1 = s_obj[n].d184;
            double ay1 = s_obj[n].d192;
            if (!start_key) {
                s_obj[n].d152 = s_obj[n].d232;
                s_obj[n].d160 = s_obj[n].d240;
                s_obj[n].d168 = s_obj[n].d248;
                s_obj[n].d176 = s_obj[n].d256;
            }
            s_obj[n].d200 = 0;
            s_obj[n].d208 = 0;
            s_obj[n].d200 = s_obj[n].d200 + s_obj[n].d272;
            s_obj[n].d208 = s_obj[n].d208 + s_obj[n].d280;
            if (EARTH_G)
                s_obj[n].d208 = s_obj[n].d208 - s_obj[n].d216 * PHY_GG;
            s_obj_force[n].d0 = s_obj[n].d200;
            s_obj_force[n].d8 = s_obj[n].d208;
            if (s_obj[n].i0 == 1 || s_obj[n].i0 == 2) {
                if (F_NEWTON)
                    f_Newton(n);
                if (EACH_NEWTON)
                    each_Newton(n);
                if (F_E)
                    f_E(n);
                if (F_EA)
                    f_EA(n);
                if (EACH_E)
                    each_E(n);
                if (F_BA)
                    f_BA(n);
                if (EACH_TH)
                    each_Th(n);
                if (F_TH)
                    f_Th(n);
                if (FORCE_Z)
                    force_z(n);
                s_obj_force[n].d0 = s_obj[n].d200;
                s_obj_force[n].d8 = s_obj[n].d208;
                if (CT_FUN && s_obj[n].i0 == 1) {
                    ct_get_ddd(n);
                    ct_moca_f(n);
                }
                if (s_obj[n].i0 == 1) {
                    tb_get_no(n);
                    tb_moca_f(n);
                }
                if (RELATIVITY)
                    Relativity(n);
            }
            if (s_obj[n].i0 == 2 || s_obj[n].i0 == 3 || s_obj[n].i0 == 4) {
                f_moca_with_mukuai(n);
                f_moca_with_ground(n);
            }
            s_obj[n].d184 = (ax1 + invm * s_obj[n].d200) / 2.0;
            s_obj[n].d192 = (ay1 + invm * s_obj[n].d208) / 2.0;
            s_obj[n].d152 = x0;
            s_obj[n].d160 = y0;
            s_obj[n].d168 = vx0 + S_movin * s_obj[n].d184;
            s_obj[n].d176 = vy0 + S_movin * s_obj[n].d192;
            if (v_stopped == 1 || stopped == 1) {
                s_obj[n].d168 = 0;
                s_obj[n].d176 = 0;
            }
        }
        if (s_obj[n].i0 == 1 || s_obj[n].i0 == 2) {
            if (F_SH)
                f_Sh(n);
            if (F_GAN)
                f_gan(n);
            if (EACH_SH)
                each_Sh(n);
            if (EACH_GAN)
                each_gan(n);
            if (BUMP)
                bump_mukuai(n);
            if (s_obj[n].i0 == 1) {
                bump_ding(n);
                if (BUMP && s_obj[n].i0 == 1 && s_obj[n].i116 != 0) {
                    for (int j = 0; s_obj[j].i0 != 0; j++) {
                        if (j != n && s_obj[j].i116 != 0 && s_obj[j].i0 == 1) {
                            double r = s_obj[j].d288 + s_obj[n].d288;
                            if (fabs(s_obj[j].d152 - s_obj[n].d152) > r)
                                continue;
                            if (fabs(s_obj[j].d160 - s_obj[n].d160) > r)
                                continue;
                            if (r * r < (s_obj[j].d160 - s_obj[n].d160) * (s_obj[j].d160 - s_obj[n].d160) + pow2(s_obj[j].d152 - s_obj[n].d152, 2))
                                continue;
                            bump(n, j);
                        }
                    }
                }
                if (CT_FUN)
                    Ct_fun_in(n);
                Tb_fun_in(n);
            }
        }
        if (s_obj[n].i0 == 3 || s_obj[n].i0 == 4)
            s_obj[n].d176 = 0;
        deal_mukuai_sudu(n, 1);
        if ((ct_have_ddd == 1 && CT_FUN == 1) || (tb_have == 1 && TB_FUN == 1) || v_stopped == 1 || stopped == 1) {
            s_obj[n].d152 = s_obj[n].d152 + S_movin * s_obj[n].d168;
            s_obj[n].d160 = s_obj[n].d160 + S_movin * s_obj[n].d176;
        } else {
            s_obj[n].d152 = s_obj[n].d152 + (s_obj[n].d312 + s_obj[n].d168) * S_movin / 2.0;
            s_obj[n].d160 = s_obj[n].d160 + S_movin * (s_obj[n].d320 + s_obj[n].d176) / 2.0;
        }
        if (s_obj[n].i0 == 1 || s_obj[n].i0 == 2) {
            if (F_SH)
                f_Sh_position(n);
            if (F_GAN)
                f_GAN_position(n);
            if (EACH_SH)
                each_sh_position(n);
            if (EACH_SH && have_each_sh == 1) {
                int ball = -1;
                if (s_obj[n].i0 == 1) {
                    for (int r = 0; r < 20; r++) {
                        if ((int)E_SH[r][3] == 0)
                            break;
                        if ((int)E_SH[r][0] == n && s_obj[(int)E_SH[r][1]].i0 == 1) {
                            ball = (int)E_SH[r][0];
                            break;
                        }
                        if ((int)E_SH[r][1] == n && s_obj[(int)E_SH[r][0]].i0 == 1) {
                            ball = (int)E_SH[r][1];
                            break;
                        }
                    }
                }
                if (ball == -1)
                    need_each_sh_position(n);
                if (s_obj[n].i0 == 1) {
                    if (tb_get_no_n(n) != 0 || ct_get_no_n(n) != 0)
                        need_each_sh_position(n);
                }
            }
            if (EACH_GAN)
                f_each_gan_position(n);
            if (s_obj[n].i0 == 1) {
                Tb_fun(n);
                Tb_fun_position(n);
                Tb_fun_in_position(n);
                if (CT_FUN) {
                    Ct_fun(n);
                    f_CT_position(n);
                }
            }
        }
        s_obj[n].d184 = inv_s * (s_obj[n].d168 - vx0);
        s_obj[n].d192 = inv_s * (s_obj[n].d176 - vy0);
        if (start_key == 1) {
            s_obj[n].i348 = (int)(CENTRX + inv_e * s_obj[n].d152 + 0.5);
            s_obj[n].i352 = (int)(CENTRY - inv_e * s_obj[n].d160 + 0.5);
        }
    }
    for (int i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 2 && s_obj[i].i80 != -1) {
            deal_mukuai_sudu(i, 1);
            deal_mukuai_positoin(i, 1);
            if (start_key == 1) {
                s_obj[i].i348 = (int)(CENTRX + s_obj[i].d152 / ENLARGE + 0.5);
                s_obj[i].i352 = (int)(CENTRY - s_obj[i].d160 / ENLARGE + 0.5);
            }
        }
    }
    for (int i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        s_obj[i].d184 = (s_obj[i].d168 - s_obj[i].d312) / S_movin;
        s_obj[i].d192 = (s_obj[i].d176 - s_obj[i].d320) / S_movin;
    }
    ji_suan_jing_ding();
    if (!start_key)
        return 0;
    for (int i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if (s_obj[i].i0 == 2 && s_obj[i].i80 == 1) {
            if (s_obj[s_obj[i].i72].i0 == 3) {
                s_obj[i].d184 = s_obj[s_obj[i].i72].d184;
                s_obj[i].d192 = s_obj[s_obj[i].i72].d192;
                s_obj[i].d168 = s_obj[s_obj[i].i72].d168;
                s_obj[i].d176 = s_obj[s_obj[i].i72].d176;
                s_obj[i].d312 = s_obj[s_obj[i].i72].d312;
                s_obj[i].d320 = s_obj[s_obj[i].i72].d320;
                s_obj[i].d152 = s_obj[i].d296 + S_movin * (s_obj[i].d312 + s_obj[i].d168) / 2.0;
                s_obj[i].d160 = s_obj[i].d304 + S_movin * (s_obj[i].d320 + s_obj[i].d176) / 2.0;
                if (s_obj[i].i92 == 1) {
                    s_obj[i].d152 = s_obj[s_obj[i].i72].d152 + s_obj[i].d96;
                    s_obj[i].d160 = s_obj[s_obj[i].i72].d160 + s_obj[i].d104;
                }
                s_obj[i].i348 = (int)(CENTRX + s_obj[i].d152 / ENLARGE + 0.5);
                s_obj[i].i352 = (int)(CENTRY - s_obj[i].d160 / ENLARGE + 0.5);
                if (s_obj[i].i92 != 1 && !(s_obj[i].d208 > -1e-10) && !(s_obj[s_obj[i].i72].d32 < 1e-10))
                    s_obj[i].i80 = 0;
            } else if (s_obj[s_obj[i].i72].i0 == 4) {
                s_obj[i].d184 = s_obj[s_obj[i].i72].d184;
                s_obj[i].d192 = s_obj[s_obj[i].i72].d192;
                s_obj[i].d168 = s_obj[s_obj[i].i72].d168;
                s_obj[i].d176 = s_obj[s_obj[i].i72].d176;
                s_obj[i].d312 = s_obj[s_obj[i].i72].d312;
                s_obj[i].d320 = s_obj[s_obj[i].i72].d320;
                s_obj[i].d152 = s_obj[i].d296 + (s_obj[i].d312 + s_obj[i].d168) * S_movin / 2.0;
                s_obj[i].d160 = s_obj[i].d304 + S_movin * (s_obj[i].d320 + s_obj[i].d176) / 2.0;
                s_obj[i].i348 = (int)(CENTRX + s_obj[i].d152 / ENLARGE + 0.5);
                s_obj[i].i352 = (int)(CENTRY - s_obj[i].d160 / ENLARGE + 0.5);
                if (s_obj[s_obj[i].i72].i76 == 0) {
                    double f = mukuai_ya[s_obj[i].i72] * s_obj[s_obj[i].i72].d32 * sin(s_obj[s_obj[i].i72].d56 / 180.0 * 3.141592653589793);
                    if (fabs(f) < fabs(mukuai_xiemian_fy[i]))
                        s_obj[i].i80 = 0;
                    else
                        s_obj_force[i].i1992 = 2;
                } else if (s_obj[s_obj[i].i72].i76 == 1) {
                    double f = mukuai_ya[s_obj[i].i72] * s_obj[s_obj[i].i72].d32 * sin(s_obj[s_obj[i].i72].d64 / 180.0 * 3.141592653589793);
                    if (fabs(f) < fabs(mukuai_xiemian_fy[i]))
                        s_obj[i].i80 = 0;
                    else
                        s_obj_force[i].i1992 = 2;
                }
            }
        }
    }
    for (int i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if (s_obj[i].i116 == 0) {
            s_obj[i].d152 = s_obj[i].d232;
            s_obj[i].d160 = s_obj[i].d240;
            s_obj[i].d168 = s_obj[i].d248;
            s_obj[i].d176 = s_obj[i].d256;
            s_obj[i].d184 = 0;
            s_obj[i].d192 = 0;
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
