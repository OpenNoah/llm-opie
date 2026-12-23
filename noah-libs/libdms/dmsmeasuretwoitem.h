#ifndef DMSMEASURETWOITEM_H
#define DMSMEASURETWOITEM_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsvariables.h"

class QCanvas;
class QCanvasItem;
class QDataStream;

class DMSMeasureTwoItem : public DMSVariables
{
public:
    DMSMeasureTwoItem(QCanvas *);
    virtual ~DMSMeasureTwoItem();
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void setXY(double, double);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual int rtti() const;
    void setFirstitem(QCanvasItem *);
    void setSeconditem(QCanvasItem *);
    void showMeasurement();
    void settype(int);

public:
    QCanvasItem *           m_440;
    QCanvasItem *           m_444;
    int                     m_448[4];    // not seen in use
    int                     m_464;
    bool                    m_468;    // only written
    bool                    m_469;    // only written
};

#endif
