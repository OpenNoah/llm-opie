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

/* One reagent (药品), 80 B. */
struct YAOPIN {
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
    int          w156, w160, w164; /* +156 */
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

#endif /* VLCDATA_H */
