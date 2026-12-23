#ifndef DMSTRIANGLE_H
#define DMSTRIANGLE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmspolygon.h"
#include <qstring.h>

class DMSConstrainPoint;
class DMSPoint;
class QCanvas;
class QDataStream;
class QPainter;

class DMSTriangle : public DMSPolygon
{
public:
    DMSTriangle(QCanvas *);
    virtual ~DMSTriangle();
    virtual void ComputePoint();
    virtual void draw(QPainter &);
    virtual void compute();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void drawpolygon();
    virtual void setPolyName();
    virtual void SetFocus(bool);
    virtual int rtti() const;
    void setSecondPoint(DMSPoint *);
    void setCalPoint(DMSConstrainPoint *);
    void setArea();
    void setCircle();
    void getcoff();
    void setStartPoint(DMSPoint *);
    void updateItem();
    void settype(int);

public:
    DMSPoint *              m_444;
    DMSPoint *              m_448;
    DMSConstrainPoint *     m_452;
    QString                 m_456;
    QCanvasItem *           m_460;    // never set, the type is a guess
    QCanvasItem *           m_464;    // never set, the type is a guess
    QCanvasItem *           m_468;    // never set, the type is a guess
    int                     m_472;
    int                     m_476;    // not seen in use
    double                  m_480;
    double                  m_488;
    double                  m_496;
    double                  m_504;
    double                  m_512;
    int                     m_520;
    int                     m_524[5];    // not seen in use
    double                  m_544;
    double                  m_552;
};

#endif
