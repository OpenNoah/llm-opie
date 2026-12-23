#ifndef DMSAXESANDGRIDITEM_H
#define DMSAXESANDGRIDITEM_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <qcanvas.h>
#include <qpixmap.h>

class QDataStream;
class QPainter;

class DMSAxesAndGridItem : public QCanvasRectangle
{
public:
    DMSAxesAndGridItem(QCanvas *);
    virtual ~DMSAxesAndGridItem();
    virtual int rtti() const { return 512; }
    virtual void drawShape(QPainter &);
    void ZoomAxesAccRatio(double);
    void Zoomin();
    void Zoomout();
    void DrawAxesAndGrid(long, long, unsigned long, unsigned long, bool, bool, bool);
    void drawAxes(long, long, unsigned long, unsigned long, bool);
    void drawCoordinates(long, long, unsigned long, unsigned long, bool);
    void drawCircles(long, long, unsigned long, unsigned long);
    void drawLines(long, long);
    void drawGrid(long, long, unsigned long, unsigned long, bool);
    void Update();
    void save(QDataStream &);
    void load(QDataStream &);
    int getXUnit();
    void setXUnit(int);
    void initAxes();
    void getPara(double *, double *, int *, double *);

public:
    QPixmap                 m_60;
    int                     m_76;
    int                     m_80;
    int                     m_84;    // not seen in use
    double                  m_88;
    double                  m_96;
    double                  m_104;
    double                  m_112;
    double                  m_120;
    int                     m_128;
    int                     m_132;    // not seen in use
    double                  m_136;
    int                     m_144;
    int                     m_148;
    double                  m_152;
    int                     m_160;
    int                     m_164;
    bool                    m_168;
    bool                    m_169;
    bool                    m_170;
    bool                    m_171;
    int                     m_172;    // not seen in use
};

#endif
