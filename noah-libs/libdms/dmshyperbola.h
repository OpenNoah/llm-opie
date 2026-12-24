#ifndef DMSHYPERBOLA_H
#define DMSHYPERBOLA_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsconicbase.h"
#include "dmspoint.h"
#include "dmstypes.h"
#include <qpointarray.h>
#include <qpoint.h>
#include <qstring.h>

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
    static QString FormExpression(double *);
    static QString FormExpression1(tag_CDMSCONIC);
    void drawHyperbola();
    void setHyperbolaStruct(tag_CDMSCONIC *);
    tag_CDMSPOINT getPoint(int);

public:
    QPointArray             m_360;
    QPointArray             m_368;
    QPointArray             m_376;
    QPointArray             m_384;
    QPointArray             m_392;
    bool                    m_400;      // there is something to draw
    tag_CDMSPOINT           m_408[16];  // from GetPointOnConic(): four Bezier curves, screen
    tag_CDMSPOINT           m_664[76];  // the points of the curve, screen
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
    int setLenght(QString);
    int setLenght(double);
    // inline in the vendor's header, names ours
    void setLenghtText(QString text) { m_1904 = text; }
    void setLenghtExpression(QString exp) { m_1900 = exp; }
    void setPoint1(DMSPoint *point) { m_1880 = point; point->AddToList(this); }
    void setPoint2(DMSPoint *point) { m_1884 = point; point->AddToList(this); }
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
    // inline in the vendor's header, names ours
    void setPoint1(DMSPoint *point) { m_1880 = point; point->AddToList(this); }
    void setPoint2(DMSPoint *point) { m_1884 = point; point->AddToList(this); }
    void setPoint3(DMSPoint *point) { m_1888 = point; point->AddToList(this); }

public:
    DMSPoint *              m_1880;
    DMSPoint *              m_1884;
    DMSPoint *              m_1888;
    int                     m_1892;    // not seen in use
};

#endif
