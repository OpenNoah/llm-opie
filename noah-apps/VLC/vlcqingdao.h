/* vlcqingdao.h: pouring (倾倒) from tilted containers and dripping from funnels, and the control buttons of
 * the droppers, burettes and separating funnels. Static functions. */
#ifndef VLCQINGDAO_H
#define VLCQINGDAO_H

#include "vlpainter.h"
#include <qimage.h>
#include <qpixmap.h>
#include <qwidget.h>

/* What falls out of container no goes from (dot_x, dot_y) into container dot_i, dot_d from its top. */
class QingDao
{
public:
    static void deal();
    static void draw(VLPainter& p);
    static void drawRq(int no, VLPainter& p);
    static void drawLouDian(int no, VLPainter& p, int y);
    static void dealDao();
    static void dealLou();
    static void dealBlb();
    static void setDotXY(int no);
    static void getDot1(int no, bool blb);
    static void getDot2(int no);
    static void findDotObject(int no, int x, int y, int& i, int& d, bool all);
    static void getYetiHeightY(int no, int i, int x, double& h, int& y);

    static int dot_x;
    static int dot_y;
    static int dot_d;
    static int dot_i;
};

class ControlButton
{
public:
    static void deal(QWidget* widget, QPixmap& canvas);
    static void dealFen();
    static void dealJian();
    static void dealSuan();
    static void dealJiao();
    static void doXiQu();
    static void doDianDi();
    static int  findXiQuObject();
    static void findDianDiObject();
    static void drawDianDi();
    static void drawDot(int x, int y, int color);

    static QWidget* s_pWidget;
    static QPixmap* s_pCanvas;
    static QImage   s_imgCanvasBak;
    static int      dot_x;
    static int      dot_y;
    static int      dot_d;
    static int      yeti_y;
    static int      dot_i;
    static double   moveMol;
};

#endif /* VLCQINGDAO_H */
