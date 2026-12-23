#ifndef DMSTRIANGLEWITHCENTER_H
#define DMSTRIANGLEWITHCENTER_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmspolygon.h"
#include <qcanvas.h>
#include <qlist.h>
#include <qpixmap.h>

class DMSBaseAttribute;
class DMSCircle;
class DMSLine;
class DMSPoint;
class QCanvasItem;
class QDataStream;
class QObject;
class QPainter;
class QScrollView;

class DMSTriangleWithCenter : public DMSPolygon
{
public:
    DMSTriangleWithCenter(QCanvas *);
    virtual ~DMSTriangleWithCenter();
    virtual void ComputePoint();
    virtual void drawpolygon();
    virtual void draw(QPainter &);
    virtual void compute();
    virtual void load(QDataStream &);
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setDmsRelHide(bool);
    virtual void setPolyName();
    virtual void SetFocus(bool);
    virtual int rtti() const;
    void setOuterCircle();
    void setCircumcenter();
    void setCenter();
    void setInnerCircle();
    void setInnerCenter();
    void setCalPoint(DMSPoint *);
    void setStartPoint(DMSPoint *);
    void setOrthocenter();
    void setSecondPoint(int, int);
    void setArea();
    void setCircle();
    void setSecondPoint(DMSPoint *);
    void settype(int);

public:
    DMSPoint *              m_444;
    DMSPoint *              m_448;
    DMSPoint *              m_452;
    DMSPoint *              m_456;
    DMSPoint *              m_460;
    DMSPoint *              m_464;
    DMSPoint *              m_468;
    DMSCircle *             m_472;
    DMSCircle *             m_476;
    DMSLine *               m_480;
    DMSLine *               m_484;
    DMSLine *               m_488;
    int                     m_492;
    QCanvasItem *           m_496;
    QCanvasItem *           m_500;
    double                  m_504;
    double                  m_512;
};

#endif
