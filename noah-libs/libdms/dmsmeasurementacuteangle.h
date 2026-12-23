#ifndef DMSMEASUREMENTACUTEANGLE_H
#define DMSMEASUREMENTACUTEANGLE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsthreepointangle.h"
#include <qstring.h>

class DMSVariables;
class QCanvas;
class QDataStream;
class QPainter;

class DMSMeasureMentAcuteAngle : public DMSThreePointAngle
{
public:
    DMSMeasureMentAcuteAngle(QCanvas *);
    virtual ~DMSMeasureMentAcuteAngle();
    virtual int rtti() const { return 2112; }
    virtual void ComputePoint();
    virtual void draw(QPainter &);
    virtual void drawShape(QPainter &);
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setDmsRelHide(bool);

public:
    DMSVariables *          m_424;
    int                     m_428;    // not seen in use
    double                  m_432;
    QString                 m_440;
    int                     m_444;
    bool                    m_448;
    int                     m_452;    // not seen in use
};

class DMSMeasureMentAngle : public DMSThreePointAngle
{
public:
    DMSMeasureMentAngle(QCanvas *);
    virtual ~DMSMeasureMentAngle();
    virtual int rtti() const { return 2096; }
    virtual void ComputePoint();
    virtual void draw(QPainter &);
    virtual void drawShape(QPainter &);
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setDmsRelHide(bool);

public:
    DMSVariables *          m_424;
    int                     m_428;    // not seen in use
    double                  m_432;
    QString                 m_440;
    int                     m_444;
    bool                    m_448;
    int                     m_452;    // not seen in use
};

#endif
