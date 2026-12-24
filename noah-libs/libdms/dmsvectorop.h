#ifndef DMSVECTOROP_H
#define DMSVECTOROP_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsvector.h"
#include "dmshostcanvas.h"
#include <qpoint.h>
#include <qpopupmenu.h>
#include <qstring.h>

class DMSPoint;
class QCanvas;
class QCanvasLine;
class QDataStream;
class QPainter;
class QWidget;

class DMSVectorOP : public DMSVector
{
public:
    DMSVectorOP(QCanvas *);
    virtual ~DMSVectorOP();
    virtual void setDmsRelHide(bool);
    virtual void ComputePoint();
    virtual void draw(QPainter &);
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void SetFocus(bool);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual int rtti() const;
    void setVectors();
    QString FormExpession(QString, QString);
    void setSecondPoint(DMSPoint *);
    void setThirdPoint(DMSPoint *);
    void updateItem();
    void setFirstPoint(DMSPoint *);
    void drawvectors();
    void drawtvectorswithassist();
    void settype(int);

public:
    DMSPoint *              m_500;
    DMSPoint *              m_504;
    DMSPoint *              m_508;
    DMSPoint *              m_512;
    DMSVector *             m_516;
    DMSVector *             m_520;
    bool                    m_524;
    int                     m_528;
    bool                    m_532;
    QCanvasLine *           m_536;
    QCanvasLine *           m_540;
};

#endif
