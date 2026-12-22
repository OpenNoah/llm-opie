#ifndef VLOIDEALCONVEX_H
#define VLOIDEALCONVEX_H

/* VLOIdealConvex: the 理想凸透镜 (ideal convex lens) utensil (vendor TU
 * 0x4D10B0..0x4D22E0). A thin lens: the segment m_point1..m_point2 of
 * the VLOIdealMirror base with focal length m_dFoci; drawn as a double
 * arrow with the two foci and the axis.
 *
 * Object layout (140 B; VLOIdealMirror ends at +136):
 *   +136 VLOKernelLineData* m_pLine */

#include "vloidealmirror.h"

class VLOKernelLineData;

class VLOIdealConvex : public VLOIdealMirror
{
public:
    VLOIdealConvex();
    ~VLOIdealConvex();

    void deleteKernelObjects();
    static void drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2);
    void modifyKernelObjects();
    void addKernelObjects();
    void redraw();

    static int s_iNum;

    VLOKernelLineData* m_pLine;     /* +136 */
};

#endif /* VLOIDEALCONVEX_H */
