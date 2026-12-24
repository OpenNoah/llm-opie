#ifndef DMSVARIABLES_H
#define DMSVARIABLES_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmstypes.h"
#include "dmshostcanvas.h"
#include <qcanvas.h>
#include <qlist.h>
#include <qstring.h>
#include <vector>

class QCanvasItem;
class QCanvasText;
class QDataStream;

class DMSVariables : public QCanvasText, public DMSBaseAttribute
{
public:
    DMSVariables(QCanvas *);
    virtual ~DMSVariables();
    virtual int getRTTI() { return rtti(); }
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setXY(double, double);
    virtual void compute();
    virtual void ComputePoint();
    virtual int rtti() const;
    int CheckDeadCircle(QString);
    void GetDependList(QList<DMSVariables> &);
    void setChangeExpress(QString);
    void setvariableexp(QString);
    void execStat();
    void saveStatData(QDataStream &);
    void loadStatData(QDataStream &);
    void setvariablename(QString);
    double getvariablevalue();
    void setAngleLabel(int);
    void setvariablevalue(double);
    // inline in the vendor's header, name ours
    QString variableName() { return m_376; }
    void setKind(char kind) { m_417 = kind; }

public:
    QString                 m_376;
    int                     m_380;    // not seen in use
    double                  m_384;
    QString                 m_392;
    QString                 m_396;
    QString                 m_400;
    QString                 m_404;
    bool                    m_408;
    bool                    m_409;    // only written
    int                     m_412;
    bool                    m_416;
    char                    m_417;
    std::vector<tag_StatInfo> m_420;  // the values collected for the statistics
    bool                    m_432;
    bool                    m_433;    // only written
    int                     m_436;
};

#endif
