/* vlmcanvasview.cpp -- VLMCanvasView, the editing and simulation canvas
 * (vendor unit @0x580254..0x5be1c4; static initialiser @0x5a5cf4). See
 * vlmcanvasview.h for the layout.
 *
 * Written so far: set-up and drawing (the constructor, initUI, newProject,
 * initGlobalVar, initLianData, prepareObjects, paintEvent, redrawAll),
 * the simulation (play, stop, procTiming), and the accessors that forward
 * to VLMCoordItem. Editing (drawMovingObject, create*, deleteObject,
 * procObjectAttribute) is pending. Functions are in the vendor's order. */

#include "vlmcanvasview.h"
#include "vlmcoorditem.h"
#include "vlmpainter.h"
#include "vlmkernel.h"
#include "vlmrealtimedata.h"
#include "vlmprogramwnd.h"
#include "vlmrealtimesetup.h"
#include "nk2messagebox.h"
#include "nk2waitdialog.h"
#include <qapplication.h>
#include <qpopupmenu.h>
#include <math.h>
#include <qtimer.h>
#include <qfont.h>
#include <qpainter.h>
#include <stdlib.h>          /* getenv */

/* The unit's statics, in construction order: the NK2 picture directory
 * every NK2 unit gets (unused here), the canvas messages, and the object
 * pictures. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/"; /* 0x6de9c0 */
/* "实验室中的这种器件已经用完了!" */
static QString s_msgNoMoreObjects("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xd5\xe2\xd6\xd6\xc6\xf7\xbc\xfe\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb!"); /* 0x6de9c4 */
/* "变量数量溢出!" */
static QString s_msgTooManyVars("\xb1\xe4\xc1\xbf\xca\xfd\xc1\xbf\xd2\xe7\xb3\xf6!"); /* 0x6de9c8 */
/* "实验室中的度量已经用完了!" */
static QString s_msgNoMoreMeasures("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb6\xc8\xc1\xbf\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb!"); /* 0x6de9cc */
/* "确定删除所选的对象吗？" */
static QString s_msgConfirmDelete("\xc8\xb7\xb6\xa8\xc9\xbe\xb3\xfd\xcb\xf9\xd1\xa1\xb5\xc4\xb6\xd4\xcf\xf3\xc2\xf0\xa3\xbf"); /* 0x6de9d0 */
/* "您必须先删除与此运动对象相连的弹簧，绳子和连杆!" */
static QString s_msgDeleteLinksFirst("\xc4\xfa\xb1\xd8\xd0\xeb\xcf\xc8\xc9\xbe\xb3\xfd\xd3\xeb\xb4\xcb\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xcf\xe0\xc1\xac\xb5\xc4\xb5\xaf\xbb\xc9\xa3\xac\xc9\xfe\xd7\xd3\xba\xcd\xc1\xac\xb8\xcb!"); /* 0x6de9d4 */
QImage bitmap[50];           /* 0x6de830 */
QImage bitmap_flash[50];     /* 0x6de8f8 */

/* Clears the in-progress link (the two objects a spring, rope or rod is
 * being drawn between). */
void VLMCanvasView::initLianData()
{
    m_d296 = 0;
    m_c320 = 0;
    m_link[0] = 0;
    m_link[1] = 0;
    m_link[2] = 0;
    m_i724 = 0;
    m_i728 = 0;
    m_i732 = 0;
    m_d272 = 0;
    m_d280 = 0;
    m_d288 = 0;
}

/* An inclined plane (type 4) is a right triangle in its bounding box:
 * 1 when (x, y) is inside the box and on or under the slope. i76 says
 * which side is high (1: the left). */
int VLMCanvasView::bevelContainsPoint(int no, int x, int y)
{
    S_OBJ* o = &s_obj[no];
    if (o->i0 != 4)
        return 0;
    int x1 = o->i348 + o->i388;
    int x2 = o->i348 + o->i396;
    int y1 = o->i352 + o->i392;
    int y2 = o->i352 + o->i400;
    if (x < x1 || x > x2 || y < y1 || y > y2)
        return 0;
    double dx;
    if (s_obj[no].i76 == 0)
        dx = (double)(x - x1);
    else if (s_obj[no].i76 == 1)
        dx = (double)(x2 - x);
    else
        dx = (double)(x - x1);
    if (dx != 0.0 && (double)(x2 - x1) != 0.0)
        return (double)(y2 - y) / dx <= (double)(y2 - y1) / (double)(x2 - x1);
    return (double)(y2 - y) == 0.0;
}

/* The name of object `no` of kind `key`. */
QString VLMCanvasView::getObjectName(E_CREATE_KEY key, int no)
{
    switch (key) {
    case E_CREATE_BALL:       return s_obj[no].s480;
    case E_CREATE_DIANHE:     return EE_name[no];
    case E_CREATE_DIANCHANG:  return EA_name[no];
    case E_CREATE_CHICHANG:   return BA_name[no];
    case E_CREATE_YINLI:      return MMM_name[no];
    case E_CREATE_JIEZHI:     return ZZ_name[no];
    case E_CREATE_XUAN_TAN:   return TH_name[no];
    case E_CREATE_LIAN_TAN:   return E_TH_name[no];
    case E_CREATE_ZHI_GUI:    return TB_name[no];
    case E_CREATE_YUAN_GUI:   return CT_name[no];
    case E_CREATE_XUAN_XING:  return SH_name[no];
    case E_CREATE_LIAN_XING:  return E_SH_name[no];
    case E_CREATE_XUAN_GAN:   return GAN_name[no];
    case E_CREATE_LIAN_GAN:   return E_GAN_name[no];
    case E_CREATE_DINGZHI:    return ding_zi[no].s24;
    case E_CREATE_HUALUN:     return hua_lun[no].s28;
    default:                  return QString("");
    }
}

/* After an object is removed: its pictures move down with the objects
 * behind the first gap; then the kernel closes the gap in s_obj. */
void VLMCanvasView::DealObjData()
{
    int gaps = 0;
    int i = 0;
    do {
        if (s_obj[i].i0 == 0)
            gaps++;
        if (gaps > 1)
            break;
        if (gaps == 1) {
            bitmap[i] = bitmap[i + 1];
            bitmap_flash[i] = bitmap_flash[i + 1];
        }
        i++;
    } while (i < 49);
    deal_obj_data();
}

/* Drops the last sub_struct record. */
void VLMCanvasView::delSubStructData()
{
    SUB_STRUCT* p = sub_struct[sub_struct_count - 1];
    p->i0 = 0;
    p->s124 = "";
    deal_sub_struct_data();
}

/* The toolbox's choice: what the next click creates (creat_key), adjusts
 * (adjust_key) and the object type. The qDebug is the vendor's. */
void VLMCanvasView::setKey(int creat, int adjust, int type)
{
    qDebug("creat_key: %d, adjust_key: %d, obj_type: %d", creat, adjust, type);
    creat_key = creat;
    adjust_key = adjust;
    obj_type = type;
    initLianData();
}

QColor VLMCanvasView::backgroundColor() const
{
    return m_coord->backgroundColor();
}

void VLMCanvasView::pause()
{
    m_timer->stop();
}

void VLMCanvasView::keepOn()
{
    m_timer->start(20, false);
}

/* Never called. */
double VLMCanvasView::coordScale()
{
    return m_coord->coordScale();
}

void VLMCanvasView::setCoordScale(double s)
{
    m_coord->setCoordScale(s);
}

/* The vendor passes the event on only when there is one. */
void VLMCanvasView::resizeEvent(QResizeEvent* e)
{
    if (e)
        QWidget::resizeEvent(e);
}

QPixmap VLMCanvasView::backgroundPixmap() const
{
    return m_coord->backgroundPixmap();
}

void VLMCanvasView::setBackgroundPixmap(const QPixmap& pm, BACKGROUND_PIXMAP_STYLE style)
{
    m_coord->setBackgroundPixmap(pm, style);
}

void VLMCanvasView::setBackgroundColor(const QColor& c)
{
    m_modified = 1;
    m_coord->setBackgroundColor(c);
}

VLMCanvasView::~VLMCanvasView()
{
    deal_new_all();
    if (m_obj252) {
        delete m_obj252;
        m_obj252 = 0;
    }
    if (m_longPressTimer) {
        delete m_longPressTimer;
        m_longPressTimer = 0;
    }
    if (m_timer) {
        delete m_timer;
        m_timer = 0;
    }
    if (m_popup) {
        delete m_popup;
        m_popup = 0;
    }
    if (m_coord) {
        delete m_coord;
        m_coord = 0;
    }
    if (m_image232) {
        delete m_image232;
        m_image232 = 0;
    }
    if (m_image236) {
        delete m_image236;
        m_image236 = 0;
    }
    VLMRealTimeData::destroyWindow();
}

/* Drawing a new object by dragging: a dotted preview from the start
 * point (m_d272/m_d280, or the first object of a link) to the pointer,
 * over a copy of the screen. */
void VLMCanvasView::moveObject()
{
    int x = m_x;
    int y = m_y;
    int x0 = (int)(CENTRX + m_d272 / ENLARGE);
    int y0 = (int)(CENTRY - m_d280 / ENLARGE);
    QPixmap pm(m_screen);
    int w = x - x0;
    QPainter p(&pm);
    int h = y - y0;
    switch (creat_key) {
    case E_CREATE_DIANCHANG:
        if (m_c320 == 1) {
            p.setPen(QPen(QColor(160, 160, 255), 0, DotLine));
            p.drawRect(x0, y0, w, h);
        }
        break;
    case E_CREATE_CHICHANG:
        if (m_c320 == 1) {
            p.setPen(QPen(QColor(180, 255, 160), 0, DotLine));
            p.drawRect(x0, y0, w, h);
        }
        break;
    case E_CREATE_JIEZHI:
        if (m_c320 == 1) {
            p.setPen(QPen(QColor(220, 220, 200), 0, DotLine));
            p.drawRect(x0, y0, w, h);
        }
        break;
    case E_CREATE_XUAN_TAN:
    case E_CREATE_LIAN_TAN:
    case E_CREATE_XUAN_XING:
    case E_CREATE_XUAN_GAN:
    case E_CREATE_LIAN_GAN:
        if (m_c320 == 1) {
            int sx = s_obj[m_link[0]].i348;
            int sy = s_obj[m_link[0]].i352;
            p.setPen(QPen(QColor(180, 180, 180), 0, DotLine));
            p.drawLine(sx, sy, x, y);
        }
        break;
    case E_CREATE_LIAN_XING:
        if (m_c320 == 1) {
            int sx = s_obj[m_link[0]].i348;
            int sy = s_obj[m_link[0]].i352;
            p.setPen(QPen(QColor(180, 180, 180), 0, DotLine));
            p.drawLine(sx, sy, x, y);
        } else if (m_c320 > 1) {
            int sx = s_obj[m_link[0]].i348;
            int sy = s_obj[m_link[0]].i352;
            p.setPen(QPen(QColor(180, 180, 180), 0, DotLine));
            p.moveTo(sx, sy);
            for (int k = 1; k < m_c320; k++)
                p.lineTo((int)(CENTRX + hua_lun[m_link[k]].d8 / ENLARGE),
                         (int)(CENTRY - hua_lun[m_link[k]].d16 / ENLARGE));
            p.moveTo((int)(CENTRX + hua_lun[m_link[m_c320 - 1]].d8 / ENLARGE),
                     (int)(CENTRY - hua_lun[m_link[m_c320 - 1]].d16 / ENLARGE));
            p.lineTo(x, y);
        }
        break;
    case E_CREATE_ZHI_GUI:
        if (m_c320 == 1) {
            p.setPen(QPen(QColor(250, 250, 150), 1, DotLine));
            p.drawLine(x0, y0, x, y);
        }
        break;
    case E_CREATE_YUAN_GUI:
        if (m_c320 == 1) {
            p.setPen(QPen(QColor(250, 250, 150), 1, DashLine));
            int r = (int)sqrt((double)(x0 - x) * (double)(x0 - x) +
                              (double)(y0 - y) * (double)(y0 - y));
            p.drawEllipse(x0 - r, y0 - r, 2 * r, 2 * r);
        }
        break;
    case 102:
        if (m_c320 == 1) {
            p.setPen(QPen(QColor(180, 180, 180), 0, DotLine));
            p.drawLine(m_i1124, m_i1128, x, y);
        }
        break;
    case 103:
        if ((unsigned char)(m_c320 - 1) < 2) {
            p.setPen(QPen(QColor(180, 180, 180), 0, DotLine));
            p.drawLine(m_i1124, m_i1128, x, y);
        }
        break;
    }
    m_i304 = x;
    m_i308 = y;
    p.end();
    bitBlt(this, 0, 0, &pm, 0, 0, -1, -1, CopyROP, false);
}

/* Running (start_key == 1, with a frame): the moving objects are drawn
 * over a copy of the running frame. Otherwise: the background, then the
 * images 232 and 236 and the objects over it. */
void VLMCanvasView::paintEvent(QPaintEvent*)
{
    if (start_key == 1 && !m_runPixmap.isNull()) {
        QPixmap pm(m_runPixmap);
        VLMPainter p(&pm);
        m_draw.runOneTime(&p);
        p.end();
        bitBlt(this, 0, 0, &pm, 0, 0, -1, -1, CopyROP, false);
    } else {
        m_screen = m_coord->pixmap();
        QPainter p(&m_screen);
        if (m_image232)
            p.drawImage(0, 0, *m_image232, 0, 0, -1, -1);
        if (m_image236)
            p.drawImage(0, 0, *m_image236, 0, 0, -1, -1);
        if (m_objImage)
            p.drawImage(0, 0, *m_objImage, 0, 0, -1, -1);
        p.end();
        bitBlt(this, 0, 0, &m_screen, 0, 0, -1, -1, CopyROP, false);
    }
}

void VLMCanvasView::prepareObjects()
{
    m_objImage = m_draw.preparDraw();
    repaint(0, 0, width(), height(), false);
}

/* The end of a drag that moved an object: the new position goes into
 * its record (model units from the grab offset; pixels for the notes
 * and measurements). */
void VLMCanvasView::haveAdjustedObject()
{
    int x = m_x;
    int y = m_y;
    switch (adjust_key) {
    case -1:
        adjust_key = 0;
        return;
    case E_CREATE_BALL:
        s_obj_TB_CT_position(PHY_NO);
        break;
    case E_CREATE_DIANHE:
        EE[PHY_NO][0] = (double)((x - m_i312) - CENTRX) * ENLARGE;
        EE[PHY_NO][1] = ENLARGE * (double)(CENTRY - (y - m_i316));
        break;
    case E_CREATE_YINLI:
        MMM[PHY_NO][0] = (double)((x - m_i312) - CENTRX) * ENLARGE;
        MMM[PHY_NO][1] = ENLARGE * (double)(CENTRY - (y - m_i316));
        break;
    case E_CREATE_XUAN_TAN:
        TH[PHY_NO][0] = (double)((x - m_i312) - CENTRX) * ENLARGE;
        TH[PHY_NO][1] = ENLARGE * (double)(CENTRY - (y - m_i316));
        break;
    case E_CREATE_ZHI_GUI:
        ji_suan_abc(PHY_NO);
        break;
    case E_CREATE_YUAN_GUI:
        CT[PHY_NO][0] = (double)((x - m_i312) - CENTRX) * ENLARGE;
        CT[PHY_NO][1] = ENLARGE * (double)(CENTRY - (y - m_i316));
        break;
    case E_CREATE_XUAN_XING:
        SH[PHY_NO][0] = (double)((x - m_i312) - CENTRX) * ENLARGE;
        SH[PHY_NO][1] = ENLARGE * (double)(CENTRY - (y - m_i316));
        break;
    case E_CREATE_XUAN_GAN:
        GAN[PHY_NO][0] = (double)((x - m_i312) - CENTRX) * ENLARGE;
        GAN[PHY_NO][1] = ENLARGE * (double)(CENTRY - (y - m_i316));
        break;
    case E_CREATE_DINGZHI:
        ding_zi[PHY_NO].d8 = (double)((x - m_i312) - CENTRX) * ENLARGE;
        ding_zi[PHY_NO].d16 = ENLARGE * (double)(CENTRY - (y - m_i316));
        break;
    case E_CREATE_HUALUN:
        hua_lun[PHY_NO].d8 = (double)((x - m_i312) - CENTRX) * ENLARGE;
        hua_lun[PHY_NO].d16 = ENLARGE * (double)(CENTRY - (y - m_i316));
        break;
    case 51:
        gu_ding_dian[PHY_NO].d16 = ENLARGE * (double)(CENTRY - (y - m_i316));
        gu_ding_dian[PHY_NO].d8 = (double)((x - m_i312) - CENTRX) * ENLARGE;
        set_sh_e_sh();
        prepareObjects();
        return;
    case 62:
        zhu_shi[PHY_NO].i0 = (int)(double)(x - m_i312);
        zhu_shi[PHY_NO].i4 = (int)(double)(y - m_i316);
        break;
    case 101:
    case 102:
    case 103:
    case 104:
        du_liang[PHY_NO].i8 = (int)(double)(x - m_i312);
        du_liang[PHY_NO].i12 = (int)(double)(y - m_i316);
        break;
    case 1000:
        zhu_shi_s[PHY_NO].i4 = (int)(double)(x - m_i312);
        zhu_shi_s[PHY_NO].i8 = (int)(double)(y - m_i316);
        break;
    }
    set_sh_e_sh();
    prepareObjects();
}

/* A dynamic note's button (zhu_shi[PHY_NO]) was pressed: run its
 * program (PHY_NO + 1), with the measurements before and the variables
 * written back after. On an error the program window opens; cancelling
 * it stops the run. The program can ask for a pause (m_i1144). */
void VLMCanvasView::procZhuButtonClicked()
{
    adjust_key = 62;
    jisuan_du_liang();
    m_i1144 = 0;
    if (runcx(PHY_NO + 1) == 0) {
        pause();
        if (VLMProgramWnd::error(errorbh, errorhs, this) == 0) {
            stoped();
            return;
        }
        keepOn();
    }
    if (m_i1144 == 1)
        pause();
    adjust_key = 0;
    write_bl_back();
    if (PHY_t == 0.0) {
        jisuan_du_liang();
        runcx(0);
        write_bl_back();
        prepareObjects();
    }
}

/* A double click on a dynamic note's button while editing. */
void VLMCanvasView::mouseDoubleClickEvent(QMouseEvent* e)
{
    QWidget::mouseDoubleClickEvent(e);
    if (!e || start_key != 0)
        return;
    for (int i = 0; i < 100; i++) {
        if (zhu_shi[i].i40 == 0)
            return;
        if (zhu_shi[i].i0 < m_x && m_x < zhu_shi[i].i0 + zhu_shi[i].i8 &&
            zhu_shi[i].i4 < m_y && m_y < zhu_shi[i].i4 + zhu_shi[i].i24) {
            PHY_NO = i;
            procZhuButtonClicked();
            return;
        }
    }
}

/* 实时数据: the setup dialog for the object under the pointer (PHY_NO,
 * or -1). */
void VLMCanvasView::createExperimentData()
{
    int x = m_x;
    int y = m_y;
    PHY_NO = -1;
    for (int i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if (s_obj[i].i348 + s_obj[i].i388 < x && x < s_obj[i].i348 + s_obj[i].i396 &&
            s_obj[i].i352 + s_obj[i].i392 < y && y < s_obj[i].i352 + s_obj[i].i400) {
            if (s_obj[i].i0 == 4) {
                if (bevelContainsPoint(i, x, y))
                    PHY_NO = i;
            } else
                PHY_NO = i;
        }
    }
    creat_key = 0;
    VLMRealTimeSetup dlg(parentWidget());
    if (dlg.exec() == 1)
        prepareObjects();
}

void VLMCanvasView::redrawAll()
{
    m_coord->draw();
    prepareObjects();
}

/* protect: the model as it was when the run started (play saves it,
 * stop and a second play restore it): the objects, the fixed points, the
 * force-field and link tables (without their names) and each
 * sub-structure's enable/visible flags. */
#define VLM_PROTECT_TABLES(DST, SRC)                            \
    for (i = 0; i < 20; i++) {                                  \
        for (j = 0; j < 7; j++)                                 \
            DST ZZ[i][j] = SRC ZZ[i][j];                        \
        for (j = 0; j < 3; j++)                                 \
            DST MMM[i][j] = SRC MMM[i][j];                      \
        for (j = 0; j < 3; j++)                                 \
            DST EE[i][j] = SRC EE[i][j];                        \
        for (j = 0; j < 6; j++)                                 \
            DST EA[i][j] = SRC EA[i][j];                        \
        for (j = 0; j < 6; j++)                                 \
            DST BA[i][j] = SRC BA[i][j];                        \
        for (j = 0; j < 6; j++)                                 \
            DST TH[i][j] = SRC TH[i][j];                        \
        for (j = 0; j < 5; j++)                                 \
            DST E_TH[i][j] = SRC E_TH[i][j];                    \
        for (j = 0; j < 11; j++)                                \
            DST TB[i][j] = SRC TB[i][j];                        \
        for (j = 0; j < 7; j++)                                 \
            DST CT[i][j] = SRC CT[i][j];                        \
        for (j = 0; j < 6; j++)                                 \
            DST SH[i][j] = SRC SH[i][j];                        \
        for (j = 0; j < 5; j++)                                 \
            DST E_SH[i][j] = SRC E_SH[i][j];                    \
        for (j = 0; j < 6; j++)                                 \
            DST GAN[i][j] = SRC GAN[i][j];                      \
        for (j = 0; j < 5; j++)                                 \
            DST E_GAN[i][j] = SRC E_GAN[i][j];                  \
    }

#define VLM_PROTECT_RESTORE()                                   \
    for (i = 0; i < 50; i++)                                    \
        s_obj[i] = protect.s_obj[i];                            \
    for (i = 0; i < 100; i++)                                   \
        gu_ding_dian[i] = protect.gu_ding_dian[i];              \
    VLM_PROTECT_TABLES(, protect.)                              \
    for (i = 0; i < sub_struct_count; i++) {                    \
        sub_struct[i]->i4 = protect.sub_i4[i];                  \
        sub_struct[i]->i8 = protect.sub_i8[i];                  \
    }

#define VLM_PROTECT_SAVE()                                      \
    for (i = 0; i < 50; i++)                                    \
        protect.s_obj[i] = s_obj[i];                            \
    for (i = 0; i < 100; i++)                                   \
        protect.gu_ding_dian[i] = gu_ding_dian[i];              \
    VLM_PROTECT_TABLES(protect., )                              \
    for (i = 0; i < sub_struct_count; i++) {                    \
        protect.sub_i4[i] = sub_struct[i]->i4;                  \
        protect.sub_i8[i] = sub_struct[i]->i8;                  \
    }

/* Ends the run: the timer stops, the data window hides, the model goes
 * back to its saved state, the variables to their values before the run
 * (t to 0), and it is redrawn. */
void VLMCanvasView::stop()
{
    int i, j;

    start_key = 0;
    m_timer->stop();
    m_runPixmap.resize(0, 0);
    adjust_key = 0;
    VLMRealTimeData::hideWindow();
    if (protect_key == 1) {
        protect_key = 0;
        VLM_PROTECT_RESTORE()
    }
    for (i = 0; i < myallbl.num; i++)
        myallbl.b[i].value = myallbl.b[i].s64;
    myallbl.b[0].value = "0";
    PHY_t = 0;
    jisuan_du_liang();
    runcx(0);
    prepareObjects();
}

/* Starts (or restarts) the run: blocks glued to a board keep their
 * offset to it, the model is saved (or, on a restart, restored), the
 * variables are kept, and the running frame starts from the background
 * and the static objects; the timer then ticks every 20 ms. */
void VLMCanvasView::play()
{
    int i, j;

    stepRepaint();
    m_draw.initRun();
    stop_t = STOP_T;
    adjust_key = 0;
    PHY_t = 0;
    for (i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        now_gif_frame[i] = 0;
        s_obj[i].i80 = 0;
        mukuai_ya[i] = 0;
        mukuai_moca[i] = 0;
        mukuai_xiemian_fy[i] = 0;
        if (s_obj[i].i0 == 2 && s_obj[s_obj[i].i72].i0 == 3 && s_obj[i].i92 == 1) {
            s_obj[i].i80 = 1;
            s_obj[i].d96 = s_obj[i].d232 - s_obj[s_obj[i].i72].d232;
            s_obj[i].d104 = s_obj[i].d240 - s_obj[s_obj[i].i72].d240;
        }
    }
    if (protect_key == 0) {
        protect_key = 1;
        VLM_PROTECT_SAVE()
    } else {
        VLM_PROTECT_RESTORE()
    }
    for (i = 0; i < myallbl.num; i++)
        myallbl.b[i].value = myallbl.b[i].s64;
    set_sh_e_sh();
    start_key = 1;
    myallbl.b[0].value = "0";
    prepareObjects();
    for (i = 0; i < 50; i++)
        s_obj[i].d424 = s_obj[i].d416;
    g_strFlashData = "";
    if (DATA_OUT >= 0)
        VLMRealTimeData::showWindow(parentWidget());
    m_runPixmap.resize(width(), height());
    m_runPixmap.fill(white);
    QPainter p(&m_runPixmap);
    p.drawPixmap(0, 0, m_coord->pixmap());
    QImage* img = m_draw.staticObjImg();
    if (img)
        p.drawImage(0, 0, *img);
    if (dian_li_xian[5] && m_image232)
        p.drawImage(0, 0, *m_image232);
    if (deng_shi_mian[5] && m_image236)
        p.drawImage(0, 0, *m_image236);
    p.end();
    start_key = 1;
    m_timer->start(20, false);
}
#undef VLM_PROTECT_SAVE
#undef VLM_PROTECT_RESTORE
#undef VLM_PROTECT_TABLES

/* A new sub_struct record's font: 宋体 12, GB2312, white on black. */
void VLMCanvasView::setSubStructFont(int no)
{
    sub_struct[no]->s96 = "GB2312_CHARSET";
    sub_struct[no]->i104 = -16;
    sub_struct[no]->i100 = 0xffffff;
    sub_struct[no]->s108 = "fpDefault";
    sub_struct[no]->i112 = 12;
    sub_struct[no]->s116 = "";
    sub_struct[no]->s120 = tr("\xcb\xce\xcc\xe5");          /* GBK "宋体" */
}

/* The equipotential lines of the point charges, computed anew into
 * m_image236 while a wait dialog shows; dropped when there is no charge or
 * they are switched off. */
void VLMCanvasView::drawEqualForceFace()
{
    if (deng_shi_mian[0]) {
        int n = 0;
        for (int i = 0; EE_name[i] != "" && i < 20; i++) {
            if (EE[i][2] != 0.0)
                n++;
        }
        if (n > 0) {
            if (!m_image236)
                m_image236 = new QImage;
            qApp->processEvents();
            NK2WaitDialog* wait = new NK2WaitDialog(tr("\xd5\xfd\xd4\xda\xbb\xe6\xd6\xc6\xb5\xc8\xca\xc6\xc3\xe6..."), this, 0);   /* 正在绘制等势面... */
            wait->start();
            qApp->processEvents();
            *m_image236 = m_draw.drawEqualForceFace();
            wait->stop();
            delete wait;
            m_image236->setAlphaBuffer(true);
            return;
        }
    }
    if (m_image236) {
        delete m_image236;
        m_image236 = 0;
    }
}

/* The field lines, into m_image232, in the same way. */
void VLMCanvasView::drawElectricPowerLine()
{
    qApp->processEvents();
    if (dian_li_xian[0]) {
        int n = 0;
        for (int i = 0; EE_name[i] != "" && i < 20; i++) {
            if (EE[i][2] != 0.0)
                n++;
        }
        if (n > 0) {
            if (!m_image232)
                m_image232 = new QImage;
            qApp->processEvents();
            NK2WaitDialog* wait = new NK2WaitDialog(tr("\xd5\xfd\xd4\xda\xbb\xe6\xd6\xc6\xb5\xe7\xc1\xa6\xcf\xdf..."), this, 0);   /* 正在绘制电力线... */
            wait->start();
            qApp->processEvents();
            *m_image232 = m_draw.drawElectricPowerLine();
            wait->stop();
            delete wait;
            m_image232->setAlphaBuffer(true);
            return;
        }
    }
    if (m_image232) {
        delete m_image232;
        m_image232 = 0;
    }
}

/* The model's defaults: the label/annotation/fixed-point fonts (宋体 12,
 * GB2312), the variable table (only t, 时间变量), no objects, the step
 * and tolerances, and the drawing options. */
void VLMCanvasView::initGlobalVar()
{
    int i;
    for (i = 0; i < 100; i++) {
        zhu_shi[i].s16 = "GB2312_CHARSET";
        zhu_shi[i].i20 = 0xffffff;
        zhu_shi[i].i24 = -16;
        zhu_shi[i].s28 = "fpDefault";
        zhu_shi[i].i32 = 12;
        zhu_shi[i].s36 = "";
        zhu_shi[i].s48 = tr("\xcb\xce\xcc\xe5");          /* GBK "宋体" */
    }
    for (i = 0; i < 100; i++) {
        zhu_shi_s[i].s20 = "GB2312_CHARSET";
        zhu_shi_s[i].i24 = 255;
        zhu_shi_s[i].i28 = -16;
        zhu_shi_s[i].s32 = "fpDefault";
        zhu_shi_s[i].i36 = 12;
        zhu_shi_s[i].s40 = "";
        zhu_shi_s[i].s44 = tr("\xcb\xce\xcc\xe5");
    }
    for (i = 0; i < 100; i++) {
        gu_ding_dian[i].s60 = "GB2312_CHARSET";
        gu_ding_dian[i].i64 = 0xffffff;
        gu_ding_dian[i].i68 = -16;
        gu_ding_dian[i].s72 = "fpDefault";
        gu_ding_dian[i].i76 = 12;
        gu_ding_dian[i].s80 = "";
        gu_ding_dian[i].s104 = tr("\xcb\xce\xcc\xe5");
    }
    start_key = 0;
    myallbl.clear();
    deal_new_all();
    draw_width = 1;
    m_c265 = 1;
    pass_p = 20;
    PHY_S = 0.01;
    d_xiuzheng_sh = 1.0000000000001;
    LITTLE_D = 1e-08;
    LITTLE_RAD = 0.001;
    dian_li_xian[2] = 10;
    deng_shi_mian[2] = 16;
    deng_shi_mian[3] = 16;
    myallbl.b[0].text = tr("\xca\xb1\xbc\xe4\xb1\xe4\xc1\xbf");  /* GBK "时间变量" (again) */
    draw_line = 1;
    draw_sub_line = 1;
    draw_xi_sub_line = 0;
    setGndColor(m_coord->backgroundColor().rgb() | 0xff000000);
}

/* A new, empty experiment. The scale (ENLARGE) survives initGlobalVar. */
void VLMCanvasView::newProject()
{
    double enlarge = ENLARGE;
    m_modified = 0;
    initGlobalVar();
    ENLARGE = enlarge;
    initLianData();
    CENTRX = width() / 2;
    CENTRY = height() / 2;
    m_coord->draw();
    if (m_image236) {
        delete m_image236;
        m_image236 = 0;
    }
    if (m_image232) {
        delete m_image232;
        m_image232 = 0;
    }
    prepareObjects();
    stepRepaint();
}

void VLMCanvasView::initUI()
{
    QFont f = font();
    f.setPointSize(12);
    setFont(f);
    setFixedSize(320, 214);
    m_longPressTimer = new QTimer(this, 0);
    connect(m_longPressTimer, SIGNAL(timeout()), this, SLOT(procLongPress()));
    m_timer = new QTimer(this, 0);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(procTiming()));
    m_coord = new VLMCoordItem(this);
    setCoordScale(10.0);
    setBackgroundMode(NoBackground);
    newProject();
}

/* m_coord and the timers are created by initUI. */
VLMCanvasView::VLMCanvasView(QWidget* parent, const char* name, WFlags f)
    : QWidget(parent, name, f),
      m_modified(0), m_objImage(0), m_i228(0), m_image232(0), m_image236(0),
      m_popup(0), m_timer(0), m_obj252(0)
{
    initUI();
}

/* Shared by the mouse handlers: a drag of more than 2 pixels from the
 * press cancels the long press. */
void VLMCanvasView::mouseMoveEvent(QMouseEvent* e)
{
    QWidget::mouseMoveEvent(e);
    if (!e)
        return;
    m_x = e->x();
    m_y = e->y();
    if (start_key != 0 || PHY_t != 0.0)
        return;
    if ((unsigned)(creat_key - 101) < 4 && m_longPressTimer->isActive() &&
        (fabs((double)(m_i304 - m_x)) > 2.0 || fabs((double)(m_i308 - m_y)) > 2.0))
        m_longPressTimer->stop();
    if (m_c265 == 1 && creat_key != 0 && adjust_key == 0) {
        moveObject();
        m_modified = 1;
    } else if (m_pressed == 1 && m_c265 == 1 && creat_key == 0 && adjust_key != 0 &&
               (!m_longPressTimer->isActive() ||
                fabs((double)(m_i304 - m_x)) > 2.0 || fabs((double)(m_i308 - m_y)) > 2.0)) {
        m_longPressTimer->stop();
        adjustObject();
        if (adjust_key == -1 || adjust_key == 52) {
            prepareObjects();
            m_modified = 1;
        } else {
            drawMovingObject();
            m_modified = 1;
        }
    }
}

/* The run's timer tick: one display step (the flash data, the kernel
 * steps, the measurements, program 0), then the frame is repainted. A
 * program error pauses the run and shows it in the program window
 * (carrying on if the user asks to); an object out of range stops the
 * run, a stop time or the program's pause request pauses it. */
void VLMCanvasView::procTiming()
{
    if (start_key == 0)
        return;
    str_show_message = "";
    VLMPainter p(&m_runPixmap);
    m_draw.drawFlash(&p);
    int r = m_draw.runStep(&p);
    jisuan_du_liang();
    m_i1144 = 0;
    if (runcx(0) == 0) {
        if (errortype == 100) {
            p.end();
            emit stoped();
            NK2MessageBox::warning(this, QString(""),
                                   tr("\xc7\xeb\xcf\xc8\xb1\xa3\xb4\xe6\xb5\xb1\xc7\xb0\xb5\xc4\xca\xb5\xd1\xe9!"),
                                   QString::null, QString::null, QString::null, 0, -1);
            return;
        }
        pause();
        if (VLMProgramWnd::error(errorbh, errorhs, this) == 0) {
            emit stoped();
            return;
        }
        keepOn();
    }
    write_bl_back();
    if (r == 2) {
        p.end();
        emit stoped();
        NK2MessageBox::setCloseTime(6000);
        NK2MessageBox::warning(this, QString(""),
                               tr("\xd3\xd0\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xd2\xd1\xbe\xad\xb3\xac\xd4\xbd"
                                  "\xc1\xcb\xcf\xd4\xca\xbe\xb5\xc4\xb7\xb6\xce\xa7\xa3\xac\xb5\xb1\xc7\xb0"
                                  "\xca\xb5\xd1\xe9\xd2\xd1\xb1\xbb\xcd\xa3\xd6\xb9!"),
                               QString::null, QString::null, QString::null, 0, -1);
        NK2MessageBox::setCloseTime(2000);
    } else if (r == 3 || m_i1144 == 1) {
        p.end();
        emit paused();
    } else {
        p.end();
        repaint(0, 0, width(), height(), false);
        emit stepRepaint();
    }
}

/* A long press: with nothing selected, a menu with only 取消 (which
 * also clears the tool); on an object, 删除 or 属性. */
void VLMCanvasView::procLongPress()
{
    m_pressed = 0;
    if (adjust_key == 0) {
        if (!m_popup) {
            m_popup = new QPopupMenu(this, 0);
            m_popup->setFont(font());
            m_popup->insertItem(tr("\xc8\xa1\xcf\xfb"), 0, -1);           /* 取消 */
        }
        if (m_popup->exec(QPoint(m_x + 10, m_y + 20), 0) == 0) {
            adjust_key = 0;
            creat_key = 0;
        }
    } else {
        emit adjustObject(adjust_key);
        if (!m_popup) {
            m_popup = new QPopupMenu(this, 0);
            m_popup->setFont(font());
            m_popup->insertItem(tr("\xc9\xbe\xb3\xfd"), 0, -1);           /* 删除 */
            m_popup->insertItem(tr("\xca\xf4\xd0\xd4"), 1, -1);           /* 属性 */
        }
        int r = m_popup->exec(QPoint(m_x + 10, m_y + 20), 0);
        if (r == 0)
            deleteObject();
        else if (r == 1)
            procObjectAttribute();
    }
    if (m_popup) {
        delete m_popup;
        m_popup = 0;
    }
}

/* Adds one program variable per entry of `texts`/`names` for the new
 * object `objName` of kind `kind`: text "objName text", name the name. */
void VLMCanvasView::addMyAllBl(int kind, const QString& objName,
                               const QStringList& texts, const QStringList& names)
{
    uint n = texts.count();
    if ((int)n <= 0)
        return;
    uint i = 0;
    while (myallbl.num < 9999) {
        myallbl.b[myallbl.num].i8 = 0;
        myallbl.b[myallbl.num].i4 = 3;
        myallbl.b[myallbl.num].i16 = kind;
        myallbl.b[myallbl.num].s40 = objName;
        int k = myallbl.num;
        QString t = objName + " ";
        myallbl.b[k].text = t + texts[i];
        myallbl.b[myallbl.num].name = names[i];
        i++;
        myallbl.num++;
        if (i == n)
            return;
    }
    NK2MessageBox::warning(this, QString(""), tr(s_msgTooManyVars.latin1()),
                           QString::null, QString::null, QString::null, 0, -1);
}

/* The toolbox's current tool, at the press position. */
void VLMCanvasView::createObject()
{
    creating_key = 1;
    switch (creat_key) {
    case E_CREATE_BALL:       createBall(); return;
    case E_CREATE_DIANHE:     createDianHe(); return;
    case E_CREATE_DIANCHANG:  createDianChang(); return;
    case E_CREATE_CHICHANG:   createChiChang(); return;
    case E_CREATE_YINLI:      createYinLi(); return;
    case E_CREATE_JIEZHI:     createJieZhi(); return;
    case E_CREATE_XUAN_TAN:   createXuan_Tan(); return;
    case E_CREATE_LIAN_TAN:   createLian_Tan(); return;
    case E_CREATE_ZHI_GUI:    createZhi_Gui(); return;
    case E_CREATE_YUAN_GUI:   createYuan_Gui(); return;
    case E_CREATE_XUAN_XING:  createXuan_Xing(); return;
    case E_CREATE_LIAN_XING:  createLian_Xing(); return;
    case E_CREATE_XUAN_GAN:   createXuan_Gan(); return;
    case E_CREATE_LIAN_GAN:   createLian_Gan(); return;
    case E_CREATE_DINGZHI:    createDingZhi(); return;
    case E_CREATE_HUALUN:     createHuaLun(); return;
    case 51:                  createFuZhu(); return;
    case 60:                  createExperimentData(); return;
    case 62:                  createDong_Zhu(); return;
    case 101:                 createObjectPara(); return;
    case 102:                 createObjectDistance(); return;
    case 103:                 createObjectAngle(); return;
    case 104:                 createFuZhuDianPara(); return;
    case 1000:                createDuo_Zhu(); return;
    }
}

/* Creates with the current tool; the measurements (101..104) also
 * start the long-press timer. The screen is kept for the drag. */
void VLMCanvasView::toCreateObject()
{
    if (creat_key == 0)
        return;
    createObject();
    m_modified = 1;
    if ((unsigned)(creat_key - 101) < 4) {
        m_i304 = m_x;
        m_i308 = m_y;
        m_longPressTimer->start(300, true);
    }
    QImage img;
    img = m_screen;
    m_pixmap204 = img;
}

void VLMCanvasView::mouseReleaseEvent(QMouseEvent* e)
{
    QWidget::mouseReleaseEvent(e);
    if (!e)
        return;
    m_x = e->x();
    m_y = e->y();
    switch (creat_key) {
    case 51:
    case 60:
    case 62:
    case 1000:
        toCreateObject();
        break;
    }
    emit adjustObject(adjust_key);
    if (start_key == 0 && PHY_t == 0.0) {
        if (m_pressed == 1) {
            m_pressed = 0;
            m_longPressTimer->stop();
            if (adjust_key != 0) {
                if (creat_key == 0)
                    haveAdjustedObject();
                if (adjust_key == 2) {
                    if (deng_shi_mian[4] == 1) {
                        drawEqualForceFace();
                        repaint(0, 0, width(), height(), false);
                    }
                    if (dian_li_xian[4] == 1) {
                        drawElectricPowerLine();
                        repaint(0, 0, width(), height(), false);
                    }
                }
            }
        }
    } else {
        /* running: a click on a dynamic note's button */
        for (int i = 0; i < 100; i++) {
            if (zhu_shi[i].i40 == 0)
                return;
            if (zhu_shi[i].i0 < m_x && m_x < zhu_shi[i].i0 + zhu_shi[i].i8 &&
                zhu_shi[i].i4 < m_y && m_y < zhu_shi[i].i4 + zhu_shi[i].i24) {
                PHY_NO = i;
                procZhuButtonClicked();
                return;
            }
        }
    }
}

/* A press while editing: with no tool, select the object under the
 * pointer (findObject sets adjust_key and PHY_NO) and arm the long
 * press; with a tool, create (the click tools create on release). */
void VLMCanvasView::mousePressEvent(QMouseEvent* e)
{
    QWidget::mousePressEvent(e);
    if (!e)
        return;
    m_x = e->x();
    m_y = e->y();
    m_i268 = 0;
    if (start_key != 0 || PHY_t != 0.0)
        return;
    m_pressed = 1;
    if (!m_c265)
        return;
    if (creat_key == 0) {
        creating_key = 0;
        creat_key = 0;
        initLianData();
        if (adjust_key == -1) {
            m_i304 = m_x;
            m_i308 = m_y;
        } else if (findObject(m_x, m_y) != 0) {
            if (adjust_key == 1)
                obj_type = s_obj[PHY_NO].i0;
            else
                obj_type = 0;
            prepareObjects();
            m_i304 = m_x;
            m_i308 = m_y;
            if (adjust_key != -1 && adjust_key != 52)
                m_longPressTimer->start(300, true);
        } else if (adjust_key > 0) {
            adjust_key = 0;
            prepareObjects();
        }
        {
            QImage img;
            img = m_screen;
            m_pixmap204 = img;
        }
    } else {
        switch (creat_key) {
        case 51:
        case 60:
        case 62:
        case 1000:
            break;
        default:
            toCreateObject();
        }
    }
}
