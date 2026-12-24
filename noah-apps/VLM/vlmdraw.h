#ifndef VLMDRAW_H
#define VLMDRAW_H

#include <qimage.h>
#include <qstring.h>

class VLMPainter;

/* VLMDraw: renders the model for the canvas (vendor unit
 * @0x5c2310..0x608d20, vlmdraw.cpp, with the Draw_* free functions). The
 * static objects are drawn into one 320x214 pixmap, the moving ones into
 * another (both unit statics); the canvas paints m_image, the two merged.
 * 12 B, no base:
 *   +0 QImage m_image         static + dynamic (mergeImage)
 *   +4 QImage m_staticImage   (staticObjImg)
 *   +8 QImage m_dynamicImage  (dynamicObjImg) */
class VLMDraw
{
public:
    VLMDraw();
    ~VLMDraw();

    void    initRun();
    /* Nobody calls these five (empty) functions, nor runStep(), drawEqualForceFace(QPainter*),
     * redrawDynamic() and redrawAll() below; the names are ours. */
    void    unused1();
    void    unused2();
    void    unused3();
    void    unused4();
    void    unused5();
    QImage* dynamicObjImg();
    QImage* staticObjImg();
    void    mergeImage();
    int     runStep(VLMPainter*);
    int     runStep();
    void    initCanvas();
    void    drawElectricPowerLine(VLMPainter*);
    QImage  drawElectricPowerLine();
    QImage  drawEqualForceFace();
    void    drawEqualForceFace(QPainter*);
    void    runOneTime(VLMPainter*);
    QImage* redrawDynamic();
    QImage* redrawAll();
    QImage* preparDraw();
    void    drawFlash(VLMPainter*);

    QImage m_image;          /* +0 */
    QImage m_staticImage;    /* +4 */
    QImage m_dynamicImage;   /* +8 */
};

void NK2Merge2Image(QImage* dst, QImage* src);

/* The unit's free functions, in vendor order. Return types are settled as
 * each one is reconstructed (void until then). */
void makeTransparentImg(QImage*, double);
QImage DrawBall(int, int, int, int);
void xiaoshu_bit(double, int, char*);
int movin(VLMPainter*);
void Draw_obj_v(int);
void s_obj_TB_CT_position(int);
void Draw_objs();
void d_line(int, int, double, double, int, int);
void _z_line(int, int, int, int, double, int, int, int, int, int, int, int, int);
QString front_dot_end(int, QString&);
QImage DrawBoard(int, int);
QImage DrawBlock(double, double, double, int);
QImage DrawBevel(int, int, int);
void Draw_obj();
void Draw_dianlixian(VLMPainter*, int, int);
void Auto_Draw_dianlixian(VLMPainter*, int);
void Draw_deng_shi_mian(QImage*);
void Draw_CT();
void Draw_TB();
void Draw_E_GAN(int);
void Draw_GAN(int);
void Draw_E_SH(int);
void Draw_SH(int);
void Draw_E_TH(int);
void Draw_TH(int);
void Draw_BA();
void Draw_EA();
void Draw_E();
void Draw_M();
void Draw_Z();
void Draw_hua_lun();
void Draw_ding_zi();
void Draw_gdd_v(int);
void Draw_zhu_shi_s();
void drawStaticObj();
void Draw_du_lianxian(int);
void jisuan_du_liang();
double text_obj_bl(QString);
QString str_bl_to_str(QString);
void Draw_gu_ding_dian();
void Draw_zhu_shi(int);
void Draw_du_liang(int);
void drawDynamicObj();
void write_bl_back();
void prepar_obj();
void justing_draw();
void draw_flash(VLMPainter*);

#ifdef NOAH_HOST_RESIZE
extern int vlmSceneW, vlmSceneH;
#endif

#endif /* VLMDRAW_H */
