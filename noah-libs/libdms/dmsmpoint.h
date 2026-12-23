#ifndef DMSMPOINT_H
#define DMSMPOINT_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmspoint.h"
#include <qstring.h>

class QCanvas;
class QDataStream;

class DMSMPoint : public DMSPoint
{
public:
    DMSMPoint(QCanvas *);
    virtual ~DMSMPoint();
    virtual void ComputePoint();
    virtual void load(QDataStream &);
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual int rtti() const;
    void setratio(QString);
    void setStartPoint(DMSPoint *);
    void setEndPoint(DMSPoint *);

public:
    double                  m_488;
    DMSPoint *              m_496;
    DMSPoint *              m_500;
    QString                 m_504;
    QString                 m_508;
    QString                 m_512;
    bool                    m_516;
};

#endif
