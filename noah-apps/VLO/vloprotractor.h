#ifndef VLOPROTRACTOR_H
#define VLOPROTRACTOR_H

/* VLOProtractor: the 量角器 (protractor) utensil (vendor TU 0x4EC7F0..
 * 0x4EE080). Two legs m_point3..m_point1 and m_point3..m_point2 with
 * the vertex m_point3, labelled with the angle between them. No
 * fields of its own (132 B). */

#include "vloutensil.h"

class VLOProtractor : public VLOUtensil
{
public:
    VLOProtractor();
    ~VLOProtractor();

    QPoint getSomePoint(int i);
    void   drawControlPoints(QPainter& p);
    void   endMoveSelectedPart(int dx, int dy);
    QRect  tryToMoveSelectedPart(int dx, int dy);
    int    selectPart(int x, int y);
    static void drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2);
    bool   containsPoint(int x, int y) const;
    void   redraw();

    static int s_iNum;
};

#endif /* VLOPROTRACTOR_H */
