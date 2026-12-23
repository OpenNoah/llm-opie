#ifndef DMSONPOINT_H
#define DMSONPOINT_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmspoint.h"
#include "dmstypes.h"
#include <qpoint.h>

class DMSLine;
class QCanvas;
class QCanvasItem;
class QDataStream;
class QPointArray;

class DMSONPoint : public DMSPoint
{
public:
    DMSONPoint(QCanvas *);
    virtual ~DMSONPoint();
    virtual void drawMovePoint(DMSPoint *, int);
    virtual int getRTTI() { return rtti(); }
    virtual void load(QDataStream &);
    virtual void drawMoveCartoon();
    virtual void ComputePoint();
    virtual void SetFocus(bool);
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual bool isMoveCycleChange();
    virtual int rtti() const;
    void drawonpoint(double, double, QCanvasItem *);
    void drawMoveing(QPoint &);
    unsigned int getArrayIndex(QPointArray &, double, double);
    double getObjectMaxLenght();
    void calLineXY(double &, double &, DMSLine *);
    int getArrayIndex(tag_CDMSPOINT *, int, double, double);

public:
    double                  m_488;
    bool                    m_496;
    bool                    m_497;
    QCanvasItem *           m_500;    // the object the point is on
    bool                    m_504;    // only written
    int                     m_508;    // not seen in use
    double                  m_512;
    int                     m_520;
    int                     m_524;
    int                     m_528;
    int                     m_532;    // not seen in use
    int                     m_536;
};

#endif
