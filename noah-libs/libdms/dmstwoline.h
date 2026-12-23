#ifndef DMSTWOLINE_H
#define DMSTWOLINE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsline.h"

class DMSPoint;
class QCanvas;
class QDataStream;

class DMSTwoLine : public DMSLine
{
public:
    DMSTwoLine(QCanvas *);
    virtual ~DMSTwoLine();
    virtual void compute();
    virtual void save(QDataStream &);
    virtual bool AdjustExist();
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual int rtti() const;
    void setRelPoint(DMSPoint *);
    void setRelLine(DMSLine *);
    void setPointLine(DMSPoint *, DMSLine *);

public:
    bool                    m_478;
    bool                    m_479;    // only written
    DMSLine *               m_480;
    DMSPoint *              m_484;
};

#endif
