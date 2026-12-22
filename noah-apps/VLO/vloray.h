#ifndef VLORAY_H
#define VLORAY_H

/* VLORay: the 光线 (single ray) utensil (vendor TU 0x4D9FB0..
 * 0x4DB380). A light source: the segment m_point1..m_point2 of the
 * VLOIdealMirror base gives the ray's direction; the kernel ray starts
 * at m_point2 and is drawn from m_point1. Drawn as an arrow.
 *
 * Object layout (140 B; VLOIdealMirror ends at +136):
 *   +136 VLOKernelLightData* m_pLight */

#include "vloidealmirror.h"

class VLOKernelLightData;

class VLORay : public VLOIdealMirror
{
public:
    VLORay();
    ~VLORay();

    void deleteKernelObjects();
    static void drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2);
    void addKernelObjects();
    void redraw();
    void modifyKernelObjects();

    static int s_iNum;

    VLOKernelLightData* m_pLight;   /* +136 */
};

#endif /* VLORAY_H */
