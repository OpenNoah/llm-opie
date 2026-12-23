#ifndef DMSLINK_H
#define DMSLINK_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include <qcanvas.h>
#include <qstring.h>

class DMSPoint;
class QCanvasItem;
class QDataStream;

class DMSLink : public DMSBaseAttribute, public QCanvasLine
{
    Q_OBJECT
public:
    DMSLink(QCanvas *);
    virtual ~DMSLink();
    virtual int rtti() const { return 3104; }
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual int getRTTI() { return rtti(); }
    virtual void load(QDataStream &);
    virtual void ComputePoint();
    virtual bool getModified();
    virtual void save(QDataStream &);
    virtual void setModified(bool);
    virtual void loadBaseAttr(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void compute();
    void Relate(DMSBaseAttribute *, DMSBaseAttribute *, DMSBaseAttribute *, int, QString, QString);
    void ResetExp(QString, int);
    void setAngle(QString);
    void setExpx(QString);
    void setExpy(QString);

public:
    bool                    m_364;
    DMSBaseAttribute *      m_368;
    int                     m_372;    // not seen in use
    double                  m_376;
    double                  m_384;
    DMSBaseAttribute *      m_392;
    DMSPoint *              m_396;
    DMSPoint *              m_400;
    QString                 m_404;
    QString                 m_408;
    QString                 m_412;
    QString                 m_416;
    QString                 m_420;
    QString                 m_424;
    int                     m_428;    // not seen in use
};

#endif
