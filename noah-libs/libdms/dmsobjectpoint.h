#ifndef DMSOBJECTPOINT_H
#define DMSOBJECTPOINT_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsonpoint.h"
#include "dmstypes.h"
#include <qpointarray.h>
#include <qlist.h>
#include <qpoint.h>

class DMSBaseAttribute;
class DMSPoint;
class QCanvas;
class QDataStream;
class QPainter;

class DMSObjectPoint : public DMSONPoint
{
public:
    DMSObjectPoint(QCanvas *);
    virtual ~DMSObjectPoint();
    virtual int getRTTI() { return rtti(); }
    virtual int rtti() const { return 775; }
    virtual void ComputePoint();
    virtual void drawMovePoint(DMSPoint *, int);
    virtual void drawMoveCartoon();
    virtual void save(QDataStream &);
    virtual void draw(QPainter &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    void drawPoint();
    void drawMoveing(QPoint &);
    double calDistancePtoL(double &, tag_CDMSPOINT &, QPoint &, DMSPoint *, DMSPoint *);
    void calLineXY(double &, double &, DMSPoint *, DMSPoint *);
    // inline in the vendor's header, names ours
    void addPoint(DMSBaseAttribute *object) { m_540.append(object); object->AddToRel(this); }

public:
    QList<DMSBaseAttribute> m_540;
    int                     m_572;
    int                     m_576;
    int                     m_580;    // not seen in use
    double                  m_584;
    double                  m_592;
    QPointArray             m_600;
    int                     m_608;
    DMSPoint *              m_612;
};

#endif
