#ifndef DMSCONSTRAINPOINT_H
#define DMSCONSTRAINPOINT_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmspoint.h"

class QCanvas;
class QCanvasItem;
class QDataStream;

class DMSConstrainPoint : public DMSPoint
{
public:
    DMSConstrainPoint(QCanvas *);
    virtual ~DMSConstrainPoint();
    virtual void ComputePoint();
    virtual void drawMoveCartoon();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual bool isMoveCycleChange();
    virtual int rtti() const;
    void setY(double);
    void setX(double);
    void setXY(double, double);
    void setItem(QCanvasItem *);
    void settype(int);

public:
    int                     m_488;
    QCanvasItem *           m_492;
    double                  m_496;
    double                  m_504;
    double                  m_512;
    double                  m_520;
    int                     m_528;
    int                     m_532;    // not seen in use
};

#endif
