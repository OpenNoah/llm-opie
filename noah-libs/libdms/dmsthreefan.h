#ifndef DMSTHREEFAN_H
#define DMSTHREEFAN_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsfan.h"
#include <qlist.h>

class DMSPoint;
class QCanvas;
class QDataStream;
class QPainter;

class DMSThreeFan : public DMSFan
{
public:
    DMSThreeFan(QCanvas *);
    virtual ~DMSThreeFan();
    virtual int rtti() const { return 1075; }
    virtual void setCircleName();
    virtual void ComputePoint();
    virtual void getHandlePoint(QList<DMSPoint> &);
    virtual int getCopy();
    virtual void save(QDataStream &);
    virtual void setXYRadius();
    virtual void drawShape(QPainter &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setXYArea();
    virtual void setXYCircle();
    void setFirstPoint(DMSPoint *);
    void setSecondPoint(DMSPoint *);
    void setThirdPoint(DMSPoint *);
    void setSecondPoint(double, double);
    void setThirdPoint(double, double);

public:
    DMSPoint *              m_464;
    DMSPoint *              m_468;
    DMSPoint *              m_472;
    int                     m_476;
    int                     m_480;
    int                     m_484;    // not seen in use
};

#endif
