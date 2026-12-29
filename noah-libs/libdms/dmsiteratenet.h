#ifndef DMSITERATENET_H
#define DMSITERATENET_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsnames.h"
#include "dmsbaseattribute.h"
#include "dmstypes.h"
#include "dmshostcanvas.h"
#include <qcanvas.h>
#include <qstring.h>

class DMSFunction;
class DMSIntervalStepGugan;
class DMSParameterPoint;
class QCanvasItem;
class QPushButton;

// Draws the iteration x = a * x * (1 - x).
class IterateNet : public DMSBaseAttribute, public QCanvasLine
{
    Q_OBJECT
public:
    IterateNet(QCanvas *);
    virtual ~IterateNet();
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual bool getModified() { compute(); return false; }
    virtual void compute();

private slots:
    void Exit();

public:
    int                     m_364;    // not seen in use
    double                  m_368;
    double                  m_376;
    QPushButton *           m_384;
    QCanvas *               m_388;
    DMSFunction *           m_392;
    DMSParameterPoint *     m_396;
    DMSIntervalStepGugan *  m_400;
    DMSIntervalStepGugan *  m_404;
    DMSIntervalStepGugan *  m_408;
    int                     m_412;    // not seen in use
    double                  m_416;
    double                  m_424[50];
    double                  m_824[50];
    bool                    m_1224;
    int                     m_1228;    // not seen in use
};

#endif
