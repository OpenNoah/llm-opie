#ifndef VLOLIGHTOBJECT_H
#define VLOLIGHTOBJECT_H

/* VLOLightObject: the 物体 (object) utensil (vendor TU 0x4E4920..
 * 0x4EC7F0). An upright arrow m_point1..m_point2 whose two ends are
 * point sources: rays run from m_point1 to m_endPoints1 and from
 * m_point2 to m_endPoints2 (two each by default, 60 px away at 30 and
 * 0 degrees). The kernel traces its images (addImaging); drawImaging
 * draws one.
 *
 * Control points: 1 m_point1, 2 m_point2, 3.. m_endPoints1, 53..
 * m_endPoints2 (a lamp has at most 50 rays).
 *
 * Object layout (200 B; VLOUtensil ends at +132):
 *   +132 long                m_bShowLength     label arrows with their length
 *   +136 QPointArray         m_endPoints1
 *   +144 QPointArray         m_endPoints2
 *   +152 QPoint              m_ptOld1          as last given to the kernel
 *   +160 QPoint              m_ptOld2
 *   +168 QPointArray         m_oldEndPoints1
 *   +176 QPointArray         m_oldEndPoints2
 *   +184 QValueList<double>  m_angles1         the rays' directions (degrees)
 *   +188 QValueList<double>  m_angles2
 *   +192 double              m_dOldRatioMul    1.0; never updated */

#include "vloutensil.h"
#include <qpointarray.h>
#include <qstringlist.h>
#include <qvaluelist.h>

class VLOLightObject : public VLOUtensil
{
public:
    VLOLightObject();
    ~VLOLightObject();

    void   deleteKernelObjects();
    void   positionChanged(int dx, int dy);
    static void drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2);
    void   endMoveSelectedPart(int dx, int dy);
    QRect  tryToMoveSelectedPart(int dx, int dy);
    int    selectPart(int x, int y);
    void   drawControlPoints(QPainter& p);
    void   saveDataToStringList(QStringList& list);
    void   drawImaging(QPainter& p, const QPoint& from, const QPoint& to, long real);
    void   deleteKernelObjects2();
    void   deleteKernelObjects1();
    void   initEndPoints();
    void   redraw();
    bool   containsPoint(int x, int y) const;
    void   readDataFromStringList(QStringList& list, int& n);
    void   addKernelObjects1();
    void   modifyKernelObjects1();
    void   addKernelObjects2();
    void   modifyKernelObjects2();
    void   modifyKernelObjects();
    void   addKernelObjects();

    static int s_iNum;

    long               m_bShowLength;     /* +132 */
    QPointArray        m_endPoints1;      /* +136 */
    QPointArray        m_endPoints2;      /* +144 */
    QPoint             m_ptOld1;          /* +152 */
    QPoint             m_ptOld2;          /* +160 */
    QPointArray        m_oldEndPoints1;   /* +168 */
    QPointArray        m_oldEndPoints2;   /* +176 */
    QValueList<double> m_angles1;         /* +184 */
    QValueList<double> m_angles2;         /* +188 */
    double             m_dOldRatioMul;    /* +192 */
};

#endif /* VLOLIGHTOBJECT_H */
