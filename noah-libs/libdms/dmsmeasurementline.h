#ifndef DMSMEASUREMENTLINE_H
#define DMSMEASUREMENTLINE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsline.h"

class QCanvas;
class QDataStream;

class DMSMeasurementLine : public DMSLine
{
public:
    DMSMeasurementLine(QCanvas *);
    virtual ~DMSMeasurementLine();
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual int rtti() const;
    void showrule();

public:
    double                  m_480;
};

#endif
