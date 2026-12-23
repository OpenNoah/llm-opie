/* vlcdata.h: VLC's data model. Reagents (all_yp, from vlcyp.con), reaction equations (all_fcs,
 * from vlcfcs.con), and the objects on the canvas: containers (myrq), tubes (mydg), buttons,
 * notes and curves.
 *
 * RONGQI and FANGCHENGSHI are the vendor's names (.dynsym); the other type names and the
 * members are ours, after the vendor's file keys where there is one. The member types follow
 * from RONGQI::operator= and the loaders. Members named w<offset> or d<offset> are not
 * understood yet. */
#ifndef VLCDATA_H
#define VLCDATA_H

#include <qstring.h>
#include <qstringlist.h>
#include <qimage.h>

/* The vendor saves some members that it never sets, and reads them. A host
 * build starts with zeros (and needs -fno-lifetime-dse to keep them). */
#ifdef NOAH_HOST_PORT
#include <stdlib.h>
#define VLC_ZEROED \
    static void* operator new(size_t n) { return calloc(1, n); } \
    static void operator delete(void* p) { free(p); }
#else
#define VLC_ZEROED
#endif

/* One reagent (药品), 80 B. */
struct YAOPIN {
#ifndef __mips__
    YAOPIN() : index(0), fenziliang(0), huahejia(0), wutai(0), color(0), midu(0), rongdian(0), feidian(0), rongjiedu(0) {}
#endif
    int     index;           /* +0 */
    QString name;            /* +4 */
    QString symbol;          /* +8 */
    double  fenziliang;      /* +16 the molar mass */
    double  huahejia;        /* +24 the valence */
    int     wutai;           /* +32 the state, from the name's suffix (ypBiaoShiToWuTai) */
    int     color;           /* +36 */
    double  midu;            /* +40 the density */
    double  rongdian;        /* +48 the melting point */
    double  feidian;         /* +56 the boiling point */
    double  rongjiedu;       /* +64 the solubility */
    QString fcs_list;        /* +72 the numbers of its equations, "[n][m]..." (VLCYpManager::relateFcs) */
};

/* One reaction equation (方程式), 240 B. */
struct FANGCHENGSHI {
#ifndef __mips__
    FANGCHENGSHI() : index(0), source_count(0), target_count(0), fanyingre(0), d_mol(0), balance(0), i_type(0), w232(0)
    {
        for (int i = 0; i < 10; i++)
            i_source[i] = i_target[i] = 0;
    }
#endif
    int     index;           /* +0 */
    QString name;            /* +4 */
    int     source_count;    /* +8 */
    int     target_count;    /* +12 */
    QString a_source[10];    /* +16 the reactants */
    QString a_target[10];    /* +56 the products */
    int     i_source[10];    /* +96 their coefficients */
    int     i_target[10];    /* +136 */
    double  fanyingre;       /* +176 the reaction heat */
    QString tiaojian;        /* +184 the condition, such as 温度>200 */
    double  d_mol;           /* +192 */
    double  balance;         /* +200 */
    QString balance_type;    /* +208 单向, ... */
    QString fanying_type;    /* +212 普通, 离子, ... */
    QString a_data1;         /* +216 */
    QString a_data2;         /* +220 */
    QString a_data3;         /* +224 */
    int     i_type;          /* +228 fanying_type as a number (resetFcsFanyingType) */
    int     w232;            /* +232 (resetFcsTypeI) */
};

/* A note, 52 B (VLE's ZHU_SHI_S without its last member). */
struct ZHU_SHI_S {
    int         flag;        /* +0 */
    int         x, y;        /* +4 */
    int         w12, w16;    /* +12 */
    QString     s20;         /* +20 the character set's name */
    int         color;       /* +24 */
    int         w28;         /* +28 */
    QString     s32;         /* +32 */
    int         w36;         /* +36 */
    QString     s40;         /* +40 */
    QString     font;        /* +44 */
    QStringList lines;       /* +48 the text */
};

/* A container (容器) on the canvas, 18016 B. */
struct RONGQI {
    VLC_ZEROED
    int          type;             /* +0 0: unused, else the model number */
    QString      name;             /* +4 */
    int          w8, w12;          /* +8 */
    int          x, y;             /* +16 */
    int          w24;              /* +24 */
    double       d32, d40, d48;    /* +32 */
    int          w56, w60, w64, w68, w72, w76, w80, w84, w88, w92, w96, w100, w104, w108, w112;
    int          w116, w120, w124;
    QString      s128;             /* +128 */
    int          w132;             /* +132 */
    double       d136;             /* +136 */
    QString      s144, s148, s152; /* +144 */
    int          w156[3];         /* +156 */
    double       d168, d176, d184; /* +168 */
    ZHU_SHI_S    zhu_shi;          /* +192 its label */
    int          yp_count;         /* +244 */
    int          w248;             /* +248 */
    QString      yp_name[100];     /* +252 the reagents in it */
    double       d656[100];        /* +656 */
    double       d1456[100];       /* +1456 */
    double       d2256[100];       /* +2256 */
    YAOPIN*      yp[100];          /* +3056 (in all_yp) */
    QString      s3456[100];       /* +3456 */
    QString      s3856[100];       /* +3856 */
    int          fcs_count;        /* +4256 */
    FANGCHENGSHI fcs[50];          /* +4264 the reactions possible in it */
    int          w16264[20];       /* +16264 */
    double       d16344, d16352;   /* +16344 */
    int          w16360;           /* +16360 */
    double       d16368[100];      /* +16368 */
    double       d17168[100];      /* +17168 */
    double       d17968, d17976, d17984, d17992, d18000;
    int          w18008, w18012;   /* +18008 */
};

/* A tube (导管), 128 B. Its two ends hang on containers or on other tubes. */
struct DAOGUAN {
    VLC_ZEROED
    int     type;            /* +0 1: used */
    QString name;            /* +4 */
    int     x1, y1;          /* +8 end 1 */
    int     x2, y2;          /* +16 end 2 */
    int     w24, w28, w32, w36;
    int     shape;           /* +40 1..5: which way it bends, 5 straight */
    QString link1;           /* +44 what end 1 is on: a container's or a tube's name */
    int     key1;            /* +48 the container's type, 1001/1002: end 1/2 of a tube, 0: open */
    int     done1;           /* +52 end 1 is placed already (make_dg_cong_shu_position) */
    QString link2;           /* +56 */
    int     key2;            /* +60 */
    int     done2;           /* +64 */
    int     w68, w72;
    int     visited;         /* +76 find_dg_end was here */
    int     w80, w84;
    double  d88, d96, d104;
    double  qipao;           /* +112 the gas passed on under a liquid */
    int     qipao_end;       /* +120 the end it leaves at */
};

/* A button on the canvas, 92 B: ZHU_SHI_S's members with one line of text. */
struct MYBUTTON {
    int     type;            /* +0 1: used */
    int     x, y;            /* +4 the centre */
    int     w12, w16;
    QString s20;             /* +20 the character set's name */
    int     color;           /* +24 */
    int     w28;
    QString s32;             /* +32 */
    int     w36;
    QString s40;             /* +40 */
    QString font;            /* +44 */
    QString text;            /* +48 */
    int     w, h;            /* +52 */
    int     w60, w64;
    int     w68, w72, w76;   /* +68 colours */
    int     w80, w84, w88;
};

/* Two containers joined by a chain of tubes, 48 B (set_dg_before_send). */
struct BIG_DG {
    int     type;            /* +0 0: free, 1: used, -1: the gas goes from end to start */
    QString start_name;      /* +4 */
    QString end_name;        /* +8 */
    QString start_dg_name;   /* +12 */
    QString end_dg_name;     /* +16 */
    int     start_dk;        /* +20 the open end of the chain's first tube */
    int     end_dk;          /* +24 */
    double  d32;             /* +32 the gas to move */
    int     w40;             /* +40 */
};

/* A curve window, 328 B, with five curves. */
struct FUN_GRAPH {
    int     type;            /* +0 1: used */
    int     x, y;            /* +4 the centre */
    double  d16, d24;        /* +16 */
    double  origin_x, origin_y;   /* +32 */
    int     bk_color;        /* +48 */
    int     w52;
    int     w56;
    int     color[5];        /* +60 */
    int     w80[5];
    double  prev_x[5];       /* +104 */
    double  cur_x[5];        /* +144 */
    int     w184[5];
    double  prev_y[5];       /* +208 */
    double  cur_y[5];        /* +248 */
    QString x_name[5];       /* +288 the variables, or 数值0 */
    QString y_name[5];       /* +308 */
};

/* A container's equations kept over stop() (VLCCanvasView::stop), 12016 B. */
struct MYRQ_FCS {
    VLC_ZEROED
    int          w0;
    QString      name;       /* +4 */
    FANGCHENGSHI fcs[50];    /* +8 */
    int          count;      /* +12008 */
};

extern YAOPIN* all_yp[1000];
extern int all_yp_count;
extern FANGCHENGSHI* all_fcs[1000];
extern int all_fcs_count;

extern RONGQI* myrq[100];
extern int myrq_count;
extern int myrq_add_no;
extern RONGQI copy_myrq;
extern RONGQI tmp_myrq;
extern QImage* myrq_bitmap_white[100];
extern QImage* myrq_bitmap_black[100];
extern QImage* myrq_bitmap[100];
extern QImage* myrq_bitmap1[100];

extern ZHU_SHI_S zhu_shi_s[102];

extern DAOGUAN* mydg[100];
extern int mydg_count;
extern int mydg_add_no;
extern MYBUTTON mybutton[102];
extern FUN_GRAPH fun_graph[10];
extern BIG_DG big_dg[100];
extern int big_dg_count;
extern MYRQ_FCS* t_myrq_fcs[100];
extern int t_myrq_fcs_count;

/* the ends of the chain that find_dg_end followed */
extern int tmp_start_dg_no, tmp_end_dg_no;
extern QString tmp_start_dg_name, tmp_end_dg_name;
extern int tmp_start_dg_dk, tmp_end_dg_dk;

extern int copy_key;
extern int copy_rect_x1, copy_rect_y1, copy_rect_x2, copy_rect_y2;
extern int show_rq_key, show_rq_no;
extern int text_out_bit;

/* the pointer */
extern int mouse_X, mouse_Y;
extern int mouse_down_key;
extern int mouse_down_key_for_mask;   /* 1: only the dragged object is drawn (VLCCanvasView::drawRestingObjects) */

/* what VLCDraw draws: all kinds, and which objects of a kind (VLCCanvasView::drawRestingObjects) */
extern bool can_draw_rq_key, can_draw_dg_key, can_draw_fun_graph_key, can_draw_zhu_shi_s_key;
extern bool can_draw_mybutton_key;
extern bool can_draw_rq[1000];
extern bool can_draw_dg[1000];

extern QString bitmap_path;       /* the picture set */
extern int i_bitmap_type;         /* 1: 光影 pictures, 0: 黑白 */
extern QImage bitmap_guti_fen;    /* a powder */
extern QImage bitmap_mukuai;      /* wood grain */
extern QImage fun_graph_map[1];   /* there is one curve window */
extern YAOPIN* gs_pYpH2O;
extern YAOPIN* gs_pYpDxqt;        /* 惰性气体, the inert gas */
extern YAOPIN* gs_pYpCuSO4;
extern int form4_show_key;        /* 1: a container's properties are open */
extern int groundcolor;
extern double show_enlarge;
extern bool g_bSetJiujd;          /* the flames must be placed again */
extern int g_bLoadYpFcsOK;

/* the interpreter */
extern int errortype, errorbh, errorhs;
int runcx(int no);

extern double TTT;           /* the experiment's time, s */
extern double step_t;        /* the last step, s */
extern int now_t;            /* clock() at the last step */

/* Lookups by name: the index, or -1. */
int mydg_name_to_index(const QString&);
int myrq_name_to_index(const QString&);
int ypname_to_index_in_myrq(int rq, const QString&);
int fcsname_to_index_in_myrq(int rq, const QString&);
int allyp_name_to_index(const QString&, bool);
inline int tmyrq_index_of(int no);          /* in t_myrq_fcs (vlccanvasview.cpp) */

QString vlc_yp_biao_shi(const QString&);     /* the state's mark: "(固体)", ... */
QString yp_chem_sign(const QString&);        /* the formula without the mark */
int ypBiaoShiToWuTai(const QString&);         /* the mark as a state, YAOPIN::wutai */

void jisuan_zhiliang_tiji_in_myrq_k(int rq);
void jisuan_zhiliang_tiji_in_myrq();
void add_yp_by_all_fcs(int rq, int fcs);
void add_yp_by_fcs();
void run_rongjie(int rq);
void read_bl();
void write_bl_back();
void after_bl(const QString& name, const QString& new_name, int in_rq);
void deal_mybutton_data();
void deal_zhu_shi_s_data();
void new_big_dg();
int  find_dao_guan(int x, int y);
QString find_dg_end(int dg, int dk, const QString& name);
int  make_cong_shu_position(const QString& name, int dx, int dy);
int  make_dg_cong_shu_position(const QString& name, int dx, int dy);
int  make_dg_cong_shu_rq_position(const QString& name, int dx, int dy);

int  new_myrq_i_data(int);
void new_all_data(int);
void free_all_data();
void make_cong_shu();
void make_dg_cong_shu();
void deal_fun_graph_data();
void prepar_fun_graph();
void run_fun_graph();
void make_fun_graph_bitmap(QImage&, int);
void rongqi_wendu();
void run(int);
void run_fcs(int rq);
void runKeNiFcs(int rq, int fcs, double k);
void runDanXiangFcs(int rq, int fcs, double k);
bool fcsTiaoJianIsValid(const FANGCHENGSHI*, int rq);
int comp_fcs(FANGCHENGSHI* a, FANGCHENGSHI* b, int model);
int find_scw_rq_fcs(int rq, int fcs);
int find_fyw_rq_fcs(int rq, int fcs);
bool check_activator(const QString& name, int rq);
double getRqPhVal(int rq);
double getMolChroma(int rq, const QString& name);
uint get_myrq_guti_col(int rq, int model);
uint get_myrq_yeti_col(int rq, int model);
void deal_send_guti(int from, int to, double v);
void deal_send_yeti(int from, int to, double v);
void save_yp_file(const QString&);
void save_fcs_file(const QString&);
void send_by_rq();
void send_by_big_dg();
void set_dg_before_send();
int  procDgInKey(int dg, int dk);
void add_duo_qi_before_runing();
void read_all_yp(const QString&);
void read_all_fcs(const QString&);
void vlcMakeImageTransparent(QImage&, const QColor&);

#endif /* VLCDATA_H */
