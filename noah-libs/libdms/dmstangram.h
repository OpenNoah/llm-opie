#ifndef DMSTANGRAM_H
#define DMSTANGRAM_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <qlist.h>
#include <qobject.h>

class QCanvas;
class QCanvasPolygon;
class QWidget;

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
    int                     m_36;
    int                     m_40;
    int                     m_44;
    QCanvas *               m_48;
    QCanvasPolygon *        m_52;
    QList<QWidget>          m_56;
};

#endif
