#ifndef DMSTANGENTLINE_H
#define DMSTANGENTLINE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include <qcanvas.h>
#include <qstring.h>

class DMSCircle;
class DMSEllipse;
class DMSFiveConic;
class DMSFunction;
class DMSFunctionConic;
class DMSHyperbola;
class DMSLine;
class DMSParabola;
class DMSPoint;
class DMSTangent1CLine;
class QCanvasItem;
class QCanvasPolygonalItem;
class QDataStream;
class QPainter;

class DMSTangentLine : public QCanvasPolygonalItem, public DMSBaseAttribute
{
public:
    DMSTangentLine(QCanvas *);
    virtual ~DMSTangentLine();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setDmsHide(bool);
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual int getRTTI() { return rtti(); }
    virtual void compute();
    virtual QPointArray areaPoints() const { return QPointArray(); }
    virtual int rtti() const;
    virtual void drawShape(QPainter &);
    void setDmsNameStr(QString);
    void setRelPoint(DMSPoint *);
    void setRelCircle(DMSCircle *);
    void setRelEllipse(DMSEllipse *);
    void setRelParabola(DMSParabola *);
    void setRelHyperbola(DMSHyperbola *);
    void setRelFiveConic(DMSFiveConic *);
    void setRelFunction(DMSFunction *);
    void setRelFunctionConic(DMSFunctionConic *);
    void ShowTangentPoint(DMSLine *);

public:
    bool                    m_352;    // only written
    bool                    m_353;    // only written
    int                     m_356;
    DMSCircle *             m_360;
    DMSEllipse *            m_364;
    DMSParabola *           m_368;
    DMSHyperbola *          m_372;
    DMSFiveConic *          m_376;
    DMSFunction *           m_380;
    DMSFunctionConic *      m_384;
    DMSBaseAttribute *      m_388;    // the curve, one of m_360...m_384
    DMSPoint *              m_392;
    int                     m_396;
    DMSTangent1CLine *      m_400;
    DMSTangent1CLine *      m_404;
    int                     m_408;
    int                     m_412;
    QString                 m_416;
    QString                 m_420;
    QString                 m_424;
    int                     m_428;    // not seen in use
};

#endif
