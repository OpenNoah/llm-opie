#ifndef DMSRECTANGLE_H
#define DMSRECTANGLE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dms4p.h"

class QCanvas;
class QDataStream;

class DMSRectangle : public DMS4P
{
public:
    DMSRectangle(QCanvas *);
    virtual ~DMSRectangle();
    virtual int rtti() const { return 1841; }
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    void setRate(double);

public:
    double                  m_472;
};

#endif
