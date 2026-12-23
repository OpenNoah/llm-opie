#ifndef DMSFIVECONIC_H
#define DMSFIVECONIC_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsconicbase.h"
#include "dmstypes.h"
#include <qpointarray.h>
#include <qlist.h>
#include <qpoint.h>
#include <qstring.h>

class DMSPoint;
class QCanvas;
class QDataStream;
class QPainter;
class QTimerEvent;

class DMSFiveConic : public DMSConicBase
{
    Q_OBJECT
public:
    DMSFiveConic(QCanvas *);
    virtual ~DMSFiveConic();
    virtual void draw(QPainter &);
    virtual int rtti() const { return 1552; }
    virtual void ComputePoint();
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void AnimateFocus(int, int);
    virtual void save(QDataStream &);
    virtual void timerEvent(QTimerEvent *);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setDmsRelHide(bool);
    QString FormExpression1(tag_CDMSCONIC);
    QString FormExpression(tag_CDMSCONIC);
    void addPoint(DMSPoint *);
    void drawFiveConic();
    bool isOnFiveConic(QPoint &);
    tag_CDMSPOINT getPoint(int);

public:
    QList<DMSPoint>         m_360;      // the five points
    QPointArray             m_392;
    QPointArray             m_400;
    QPointArray             m_408;
    QPointArray             m_416;
    QPointArray             m_424;
    tag_CDMSPOINT           m_432[16];  // from GetPointOnConic(), screen
    tag_CDMSPOINT           m_688[76];  // the points of the curve, screen
    DMSPoint *              m_1904;     // the foci
    DMSPoint *              m_1908;
    DMSPoint *              m_1912;     // never placed
    bool                    m_1916;     // there is something to draw
};

#endif
