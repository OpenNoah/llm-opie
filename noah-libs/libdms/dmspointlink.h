#ifndef DMSPOINTLINK_H
#define DMSPOINTLINK_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmstypes.h"
#include "dmshostcanvas.h"
#include <qcanvas.h>

class DMSLine;
class DMSPoint;
class QCanvasItem;
class QDataStream;
class QPointArray;

class DMSPointLink : public DMSBaseAttribute, public QCanvasLine
{
    Q_OBJECT
public:
    DMSPointLink(QCanvas *);
    virtual ~DMSPointLink();
    virtual int rtti() const { return 3220; }
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual int getRTTI() { return rtti(); }
    virtual void load(QDataStream &);
    virtual void ComputePoint();
    virtual void drawMoveCartoon();
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void compute();
    void setRelatePoint(DMSBaseAttribute *, DMSBaseAttribute *);
    unsigned int getArrayIndex(QPointArray &, double, double);
    void computeInitPos();
    double getObjectMaxLenght();
    void calLineXY(double &, double &, DMSLine *);
    int getArrayIndex(tag_CDMSPOINT *, int, double, double);

public:
    DMSPoint *              m_364;    // the point
    DMSBaseAttribute *      m_368;    // what it moves on
    int                     m_372;    // not seen in use
    double                  m_376;
    bool                    m_384;
    bool                    m_385;
    int                     m_388;    // not seen in use
    double                  m_392;
    int                     m_400;
    int                     m_404;
    int                     m_408;
    int                     m_412;    // not seen in use
    int                     m_416;
    int                     m_420;    // not seen in use
};

#endif
