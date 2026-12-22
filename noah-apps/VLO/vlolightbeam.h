#ifndef VLOLIGHTBEAM_H
#define VLOLIGHTBEAM_H

/* VLOLightBeam: the 平行光 (parallel beam) utensil (vendor TU
 * 0x4DB380..0x4DE800). A light source: m_iNum parallel rays, m_iSpace
 * px apart, fanning out sideways from the segment m_point1..m_point2
 * of the VLOIdealMirror base. Ray i starts at m_start[i] (beside
 * m_point2) and is drawn from m_from[i] (beside m_point1).
 *
 * Object layout (176 B; VLOIdealMirror ends at +136):
 *   +136 QPoint        m_ptFar1       the far corners of the beam's
 *   +144 QPoint        m_ptFar2       hit quadrilateral (beside p1, p2)
 *   +152 VLOBeamInfo*  m_pBeam        current rays
 *   +156 VLOBeamInfo*  m_pOld         the rays last given to the kernel
 *   +160 QPoint        m_ptOld2       m_point2 when last given
 *   +168 double        m_dOldRatioMul m_dRefRatioMul when last given */

#include "vloidealmirror.h"
#include <qpointarray.h>

/* The vendor's helper struct (32 B, heap-allocated; its name is not
 * in the binary). */
struct VLOBeamInfo
{
    VLOBeamInfo() { m_iNum = 3; m_iSpace = 10; m_dAngle = 0; }
    VLOBeamInfo& operator=(const VLOBeamInfo& o)
    {
        m_iNum = o.m_iNum;
        m_iSpace = o.m_iSpace;
        m_dAngle = o.m_dAngle;
        m_from = o.m_from.copy();
        m_start = o.m_start.copy();
        return *this;
    }

    int         m_iNum;     /* +0  */
    int         m_iSpace;   /* +4  */
    double      m_dAngle;   /* +8  direction in degrees */
    QPointArray m_from;     /* +16 */
    QPointArray m_start;    /* +24 */
};

class VLOLightBeam : public VLOIdealMirror
{
public:
    VLOLightBeam();
    ~VLOLightBeam();

    int  lightNum() const;
    int  lightSpace() const;
    void setLightNum(int n);
    void setLightSpace(int n);
    void deleteKernelObjects();
    static void drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2);
    void positionChanged(int dx, int dy);
    bool containsPoint(int x, int y) const;
    void redraw();
    void readDataFromStringList(QStringList& list, int& n);
    void saveDataToStringList(QStringList& list);
    void addKernelObjects();
    void modifyKernelObjects();

    static int s_iNum;

    QPoint       m_ptFar1;          /* +136 */
    QPoint       m_ptFar2;          /* +144 */
    VLOBeamInfo* m_pBeam;           /* +152 */
    VLOBeamInfo* m_pOld;            /* +156 */
    QPoint       m_ptOld2;          /* +160 */
    double       m_dOldRatioMul;    /* +168 */
};

#endif /* VLOLIGHTBEAM_H */
