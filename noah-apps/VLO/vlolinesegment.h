#ifndef VLOLINESEGMENT_H
#define VLOLINESEGMENT_H

/* VLOLineSegment: the 普通线段 (plain line) utensil (vendor TU
 * 0x4D8DC0..0x4D9FB0). A drawing aid with no optics: the segment of
 * the VLOIdealMirror base, solid (实线) or dashed (虚线). Animation
 * buttons move objects along these.
 *
 * Object layout (140 B; VLOIdealMirror ends at +136):
 *   +136 int m_iRealXuLine   0 solid, 1 dashed */

#include "vloidealmirror.h"

class VLOLineSegment : public VLOIdealMirror
{
public:
    VLOLineSegment();
    ~VLOLineSegment();

    int  getRealXuLineFlag();
    void setRealXuLineFlag(int f);
    static void drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2);
    void redraw();
    void readDataFromStringList(QStringList& list, int& n);
    void saveDataToStringList(QStringList& list);
    void saveDataToImageList(QValueList<QImage>& list);
    void readDataFromImageList(QValueList<QImage>& list, int& n);

    static int s_iNum;

    int m_iRealXuLine;      /* +136 */
};

#endif /* VLOLINESEGMENT_H */
