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
extern SUB_STRUCT* sub_struct[1000];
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
extern ZZ_ROW ZZ[20];
extern QString ZZ_name[20];
extern int zz_no;
extern MMM_ROW MMM[20];
extern QString MMM_name[20];
extern int MMM_no;
extern EE_ROW EE[20];
extern QString EE_name[20];
extern int ee_no;
extern EA_ROW EA[20];
extern QString EA_name[20];
extern int ea_no;
extern BA_ROW BA[20];
extern QString BA_name[20];
extern int ba_no;
extern TH_ROW TH[20];
extern QString TH_name[20];
extern int th_no;
extern E_TH_ROW E_TH[20];
extern QString E_TH_name[20];
extern int e_th_no;
extern TB_ROW TB[20];
extern QString TB_name[20];
extern int tb_no;
extern CT_ROW CT[20];
extern QString CT_name[20];
extern int ct_no;
extern SH_ROW SH[20];
extern QString SH_name[20];
extern int sh_no;
extern SH_DING sh_ding[20];
extern E_SH_ROW E_SH[20];
extern QString E_SH_name[20];
extern int e_sh_no;
extern E_SH_HUA_LUN e_sh_hua_lun[20];
extern GAN_ROW GAN[20];
extern QString GAN_name[20];
extern int gan_no;
extern E_GAN_ROW E_GAN[20];
extern QString E_GAN_name[20];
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

/* kernel functions (declared here as they are reconstructed; the ones
 * marked pending have placeholders in vlmpending.cpp) */
void deal_new_all();
void jisuan_sheng_ding_c(int, int);    /* pending @0x6360ac */
void deal_mukuai_positoin(int, int);   /* pending @0x636784 */
void deal_mukuai_sudu(int, int);       /* pending @0x6375e4 */
void kernel();                         /* pending @0x64e628 */

/* The program interpreter (vendor unit after VLMRealTimeData; VLE's
 * vlcal.cpp, changed). */
int runcx(int);                        /* pending @0x618900 */

#endif /* VLMKERNEL_H */
