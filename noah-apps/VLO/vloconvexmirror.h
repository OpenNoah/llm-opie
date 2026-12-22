#ifndef VLOCONVEXMIRROR_H
#define VLOCONVEXMIRROR_H

/* VLOConvexMirror: the 凸面镜 (convex mirror) utensil (vendor TU
 * 0x4D3510..0x4D47C0). The arc of the VLOBallMirror base as a mirror
 * reflecting on its outer side: one kernel arc of type 2. Drawn with
 * hatching on the inner side.
 *
 * Object layout (160 B; VLOBallMirror ends at +156):
 *   +156 VLOKernelLineData* m_pArc */

#include "vloballmirror.h"

class VLOKernelLineData;

class VLOConvexMirror : public VLOBallMirror
{
public:
    VLOConvexMirror();
    ~VLOConvexMirror();

    void deleteKernelObjects();
    static void drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2);
    void modifyKernelObjects();
    void addKernelObjects();
    void redraw();

    static int s_iNum;

    VLOKernelLineData* m_pArc;      /* +156 */
};

#endif /* VLOCONVEXMIRROR_H */
