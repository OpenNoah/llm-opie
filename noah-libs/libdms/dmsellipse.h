#ifndef DMSELLIPSE_H
#define DMSELLIPSE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsconicbase.h"
#include "dmstypes.h"
#include <qpointarray.h>
#include <qpoint.h>
#include <qstring.h>

class DMSPoint;
class QCanvas;
class QDataStream;
class QPainter;
class QTimerEvent;

class DMSEllipse : public DMSConicBase
{
public:
    DMSEllipse(QCanvas *);
    virtual ~DMSEllipse();
    virtual bool isOnEllipse(QPoint &) { return false; }
    virtual double getEllipseAngle() { return 0; }
    virtual void draw(QPainter &);
    virtual void drawShape(QPainter &);
    virtual int rtti() const { return 1568; }
    virtual void compute();
    virtual void AnimateFocus(int, int);
    virtual void load(QDataStream &);
    virtual void timerEvent(QTimerEvent *);
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void ComputePoint() = 0;
    void computXXX();
    QString FormExpression1(tag_CDMSCONIC);
    QString FormExpression(double *);
    void drawEllipse();
    tag_CDMSPOINT getPoint(int);

public:
    QPointArray             m_360;
    QPointArray             m_368;
    QPointArray             m_376;
    QPointArray             m_384;
    QPointArray             m_392;
    bool                    m_400;
    int                     m_404;    // not seen in use
    double                  m_408;
    double                  m_416;
    double                  m_424;
    double                  m_432;
    double                  m_440;
    double                  m_448;
    double                  m_456;
    double                  m_464;
    double                  m_472;
    double                  m_480;
    double                  m_488;
    double                  m_496;
    double                  m_504;
    double                  m_512;
    double                  m_520;
    double                  m_528;
    double                  m_536;
    double                  m_544;
    double                  m_552;
    double                  m_560;
    double                  m_568;
    double                  m_576;
    double                  m_584;
    double                  m_592;
    double                  m_600;
    double                  m_608;
    double                  m_616;
    double                  m_624;
    double                  m_632;
    double                  m_640;
    double                  m_648;
    double                  m_656;
    int                     m_664[304];    // not seen in use
};

class DMSEllipseFocusLenght : public DMSEllipse
{
public:
    DMSEllipseFocusLenght(QCanvas *);
    virtual ~DMSEllipseFocusLenght();
    virtual int rtti() const { return 1569; }
    virtual void ComputePoint();
    virtual void load(QDataStream &);
    virtual bool isOnEllipse(QPoint &);
    virtual void save(QDataStream &);
    virtual double getEllipseAngle();
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    void setLenght(QString);
    int setLenght(double);

public:
    DMSPoint *              m_1880;
    DMSPoint *              m_1884;
    double                  m_1888;
    bool                    m_1896;
    QString                 m_1900;
    QString                 m_1904;
    QString                 m_1908;
    QString                 m_1912;
    bool                    m_1916;
};

class DMSEllipseThreePoint : public DMSEllipse
{
public:
    DMSEllipseThreePoint(QCanvas *);
    virtual ~DMSEllipseThreePoint();
    virtual int rtti() const { return 1570; }
    virtual bool isOnEllipse(QPoint &);
    virtual void load(QDataStream &);
    virtual void save(QDataStream &);
    virtual void ComputePoint();
    virtual double getEllipseAngle();
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);

public:
    DMSPoint *              m_1880;
    DMSPoint *              m_1884;
    DMSPoint *              m_1888;
    int                     m_1892;    // not seen in use
};

#endif
