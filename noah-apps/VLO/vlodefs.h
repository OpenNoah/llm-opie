#ifndef VLODEFS_H
#define VLODEFS_H

/* vlodefs.h -- the VLO model's types, constant tables and globals.
 *
 * The constant tables are defined in vlfree.cpp (their .rodata follows
 * that TU's strings); the model globals in the TUs whose static
 * initialisers build them (see each definition).
 *
 * Flags are `long` (the vendor's BOOL), as the mangled names show
 * (setVisible(long), timeChanged(long), ...). */

#include <qstring.h>
#include <qlist.h>
#include <qpoint.h>
#include <math.h>

class VLOUtensil;
class VLOMainWindow;
class QPointArray;

#define PI 3.141592653589793

/* The sign of a double with a 1e-5 dead band; the vendor's comparisons
 * of doubles all have this shape. */
inline int vloSign(double d)
{
    if (d <= -1e-5)
        return -1;
    if (d >= 1e-5)
        return 1;
    return 0;
}

/* The direction from (x1, y1) to (x2, y2) in degrees, 0..360,
 * counter-clockwise (screen y grows downwards). The vendor inlines
 * this shape everywhere, also where the result is turned into radians
 * at once (the constant multiplications then fold into 1.5707...,
 * 4.7123...). VLOUtensil::getAngle is the same on its two points. */
inline double vloAngle(double x1, double y1, double x2, double y2)
{
    double dx = x2 - x1;
    double dy = -(y2 - y1);
    int sx = vloSign(dx);
    int sy = vloSign(dy);
    if (sx == 0) {
        if (sy > 0)
            return 90.0;
        if (sy < 0)
            return 270.0;
        return 0.0;
    }
    if (sy == 0) {
        if (sx < 0)
            return 180.0;
        return 0.0;
    }
    double a = atan(dy / dx) * 180.0 / PI;
    if (sx < 0)
        return a + 180.0;
    if (sx > 0 && sy < 0)
        return a + 360.0;
    return a;
}

/* The same on two points. The vendor reads each point once (one
 * QArray::at() per element in the point-array loops), so its helper
 * takes points. */
inline double vloAngle(const QPoint& p1, const QPoint& p2)
{
    return vloAngle(p1.x(), p1.y(), p2.x(), p2.y());
}

/* Distance p1..p2, the vendor's expression shape. */
inline double vloDistance(const QPoint& p1, const QPoint& p2)
{
    return sqrt(((double)p2.x() - (double)p1.x()) * ((double)p2.x() - (double)p1.x())
                + ((double)p2.y() - (double)p1.y()) * ((double)p2.y() - (double)p1.y()));
}

/* The utensil kinds. UTENSIL_TYPE_NAME holds the enumerator names (the
 * file format stores them), UTENSIL_TYPE_CNAME the display names. */
enum UTENSIL_TYPE {
    UT_NULL = 0,
    UT_SQU_MEDIUM,          /*  1 方形介质 */
    UT_TRI_MEDIUM,          /*  2 三角介质 */
    UT_REAL_CONVEX,         /*  3 真实凸透镜 */
    UT_REAL_CONCAVE,        /*  4 真实凹透镜 */
    UT_IDEAL_CONVEX,        /*  5 理想凸透镜 */
    UT_IDEAL_CONCAVE,       /*  6 理想凹透镜 */
    UT_CONVEX_MIRROR,       /*  7 凸面镜 */
    UT_CONCAVE_MIRROR,      /*  8 凹面镜 */
    UT_PLANE_MIRROR,        /*  9 平面镜 */
    UT_DOT_LAMP_HOUSE,      /* 10 点光源 */
    UT_RAY,                 /* 11 光线 */
    UT_LIGHT_BEAM,          /* 12 平行光束 */
    UT_LIGHT_OBJECT,        /* 13 物体 */
    UT_WHITE_SCREEN,        /* 14 白屏 */
    UT_NOTE,                /* 15 注释文本 */
    UT_BUTTON,              /* 16 动画按钮 */
    UT_LINE_SEGMENT,        /* 17 普通线段 */
    UT_PROTRACTOR,          /* 18 量角器 */
    UT_COUNT
};

/* vlfree.cpp (.rodata 0x56a710..0x56aa78) */
extern const char FILE_FLAG[11];                 /* "NOAH VLO V" */
extern const char FILE_VERSION[4];              /* "1.0" (read as a string) */
extern const int  IMG_DEPTH;                     /* 32 */
extern const char UTENSIL_TYPE_NAME[UT_COUNT][20];
extern const char UTENSIL_TYPE_CNAME[UT_COUNT][20];
extern const int  UTENSIL_LAYER_LEVEL[UT_COUNT];

/* vloutensil.cpp (.rodata 0x569d50) */
extern const int  CONTROL_RECT_SIDE_LEN;         /* 9 */

/* vloglobal.cpp: the model (.bss 0x5d7b20..0x5d7bb0) */
extern VLOUtensil*       g_pSelectedOne;
extern QList<VLOUtensil> g_utensilList;
extern UTENSIL_TYPE      g_tCreateType;
extern QString           g_strFileVersion;
extern QString           g_strExpIntro;
extern int  g_iCentreX;
extern int  g_iCentreY;
extern int  g_iLineWidth;
extern int  g_iExpSpeed;
extern int  g_iUtensilColor;
extern int  g_iBgColor;
extern int  g_iNormalColor;
extern long g_bDrawNormal;
extern long g_bDrawReflection;
extern long g_bDrawOrigProlong;
extern long g_bDrawOrigRevProlong;
extern long g_bDrawReflectRevProlong;
extern long g_bDrawRefractRevProlong;
extern int  gnCheckNum;
extern QPoint gDotPos;               /* vlocanvasview.cpp: the related lamp position */
extern int  gnRelateNum[10];

/* main.cpp */
extern VLOMainWindow* g_pMainWindow;

/* vloglobal.cpp: the free functions */
double getNumPrec(double, int);
UTENSIL_TYPE utensilNameToType(const QString&);
bool PtInRegion(const QPointArray&, int, int);   /* bool: callers pass the result on unconverted */
void appendToUtensilList(VLOUtensil*);
void freeGlobalVar();
void initGlobalVar();

#endif /* VLODEFS_H */
