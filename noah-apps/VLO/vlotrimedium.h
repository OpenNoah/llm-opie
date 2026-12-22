#ifndef VLOTRIMEDIUM_H
#define VLOTRIMEDIUM_H

/* VLOTriMedium: the 三角介质 (triangular medium) utensil (vendor TU
 * 0x4CBB20..0x4CD750). A triangle m_point1..m_point3; its sides are
 * refracting kernel lines and its corners the control points 1..3.
 *
 * Object layout (144 B; VLOUtensil ends at +132):
 *   +132 VLOKernelLineData* m_line[3]   p1-p2, p1-p3, p2-p3 */

#include "vloutensil.h"

class VLOKernelLineData;

class VLOTriMedium : public VLOUtensil
{
public:
    VLOTriMedium();                                     /* uncalled */
    VLOTriMedium(const QPoint& p1, const QPoint& p2, const QPoint& p3);
    ~VLOTriMedium();

    QPoint getSomePoint(int i);
    void deleteKernelObjects();
    void drawControlPoints(QPainter& p);
    void init();
    void modifyKernelObjects();
    void addKernelObjects();
    void endMoveSelectedPart(int dx, int dy);
    QRect tryToMoveSelectedPart(int dx, int dy);
    int selectPart(int x, int y);
    static void drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2);
    void redraw();
    bool containsPoint(int x, int y) const;

    static int s_iNum;

    VLOKernelLineData* m_line[3];   /* +132 */
};

#endif /* VLOTRIMEDIUM_H */
