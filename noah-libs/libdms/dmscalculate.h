#ifndef DMSCALCULATE_H
#define DMSCALCULATE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsvariables.h"

class QCanvas;
class QCanvasItem;
class QDataStream;

class DMSCalculate : public DMSVariables
{
public:
    DMSCalculate(QCanvas *);
    virtual ~DMSCalculate();
    virtual void ComputePoint();
    virtual void load(QDataStream &);
    virtual void setXY(double, double);
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual int rtti() const;
    void setQitem(QCanvasItem *);
    void showCalculate();

public:
    int                     m_440[4];    // not seen in use
    QCanvasItem *           m_456;
    int                     m_460;    // not seen in use
};

#endif
