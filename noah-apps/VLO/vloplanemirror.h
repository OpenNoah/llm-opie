#ifndef VLOPLANEMIRROR_H
#define VLOPLANEMIRROR_H

/* VLOPlaneMirror: the 平面镜 (plane mirror) utensil (vendor TU
 * 0x4D5A70..0x4D6A60). The segment m_point1..m_point2 of the
 * VLOIdealMirror base as a reflecting kernel line; drawn with hatching
 * on its back.
 *
 * Object layout (140 B; VLOIdealMirror ends at +136):
 *   +136 VLOKernelLineData* m_pLine */

#include "vloidealmirror.h"

class VLOKernelLineData;

class VLOPlaneMirror : public VLOIdealMirror
{
public:
    VLOPlaneMirror();
    ~VLOPlaneMirror();

    void deleteKernelObjects();
    static void drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2);
    void modifyKernelObjects();
    void addKernelObjects();
    void redraw();

    static int s_iNum;

    VLOKernelLineData* m_pLine;     /* +136 */
};

#endif /* VLOPLANEMIRROR_H */
