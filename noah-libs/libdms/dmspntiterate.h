#ifndef DMSPNTITERATE_H
#define DMSPNTITERATE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmshostcanvas.h"
#include <qcanvas.h>
#include <qlist.h>
#include <qstring.h>

class DMSPoint;
class QCanvasItem;
class QDataStream;

class DMSPntIterate : public DMSBaseAttribute, public QCanvasLine
{
    Q_OBJECT
public:
    DMSPntIterate(QCanvas *);
    virtual ~DMSPntIterate();
    virtual int rtti() const { return 3217; }
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual int getRTTI() { return rtti(); }
    virtual void load(QDataStream &);
    virtual void compute();
    virtual void save(QDataStream &);
    void setExpressionX(QString);
    void setExpressionY(QString);
    void RelateToVar(QString, bool);

public:
    bool                    m_364;
    QList<DMSPoint>         m_368;
    QString                 m_400;
    QString                 m_404;
    DMSPoint *              m_408;    // the first point
    int                     m_412;
};

#endif
