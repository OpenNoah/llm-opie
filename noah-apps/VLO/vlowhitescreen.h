#ifndef VLOWHITESCREEN_H
#define VLOWHITESCREEN_H

/* VLOWhiteScreen: the 白屏 (screen) utensil (vendor TU 0x4F1020..
 * 0x4F2170). A vertical screen m_point1..m_point2 of the VLOIdealMirror
 * base; drawControlPoints straightens it to vertical. Images formed on
 * it are shown in VLOWhiteScreenWidget (by id).
 *
 * Object layout (140 B; VLOIdealMirror ends at +136):
 *   +136 long m_lId */

#include "vloidealmirror.h"

class VLOWhiteScreen : public VLOIdealMirror
{
public:
    VLOWhiteScreen();
    ~VLOWhiteScreen();

    long  getId();
    void  setID(long id);
    void  endMoveSelectedPart(int dx, int dy);
    static void drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2);
    QRect tryToMoveSelectedPart(int dx, int dy);
    int   getWhiteScreenHeight();
    void  drawControlPoints(QPainter& p);
    void  redraw();

    static int s_iNum;      /* the number of white screens on the canvas */

    long m_lId;             /* +136 */
};

#endif /* VLOWHITESCREEN_H */
