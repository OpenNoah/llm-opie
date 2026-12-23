/* vlceffect.cpp: the picture effects: pouring, dropping, bubbles, deposits, flames. */

#include "vlcdata.h"
#include "vlcqingdao.h"
#include "vlcbuble.h"
#include <qimage.h>
#include <qcolor.h>

/* Makes the pixels of colour c transparent. */
void vlcMakeImageTransparent(QImage& image, const QColor& c)
{
    int w = image.width();
    int h = image.height();
    int r = c.red();
    int g = c.green();
    int b = c.blue();
    image.setAlphaBuffer(true);
    image = image.convertDepth(32);
    for (int i = 0; i < h; i++) {
        uchar* p = image.scanLine(i);
        for (int j = 0; j < w; j++) {
            if (p[0] == b && p[1] == g && p[2] == r)
                p[3] = 0;
            p += 4;
        }
    }
}
