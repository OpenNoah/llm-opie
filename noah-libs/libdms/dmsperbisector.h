#ifndef DMSPERBISECTOR_H
#define DMSPERBISECTOR_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsline.h"
#include "dmspoint.h"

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
    // inline in the vendor's header, names ours
    void setPoint1(DMSPoint *point) { m_480 = point; point->AddToRel(this); }
    void setPoint2(DMSPoint *point) { m_484 = point; point->AddToRel(this); }
    void setSegment(DMSLine *line) { m_488 = line; line->AddToRel(this); }

public:
    DMSPoint *              m_480;    // the two points, for kind 1
    DMSPoint *              m_484;
    DMSLine *               m_488;    // the segment, for kind 2
    int                     m_492;    // kind
};

#endif
