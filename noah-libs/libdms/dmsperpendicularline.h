#ifndef DMSPERPENDICULARLINE_H
#define DMSPERPENDICULARLINE_H

#include "dmstwoline.h"

class QCanvas;
class QDataStream;

class DMSPerpendicularLine : public DMSTwoLine
{
public:
    DMSPerpendicularLine(QCanvas *);
    virtual ~DMSPerpendicularLine();
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual int rtti() const;
};

#endif
