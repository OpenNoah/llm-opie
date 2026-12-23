#ifndef DMSCIRCLEGUGAN_H
#define DMSCIRCLEGUGAN_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsline.h"
#include "dmsthreepointangle.h"
#include <qpoint.h>
#include <qstring.h>

class DMSConstrainPoint;
class DMSPoint;
class DMSUnMovePoint;
class DMSVariables;
class QCanvas;
class QDataStream;
class QPainter;

class DMSCircleGugan : public DMSThreePointAngle
{
public:
    DMSCircleGugan(QCanvas *);
    virtual ~DMSCircleGugan();
    virtual int rtti() const { return 1395; }
    virtual void ComputePoint();
    virtual void load(QDataStream &);
    virtual void setDmsRelHide(bool);
    virtual void draw(QPainter &);
    virtual void drawShape(QPainter &);
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    void setAnglePoints(QCanvas *, DMSPoint *);
    void setAngle(double);

public:
    double                  m_424;
    double                  m_432;
    double                  m_440;
    double                  m_448;
    DMSVariables *          m_456;
    int                     m_460;    // not seen in use
    double                  m_464;
    QString                 m_472;
    int                     m_476;
    int                     m_480;
    int                     m_484;    // not seen in use
    double                  m_488;
    double                  m_496;
    double                  m_504;
    int                     m_512;    // not seen in use
    DMSUnMovePoint *        m_516;
    DMSConstrainPoint *     m_520;
    int                     m_524;    // not seen in use
};

class DMSIntervalStepGugan : public DMSLine
{
public:
    DMSIntervalStepGugan(QCanvas *);
    virtual ~DMSIntervalStepGugan();
    virtual void setDmsRelHide(bool);
    virtual void load(QDataStream &);
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual int rtti() const;
    void setGugan(QPoint, double, double, double);
    void setGuganText();
    void setIntervalMinX(double);
    void setIntervalMaxX(double);
    void setIntervalStep(double);
    void setLength(double);

public:
    DMSConstrainPoint *     m_480;
    DMSVariables *          m_484;
    int                     m_488;
    int                     m_492;    // not seen in use
    double                  m_496;
    double                  m_504;
    double                  m_512;
    double                  m_520;
    double                  m_528;
    int                     m_536;
    int                     m_540;    // not seen in use
    double                  m_544;
    double                  m_552;
    double                  m_560;
    double                  m_568;
    double                  m_576;
    double                  m_584;
};

#endif
