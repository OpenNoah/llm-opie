#ifndef VLMKERNEL_H
#define VLMKERNEL_H

/* vlmkernel.h -- the simulation model's globals and the kernel's
 * functions (vlmkernel.cpp, the vendor unit @0x633950..0x6551c0). The
 * record types are in vlmrecords.h. */

#include <qstring.h>
#include "vlmrecords.h"

extern double LITTLE_RAD;
extern double LITTLE_D;
extern int text_out_bit;
extern double d_xiuzheng_sh;
extern double G_N;
extern double E_K;
extern double CEEC;
extern double PHY_GG;
extern double PHY_C;
extern int CENTRX;
extern int CENTRY;
extern double ENLARGE;
extern double vector_v_bili;
extern double vector_a_bili;
extern double vector_f_bili;
extern int vector_v_color;
extern int vector_a_color;
extern int vectot_f0_color;
extern int vectot_fh_color;
extern int vectot_g_color;
extern int vectot_kulun_color;
extern int vectot_wanyouyinli_color;
extern int vectot_luolunzi_color;
extern int vectot_zunili_color;
extern int vectot_tanli_color;
extern int vectot_zhichili_color;
extern int vectot_mocali_color;
extern int vectot_layali_color;
extern double PHY_S;
extern char draw_line;
extern char draw_sub_line;
extern int draw_line_color;
extern int draw_width;
extern int pass_p;
extern int DATA_OUT;
extern QString str_show_message;
extern QString bmp_file_name;
extern QString start_path;
extern char creating_key;
extern char start_key;
extern char bmp_have;
extern int creat_key;
extern int adjust_key;
extern int protect_key;
extern int jian_qie;
extern int PHY_NO;
extern int temp_NO;
extern double PHY_t;
extern double S_movin;
extern double stop_t;
extern double STOP_T;
extern char draw_xi_sub_line;
extern unsigned int gndcolor;
extern int ding_zi_no;
extern DING_ZI ding_zi[20];
extern int hua_lun_no;
extern HUA_LUN hua_lun[20];
#ifdef NOAH_HOST_PORT
extern VlSafePtrArray<SUB_STRUCT, 1000> sub_struct;
#else
extern SUB_STRUCT* sub_struct[1000];
#endif
extern int sub_struct_count;
extern int deng_shi_mian[6];
extern int dian_li_xian[6];
extern DU_LIANG du_liang[100];
extern DU_LIANG tmp_du_liang[100];
extern ZHU_SHI_S zhu_shi_s[100];
extern int zhu_shi_s_no;
extern int obj_type;
extern int s_obj_no;
extern int now_gif_frame[50];
extern int now_gif_clock[50];
extern S_OBJ s_obj[50];
extern S_OBJ aaaa;            /* the object new ones are copied from (vlmsportobjectset.cpp) */
extern S_OBJ_FORCE s_obj_force[50];
extern int v_stopped;
extern GU_DING_DIAN gu_ding_dian[100];
extern double gu_ding_dian_n_p[100];
extern int gu_ding_dian_no;
extern char graph_obj[50];
extern GRAPH_SET graph_set;
extern FUN_GRAPH fun_graph[10];
extern ZHU_SHI zhu_shi[100];
extern int zhu_shi_no;
/* Up to 20 of each kind; many loops end at the first empty one and read
 * behind a full table. */
#ifdef NOAH_HOST_PORT
#define VLM_TABLE 21
#else
#define VLM_TABLE 20
#endif
extern ZZ_ROW ZZ[VLM_TABLE];
extern QString ZZ_name[VLM_TABLE];
extern int zz_no;
extern MMM_ROW MMM[VLM_TABLE];
extern QString MMM_name[VLM_TABLE];
extern int MMM_no;
extern EE_ROW EE[VLM_TABLE];
extern QString EE_name[VLM_TABLE];
extern int ee_no;
extern EA_ROW EA[VLM_TABLE];
extern QString EA_name[VLM_TABLE];
extern int ea_no;
extern BA_ROW BA[VLM_TABLE];
extern QString BA_name[VLM_TABLE];
extern int ba_no;
extern TH_ROW TH[VLM_TABLE];
extern QString TH_name[VLM_TABLE];
extern int th_no;
extern E_TH_ROW E_TH[VLM_TABLE];
extern QString E_TH_name[VLM_TABLE];
extern int e_th_no;
extern TB_ROW TB[VLM_TABLE];
extern QString TB_name[VLM_TABLE];
extern int tb_no;
extern CT_ROW CT[VLM_TABLE];
extern QString CT_name[VLM_TABLE];
extern int ct_no;
extern SH_ROW SH[VLM_TABLE];
extern QString SH_name[VLM_TABLE];
extern int sh_no;
extern SH_DING sh_ding[VLM_TABLE];
extern E_SH_ROW E_SH[VLM_TABLE];
extern QString E_SH_name[VLM_TABLE];
extern int e_sh_no;
extern E_SH_HUA_LUN e_sh_hua_lun[VLM_TABLE];
extern GAN_ROW GAN[VLM_TABLE];
extern QString GAN_name[VLM_TABLE];
extern int gan_no;
extern E_GAN_ROW E_GAN[VLM_TABLE];
extern QString E_GAN_name[VLM_TABLE];
extern int e_gan_no;
extern char FORCE_Z;
extern char EARTH_G;
extern char EACH_NEWTON;
extern char F_E;
extern char F_EA;
extern char F_NEWTON;
extern char EACH_E;
extern char F_BA;
extern char F_TH;
extern char EACH_TH;
extern char F_SH;
extern char EACH_SH;
extern char F_GAN;
extern char EACH_GAN;
extern char RELATIVITY;
extern char TB_FUN;
extern char CT_FUN;
extern char BUMP;
extern PROTECT protect;
extern OPERATE operate;
extern double mukuai_ya[50];
extern double mukuai_moca[50];
extern double mukuai_xiemian_fy[50];
extern int have_each_sh;
extern int use_tb;
extern int use_ct;
extern int ct_have_ddd;
extern int tb_have;
extern int tb_adj_n;
extern double ct_ddd;
extern int ct_adj_n;
extern allbl myallbl;
extern allcx myallcx;

/* kernel functions */
void deal_new_all();
double pow2(double, double);
double pow3(double, double);
int  sjx_zhongxin_x(double, double, double, double, double, double, double*, double*);
int  f_moca_with_ground(int);
double powx(double, double);
void bump(int, int);
int  Relativity(int);
int  each_E(int);
int  each_Newton(int);
int  about_obj_lian_sheng_gan(int);
int  set_sheng_ding_enable(int);
int  tb_moca_f(int);
int  f_moca_with_mukuai(int);
int  bump_mukuai(int);
void deal_hua_lun_data();
void deal_ding_zi_data();
void deal_zhu_shi();
void deal_zz_data();
void deal_ct_data();
void deal_tb_data();
void deal_ba_data();
void deal_ea_data();
void deal_MMM_data();
void deal_ee_data();
void deal_gu_ding_dian();
int  obj_name_to_index(int, QString);
void chang_du_liang_name(QString, QString);
void change_gudingdian_bl_name(QString, QString);
void chang_duliang_bl_name(QString, QString);
int  change_name_in_sub_struct(QString, QString);
int  Ct_fun_in(int);
int  ct_moca_f(int);
void bump_ding(int);
void deal_e_gan_data();
void deal_gan_data();
void deal_e_sh_data();
void deal_sh_data();
void deal_e_th_data();
void deal_th_data();
int  Tb_fun_in_position(int);
int  Tb_fun_in(int);
void f_E(int);
void f_Newton(int);
int  force_z(int);
void deal_zhu_shi_s_data();
void ji_suan_jing_ding();
void deal_du_liang_data();
void deal_bl_du_liang_data(QString);
int  f_CT_position(int);
int  Ct_fun(int);
int  find_ct(int, int, int);
int  ct_get_no_n(int);
int  ct_get_ddd(int);
int  Tb_fun_position(int);
int  Tb_fun(int);
int  tb_get_no_n(int);
int  each_sh_position(int);
int  each_Sh(int);
void f_Sh_position(int);
int  f_Sh(int);
void each_Th(int);
void f_Th(int);
int  f_BA(int);
void f_EA(int);
int  each_gan(int);
int  f_GAN_position(int);
int  f_gan(int);
int  need_each_sh_position(int);
int  tb_get_no(int);
int  f_each_gan_position(int);
int  jisuan_sheng_ding_c(int, int);
void deal_mukuai_positoin(int, int);
void deal_mukuai_sudu(int, int);
int  kernel();
void ji_suan_abc(int);
void set_sh_e_sh();
int  sub_struct_name_to_index(QString);
void deal_obj_data();
void deal_sub_struct_data();

/* The program interpreter (vendor unit after VLMRealTimeData; VLE's
 * vlcal.cpp, changed). */
void change_name_in_mybl(QString&, QString&);
int runcx(int);                        /* vlmcal.cpp */
extern int errorbh;                    /* runcx's failing program and line */
extern int errorhs;                    /*   (vlmcal.cpp) */
extern int errortype;                  /* 100: the program wants the experiment saved */
extern QString g_strFlashData;         /* vlmflashdata.cpp */
#ifdef NOAH_HOST_PORT
#define VL_LINE_BYTES 500      /* as LINE_BUF in vlhostcheck.h */
#else
#define VL_LINE_BYTES 100
#endif
extern char maincx[500][VL_LINE_BYTES];        /* program 0's lines, GBK (vlmcal.cpp) */

#endif /* VLMKERNEL_H */
