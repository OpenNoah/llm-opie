#ifndef VLPLIQUIDPIEZ_H
#define VLPLIQUIDPIEZ_H

/* VLPLiquidPiez: 液体压强计, a U-shaped pressure gauge with a probe on a tube
 * (vendor 0x4E5260..0x4E97B0). 84 bytes. The probe is the part that can be
 * moved by itself; it stays where it is when the gauge is moved. */

#include "vlpvessel.h"
#include <qfont.h>

class VLPLiquidPiez : public VLPUtensil
{
public:
    enum PROBE_DIRECTION { PD_SIDE = 0, PD_DOWN, PD_UP };   /* names ours */
    enum { PROBE_RADIUS = 5 };

    VLPLiquidPiez(int x, int y);
    virtual ~VLPLiquidPiez();

    virtual long hasSelectedPart() { return m_bSelected; }
    virtual long selectPart(int x, int y);
    virtual QRect selectedPartRect();
    virtual QRect tryToMoveSelectedPart(int dx, int dy);
    virtual void endMoveSelectedPart(int dx, int dy);
    virtual void someUtensilWillBeRemoved(VLPUtensil* u);
    virtual long tryToLinkSomeUtensil(VLPUtensil* u);
    virtual QRect baseRect();
    virtual long containsPoint(int x, int y);
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual void resetLinkPointer(long clear);
    virtual void readDataOK();
    virtual void positionChanged(int dx, int dy);

    void calOffset();
    void probeVessel();
    void drawProbe(QPainter& p);
    void calRect(const QPoint& base, const QPoint& probe);
    void drawPiezColumn(QPainter& p);
    void redraw();
    void vesselLiquidChanged(VLPVessel* v);
    void setProbeDirection(PROBE_DIRECTION direction);
    static void loadOriginImages();
    static void freeOriginImages();

    PROBE_DIRECTION getProbeDirection() const { return m_direction; }   /* name ours */

    static int     s_iNum;
    static QImage* s_pImgBase;

protected:
    /* Name ours. */
    QRect probeRect() const
    {
        return QRect(QPoint(m_pntProbe.x() - PROBE_RADIUS, m_pntProbe.y() - PROBE_RADIUS),
                     QPoint(m_pntProbe.x() + PROBE_RADIUS, m_pntProbe.y() + PROBE_RADIUS));
    }

    int             m_iOffset;      /* +48 between the columns, in pixels */
    QPoint          m_pntBase;      /* +52 the gauge in the picture */
    QPoint          m_pntProbe;     /* +60 the middle of the probe in the picture */
    long            m_bSelected;    /* +68 the probe is selected */
    VLPVessel*      m_pVessel;      /* +72 the probe is in its liquid */
    QFont           m_font;         /* +76 */
    PROBE_DIRECTION m_direction;    /* +80 */
};

#endif /* VLPLIQUIDPIEZ_H */
