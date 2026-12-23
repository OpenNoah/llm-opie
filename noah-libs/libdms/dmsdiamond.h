#ifndef DMSDIAMOND_H
#define DMSDIAMOND_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dms4p.h"

class QCanvas;
class QDataStream;

class DMSDiamond : public DMS4P
{
public:
    DMSDiamond(QCanvas *);
    virtual ~DMSDiamond();
    virtual int rtti() const { return 1844; }
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);

public:
    double                  m_472;
};

#endif
