/* vlfact.h — the experiment pictures (defined in vledraw.cpp) and the
 * fact-data functions (vlfactdata.cpp). */
#ifndef VLFACT_H
#define VLFACT_H

#include <qimage.h>

struct PicObj;

extern int draw_direct;
extern int adjust_dianxian_key;
extern int adjust_dianxian_no;
extern int need_redo;
extern QImage objmap;
extern QImage bmp_dianzu;
extern QImage bmp_hdbzq;
extern QImage bmp_hk;
extern QImage bmp_dianzusi;
extern QImage bmp_bianzuxiang;
extern QImage bmp_gandianchi;
extern QImage bmp_xudianchi;
extern QImage bmp_gandianchizu;
extern QImage bmp_xudianchizu;
extern QImage bmp_9vdianchi;
extern QImage bmp_dianyuan;
extern QImage bmp_3_15ya;
extern QImage bmp_3_15ya2;
extern QImage bmp_06_3liu;
extern QImage bmp_06_3liu2;
extern QImage bmp_dianliuji;
extern QImage bmp_dianliuji2;
extern QImage bmp_dianyabiao;
extern QImage bmp_dianyabiao2;
extern QImage bmp_dianliubiao;
extern QImage bmp_dianliubiao2;
extern QImage bmp_oumubiao;
extern QImage bmp_wanyongbiao;
extern QImage bmp_haoanbiao;
extern QImage bmp_haoanbiao2;
extern QImage bmp_ddkg0;
extern QImage bmp_ddkg1;
extern QImage bmp_shdkg0;
extern QImage bmp_shdkg1;
extern QImage bmp_shdkg2;
extern QImage bmp_diandeng;
extern QImage bmp_xinhaodeng;
extern QImage bmp_xinhaodeng_hong;
extern QImage bmp_xinhaodeng_cheng;
extern QImage bmp_xinhaodeng_huang;
extern QImage bmp_xinhaodeng_lan;
extern QImage bmp_xinhaodeng_lv;
extern QImage bmp_xinhaodeng_qing;
extern QImage bmp_xinhaodeng_zi;
extern QImage bmp_dianling;
extern QImage bmp_dianling1;
extern QImage bmp_baoxiansi0;
extern QImage bmp_baoxiansi1;
extern QImage bmp_erjiguan;
extern QImage bmp_dcjdq0;
extern QImage bmp_dcjdq1;
extern QImage bmp_yinchuxian;
extern QImage bmp_shuiweiji;
extern QImage bmp_swjyemian;
extern QImage bmp_wenduji;
extern QImage bmp_xianquan0;
extern QImage bmp_xianquan1;
extern QImage bmp_citie0;
extern QImage bmp_citie1;
extern QImage bmp_qiege0;
extern QImage bmp_qiege1;
extern QImage bmp_jinshugan;
extern QImage bmp_djctn;
extern QImage bmp_djcts;
extern QImage* bmp_fact_two_obj[200];
extern QImage* fun_graph_map[10];
extern QImage bmp_deng[11];
extern PicObj pic[200];

void initPuTongFuTeBiaoJieXianZhu(int i);
void initPuTongAnPeiBiaoJieXianZhu(int i);
void initWeiAnBiaoJieXianZhu(int i);
void make_fun_graph_bitmap(int i);
void NK2_Write_hls();
void NK2_HLS_fun();
void deal_pic_data();
void free_all_data();
void deal_fact_two_obj_data();
void loadFactImage(int i);
void makeFactImageSymbol(int i);
void makeImageTransparent(QImage& img, int color);
int judge_name(const QString& name);
void makeFactImageTurn_180(int i);
void makeFactImageTurn_90(int i);
void makeFactImageTurn2(int i, bool b);
void makeFactImageTurn(int i);
void make_fact_two_obj_pic(int i);
void prepar_fun_graph(int i);
void new_all_data();
QString str_bl_to_str(const QString& s);
void dingyibl(int i, int type);

#endif /* VLFACT_H */
