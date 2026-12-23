#ifndef VLFUNGRAPH_H
#define VLFUNGRAPH_H

#include <qstring.h>

/* One curve object. fun_graph (vldlk.cpp) holds ten; the variable-curve
 * windows (VLEVarbCurve, VLEBaseAttr, VLERelatedVarb, VLECurveSetup) only
 * use record 0. Notes 16 §55, §105. */
struct FunGraphRec {
    double  xScale;        /* +0 */
    double  yScale;        /* +8 */
    float   w16, w20;      /* +16 */
    float   originX;       /* +24 */
    float   originY;       /* +28 */
    int     bgRgb;         /* +32 */
    int     lineRgb;       /* +36 */
    int     w40;           /* +40 a colour (red by default) */
    bool    b44, b45;      /* +44 */
    QString s48;           /* +48 "grid" */
    bool    b52;           /* +52 */
    QString s56;           /* +56 "ruler" */
    bool    b60;           /* +60 */
    int     w64;           /* +64 */
    int     inUse;         /* +68 */
    int     x, y;          /* +72 */
    int     bgIsNull;      /* +80 */
    int     runState;      /* +84: 1 recording, 2 stopped, 3 cleared */
    int     color[5];      /* +88: curve k's RGB */
    int     w108[5];
    QString xName[5];      /* +128: curve k's x variable, or 无变量 */
    QString yName[5];      /* +148 */
    int     w168[5];
    double  prevX[5];      /* +192 */
    double  curX[5];       /* +232 */
    int     w272[5];
    double  prevY[5];      /* +296 */
    double  curY[5];       /* +336 */
    double  t;             /* +376: the value used for "t" */
};
extern FunGraphRec fun_graph[10];
void prepar_fun_graph(int i);

#endif /* VLFUNGRAPH_H */
