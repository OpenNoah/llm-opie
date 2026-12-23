#ifndef DMSFUNCTIONCONIC_H
#define DMSFUNCTIONCONIC_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsconicbase.h"
#include "dmstypes.h"
#include <qpointarray.h>
#include <qpoint.h>
#include <qstring.h>

class DMSPoint;
class QCanvas;
class QDataStream;
class QPainter;
class QTimerEvent;

class DMSFunctionConic : public DMSConicBase
{
    Q_OBJECT
public:
    DMSFunctionConic(QCanvas *);
    virtual ~DMSFunctionConic();
    virtual void draw(QPainter &);
    virtual int rtti() const { return 1616; }
    virtual void ComputePoint();
    virtual void load(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void AnimateFocus(int, int);
    virtual void timerEvent(QTimerEvent *);
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void setDmsRelHide(bool);
    void functionSymmetry(int);
    void setFunctionConicStr(QString);
    void functionMove(Vector);
    QString FormExpression1(tag_CDMSCONIC);
    QString FormExpression(tag_CDMSCONIC);
    void drawFunctionConic();
    bool isOnFunctionConic(QPoint &);
    tag_CDMSPOINT getPoint(int);

public:
    DMSPoint *              m_360;
    QPointArray             m_364;
    QPointArray             m_372;
    QPointArray             m_380;
    QPointArray             m_388;
    QPointArray             m_396;
    tag_CDMSPOINT           m_408[16];
    tag_CDMSPOINT           m_664[76];
    DMSPoint *              m_1880;
    DMSPoint *              m_1884;
    DMSPoint *              m_1888;
    QString                 m_1892;
    bool                    m_1896;
    int                     m_1900;    // not seen in use
};

#endif
