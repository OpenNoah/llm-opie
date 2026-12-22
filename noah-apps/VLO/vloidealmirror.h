#ifndef VLOIDEALMIRROR_H
#define VLOIDEALMIRROR_H

/* VLOIdealMirror: the base of the straight utensils (vendor TU
 * 0x4D84A0..0x4D8DC0): VLOIdealConvex, VLOIdealConcave, VLOPlaneMirror.
 * A segment from m_point1 to m_point2, both ends control points.
 *
 * Object layout (136 B; VLOUtensil ends at +132):
 *   +132 int m_iHitLen   containsPoint: the most the distances to the
 *                        two ends may add up to (set by the subclass) */

#include "vloutensil.h"

class VLOIdealMirror : public VLOUtensil
{
public:
    VLOIdealMirror(UTENSIL_TYPE type);
    ~VLOIdealMirror();

    void redraw();
    QPoint getSomePoint(int i);
    void drawControlPoints(QPainter& p);
    static void drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2);
    void endMoveSelectedPart(int dx, int dy);
    QRect tryToMoveSelectedPart(int dx, int dy);
    int selectPart(int x, int y);
    bool containsPoint(int x, int y) const;

    int m_iHitLen;      /* +132 */
};

#endif /* VLOIDEALMIRROR_H */
