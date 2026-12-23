/* vlrecords.h — the experiment record types: the element types of the
 * data-model arrays (vlcanvasdata.h). The static initializer of vldlk.cpp
 * constructs their QStrings and the deal_* functions copy them with the
 * implicit operator=, which fixes the member types. Notes 16 §86, §105. */
#ifndef VLRECORDS_H
#define VLRECORDS_H

#include <qstring.h>
#include <qstringlist.h>

/* Copy views of the fact records, as the deal_* compactions copy them
 * (implicit operator=: the QString name by its operator=, the rest
 * member by member). The layouts, including the padding words the
 * vendor skips, follow from which offsets the vendor copies and which
 * it copies with lwc1/swc1 (the doubles). Notes 16 §86. */
struct HhzRec {                      /* heihezi, 28 B */
    int     w0;                      /* +0 the in-use flag */
    int     w4, w8, w12, w16, w20;
    QString s24;                     /* +24 */
};
struct DcjRec {                     /* 136 B */
    QString name;                    /* +0 */
    int     w4;
    int     w8;
    int     w12;    /* the in-use flag */
    int     w16;
    int     w20;
    double  d24;
    double  d32;
    int     w40;
    int     w44;
    int     w48;
    int     w52;
    int     w56;
    int     w60;
    int     w64;
    int     w68;
    int     w72;
    int     w76;
    int     w80;
    int     w84;
    int     w88;
    int     w92;
    double  d96;
    double  d104;
    double  d112;
    double  d120;
    double  d128;
};
struct F3Rec {                     /* 144 B */
    QString name;                    /* +0 */
    int     w4;
    int     w8;
    double  d16;
    double  d24;
    int     w32;    /* the in-use flag */
    int     w36;
    int     w40;
    int     w44;
    int     w48;
    int     w52;    /* the wire id */
    int     w56;
    int     w60;
    int     w64;
    int     w68;
    int     w72;
    int     w76;
    int     w80;
    int     w84;
    double  d88;
    double  d96;
    double  d104;
    double  d112;
    int     w120;
    int     w124;
    double  d128;
    double  d136;
};
struct HdbRec {                     /* 224 B */
    QString name;                    /* +0 */
    int     w4;
    int     w8;
    int     w12;    /* the in-use flag */
    int     w16;
    double  d24;
    double  d32;
    double  d40;
    double  d48;
    double  d56;
    double  d64;
    double  d72;
    int     w80;
    int     w84;
    int     w88;
    int     w92;
    int     w96;
    int     w100;
    int     w104;
    int     w108;    /* the wire id */
    int     w112;
    int     w116;
    int     w120;
    int     w124;
    int     w128;
    int     w132;
    int     w136;
    int     w140;
    int     w144;
    int     w148;
    int     w152;
    int     w156;
    double  d160;
    double  d168;
    double  d176;
    double  d184;
    double  d192;
    double  d200;
    double  d208;
    double  d216;
};
struct DdsRec {                     /* 104 B */
    QString name;                    /* +0 */
    int     w4;
    int     w8;
    int     w12;    /* the in-use flag */
    int     w16;
    int     w20;
    int     w24;
    int     w28;
    int     w32;
    int     w36;    /* the wire id */
    int     w40;
    int     w44;
    int     w48;
    int     w52;
    int     w56;
    int     w60;
    int     w64;
    int     w68;
    double  d72;
    double  d80;
    double  d88;
    double  d96;
};
/* One dianxian wire record (848 B) as deal_dianxian_data copies it: the
 * implicit operator= assigns the QString name and block-copies the rest. */
struct DxRec {
    QString name;        /* +0 */
    int     w4, w8, w12; /* +4..+12 */
    int     pt[100][2];  /* +16..+815 the bend points */
    int     w816;        /* +816 */
    int     mode;        /* +820 the in-use flag (DXW(j, 205)) */
    int     w824, w828;  /* +824/+828 */
    double  d832, d840;  /* +832/+840 (copied with lwc1/swc1) */
};
/* One branch of the circuit, as the solver sees it (dianzu, 80 B). */
struct DzRec {
    int     used;           /* +0 */
    int     visited;        /* +4 found_first_jie's mark */
    double  r;              /* +8 */
    double  e;              /* +16 */
    int     jd1, jd2, jd3;  /* +24 the two terminals' and the current's ids */
    int     no1, no2, no3;  /* +36 their numbers in the equations */
    double  v1, v2;         /* +48 the potentials of the terminals */
    double  i;              /* +64 the current */
    double  v;              /* +72 v1 - v2 */
};
/* One unknown of the equations (bianliang_no, 8 B). */
struct BlRec {
    int no;
    int jd;
};

/* One zhu_shi_s note record (56 B). The vendor's name is ZHU_SHI_S
 * (VLEDraw::drawZhuShi(ZHU_SHI_S&, bool, int, int) in .dynsym).
 * deal_zhu_shi_s_data copies records
 * with the implicit operator=, which fixes the member types: the four
 * QStrings and the QStringList are copied by their operator=, the rest
 * as plain words/bytes. */
struct ZHU_SHI_S {
    int         flag;    /* +0 */
    int         x, y;    /* +4/+8 */
    int         w12;     /* +12 */
    int         w16;     /* +16 */
    QString     s20;     /* +20 */
    int         w24;     /* +24 */
    int         w28;     /* +28 */
    QString     s32;     /* +32 */
    int         w36;     /* +36 */
    QString     s40;     /* +40 */
    QString     s44;     /* +44 */
    QStringList lines;   /* +48 the note text */
    bool        b52;   /* +52 (procTiming tests it with lbu) */
};

/* One two-terminal component (fact_two_obj, 312 B). */
struct FtoObj {
    QString name;       /* +0 */
    int     type;       /* +4 */
    int     flag;       /* +8 the in-use flag */
    int     show;       /* +12 */
    int     w16;        /* +16 */
    int     x, y;       /* +20/+24 */
    int     jd[3];      /* +28/+32/+36 the junction ids */
    int     pt1[8][2];  /* +40 the first terminal, per state (flag - 1) */
    int     pt2[8][2];  /* +104 the second terminal */
    int     pt3[8][2];  /* +168 half the size of the picture */
    double  d232, d240, d248, d256, d264, d272;
    double  d280;       /* +280 */
    double  d288, d296; /* +288/+296 the terminal potentials (Draw_dianyabiao
                           shows d296 - d288) */
    double  d304;       /* +304 the current (procTiming's overload test) */
};

/* One picture (pic, 16 B). */
class QImage;
struct PicObj {
    QImage* img;
    int     x, y;
    int     flag;       /* the in-use flag */
};

#endif /* VLRECORDS_H */
