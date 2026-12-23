#ifndef DMSRAY_H
#define DMSRAY_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsline.h"

class QCanvas;
class QDataStream;

class DMSRay : public DMSLine
{
public:
    DMSRay(QCanvas *);
    virtual ~DMSRay();
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual int rtti() const;

public:
    bool                    m_478;
};

#endif
