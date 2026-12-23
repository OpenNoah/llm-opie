#ifndef DMSLINERATIO_H
#define DMSLINERATIO_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsvariables.h"

class DMSLine;
class DMSPoint;
class QCanvas;
class QDataStream;

class DMSLineRatio : public DMSVariables
{
public:
    DMSLineRatio(QCanvas *);
    virtual ~DMSLineRatio();
    virtual void ComputePoint();
    virtual void load(QDataStream &);
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual int rtti() const;
    void drawLineRatio();
    void setLine(DMSLine *);
    void setRootPoint(DMSPoint *);
    void setPointP1(DMSPoint *);
    void setPointP2(DMSPoint *);

    static int iRatioIndex;    // 4 bytes

public:
    DMSLine *               m_440;
    DMSPoint *              m_444;
    DMSPoint *              m_448;
    DMSPoint *              m_452;
    double                  m_456;
};

#endif
