#ifndef VLOREALCONCAVE_H
#define VLOREALCONCAVE_H

/* VLORealConcave: the 真实凹透镜 (real concave lens) utensil (vendor TU
 * 0x4CEA70..0x4D10B0). The arc of the VLOBallMirror base is the lens's
 * hollow face; a polygon closes it on the convex side of the arc: from
 * the arc's ends out to two corners at distance radius + m_iThick from
 * the centre. The three straight sides and the arc are refracting
 * kernel lines.
 *
 * Object layout (192 B; VLOBallMirror ends at +156):
 *   +156 int    m_iThick        saved and loaded with the base data
 *   +160 QPoint m_ptCorner1     beside m_ptEnd1
 *   +168 QPoint m_ptCorner2     beside m_ptEnd2
 *   +176 VLOKernelLineData* m_pLine[3]   end1-corner1, corner1-corner2,
 *                                        end2-corner2
 *   +188 VLOKernelLineData* m_pArc */

#include "vloballmirror.h"

class VLOKernelLineData;

class VLORealConcave : public VLOBallMirror
{
public:
    VLORealConcave();
    ~VLORealConcave();

    void deleteKernelObjects();
    static void drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2);
    void modifyKernelObjects();
    void addKernelObjects();
    void positionChanged(int dx, int dy);
    void readDataFromStringList(QStringList& list, int& n);
    bool containsPoint(int x, int y) const;
    void saveDataToStringList(QStringList& list);
    void redraw();

    static int s_iNum;

    int    m_iThick;                    /* +156 */
    QPoint m_ptCorner1;                 /* +160 */
    QPoint m_ptCorner2;                 /* +168 */
    VLOKernelLineData* m_pLine[3];      /* +176 */
    VLOKernelLineData* m_pArc;          /* +188 */
};

#endif /* VLOREALCONCAVE_H */
