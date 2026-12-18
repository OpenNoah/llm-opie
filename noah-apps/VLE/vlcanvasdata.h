/* vlcanvasdata.h — the experiment data arrays shared by the canvas TU
 * (vlecanvasview.cpp, which defines them) and the vendor's separate
 * free-function TU (vldlk.cpp). Notes 16 §86. */
#ifndef VLCANVASDATA_H
#define VLCANVASDATA_H

#include <qstring.h>
#include <qstringlist.h>

extern int jie_dot_no;
extern int heihezi[700];
extern int fact_hdbzq[2800];
extern int fact_3_15vbiao[7200];
extern int fact_06_3abiao[7200];
extern int fact_ddszkg[1300];
extern int dianxian[106016];
extern int dianzu[10000];
extern int zhu_shi_s[1400];
extern int fact_two_obj[15600];
extern int fact_dcjdq[1700];
extern int I;
extern int J;
extern int bianliang_no[4002];
extern int answer[1002];
extern int over[501];
extern int b[1002];
extern int a[500002];

/* One zhu_shi_s note record (56 B). deal_zhu_shi_s_data copies records
 * with the implicit operator=, which fixes the member types: the four
 * QStrings and the QStringList are copied by their operator=, the rest
 * as plain words/bytes. */
struct ZssObj {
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
    unsigned char b52;   /* +52 (procTiming tests it with lbu) */
};
#define ZSS(i)      ((*(ZssObj (*)[100])zhu_shi_s)[i])

#endif /* VLCANVASDATA_H */
