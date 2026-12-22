#ifndef VLOSQUMEDIUM_H
#define VLOSQUMEDIUM_H

/* VLOSquMedium: the 方形介质 (rectangular medium) utensil (vendor TU
 * 0x4C9D80..0x4CBB20). A rectangle between m_point1 (top left) and
 * m_point2 (bottom right); its four sides are refracting kernel
 * lines. The four corners are the control points (parts 1..4: top
 * left, top right, bottom left, bottom right).
 *
 * Object layout (148 B; VLOUtensil ends at +132):
 *   +132 VLOKernelLineData* m_line[4]   left, top, bottom, right */

#include "vloutensil.h"

class VLOKernelLineData;

class VLOSquMedium : public VLOUtensil
{
public:
    VLOSquMedium();                                     /* uncalled */
    VLOSquMedium(const QPoint& p1, const QPoint& p2);
    ~VLOSquMedium();

    bool containsPoint(int x, int y) const;
    void deleteKernelObjects();
    void drawControlPoints(QPainter& p);
    static void drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2);
    void redraw();
    void init();
    void modifyKernelObjects();
    void addKernelObjects();
    QPoint getSomePoint(int i);
    void endMoveSelectedPart(int dx, int dy);
    QRect tryToMoveSelectedPart(int dx, int dy);
    int selectPart(int x, int y);

    static int s_iNum;      /* the number of these on the canvas */

    VLOKernelLineData* m_line[4];   /* +132 */
};

#endif /* VLOSQUMEDIUM_H */
