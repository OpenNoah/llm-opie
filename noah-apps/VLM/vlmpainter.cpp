/* vlmpainter.cpp -- VLMPainter and setGndColor (vendor unit
 * @0x609de0..0x609fac). */

#include "vlmpainter.h"

extern unsigned int gndcolor;      /* vlmkernel.cpp */
extern unsigned int gn_FocusColor; /* vlmdraw.cpp */

VLMPainter::VLMPainter(const QPaintDevice* pd)
    : QPainter(pd)
{
}

VLMPainter::VLMPainter()
{
}

void VLMPainter::Rectangle(int x1, int y1, int x2, int y2)
{
    drawRect(QRect(QPoint(x1, y1), QPoint(x2, y2)));
}

void VLMPainter::Ellipse(int x1, int y1, int x2, int y2)
{
    drawEllipse(QRect(QPoint(x1, y1), QPoint(x2, y2)));
}

void setGndColor(unsigned int c) throw()
{
    gndcolor = c;
    if (c == 0xffffffff)
        gn_FocusColor = 0;
    else
        gn_FocusColor = 0xffffff;
}
