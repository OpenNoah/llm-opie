#ifndef DMSPERSEGMENT_H
#define DMSPERSEGMENT_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmstwoline.h"
#include <qstring.h>

class QCanvas;
class QDataStream;

class DMSPerSegment : public DMSTwoLine
{
public:
    DMSPerSegment(QCanvas *);
    virtual ~DMSPerSegment();
    virtual void setDmsRelHide(bool);
    virtual void load(QDataStream &);
    virtual void save(QDataStream &);
    virtual void ComputePoint();
    virtual void compute();
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual int rtti() const;

public:
    QString                 m_488;
    int                     m_492;    // not seen in use
};

#endif
