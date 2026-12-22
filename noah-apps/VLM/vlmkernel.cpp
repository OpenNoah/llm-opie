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
 * here those are packed.
 *
 * Written so far: the globals and deal_new_all. Pending: the kernel
 * functions (0x633950..0x6520f4). */

#include <iostream>
#include <qstring.h>
#include <qstringlist.h>
#include "vlmkernel.h"
#include <stdlib.h>          /* srand */
#include <time.h>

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
