#ifndef VLOIDEALCONCAVE_H
#define VLOIDEALCONCAVE_H

/* VLOIdealConcave: the 理想凹透镜 (ideal concave lens) utensil (vendor TU
 * 0x4D22E0..0x4D3510). A thin lens: the segment m_point1..m_point2 of
 * the VLOIdealMirror base with focal length m_dFoci; drawn with inward
 * arrow heads, the two foci and the axis.
 *
 * Object layout (140 B; VLOIdealMirror ends at +136):
 *   +136 VLOKernelLineData* m_pLine */

#include "vloidealmirror.h"

class VLOKernelLineData;

class VLOIdealConcave : public VLOIdealMirror
{
public:
    VLOIdealConcave();
    ~VLOIdealConcave();

    void deleteKernelObjects();
    static void drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2);
    void modifyKernelObjects();
    void addKernelObjects();
    void redraw();

    static int s_iNum;

    VLOKernelLineData* m_pLine;     /* +136 */
};

#endif /* VLOIDEALCONCAVE_H */
