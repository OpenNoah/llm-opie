/* vlrecords.h — the experiment record types (the element types of the
 * data-model arrays that vldlk.cpp defines: heihezi, fact_dcjdq,
 * fact_3_15vbiao/fact_06_3abiao, fact_hdbzq, fact_ddszkg, dianxian).
 * Notes 16 §86, §105, §114.
 *
 * vldlk.cpp includes this header in every build. The other canvas files
 * (vlecanvasview.cpp, vledraw.cpp) reach the records through int views
 * and get this header only on 64-bit builds, through vlcanvasdata.h:
 * on the 32-bit build, making these QString-holding types visible there
 * changes gcc 4.1's output for the whole file, so their offsets are the
 * vendor's constants (VL_OFF32 and friends in vlcanvasdata.h). */
#ifndef VLRECORDS_H
#define VLRECORDS_H

#include <qstring.h>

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
 * implicit operator= assigns the QString name and block-copies the rest
 * (the 800-byte point block in 16-byte chunks). */
struct DxPt { int w[4]; };
struct DxRec {
    QString name;        /* +0 */
    int     w4, w8, w12; /* +4..+12 */
    DxPt    pts[50];     /* +16..+815 */
    int     w816;        /* +816 */
    int     mode;        /* +820 the in-use flag (DXW(j, 205)) */
    int     w824, w828;  /* +824/+828 */
    double  d832, d840;  /* +832/+840 (copied with lwc1/swc1) */
};

#endif /* VLRECORDS_H */
