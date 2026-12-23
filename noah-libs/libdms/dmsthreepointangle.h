#ifndef DMSTHREEPOINTANGLE_H
#define DMSTHREEPOINTANGLE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmstypes.h"
#include <qcanvas.h>
#include <qlist.h>
#include <qstring.h>

class DMSConstrainPoint;
class DMSLine;
class DMSPoint;
class DMSRay;
class DMSUnMovePoint;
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
    int removeFormListOne(DMSBaseAttribute *);
    void setShowAngleText(bool);
    int findLine(DMSPoint *, DMSPoint *);
    void setAangle();
    void setAngleStruct(tag_CDMSAngle *);
    void drawRightArcMark(QPainter &);
    void updateItem();
    void setAngleArcType(int);
    int getAngleStruct();

public:
    int                     m_368;
    float                   m_372;
    double                  m_376;
    double                  m_384;
    bool                    m_392;
    bool                    m_393;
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

public:
    int                     m_400;
    int                     m_404;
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

public:
    DMSUnMovePoint *        m_400;
    DMSPoint *              m_404;
    DMSConstrainPoint *     m_408;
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

#endif
