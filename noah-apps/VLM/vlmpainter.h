#ifndef VLMPAINTER_H
#define VLMPAINTER_H

#include <qpainter.h>

/* VLMPainter: the QPainter the draw module paints with (vendor unit
 * @0x609de0..0x609fac, vlmpainter.cpp). Rectangle and Ellipse take two
 * corner points, as the drawing code computes them, and normalise them
 * through a QRect. No data members (264 B = QPainter). */
class VLMPainter : public QPainter
{
public:
    VLMPainter(const QPaintDevice* pd);
    VLMPainter();

    void Rectangle(int x1, int y1, int x2, int y2);
    void Ellipse(int x1, int y1, int x2, int y2);
};

/* @0x609f70: sets gndcolor, the canvas background colour, and
 * gn_FocusColor (vlmdraw.cpp): black for an all-ones colour, else
 * white. Declared throw(): VLMCoordItem's constructor tail-calls it, which
 * gcc does from inside the constructor's cleanup region only for a
 * function that cannot throw. */
void setGndColor(unsigned int c) throw();

#endif /* VLMPAINTER_H */
