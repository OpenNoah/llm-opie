#ifndef DMSTANGENTCIRCLE_H
#define DMSTANGENTCIRCLE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmscircle.h"

class DMSPoint;
class QCanvas;
class QDataStream;

class DMSTangentCircle : public DMSCircle
{
public:
    DMSTangentCircle(QCanvas *);
    virtual ~DMSTangentCircle();
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setDmsRelHide(bool);
    virtual int rtti() const;
    void setDmsNameStrs();
    void setDmsNameString();
    void setRelPoint(DMSPoint *);
    void setRelCircle(DMSCircle *);
    void setCircleType(char);
    int getCircleType();
    void drawtangentcircle();

public:
    bool                    m_445;    // only written
    bool                    m_446;    // only written
    DMSCircle *             m_448;
    DMSCircle *             m_452;
    DMSPoint *              m_456;
    int                     m_460;
    char                    m_464;
    int                     m_468;    // not seen in use
};

#endif
