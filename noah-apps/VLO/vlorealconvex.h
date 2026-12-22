#ifndef VLOREALCONVEX_H
#define VLOREALCONVEX_H

/* VLORealConvex: the 真实凸透镜 (real convex lens) utensil (vendor TU
 * 0x4CD750..0x4CEA70). A circular segment: the arc of the VLOBallMirror
 * base closed by its chord. Both are refracting kernel lines.
 *
 * Object layout (180 B; VLOBallMirror ends at +156):
 *   +156 QPoint m_pt156, +164 QPoint m_pt164   (zeroed; unused here)
 *   +172 VLOKernelLineData* m_pChord   line 1
 *   +176 VLOKernelLineData* m_pArc     line 2 */

#include "vloballmirror.h"

class VLOKernelLineData;

class VLORealConvex : public VLOBallMirror
{
public:
    VLORealConvex();
    ~VLORealConvex();

    void deleteKernelObjects();
    static void drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2);
    void modifyKernelObjects();
    void addKernelObjects();
    void redraw();

    static int s_iNum;

    QPoint m_pt156;                 /* +156 */
    QPoint m_pt164;                 /* +164 */
    VLOKernelLineData* m_pChord;    /* +172 */
    VLOKernelLineData* m_pArc;      /* +176 */
};

#endif /* VLOREALCONVEX_H */
