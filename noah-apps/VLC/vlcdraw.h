/* vlcdraw.h: VLCDraw draws everything on the canvas. It is a member of VLCCanvasView (304 B). */
#ifndef VLCDRAW_H
#define VLCDRAW_H

#include "vlpainter.h"
#include "vlcdata.h"
#include <qobject.h>
#include <qpixmap.h>
#include <qrect.h>

class VLCDraw : public QObject
{
public:
    VLCDraw();
    ~VLCDraw();

    void redraw(QPixmap&);
    void draw_rq();
    void draw_dg();
    void draw_dg_byNo(int, VLPainter*);
    void draw_tiejt1();
    void draw_tiejt2();
    void draw_tiejt2_byNo(int, VLPainter*);
    void draw_jiujd();
    void set_jiujd();
    void draw_muk();
    void draw_picobj();
    void draw_bolb();
    void draw_wendj();
    void draw_mybutton();
    void draw_fun_graph();
    void draw_zhu_shi_s();
    void draw_rq_zhu_shi_s();
    void drawZhuShi(ZHU_SHI_S&, bool, int, int);
    void reloadTieJ1Bitmap(int);
    void touMingToDesktop(int);
    void draw_rq_gaizi1(int);
    void draw_rq_gaizi2(int);
    void draw_rq_normal(int);
    void draw_rq_kongzhi(int);
    void draw_rq_qingdao(int);
    void draw_rq_qingdao_blg(VLPainter&, int);
    void draw_rq_qingdao_yigu(VLPainter&, int, int, int, int, double);
    void draw_rq_end(int);
    void draw_myrq_yemian(VLPainter&, int);
    void draw_myrq_qiti(VLPainter&, int);
    void draw_myrq_yeti(VLPainter&, int);
    void draw_myrq_guti(int);
    void draw_rq_buble(VLPainter&, int);
    void draw_rq_deposit(VLPainter&, int);
    QRect   getControlButtonRect(int, int);
    QString str_bl_to_str(const QString&);

private:
    VLPainter m_painter;   /* +40 */
};

#endif /* VLCDRAW_H */
