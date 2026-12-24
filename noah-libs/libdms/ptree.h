#ifndef PTREE_H
#define PTREE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmstypes.h"
#include "dmshostcanvas.h"
#include <qarray.h>
#include <qcanvas.h>
#include <qpoint.h>

class PTree : public QCanvasPolygon
{
public:
    PTree(PTree *, QCanvas *);
    void reset(tag_CDMSPOINT, tag_CDMSPOINT);
    void offset(int, int);
    void UpdateByPointC(QPoint);
    void ShowChild();
    void FixMe(QPoint, QPoint);
    QPoint getTopPoint();
    void ShowMe();

    static int MAX;    // 4 bytes
    static int Colornum;    // 4 bytes
    static QCanvas *container;    // 4 bytes
    static double angle;    // 8 bytes
    static int count;    // 4 bytes

public:
    PTree *                 left;
    PTree *                 right;
    PTree *                 parent;
    int                     depth;
    QPointArray             points;
    int                     m_84[3];    // not seen in use
};

#endif
