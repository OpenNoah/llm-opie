#ifndef DMSCONSTRADIUSCIRCLE_H
#define DMSCONSTRADIUSCIRCLE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmscircle.h"
#include <qstring.h>

class QCanvas;
class QDataStream;

class DMSConstRadiusCircle : public DMSCircle
{
public:
    DMSConstRadiusCircle(QCanvas *);
    virtual ~DMSConstRadiusCircle();
    virtual int rtti() const { return 1088; }
    virtual void load(QDataStream &);
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setXYRadius();
    virtual void setCircleName();
    void setRadius(QString);
    // inline in the vendor's header, names ours
    void setRadiusText(QString text) { m_452 = text; }
    void setRadiusExpression(QString exp) { m_448 = exp; }

public:
    QString                 m_448;
    QString                 m_452;
    QString                 m_456;
    QString                 m_460;
    bool                    m_464;
    int                     m_468;    // not seen in use
};

#endif
