#ifndef VLOBALLMIRROR_H
#define VLOBALLMIRROR_H

/* VLOBallMirror: the base of the curved utensils (vendor TU
 * 0x4D6A60..0x4D84A0): VLORealConvex, VLORealConcave, VLOConvexMirror,
 * VLOConcaveMirror. An arc of a circle about m_point1 with radius
 * m_dRadius from m_dAngle1 to m_dAngle2 (degrees, counter-clockwise).
 * Its control points are the arc's ends (parts 1 and 2); dragging an
 * end turns the whole arc. redraw() only recomputes the three points;
 * the subclasses draw.
 *
 * Object layout (156 B; VLOUtensil ends at +132):
 *   +132 QPoint m_ptEnd1   the arc's end at m_dAngle1
 *   +140 QPoint m_ptEnd2   the end at m_dAngle2
 *   +148 QPoint m_ptMid    the arc's middle */

#include "vloutensil.h"

class VLOBallMirror : public VLOUtensil
{
public:
    VLOBallMirror(UTENSIL_TYPE type);
    ~VLOBallMirror();

    void drawControlPoints(QPainter& p);
    void positionChanged(int dx, int dy);
    int selectPart(int x, int y);
    static void drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2);
    QRect tryToMoveSelectedPart(int dx, int dy);
    void redraw();
    bool containsPoint(int x, int y) const;
    void endMoveSelectedPart(int dx, int dy);

    QPoint m_ptEnd1;    /* +132 */
    QPoint m_ptEnd2;    /* +140 */
    QPoint m_ptMid;     /* +148 */
};

#endif /* VLOBALLMIRROR_H */
