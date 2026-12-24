#ifndef DMSARC_H
#define DMSARC_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmshostcanvas.h"
#include <qcanvas.h>
#include <qlist.h>

class DMSPoint;
class QCanvasEllipse;
class QCanvasItem;
class QDataStream;
class QPainter;
class QTimerEvent;

class DMSArc : public QCanvasEllipse, public DMSBaseAttribute
{
public:
    DMSArc(QCanvas *);
    virtual ~DMSArc();
    virtual void getHandlePoint(QList<DMSPoint> &);
    virtual void AnimateFocus(int, int);
    virtual void timerEvent(QTimerEvent *);
    virtual int getRTTI() { return rtti(); }
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setArcName();
    virtual void setXYRadius();
    virtual void setXYArc();
    virtual void setXYCircle();
    virtual void compute();
    virtual void setDmsRelHide(bool);
    virtual void setDmsArcStyle(int) {}
    virtual int getDmsArcStyle() { return m_376; }
    virtual void ComputePoint();
    virtual int rtti() const { return 1056; }
    virtual void draw(QPainter &);
    virtual void drawShape(QPainter &);
    void setCenter(DMSPoint *);
    DMSPoint *getCenter();
    void setFirstPoint(DMSPoint *);
    void setSecondPoint(DMSPoint *);
    void setSecondPoint(double, double);
    void setFirstPoint(double, double);
    void updateItem();
    void setArc();
    void SwapFirstAndSecondPoints();

public:
    int                     m_368;    // start angle, degrees
    int                     m_372;    // extent, degrees
    int                     m_376;
    int                     m_380;    // not seen in use
    double                  m_384;
    double                  m_392;
    double                  m_400;
    DMSPoint *              m_408;
    DMSPoint *              m_412;
    DMSPoint *              m_416;
    int                     m_420[3];    // not seen in use
    double                  m_432;
    double                  m_440;
    double                  m_448;
    bool                    m_456;    // only written
    bool                    m_457;
};

#endif
