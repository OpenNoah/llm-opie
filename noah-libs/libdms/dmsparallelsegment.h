#ifndef DMSPARALLELSEGMENT_H
#define DMSPARALLELSEGMENT_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmstwoline.h"
#include <qstring.h>

class QCanvas;
class QDataStream;

class DMSParallelSegment : public DMSTwoLine
{
public:
    DMSParallelSegment(QCanvas *);
    virtual ~DMSParallelSegment();
    virtual void setDmsRelHide(bool);
    virtual void save(QDataStream &);
    virtual void ComputePoint();
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual int rtti() const;

public:
    QString                 m_488;
    int                     m_492;    // not seen in use
};

#endif
