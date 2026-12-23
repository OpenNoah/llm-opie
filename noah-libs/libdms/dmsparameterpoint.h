#ifndef DMSPARAMETERPOINT_H
#define DMSPARAMETERPOINT_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmspoint.h"
#include <qstring.h>

class DMSText;
class QCanvas;
class QDataStream;
class QPainter;

class DMSParameterPoint : public DMSPoint
{
    Q_OBJECT
public:
    DMSParameterPoint(QCanvas *);
    virtual ~DMSParameterPoint();
    virtual void ComputePoint();
    virtual void load(QDataStream &);
    virtual void draw(QPainter &);
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setDmsRelHide(bool);
    virtual int rtti() const;

public slots:
    void setisconstx(int value) { m_532 = value == 2; }
    void setisconsty(int value) { m_533 = value == 2; }
    void setParameterX(QString);
    void setParameterY(QString);
    void setChangeExpressX(QString);
    void setChangeExpressY(QString);
    DMSText *getTextx() { return m_524; }
    DMSText *getTexty() { return m_528; }
    bool getExpShow();
    void setExpShow(bool);

public:
    QString                 m_488;
    QString                 m_492;
    QString                 m_496;
    QString                 m_500;
    QString                 m_504;
    QString                 m_508;
    QString                 m_512;
    QString                 m_516;
    bool                    m_520;
    bool                    m_521;
    DMSText *               m_524;
    DMSText *               m_528;
    bool                    m_532;
    bool                    m_533;
};

#endif
