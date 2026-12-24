#ifndef DMSTHREEPOINTANGLE_H
#define DMSTHREEPOINTANGLE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmsline.h"
#include "dmspoint.h"
#include "dmstypes.h"
#include "dmshostcanvas.h"
#include <qcanvas.h>
#include <qlist.h>
#include <qstring.h>

class DMSRay;
class QCanvasEllipse;
class QCanvasItem;
class QDataStream;
class QPainter;

class DMSAngle : public QCanvasEllipse, public DMSBaseAttribute
{
public:
    DMSAngle(QCanvas *);
    virtual ~DMSAngle();
    virtual int getRTTI() { return rtti(); }
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void compute();
    virtual void ComputePoint() = 0;
    virtual int rtti() const { return 2064; }
    virtual void drawShape(QPainter &);
    virtual void draw(QPainter &);
    static int removeFormListOne(DMSBaseAttribute *);
    void setShowAngleText(bool);
    static int findLine(DMSPoint *, DMSPoint *);
    void setAangle();
    void setAngleStruct(tag_CDMSAngle *);
    void drawRightArcMark(QPainter &);
    void updateItem();
    void setAngleArcType(int);
    tag_CDMSAngle *getAngleStruct();

public:
    tag_CDMSAngle *         m_368;
    int                     m_372;    // radius of the arc
    double                  m_376;    // start of the arc, degrees
    double                  m_384;    // the angle, degrees
    bool                    m_392;    // the value is shown, see setShowAngleText()
    bool                    m_393;    // the angle can be computed
    int                     m_396;
};

class DMSBisectorAngle : public DMSAngle
{
public:
    DMSBisectorAngle(QCanvas *);
    virtual ~DMSBisectorAngle();
    virtual void setDmsRelHide(bool);
    virtual int rtti() const { return 2067; }
    virtual void ComputePoint();
    virtual void load(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void save(QDataStream &);
    void setBisectorNumber(int);
    // inline in the vendor's header, names ours
    void setPoint1(DMSPoint *point) { m_400 = point; point->AddToList(this); }
    void setPoint2(DMSPoint *point) { m_404 = point; point->AddToList(this); }
    void setPoint3(DMSPoint *point) { m_408 = point; point->AddToList(this); }

public:
    DMSPoint *              m_400;
    DMSPoint *              m_404;
    DMSPoint *              m_408;
    int                     m_412;
    QList<DMSPoint>         m_416;
    QList<DMSRay>           m_448;
    DMSLine *               m_480;
    DMSLine *               m_484;
};

class DMSLineConstAngle : public DMSAngle
{
public:
    DMSLineConstAngle(QCanvas *);
    virtual ~DMSLineConstAngle();
    virtual void setDmsRelHide(bool);
    virtual int rtti() const { return 2082; }
    virtual void load(QDataStream &);
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    void setConstAngle(QString);
    QString angleText() { return m_416; }
    void setAngleText(QString text) { m_416 = text; }      // inline in the vendor's header, name ours
    void setLine(DMSLine *line) { m_400 = line; line->AddToRel(this); }
    void setPoint(DMSPoint *point) { m_404 = point; point->AddToList(this); }

public:
    DMSLine *               m_400;
    DMSPoint *              m_404;
    DMSLine *               m_408;
    DMSPoint *              m_412;
    QString                 m_416;
    QString                 m_420;
    QString                 m_424;
    bool                    m_428;
};

class DMSThreePointAngle : public DMSAngle
{
public:
    DMSThreePointAngle(QCanvas *);
    virtual ~DMSThreePointAngle();
    virtual void setDmsRelHide(bool);
    virtual int rtti() const { return 2065; }
    virtual void ComputePoint();
    virtual void load(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    // inline in the vendor's header, names ours
    void setPoint1(DMSPoint *point) { m_400 = point; point->AddToList(this); }
    void setPoint2(DMSPoint *point) { m_404 = point; point->AddToList(this); }
    void setPoint3(DMSPoint *point) { m_408 = point; point->AddToList(this); }

public:
    DMSPoint *              m_400;
    DMSPoint *              m_404;
    DMSPoint *              m_408;
    DMSLine *               m_412;
    DMSLine *               m_416;
    bool                    m_420;
};

class DMSTwoPointConstAngle : public DMSAngle
{
public:
    DMSTwoPointConstAngle(QCanvas *);
    virtual ~DMSTwoPointConstAngle();
    virtual void setDmsRelHide(bool);
    virtual int rtti() const { return 2081; }
    virtual void load(QDataStream &);
    virtual void ComputePoint();
    virtual void loadBaseAttr(QDataStream &);
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    void setConstAngle(QString);
    void setAngleText(QString text) { m_420 = text; }      // inline in the vendor's header, name ours
    void setPoint1(DMSPoint *point) { m_400 = point; point->AddToList(this); }
    void setPoint2(DMSPoint *point) { m_404 = point; point->AddToList(this); }

public:
    DMSPoint *              m_400;
    DMSPoint *              m_404;
    DMSLine *               m_408;
    DMSLine *               m_412;
    DMSPoint *              m_416;
    QString                 m_420;
    QString                 m_424;
    QString                 m_428;
    bool                    m_432;
    int                     m_436;    // not seen in use
};

// The position of a point in the user's coordinates, for the sources of the angles.
#define toUser(p, point) { double x = (point)->m_368, y = (point)->m_376; p.x = ScreenXtoX(x); p.y = ScreenYtoY(y); }

#endif
