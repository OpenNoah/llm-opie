#ifndef DMSHYPERBOLA_H
#define DMSHYPERBOLA_H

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

class DMSHyperbola : public DMSConicBase
{
public:
    DMSHyperbola(QCanvas *);
    virtual ~DMSHyperbola();
    virtual int isOnHyperbola(QPoint &) { return 0; }
    virtual double getHyperbolaAngle() { return 0; }
    virtual void draw(QPainter &);
    virtual void drawShape(QPainter &);
    virtual int rtti() const { return 1584; }
    virtual void compute();
    virtual void AnimateFocus(int, int);
    virtual void timerEvent(QTimerEvent *);
    virtual void load(QDataStream &);
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void ComputePoint() = 0;
    void computXXX();
    QString FormExpression(double *);
    QString FormExpression1(tag_CDMSCONIC);
    void drawHyperbola();
    void setHyperbolaStruct(tag_CDMSCONIC *);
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

class DMSHyperbolaFocusLenght : public DMSHyperbola
{
public:
    DMSHyperbolaFocusLenght(QCanvas *);
    virtual ~DMSHyperbolaFocusLenght();
    virtual int rtti() const { return 1586; }
    virtual void ComputePoint();
    virtual void load(QDataStream &);
    virtual int isOnHyperbola(QPoint &);
    virtual void save(QDataStream &);
    virtual double getHyperbolaAngle();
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

class DMSHyperbolaFocusOnPoint : public DMSHyperbola
{
public:
    DMSHyperbolaFocusOnPoint(QCanvas *);
    virtual ~DMSHyperbolaFocusOnPoint();
    virtual int rtti() const { return 1585; }
    virtual int isOnHyperbola(QPoint &);
    virtual void load(QDataStream &);
    virtual void save(QDataStream &);
    virtual void ComputePoint();
    virtual double getHyperbolaAngle();
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);

public:
    DMSPoint *              m_1880;
    DMSPoint *              m_1884;
    DMSPoint *              m_1888;
    int                     m_1892;    // not seen in use
};

#endif
