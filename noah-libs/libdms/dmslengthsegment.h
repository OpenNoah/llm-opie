#ifndef DMSLENGTHSEGMENT_H
#define DMSLENGTHSEGMENT_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsline.h"
#include <qstring.h>

class DMSPoint;
class QCanvas;
class QDataStream;
class QPainter;

class DMSLengthSegment : public DMSLine
{
public:
    DMSLengthSegment(QCanvas *);
    virtual ~DMSLengthSegment();
    virtual void setDmsRelHide(bool);
    virtual void load(QDataStream &);
    virtual void ComputePoint();
    virtual void loadBaseAttr(QDataStream &);
    virtual void draw(QPainter &);
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual int rtti() const;
    void setlength(QString);
    void setOnEndPoint(double, double);
    void setLengthStartPoint(DMSPoint *);
    // inline in the vendor's header, names ours
    void setLengthText(QString text) { m_488 = text; }
    void setLengthExpression(QString text) { m_492 = text; }

public:
    double                  m_480;
    QString                 m_488;
    QString                 m_492;
    QString                 m_496;
    QString                 m_500;
    double                  m_504;
    bool                    m_512;
    QString                 m_516;
};

#endif
