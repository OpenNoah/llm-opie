/* vlcqingdao.h: pouring (倾倒) from tilted containers, and the control buttons of the droppers,
 * burettes and separating funnels. Static functions. */
#ifndef VLCQINGDAO_H
#define VLCQINGDAO_H

#include "vlpainter.h"
#include <qpixmap.h>

class QingDao
{
public:
    static void deal();
    static void draw(VLPainter&);
    static void drawRq(int, VLPainter&);
};

class ControlButton
{
public:
    static void deal(QWidget*, QPixmap&);
};

#endif /* VLCQINGDAO_H */
