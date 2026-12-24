#ifndef DMSTANGRAM_H
#define DMSTANGRAM_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmshostcanvas.h"
#include <qlist.h>
#include <qobject.h>
#include <qpoint.h>

class QCanvas;
class QCanvasPolygon;
class QWidget;
class DMSRegion;

class DMSTangram : public QObject
{
    Q_OBJECT
public:
    DMSTangram(QCanvas *);
    virtual ~DMSTangram();

    static double defaultAng;    // 8 bytes

public slots:
    void RotateRegionSelf();
    void ReverseRotateRegionSelf();
    void MirrorRegionSelf();
    void DrawFish();
    void DrawRabbit();
    void DrawFox();
    void DrawBoat();
    void Clear();
    void Exit();
    void Close();

public:
    DMSRegion **            m_36;     // the chosen piece
    QPoint                  m_40;     // position of the silhouette
    QCanvas *               m_48;
    QCanvasPolygon *        m_52;
    QList<QWidget>          m_56;
};

#endif
