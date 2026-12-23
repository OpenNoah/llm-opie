#ifndef DMSSQUARE_H
#define DMSSQUARE_H

#include "dms4p.h"

class QCanvas;
class QDataStream;

class DMSSquare : public DMS4P
{
public:
    DMSSquare(QCanvas *);
    virtual ~DMSSquare();
    virtual int rtti() const { return 1842; }
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
};

#endif
