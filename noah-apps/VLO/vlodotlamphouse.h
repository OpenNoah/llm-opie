#ifndef VLODOTLAMPHOUSE_H
#define VLODOTLAMPHOUSE_H

/* VLODotLampHouse: the 点光源 (point light) utensil (vendor TU
 * 0x4DE800..0x4E4920). A light source at m_point1 sending rays to the
 * control points m_endPoints (three by default, 80 px away at -30, 0
 * and 30 degrees); the kernel also traces its images (addImaging).
 * The flags and the allowable offset are edited in
 * VLODotLampHouseWidget.
 *
 * Object layout (208 B; VLOUtensil ends at +132):
 *   +132 QPointArray         m_endPoints
 *   +140 QString             m_markText        label drawn beside it
 *   +144 long                m_bRelatingX
 *   +148 long                m_bRelatingRealObject
 *   +152 long                m_bShowRelatinHeight
 *   +156 long                m_bShowImagingTrack
 *   +160 double              m_dAllowableOffset   (2.0)
 *   +168 QPoint              m_ptOld           m_point1, m_endPoints
 *   +176 QPointArray         m_oldEndPoints    when last given to the kernel
 *   +184 QValueList<double>  m_angles          the rays' directions (degrees)
 *   +192 double              m_dOldRatioMul    1.0; never updated (see
 *                                              modifyKernelObjects)
 *   +200 int                 m_iLightNum       (3; clamped to 2..50) */

#include "vloutensil.h"
#include <qpointarray.h>
#include <qstring.h>
#include <qstringlist.h>
#include <qvaluelist.h>

class VLODotLampHouse : public VLOUtensil
{
public:
    VLODotLampHouse();
    ~VLODotLampHouse();

    void    setRelatingX(bool b);
    bool    getRelatingX();
    void    setRelatingRealObject(bool b);
    bool    getRelatingRealObject();
    void    setShowRelatinHeight(bool b);
    bool    getShowRelatinHeight();
    void    setShowImagingTrack(bool b);
    bool    getShowImagingTrack();
    void    setLightNum(int n);
    int     getLightNum();
    void    setAllowableOffset(double d);
    double  getAllowableOffset();
    QString getMarkText();
    void    setMarkText(QString& s);
    void    deleteKernelObjects();
    void    positionChanged(int dx, int dy);
    static void drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2);
    QPoint  getSomePoint(int i);
    void    getMinMaxXY(int& minX, int& minY, int& maxX, int& maxY);
    void    endMoveSelectedPart(int dx, int dy);
    QRect   tryToMoveSelectedPart(int dx, int dy);
    int     selectPart(int x, int y);
    void    drawControlPoints(QPainter& p);
    void    modifyKernelObjects();
    void    setLightAngle(QStringList& list);
    void    saveDataToStringList(QStringList& list);
    QStringList getLightAngle();
    void    addKernelObjects();
    void    initEndPoints();
    void    redraw();
    bool    containsPoint(int x, int y) const;
    void    readDataFromStringList(QStringList& list, int& n);

    static int s_iNum;

    QPointArray        m_endPoints;            /* +132 */
    QString            m_markText;             /* +140 */
    long               m_bRelatingX;           /* +144 */
    long               m_bRelatingRealObject;  /* +148 */
    long               m_bShowRelatinHeight;   /* +152 */
    long               m_bShowImagingTrack;    /* +156 */
    double             m_dAllowableOffset;     /* +160 */
    QPoint             m_ptOld;                /* +168 */
    QPointArray        m_oldEndPoints;         /* +176 */
    QValueList<double> m_angles;               /* +184 */
    double             m_dOldRatioMul;         /* +192 */
    int                m_iLightNum;            /* +200 */
};

#endif /* VLODOTLAMPHOUSE_H */
