#ifndef DMSGROUP_H
#define DMSGROUP_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsnames.h"
#include "dmsbaseattribute.h"
#include "dmstypes.h"
#include "dmshostcanvas.h"
#include <qcanvas.h>
#include <qlist.h>
#include <qstring.h>

class DMSImageData;
class DMSLine;
class DMSLink;
class DMSPoint;
class QCanvasItem;
class QDataStream;

class DMSGroup : public DMSBaseAttribute, public QCanvasLine
{
    Q_OBJECT
public:
    DMSGroup(QCanvas *);
    virtual ~DMSGroup();
    virtual int rtti() const { return 3105; }
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual int getRTTI() { return rtti(); }
    virtual void load(QDataStream &);
    virtual void save(QDataStream &);
    virtual void compute();
    virtual void setModified(bool);
    virtual bool getModified();
    DMSImageData *getFirstImage();
    void FindRelationShip(int);
    DMSLink *SearchLink(DMSPoint *, DMSPoint *, int);
    int IsFree(DMSPoint *);
    DMSLine *SearchLine(DMSPoint *, DMSPoint *);
    DMSImageData *MakeImage(DMSImageData *, int);
    DMSPoint *LocatePoint(int);
    void GetData();
    QString SetMapString();
    int getMap(int);
    void Swap(int, int);
    void ClearMap();
    void ChangeMap(int);
    int AddToGroup(DMSBaseAttribute *);
    void SetMap();
    int LocatePoint(int, double);

    static int IterateTimes;    // 4 bytes

public slots:
    void Update();
    void Iterate(int);
    void IterateIncrease();
    void IterateDecrease();

signals:
    void Iterated(int);

public:
    QList<SearchValue>      m_364;
    QList<SearchValue>      m_396;
    QList<DMSImageData>     m_428;
    QList<DMSPoint>         m_460;
    QList<int>              m_492;
    QList<int>              m_524;
    QList<int>              m_556;
    QList<QString>          m_588;
    QString                 m_620;
    int depth() { return m_624; }   // inline in the vendor's header, name ours
    QList<DMSPoint> &points() { return m_460; }

    int                     m_624;
    int                     m_628;    // not seen in use
};

#endif
