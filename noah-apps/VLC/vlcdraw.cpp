/* vlcdraw.cpp: VLCDraw draws everything on the canvas. See vlcdraw.h. */

#include "vlcdraw.h"
#include "vlcdefs.h"
#include "vlcqingdao.h"
#include <qimage.h>

VLCDraw::VLCDraw()
{
}

VLCDraw::~VLCDraw()
{
}

/* The buttons beside a dropper (204), a burette (207, 208) and a separating funnel (211). */
QRect VLCDraw::getControlButtonRect(int rq, int no)
{
    QRect rect;
    int x = myrq[rq]->x;
    int y = myrq[rq]->y;
    int w1 = myrq_bitmap[rq]->width() / 2;
    int h1 = myrq_bitmap[rq]->height() / 2;
    int w = m_painter.TextWidth(QObject::tr("\xce\xfc\xc8\xa1")) + 2;   /* 吸取 */
    int h = m_painter.TextHeight() + 2;
    switch (myrq[rq]->w8) {
    case 204:
    case 211:
        rect.setRect(x + w1 + 4, y - h1 + no * (h + 2), w, h);
        break;
    case 207:
    case 208:
        rect.setRect(x + w1 + 4, y + h1 - h * 3 - 4 + no * (h + 2), w, h);
        break;
    }
    return rect;
}

void VLCDraw::redraw(QPixmap& pm)
{
    if (pm.isNull())
        return;
    m_painter.begin(&pm);
    m_painter.setFontSize(12);
    m_painter.setPenWidth(1);
    set_jiujd();
    draw_picobj();
    draw_fun_graph();
    draw_zhu_shi_s();
    draw_muk();
    draw_jiujd();
    draw_tiejt1();
    draw_dg();
    draw_wendj();
    draw_bolb();
    if (doing_key == 1 && mouse_down_key == 0)
        QingDao::draw(m_painter);
    draw_rq();
    draw_rq_zhu_shi_s();
    draw_tiejt2();
    draw_mybutton();
    m_painter.end();
}
