#ifndef DMSPERBISECTOR_H
#define DMSPERBISECTOR_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsline.h"

class QCanvas;
class QDataStream;

class DMSPerBisector : public DMSLine
{
public:
    DMSPerBisector(QCanvas *);
    virtual ~DMSPerBisector();
    virtual void load(QDataStream &);
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual int rtti() const;

public:
    DMSPoint *              m_480;    // the two points, for kind 1
    DMSPoint *              m_484;
    DMSLine *               m_488;    // the segment, for kind 2
    int                     m_492;    // kind
};

#endif
