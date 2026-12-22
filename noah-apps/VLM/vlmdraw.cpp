/* vlmdraw.cpp -- VLMDraw and the Draw_* functions (vendor unit
 * @0x5c2310..0x608d20; static initialiser @0x5f8798, after runOneTime).
 *
 * Written so far: the VLMDraw methods and the three functions that drive
 * a redraw (prepar_obj, drawStaticObj, drawDynamicObj). The Draw_*
 * functions and the measurement code follow; until then vlmpending.cpp
 * holds empty placeholders for the ones a new experiment calls.
 * Functions are in the vendor's order. */

#include "vlmdraw.h"
#include "vlmpainter.h"
#include "vlmkernel.h"
#include <qpixmap.h>
#include <stdlib.h>          /* getenv */


/* The unit's statics: the NK2 picture directory every NK2 unit gets
 * (0x6dea90, unused here), the painter the Draw_* functions use
 * (0x6dea94), the static and dynamic object pixmaps (0x6dea98, 0x6deaa0)
 * and the painter of the frame being run (0x6dea9c). Only the first has a
 * constructor. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";
static VLMPainter* s_painter;
static QPixmap* s_staticPixmap;
static VLMPainter* s_runPainter;
static QPixmap* s_dynamicPixmap;

/* The colour of the selection marks: black on a white background, else
 * white (setGndColor). */
unsigned int gn_FocusColor;

void VLMDraw::initRun()
{
}

/* Copies every pixel of src that is not fully transparent onto dst (both
 * 32-bit; over the common size). An NK2 helper, but defined here. */
void NK2Merge2Image(QImage* dst, QImage* src)
{
    if (!dst || !src) {
        qWarning("NK2Merge2Image: image is null");
        return;
    }
    if (dst->depth() != 32 || src->depth() != 32) {
        qWarning("Image depth is not 32");
        return;
    }
    int dw = dst->width();
    int sw = src->width();
    int w = sw < dw ? sw : dw;
    int dh = dst->height();
    int sh = src->height();
    int h = sh < dh ? sh : dh;
    uchar* d = dst->bits();
    uchar* s = src->bits();
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            int so = (y * sw + x) * 4;
            int dof = (y * dw + x) * 4;
            if (s[so + 3]) {
                d[dof] = s[so];
                d[dof + 1] = s[so + 1];
                d[dof + 2] = s[so + 2];
                d[dof + 3] = s[so + 3];
            }
        }
    }
}

QImage* VLMDraw::dynamicObjImg()
{
    m_dynamicImage = s_dynamicPixmap->convertToImage();
    m_dynamicImage.setAlphaBuffer(true);
    return &m_dynamicImage;
}

QImage* VLMDraw::staticObjImg()
{
    m_staticImage = s_staticPixmap->convertToImage();
    m_staticImage.setAlphaBuffer(true);
    return &m_staticImage;
}

/* The static objects with the dynamic ones over them. */
void VLMDraw::mergeImage()
{
    m_image = s_staticPixmap->convertToImage();
    m_image.setAlphaBuffer(true);
    NK2Merge2Image(&m_image, dynamicObjImg());
}

void VLMDraw::runStep(VLMPainter* p)
{
    movin(p);
}

/* Fresh 320x214 pixmaps for both object layers. (The vendor's code has the
 * allocation in both arms of each test, hence this shape.) */
void VLMDraw::initCanvas()
{
    if (s_staticPixmap) {
        delete s_staticPixmap;
        s_staticPixmap = 0;
        s_staticPixmap = new QPixmap(320, 214, -1, QPixmap::DefaultOptim);
    } else
        s_staticPixmap = new QPixmap(320, 214, -1, QPixmap::DefaultOptim);
    if (s_dynamicPixmap) {
        delete s_dynamicPixmap;
        s_dynamicPixmap = 0;
        s_dynamicPixmap = new QPixmap(320, 214, -1, QPixmap::DefaultOptim);
    } else
        s_dynamicPixmap = new QPixmap(320, 214, -1, QPixmap::DefaultOptim);
}

VLMDraw::VLMDraw()
{
    s_staticPixmap = 0;
    s_dynamicPixmap = 0;
    s_runPainter = 0;
    s_painter = new VLMPainter();
}

VLMDraw::~VLMDraw()
{
    if (s_staticPixmap) {
        delete s_staticPixmap;
        s_staticPixmap = 0;
    }
    if (s_dynamicPixmap) {
        delete s_dynamicPixmap;
        s_dynamicPixmap = 0;
    }
    if (s_painter) {
        delete s_painter;
        s_painter = 0;
    }
}

/* The static objects, back to front. */
void drawStaticObj()
{
    Draw_zhu_shi_s();
    Draw_ding_zi();
    Draw_hua_lun();
    Draw_Z();
    Draw_M();
    Draw_E();
    Draw_EA();
    Draw_BA();
    Draw_TB();
    Draw_CT();
}

/* The links, fixed points, measurements and labels, then the moving
 * objects (with their trails while running) and their vectors. */
void drawDynamicObj()
{
    Draw_TH(0);
    Draw_E_TH(0);
    Draw_SH(0);
    Draw_E_SH(0);
    Draw_GAN(0);
    Draw_E_GAN(0);
    Draw_gu_ding_dian();
    Draw_gdd_v(0);
    Draw_du_lianxian(0);
    Draw_du_liang(0);
    Draw_zhu_shi(0);
    if (start_key == 1)
        Draw_objs();
    else
        Draw_obj();
    Draw_obj_v(0);
}

/* One frame of the running experiment, drawn with the caller's painter. */
void VLMDraw::runOneTime(VLMPainter* p)
{
    s_runPainter = p;
    drawDynamicObj();
    s_runPainter = 0;
}

/* Brings the model up to date for drawing: the force-field flags from the
 * field names, the objects' positions and speeds, the rope lengths, the
 * measurements, program 0 and the variables; when not running, one kernel
 * step. Then draws both layers. */
void prepar_obj()
{
    int i;
    S_OBJ* s;

    if (ZZ_name[0] != "")
        FORCE_Z = 1;
    else
        FORCE_Z = 0;
    if (MMM_name[0] != "")
        F_NEWTON = 1;
    else
        F_NEWTON = 0;
    if (EE_name[0] != "")
        F_E = 1;
    else
        F_E = 0;
    if (EA_name[0] != "")
        F_EA = 1;
    else
        F_EA = 0;
    if (BA_name[0] != "")
        F_BA = 1;
    else
        F_BA = 0;
    if (TB_name[0] != "")
        TB_FUN = 1;
    else
        TB_FUN = 0;
    if (CT_name[0] != "")
        CT_FUN = 1;
    else
        CT_FUN = 0;
    if (TH_name[0] != "")
        F_TH = 1;
    else
        F_TH = 0;
    if (E_TH_name[0] != "")
        EACH_TH = 1;
    else
        EACH_TH = 0;
    if (SH_name[0] != "")
        F_SH = 1;
    else
        F_SH = 0;
    if (E_SH_name[0] != "")
        EACH_SH = 1;
    else
        EACH_SH = 0;
    if (GAN_name[0] != "")
        F_GAN = 1;
    else
        F_GAN = 0;
    if (E_GAN_name[0] != "")
        EACH_GAN = 1;
    else
        EACH_GAN = 0;

    for (i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        deal_mukuai_positoin(i, 0);
    }
    for (i = 0; i < 50; i++) {
        s = &s_obj[i];
        if (s->i0 == 0)
            break;
        s->d296 = s->d152 = s->d232;
        s->d304 = s->d160 = s->d240;
        s->d216 = s->d264;
        s->d168 = s->d248;
        s->d176 = s->d256;
        deal_mukuai_sudu(i, 0);
        s->d312 = s->d168;
        s->d320 = s->d176;
        s->d184 = 0;
        s->d192 = 0;
        s->d328 = 0;
        s->d336 = 0;
        s->i348 = (int)(CENTRX + s->d232 / ENLARGE + 0.5);
        s->i352 = (int)(CENTRY - s->d240 / ENLARGE + 0.5);
        s->i356 = (int)(s->d288 / ENLARGE + 0.5);
        if (s->i356 < 3)
            s->i356 = 3;
    }
    /* No bound: the list ends at the first unnamed rope. */
    for (i = 0; ; i++) {
        if (SH_name[i] == "")
            break;
        jisuan_sheng_ding_c(i, 0);
    }
    jisuan_du_liang();
    runcx(0);
    write_bl_back();
    if (start_key != 0) {
        drawStaticObj();
        return;
    }

    kernel();
    for (i = 0; i < 50; i++) {
        s = &s_obj[i];
        if (s->i0 == 0)
            break;
        s->d296 = s->d152 = s->d232;
        s->d304 = s->d160 = s->d240;
        s->d216 = s->d264;
        if (start_key == 1) {
            s->d184 = (s->d168 - s->d248) / S_movin;
            s->d192 = (s->d176 - s->d256) / S_movin;
        }
        s->d168 = s->d248;
        s->d176 = s->d256;
        deal_mukuai_sudu(i, 0);
        s->i348 = (int)(CENTRX + s->d232 / ENLARGE + 0.5);
        s->i352 = (int)(CENTRY - s->d240 / ENLARGE + 0.5);
    }
    jisuan_du_liang();
    runcx(0);
    write_bl_back();
    for (i = 0; i < 50; i++) {
        s = &s_obj[i];
        if (s->i0 == 0)
            break;
        s->i348 = (int)(CENTRX + s->d232 / ENLARGE + 0.5);
        s->i352 = (int)(CENTRY - s->d240 / ENLARGE + 0.5);
    }
    drawStaticObj();
    drawDynamicObj();
}

QImage* VLMDraw::preparDraw()
{
    initCanvas();
    prepar_obj();
    mergeImage();
    return &m_image;
}

void VLMDraw::drawFlash(VLMPainter* p)
{
    draw_flash(p);
}
