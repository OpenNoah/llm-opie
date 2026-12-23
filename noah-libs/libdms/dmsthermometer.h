#ifndef DMSTHERMOMETER_H
#define DMSTHERMOMETER_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmszline.h"

class DMSParameterPoint;
class QCanvas;
class QCanvasItem;
class QDataStream;

class DMSThermometer : public DMSZLine
{
public:
    DMSThermometer(QCanvas *);
    virtual ~DMSThermometer();
    virtual int getRTTI() { return rtti(); }
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void compute();
    virtual int rtti() const;
    void reDraw();
    void InitUI();

public:
    int                     m_492[24];    // not seen in use
    DMSZLine *              m_588;
    DMSZLine *              m_592;
    DMSParameterPoint *     m_596;
    bool                    m_600;
    bool                    m_601;
    bool                    m_602;
    int                     m_604;    // not seen in use
};

#endif
