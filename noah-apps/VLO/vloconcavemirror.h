#ifndef VLOCONCAVEMIRROR_H
#define VLOCONCAVEMIRROR_H

/* VLOConcaveMirror: the 凹面镜 (concave mirror) utensil (vendor TU
 * 0x4D47C0..0x4D5A70). The arc of the VLOBallMirror base as a mirror
 * reflecting on its inner side: one kernel arc of type 3. Drawn with
 * hatching on the outer side.
 *
 * Object layout (160 B; VLOBallMirror ends at +156):
 *   +156 VLOKernelLineData* m_pArc */

#include "vloballmirror.h"

class VLOKernelLineData;

class VLOConcaveMirror : public VLOBallMirror
{
public:
    VLOConcaveMirror();
    ~VLOConcaveMirror();

    void deleteKernelObjects();
    static void drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2);
    void modifyKernelObjects();
    void addKernelObjects();
    void redraw();

    static int s_iNum;

    VLOKernelLineData* m_pArc;      /* +156 */
};

#endif /* VLOCONCAVEMIRROR_H */
