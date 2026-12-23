#ifndef DMSPARABOLA_H
#define DMSPARABOLA_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsconicbase.h"
#include "dmstypes.h"
#include <qpointarray.h>
#include <qpoint.h>
#include <qstring.h>

class DMSLine;
class DMSPoint;
class QCanvas;
class QDataStream;
class QPainter;
class QTimerEvent;

class DMSParabola : public DMSConicBase
{
public:
    DMSParabola(QCanvas *);
    virtual ~DMSParabola();
    virtual bool isOnParabola(QPoint &) { return false; }
    virtual double getParabolaAngle() { return 0; }
    virtual double getParabolaP() { return 1; }
    virtual void draw(QPainter &);
    virtual void drawShape(QPainter &);
    virtual int rtti() const { return 1600; }
    virtual void compute();
    virtual void timerEvent(QTimerEvent *);
    virtual void load(QDataStream &);
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void AnimateFocus(int, int);
    virtual void ComputePoint() = 0;
    static QString FormExpression(double *);
    static QString FormExpression1(tag_CDMSCONIC);
    void computXXX();
    void drawParabola();
    void updateItem();
    void setParabolaStruct(tag_CDMSCONIC *);
    tag_CDMSPOINT getPoint(int);

public:
    QPointArray             m_360;
    QPointArray             m_368;
    tag_CDMSPOINT           m_376[4];   // from GetPointOnConic(): a Bezier curve, screen
    tag_CDMSPOINT           m_440[20];  // the points of the curve, screen
    bool                    m_760;      // there is something to draw
};

class DMSParabolaFocusLine : public DMSParabola
{
public:
    DMSParabolaFocusLine(QCanvas *);
    virtual ~DMSParabolaFocusLine();
    virtual int rtti() const { return 1602; }
    virtual bool isOnParabola(QPoint &);
    virtual void load(QDataStream &);
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual double getParabolaAngle();
    virtual double getParabolaP();
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);

public:
    DMSPoint *              m_764;
    DMSLine *               m_768;
    int                     m_772;
};

class DMSParabolaFocusOnLinePoint : public DMSParabola
{
public:
    DMSParabolaFocusOnLinePoint(QCanvas *);
    virtual ~DMSParabolaFocusOnLinePoint();
    virtual int rtti() const { return 1601; }
    virtual bool isOnParabola(QPoint &);
    virtual void load(QDataStream &);
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual double getParabolaAngle();
    virtual double getParabolaP();
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);

public:
    DMSPoint *              m_764;
    DMSPoint *              m_768;
    DMSPoint *              m_772;
};

#endif
