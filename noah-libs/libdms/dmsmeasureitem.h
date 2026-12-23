#ifndef DMSMEASUREITEM_H
#define DMSMEASUREITEM_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsvariables.h"

class QCanvas;
class QCanvasItem;
class QDataStream;

class DMSMeasureItem : public DMSVariables
{
public:
    DMSMeasureItem(QCanvas *);
    virtual ~DMSMeasureItem();
    virtual void ComputePoint();
    virtual void load(QDataStream &);
    virtual void setXY(double, double);
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual int rtti() const;
    void setQitem(QCanvasItem *);
    void showMeasurement();
    void settype(int);

public:
    QCanvasItem *           m_440;
    int                     m_444[5];    // not seen in use
    int                     m_464;
    int                     m_468;    // not seen in use
};

#endif
