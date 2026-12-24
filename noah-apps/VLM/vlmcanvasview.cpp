/* vlmcanvasview.cpp -- VLMCanvasView, the editing and simulation canvas
 * (vendor unit @0x580254..0x5be1c4; static initialiser @0x5a5cf4). See
 * vlmcanvasview.h for the layout.
 *
 * Set-up and drawing, the simulation (play, stop, procTiming), the
 * accessors that forward to VLMCoordItem, and the editing tools: one
 * create* function per E_CREATE_KEY, findObject (what is under the
 * pointer), adjustObject (drag it), deleteObject and the property windows
 * (procObjectAttribute). Functions are in the vendor's order. */

#include <qpe/config.h>
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif
#include "vlmcanvasview.h"
#include "vlmcoorditem.h"
#include "vlmpainter.h"
#include "vlmkernel.h"
#include "vlmrealtimedata.h"
#include "vlmprogramwnd.h"
#include "vlmrealtimesetup.h"
#include "nk2messagebox.h"
#include "vlmsportobjectset.h"
#include "vlmath.h"
#include "vlmselectobject.h"
#include "vlmfuzhupara.h"
#include "vlmobjectpara.h"
#include "vlmanglesetup.h"
#include "vlmdistancesetup.h"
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
    m_endY = 0;
    m_step = 0;
    m_link[0] = 0;
    m_link[1] = 0;
    m_link[2] = 0;
    m_kind1 = 0;
    m_kind2 = 0;
    m_kind3 = 0;
    m_startX = 0;
    m_startY = 0;
    m_endX = 0;
}

/* An inclined plane (type 4) is a right triangle in its bounding box:
 * 1 when (x, y) is inside the box and on or under the slope. i76 says
 * which side is high (1: the left). */
int VLMCanvasView::bevelContainsPoint(int no, int x, int y)
{
    if (s_obj[no].i0 != 4)
        return 0;
    int x1 = s_obj[no].i348 + s_obj[no].i388;
    int x2 = s_obj[no].i348 + s_obj[no].i396;
    int y1 = s_obj[no].i352 + s_obj[no].i392;
    int y2 = s_obj[no].i352 + s_obj[no].i400;
    if (x < x1 || x > x2 || y < y1 || y > y2)
        return 0;
    QPoint p[3];
    p[0] = QPoint(x1, y2);
    p[1] = QPoint(x2, y2);
    p[2] = QPoint(0, y1);
    double dx, dy, w, h;
    if (s_obj[no].i76 == 0) {
        p[2].rx() = p[1].x();
        dx = x - p[0].x();
    } else if (s_obj[no].i76 == 1) {
        p[2].rx() = p[0].x();
        dx = p[1].x() - x;
    } else
        dx = x - p[0].x();
    dy = p[0].y() - y;
    w = p[1].x() - p[0].x();
    h = p[1].y() - p[2].y();
    if (dx == 0.0 || w == 0.0)
        return dy == 0.0;
    return dy / dx <= h / w;
}

/* Nobody calls it, the name is ours. */
void VLMCanvasView::unused1()
{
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
#ifdef NOAH_HOST_RESIZE
    /* Host resize: the pictures follow the widget. The objects and the origin
     * keep their places; more or less of the bench shows. */
    if (!m_coord || !isVisible() || (vlmSceneW == width() && vlmSceneH == height()))
        return;
    vlmSceneW = width();
    vlmSceneH = height();
    m_coord->draw();
    if (start_key == 1 && !m_runPixmap.isNull()) {
        QPixmap old(m_runPixmap);       /* with the traces so far */
        m_runPixmap = QPixmap(width(), height());
        m_runPixmap.fill(white);
        QPainter p(&m_runPixmap);
        p.drawPixmap(0, 0, m_coord->pixmap());
        p.drawPixmap(0, 0, old);
        p.end();
        update();
    } else {
        if (m_image236)
            *m_image236 = m_draw.drawEqualForceFace();
        if (m_image232)
            *m_image232 = m_draw.drawElectricPowerLine();
        if (m_image236)
            m_image236->setAlphaBuffer(true);
        if (m_image232)
            m_image232->setAlphaBuffer(true);
        prepareObjects();
    }
#endif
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

/* Nobody calls it. */
int VLMCanvasView::bevelContainsPoint(int no, QPoint p)
{
    return bevelContainsPoint(no, p.x(), p.y());
}

/* Drawing a new object by dragging: a dotted preview from the start
 * point (m_startX/m_startY, or the first object of a link) to the pointer,
 * over a copy of the screen. */
void VLMCanvasView::moveObject()
{
    int x = m_x;
    int y = m_y;
    int x0 = (int)(CENTRX + m_startX / ENLARGE);
    int y0 = (int)(CENTRY - m_startY / ENLARGE);
    QPixmap pm(m_screen);
    int w = x - x0;
    QPainter p(&pm);
    int h = y - y0;
    switch (creat_key) {
    case E_CREATE_DIANCHANG:
        if (m_step == 1) {
            p.setPen(QPen(QColor(160, 160, 255), 0, DotLine));
            p.drawRect(x0, y0, w, h);
        }
        break;
    case E_CREATE_CHICHANG:
        if (m_step == 1) {
            p.setPen(QPen(QColor(180, 255, 160), 0, DotLine));
            p.drawRect(x0, y0, w, h);
        }
        break;
    case E_CREATE_JIEZHI:
        if (m_step == 1) {
            p.setPen(QPen(QColor(220, 220, 200), 0, DotLine));
            p.drawRect(x0, y0, w, h);
        }
        break;
    case E_CREATE_XUAN_TAN:
    case E_CREATE_LIAN_TAN:
    case E_CREATE_XUAN_XING:
    case E_CREATE_XUAN_GAN:
    case E_CREATE_LIAN_GAN:
        if (m_step == 1) {
            int sx = s_obj[m_link[0]].i348;
            int sy = s_obj[m_link[0]].i352;
            p.setPen(QPen(QColor(180, 180, 180), 0, DotLine));
            p.drawLine(sx, sy, x, y);
        }
        break;
    case E_CREATE_ZHI_GUI:
        if (m_step == 1) {
            p.setPen(QPen(QColor(250, 250, 150), 1, DotLine));
            p.drawLine(x0, y0, x, y);
        }
        break;
    case E_CREATE_YUAN_GUI:
        if (m_step == 1) {
            p.setPen(QPen(QColor(250, 250, 150), 1, DashLine));
            int r = (int)sqrt((double)(x0 - x) * (double)(x0 - x) +
                              (double)(y0 - y) * (double)(y0 - y));
            p.drawEllipse(x0 - r, y0 - r, 2 * r, 2 * r);
        }
        break;
    case E_CREATE_LIAN_XING:
        if (m_step == 1) {
            int sx = s_obj[m_link[0]].i348;
            int sy = s_obj[m_link[0]].i352;
            p.setPen(QPen(QColor(180, 180, 180), 0, DotLine));
            p.drawLine(sx, sy, x, y);
        } else if (m_step > 1) {
            int sx = s_obj[m_link[0]].i348;
            int sy = s_obj[m_link[0]].i352;
            p.setPen(QPen(QColor(180, 180, 180), 0, DotLine));
            p.moveTo(sx, sy);
            for (int k = 1; k < m_step; k++)
                p.lineTo((int)(CENTRX + hua_lun[m_link[k]].d8 / ENLARGE),
                         (int)(CENTRY - hua_lun[m_link[k]].d16 / ENLARGE));
            p.moveTo((int)(CENTRX + hua_lun[m_link[m_step - 1]].d8 / ENLARGE),
                     (int)(CENTRY - hua_lun[m_link[m_step - 1]].d16 / ENLARGE));
            p.lineTo(x, y);
        }
        break;
    case 102:
        if (m_step == 1) {
            p.setPen(QPen(QColor(180, 180, 180), 0, DotLine));
            p.drawLine(m_fromX, m_fromY, x, y);
        }
        break;
    case 103:
        if ((unsigned char)(m_step - 1) < 2) {
            p.setPen(QPen(QColor(180, 180, 180), 0, DotLine));
            p.drawLine(m_fromX, m_fromY, x, y);
        }
        break;
    }
    m_pressX = x;
    m_pressY = y;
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
    case E_CREATE_DIANHE: {
        double ox = (double)((x - m_grabX) - CENTRX) * ENLARGE;
        double oy = ENLARGE * (double)(CENTRY - (y - m_grabY));
        EE[PHY_NO][0] = ox;
        EE[PHY_NO][1] = oy;
        break;
    }
    case E_CREATE_YINLI: {
        double ox = (double)((x - m_grabX) - CENTRX) * ENLARGE;
        double oy = ENLARGE * (double)(CENTRY - (y - m_grabY));
        MMM[PHY_NO][0] = ox;
        MMM[PHY_NO][1] = oy;
        break;
    }
    case E_CREATE_XUAN_TAN: {
        double ox = (double)((x - m_grabX) - CENTRX) * ENLARGE;
        double oy = ENLARGE * (double)(CENTRY - (y - m_grabY));
        TH[PHY_NO][0] = ox;
        TH[PHY_NO][1] = oy;
        break;
    }
    case E_CREATE_ZHI_GUI:
        ji_suan_abc(PHY_NO);
        break;
    case E_CREATE_YUAN_GUI: {
        double ox = (double)((x - m_grabX) - CENTRX) * ENLARGE;
        double oy = ENLARGE * (double)(CENTRY - (y - m_grabY));
        CT[PHY_NO][0] = ox;
        CT[PHY_NO][1] = oy;
        break;
    }
    case E_CREATE_XUAN_XING: {
        double ox = (double)((x - m_grabX) - CENTRX) * ENLARGE;
        double oy = ENLARGE * (double)(CENTRY - (y - m_grabY));
        SH[PHY_NO][0] = ox;
        SH[PHY_NO][1] = oy;
        break;
    }
    case E_CREATE_XUAN_GAN: {
        double ox = (double)((x - m_grabX) - CENTRX) * ENLARGE;
        double oy = ENLARGE * (double)(CENTRY - (y - m_grabY));
        GAN[PHY_NO][0] = ox;
        GAN[PHY_NO][1] = oy;
        break;
    }
    case E_CREATE_DINGZHI: {
        double ox = (double)((x - m_grabX) - CENTRX) * ENLARGE;
        double oy = ENLARGE * (double)(CENTRY - (y - m_grabY));
        ding_zi[PHY_NO].d8 = ox;
        ding_zi[PHY_NO].d16 = oy;
        break;
    }
    case E_CREATE_HUALUN: {
        double ox = (double)((x - m_grabX) - CENTRX) * ENLARGE;
        double oy = ENLARGE * (double)(CENTRY - (y - m_grabY));
        hua_lun[PHY_NO].d8 = ox;
        hua_lun[PHY_NO].d16 = oy;
        break;
    }
    case 51: {
        double ox = (double)((x - m_grabX) - CENTRX) * ENLARGE;
        double oy = ENLARGE * (double)(CENTRY - (y - m_grabY));
        gu_ding_dian[PHY_NO].d8 = ox;
        gu_ding_dian[PHY_NO].d16 = oy;
        break;
    }
    case 62: {
        double ox = x - m_grabX;
        double oy = y - m_grabY;
        zhu_shi[PHY_NO].i0 = (int)ox;
        zhu_shi[PHY_NO].i4 = (int)oy;
        break;
    }
    case 101:
    case 102:
    case 103:
    case 104: {
        double ox = x - m_grabX;
        double oy = y - m_grabY;
        du_liang[PHY_NO].i8 = (int)ox;
        du_liang[PHY_NO].i12 = (int)oy;
        break;
    }
    case 1000: {
        double ox = x - m_grabX;
        double oy = y - m_grabY;
        zhu_shi_s[PHY_NO].i4 = (int)ox;
        zhu_shi_s[PHY_NO].i8 = (int)oy;
        break;
    }
    }
    set_sh_e_sh();
    prepareObjects();
}

/* A dynamic note's button (zhu_shi[PHY_NO]) was pressed: run its
 * program (PHY_NO + 1), with the measurements before and the variables
 * written back after. On an error the program window opens; cancelling
 * it stops the run. The program can ask for a pause (m_pauseRequest). */
void VLMCanvasView::procZhuButtonClicked()
{
    adjust_key = 62;
    jisuan_du_liang();
    m_pauseRequest = 0;
    if (runcx(PHY_NO + 1) == 0) {
        pause();
        if (VLMProgramWnd::error(errorbh, errorhs, this) == 0) {
            stoped();
            return;
        }
        keepOn();
    }
    if (m_pauseRequest == 1)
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

/* The property window of the selected object (or first choose one). */
void VLMCanvasView::procObjectAttribute()
{
    qDebug("procObjectAttribute(),creat_key:%d, adjust_key:%d, obj_type:%d", creat_key, adjust_key, obj_type);
    if (adjust_key <= 0 || adjust_key == 52) {
        VLMSelectObject dlg(this, "VLMSelectObject");
        if (dlg.exec() != 1)
            return;
        prepareObjects();
    }
    int i;
    switch (adjust_key) {
    case 101:
        for (i = 0; i < 50; i++) {
            if (s_obj[i].i0 == 0)
                break;
            if (du_liang[PHY_NO].s76 == s_obj[i].s480) {
                temp_NO = i;
                VLMObjectPara dlg(parentWidget());
                if (dlg.exec() == 1) {
                    prepareObjects();
                    m_modified = 1;
                }
                break;
            }
        }
        break;
    case 102: {
        qDebug("case ECK_LIANG_DISTANCE:");
        VLMDistanceSetup dlg(parentWidget());
        if (dlg.exec() == 1) {
            prepareObjects();
            m_modified = 1;
        }
        break;
    }
    case 103: {
        VLMAngleSetup dlg(parentWidget());
        if (dlg.exec() == 1) {
            prepareObjects();
            m_modified = 1;
        }
        break;
    }
    case 104:
        qDebug("case ECK_LIANG_FUZHU");
        for (i = 0; i < 100; i++) {
            if (gu_ding_dian[i].i0 == 0)
                break;
            if (du_liang[PHY_NO].s76 == gu_ding_dian[i].s88) {
                temp_NO = i;
                VLMFuZhuPara dlg(parentWidget());
                if (dlg.exec() == 1) {
                    prepareObjects();
                    m_modified = 1;
                }
                break;
            }
        }
        break;
    default: {
        E_CREATE_KEY key = (E_CREATE_KEY)adjust_key;
        int type = 0;
        if (key == 1)
            type = obj_type;
        QString name = getObjectName(key, PHY_NO);
        vlmSportObjectSet dlg(key, (THINGTYPE)type, this, "vlmSportObjectSetMainWin");
        if (dlg.exec() == 1) {
            QString s = getObjectName(key, PHY_NO);
            if (s != name)
                change_name_in_mybl(name, s);
            if (s_obj[PHY_NO].i0 == 4) {
                double a = atan2(s_obj[PHY_NO].d16, s_obj[PHY_NO].d8);
                double deg = a * 180 / M_PI;
                if (s_obj[PHY_NO].i76 == 0)
                    s_obj[PHY_NO].d56 = deg;
                else if (s_obj[PHY_NO].i76 == 1)
                    s_obj[PHY_NO].d64 = deg;
                for (int i = 0; i < 50; i++) {
                    if (s_obj[i].i0 == 0)
                        break;
                    if (i == PHY_NO)
                        continue;
                    if (s_obj[i].i72 == PHY_NO && s_obj[i].i0 == 2) {
                        s_obj[i].i76 = s_obj[PHY_NO].i76;
                        double c, n;
                        if (s_obj[PHY_NO].i76 == 0) {
                            s_obj[i].d56 = s_obj[PHY_NO].d56;
                            c = cos(a);
                            n = sin(a);
                        } else {
                            s_obj[i].d64 = s_obj[PHY_NO].d64;
                            c = cos(a);
                            n = sin(a);
                        }
                        double bw = s_obj[i].d8;
                        double bh = s_obj[i].d16;
                        double w = (bw * c + bh * n) / ENLARGE;
                        double h = (bw * n + bh * c) / ENLARGE;
                        double x0 = -w / 2;
                        double y0 = -h / 2;
                        s_obj[i].i384 = 1;
                        s_obj[i].i388 = (int)x0;
                        s_obj[i].i392 = (int)y0;
                        s_obj[i].i396 = (int)(w + x0);
                        s_obj[i].i400 = (int)(h + y0);
                        bw = bw / ENLARGE;
                        bh = bh / ENLARGE;
                        bitmap[i] = DrawBlock(bw, bh, deg, s_obj[i].i76);
                        bitmap_flash[i] = DrawBlock(bw, bh, deg, s_obj[i].i76);
                        makeTransparentImg(&bitmap_flash[i], 0.55);
                    }
                }
            }
            if (adjust_key == 2) {
                if (deng_shi_mian[4] == 1)
                    drawEqualForceFace();
                if (dian_li_xian[4] == 1)
                    drawElectricPowerLine();
            }
            prepareObjects();
            m_modified = 1;
        }
        break;
    }
    }
    set_sh_e_sh();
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
    m_editable = 1;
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
#ifdef NOAH_HOST_RESIZE         /* files keep the origin: the device's at any size */
    CENTRX = 320 / 2;
    CENTRY = 214 / 2;
#else
    CENTRX = width() / 2;
    CENTRY = height() / 2;
#endif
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
        (fabs((double)(m_pressX - m_x)) > 2.0 || fabs((double)(m_pressY - m_y)) > 2.0))
        m_longPressTimer->stop();
    if (m_editable == 1 && creat_key != 0 && adjust_key == 0) {
        moveObject();
        m_modified = 1;
    } else if (m_pressed == 1 && m_editable == 1 && creat_key == 0 && adjust_key != 0 &&
               (!m_longPressTimer->isActive() ||
                fabs((double)(m_pressX - m_x)) > 2.0 || fabs((double)(m_pressY - m_y)) > 2.0)) {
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
    m_pauseRequest = 0;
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
    } else if (r == 3 || m_pauseRequest == 1) {
        p.end();
        emit paused();
    } else {
        p.end();
        repaint(0, 0, width(), height(), false);
        emit stepRepaint();
    }
}

/* Delete the selected object together with its variables; jian_qie (cut)
 * skips the question. */
void VLMCanvasView::deleteObject()
{
    if (adjust_key <= 0)
        return;
    int i;
    switch (adjust_key) {
    case 1:
        delete_s_obj(PHY_NO);
        break;
    case 2:
        if (jian_qie == 1) {
            adjust_key = 0;
            for (i = 0; i < myallbl.num; i++) {
                if (front_dot_end(0, myallbl.b[i].name) == EE_name[PHY_NO]) {
                    myallbl.deletebl(i);
                    i--;
                }
            }
            sub_struct[sub_struct_name_to_index(EE_name[PHY_NO])]->i0 = 0;
            sub_struct[sub_struct_name_to_index(EE_name[PHY_NO])]->s124 = "";
            deal_sub_struct_data();
            EE_name[PHY_NO] = "";
            deal_ee_data();
            jian_qie = 0;
        } else {
            if (NK2MessageBox::query("", tr(s_msgConfirmDelete), tr("\xca\xc7"), tr("\xb7\xf1"), this)) {   /* 是 / 否 */
                adjust_key = 0;
                for (i = 0; i < myallbl.num; i++) {
                    if (front_dot_end(0, myallbl.b[i].name) == EE_name[PHY_NO]) {
                        myallbl.deletebl(i);
                        i--;
                    }
                }
                sub_struct[sub_struct_name_to_index(EE_name[PHY_NO])]->i0 = 0;
                sub_struct[sub_struct_name_to_index(EE_name[PHY_NO])]->s124 = "";
                deal_sub_struct_data();
                EE_name[PHY_NO] = "";
                deal_ee_data();
                if (deng_shi_mian[4] == 1)
                    drawEqualForceFace();
                if (dian_li_xian[4] == 1)
                    drawElectricPowerLine();
            }
        }
        break;
    case 3:
        if (jian_qie == 1) {
            adjust_key = 0;
            for (i = 0; i < myallbl.num; i++) {
                if (front_dot_end(0, myallbl.b[i].name) == EA_name[PHY_NO]) {
                    myallbl.deletebl(i);
                    i--;
                }
            }
            sub_struct[sub_struct_name_to_index(EA_name[PHY_NO])]->i0 = 0;
            sub_struct[sub_struct_name_to_index(EA_name[PHY_NO])]->s124 = "";
            deal_sub_struct_data();
            EA_name[PHY_NO] = "";
            deal_ea_data();
            jian_qie = 0;
        } else {
            if (NK2MessageBox::query("", tr(s_msgConfirmDelete), tr("\xca\xc7"), tr("\xb7\xf1"), this)) {   /* 是 / 否 */
                adjust_key = 0;
                for (i = 0; i < myallbl.num; i++) {
                    if (front_dot_end(0, myallbl.b[i].name) == EA_name[PHY_NO]) {
                        myallbl.deletebl(i);
                        i--;
                    }
                }
                sub_struct[sub_struct_name_to_index(EA_name[PHY_NO])]->i0 = 0;
                sub_struct[sub_struct_name_to_index(EA_name[PHY_NO])]->s124 = "";
                deal_sub_struct_data();
                EA_name[PHY_NO] = "";
                deal_ea_data();
            }
        }
        break;
    case 5:
        if (jian_qie == 1) {
            adjust_key = 0;
            for (i = 0; i < myallbl.num; i++) {
                if (front_dot_end(0, myallbl.b[i].name) == BA_name[PHY_NO]) {
                    myallbl.deletebl(i);
                    i--;
                }
            }
            sub_struct[sub_struct_name_to_index(BA_name[PHY_NO])]->i0 = 0;
            sub_struct[sub_struct_name_to_index(BA_name[PHY_NO])]->s124 = "";
            deal_sub_struct_data();
            BA_name[PHY_NO] = "";
            deal_ba_data();
            jian_qie = 0;
        } else {
            if (NK2MessageBox::query("", tr(s_msgConfirmDelete), tr("\xca\xc7"), tr("\xb7\xf1"), this)) {   /* 是 / 否 */
                adjust_key = 0;
                for (i = 0; i < myallbl.num; i++) {
                    if (front_dot_end(0, myallbl.b[i].name) == BA_name[PHY_NO]) {
                        myallbl.deletebl(i);
                        i--;
                    }
                }
                sub_struct[sub_struct_name_to_index(BA_name[PHY_NO])]->i0 = 0;
                sub_struct[sub_struct_name_to_index(BA_name[PHY_NO])]->s124 = "";
                deal_sub_struct_data();
                BA_name[PHY_NO] = "";
                deal_ba_data();
            }
        }
        break;
    case 6:
        if (jian_qie == 1) {
            adjust_key = 0;
            for (i = 0; i < myallbl.num; i++) {
                if (front_dot_end(0, myallbl.b[i].name) == MMM_name[PHY_NO]) {
                    myallbl.deletebl(i);
                    i--;
                }
            }
            sub_struct[sub_struct_name_to_index(MMM_name[PHY_NO])]->i0 = 0;
            sub_struct[sub_struct_name_to_index(MMM_name[PHY_NO])]->s124 = "";
            deal_sub_struct_data();
            MMM_name[PHY_NO] = "";
            deal_MMM_data();
            jian_qie = 0;
        } else {
            if (NK2MessageBox::query("", tr(s_msgConfirmDelete), tr("\xca\xc7"), tr("\xb7\xf1"), this)) {   /* 是 / 否 */
                adjust_key = 0;
                for (i = 0; i < myallbl.num; i++) {
                    if (front_dot_end(0, myallbl.b[i].name) == MMM_name[PHY_NO]) {
                        myallbl.deletebl(i);
                        i--;
                    }
                }
                sub_struct[sub_struct_name_to_index(MMM_name[PHY_NO])]->i0 = 0;
                sub_struct[sub_struct_name_to_index(MMM_name[PHY_NO])]->s124 = "";
                deal_sub_struct_data();
                MMM_name[PHY_NO] = "";
                deal_MMM_data();
            }
        }
        break;
    case 7:
        if (jian_qie == 1) {
            adjust_key = 0;
            for (i = 0; i < myallbl.num; i++) {
                if (front_dot_end(0, myallbl.b[i].name) == ZZ_name[PHY_NO]) {
                    myallbl.deletebl(i);
                    i--;
                }
            }
            sub_struct[sub_struct_name_to_index(ZZ_name[PHY_NO])]->i0 = 0;
            sub_struct[sub_struct_name_to_index(ZZ_name[PHY_NO])]->s124 = "";
            deal_sub_struct_data();
            ZZ_name[PHY_NO] = "";
            deal_zz_data();
            jian_qie = 0;
        } else {
            if (NK2MessageBox::query("", tr(s_msgConfirmDelete), tr("\xca\xc7"), tr("\xb7\xf1"), this)) {   /* 是 / 否 */
                adjust_key = 0;
                for (i = 0; i < myallbl.num; i++) {
                    if (front_dot_end(0, myallbl.b[i].name) == ZZ_name[PHY_NO]) {
                        myallbl.deletebl(i);
                        i--;
                    }
                }
                sub_struct[sub_struct_name_to_index(ZZ_name[PHY_NO])]->i0 = 0;
                sub_struct[sub_struct_name_to_index(ZZ_name[PHY_NO])]->s124 = "";
                deal_sub_struct_data();
                ZZ_name[PHY_NO] = "";
                deal_zz_data();
            }
        }
        break;
    case 12:
        if (jian_qie == 1) {
            adjust_key = 0;
            for (i = 0; i < myallbl.num; i++) {
                if (front_dot_end(0, myallbl.b[i].name) == TH_name[PHY_NO]) {
                    myallbl.deletebl(i);
                    i--;
                }
            }
            sub_struct[sub_struct_name_to_index(TH_name[PHY_NO])]->i0 = 0;
            sub_struct[sub_struct_name_to_index(TH_name[PHY_NO])]->s124 = "";
            deal_sub_struct_data();
            TH_name[PHY_NO] = "";
            deal_th_data();
            jian_qie = 0;
        } else {
            if (NK2MessageBox::query("", tr(s_msgConfirmDelete), tr("\xca\xc7"), tr("\xb7\xf1"), this)) {   /* 是 / 否 */
                adjust_key = 0;
                for (i = 0; i < myallbl.num; i++) {
                    if (front_dot_end(0, myallbl.b[i].name) == TH_name[PHY_NO]) {
                        myallbl.deletebl(i);
                        i--;
                    }
                }
                sub_struct[sub_struct_name_to_index(TH_name[PHY_NO])]->i0 = 0;
                sub_struct[sub_struct_name_to_index(TH_name[PHY_NO])]->s124 = "";
                deal_sub_struct_data();
                TH_name[PHY_NO] = "";
                deal_th_data();
            }
        }
        break;
    case 13:
        if (jian_qie == 1) {
            adjust_key = 0;
            for (i = 0; i < myallbl.num; i++) {
                if (front_dot_end(0, myallbl.b[i].name) == E_TH_name[PHY_NO]) {
                    myallbl.deletebl(i);
                    i--;
                }
            }
            sub_struct[sub_struct_name_to_index(E_TH_name[PHY_NO])]->i0 = 0;
            sub_struct[sub_struct_name_to_index(E_TH_name[PHY_NO])]->s124 = "";
            deal_sub_struct_data();
            E_TH_name[PHY_NO] = "";
            deal_e_th_data();
            jian_qie = 0;
        } else {
            if (NK2MessageBox::query("", tr(s_msgConfirmDelete), tr("\xca\xc7"), tr("\xb7\xf1"), this)) {   /* 是 / 否 */
                adjust_key = 0;
                for (i = 0; i < myallbl.num; i++) {
                    if (front_dot_end(0, myallbl.b[i].name) == E_TH_name[PHY_NO]) {
                        myallbl.deletebl(i);
                        i--;
                    }
                }
                sub_struct[sub_struct_name_to_index(E_TH_name[PHY_NO])]->i0 = 0;
                sub_struct[sub_struct_name_to_index(E_TH_name[PHY_NO])]->s124 = "";
                deal_sub_struct_data();
                E_TH_name[PHY_NO] = "";
                deal_e_th_data();
            }
        }
        break;
    case 14:
        if (jian_qie == 1) {
            adjust_key = 0;
            for (i = 0; i < myallbl.num; i++) {
                if (front_dot_end(0, myallbl.b[i].name) == TB_name[PHY_NO]) {
                    myallbl.deletebl(i);
                    i--;
                }
            }
            sub_struct[sub_struct_name_to_index(TB_name[PHY_NO])]->i0 = 0;
            sub_struct[sub_struct_name_to_index(TB_name[PHY_NO])]->s124 = "";
            deal_sub_struct_data();
            TB_name[PHY_NO] = "";
            deal_tb_data();
            jian_qie = 0;
        } else {
            if (NK2MessageBox::query("", tr(s_msgConfirmDelete), tr("\xca\xc7"), tr("\xb7\xf1"), this)) {   /* 是 / 否 */
                adjust_key = 0;
                for (i = 0; i < myallbl.num; i++) {
                    if (front_dot_end(0, myallbl.b[i].name) == TB_name[PHY_NO]) {
                        myallbl.deletebl(i);
                        i--;
                    }
                }
                sub_struct[sub_struct_name_to_index(TB_name[PHY_NO])]->i0 = 0;
                sub_struct[sub_struct_name_to_index(TB_name[PHY_NO])]->s124 = "";
                deal_sub_struct_data();
                TB_name[PHY_NO] = "";
                deal_tb_data();
            }
        }
        break;
    case 15:
        if (jian_qie == 1) {
            adjust_key = 0;
            for (i = 0; i < myallbl.num; i++) {
                if (front_dot_end(0, myallbl.b[i].name) == CT_name[PHY_NO]) {
                    myallbl.deletebl(i);
                    i--;
                }
            }
            sub_struct[sub_struct_name_to_index(CT_name[PHY_NO])]->i0 = 0;
            sub_struct[sub_struct_name_to_index(CT_name[PHY_NO])]->s124 = "";
            deal_sub_struct_data();
            CT_name[PHY_NO] = "";
            deal_ct_data();
            jian_qie = 0;
        } else {
            if (NK2MessageBox::query("", tr(s_msgConfirmDelete), tr("\xca\xc7"), tr("\xb7\xf1"), this)) {   /* 是 / 否 */
                adjust_key = 0;
                for (i = 0; i < myallbl.num; i++) {
                    if (front_dot_end(0, myallbl.b[i].name) == CT_name[PHY_NO]) {
                        myallbl.deletebl(i);
                        i--;
                    }
                }
                sub_struct[sub_struct_name_to_index(CT_name[PHY_NO])]->i0 = 0;
                sub_struct[sub_struct_name_to_index(CT_name[PHY_NO])]->s124 = "";
                deal_sub_struct_data();
                CT_name[PHY_NO] = "";
                deal_ct_data();
            }
        }
        break;
    case 16:
        if (jian_qie == 1) {
            adjust_key = 0;
            for (i = 0; i < myallbl.num; i++) {
                if (front_dot_end(0, myallbl.b[i].name) == SH_name[PHY_NO]) {
                    myallbl.deletebl(i);
                    i--;
                }
            }
            sub_struct[sub_struct_name_to_index(SH_name[PHY_NO])]->i0 = 0;
            sub_struct[sub_struct_name_to_index(SH_name[PHY_NO])]->s124 = "";
            deal_sub_struct_data();
            SH_name[PHY_NO] = "";
            deal_sh_data();
            jian_qie = 0;
        } else {
            if (NK2MessageBox::query("", tr(s_msgConfirmDelete), tr("\xca\xc7"), tr("\xb7\xf1"), this)) {   /* 是 / 否 */
                adjust_key = 0;
                for (i = 0; i < myallbl.num; i++) {
                    if (front_dot_end(0, myallbl.b[i].name) == SH_name[PHY_NO]) {
                        myallbl.deletebl(i);
                        i--;
                    }
                }
                sub_struct[sub_struct_name_to_index(SH_name[PHY_NO])]->i0 = 0;
                sub_struct[sub_struct_name_to_index(SH_name[PHY_NO])]->s124 = "";
                deal_sub_struct_data();
                SH_name[PHY_NO] = "";
                deal_sh_data();
            }
        }
        break;
    case 17:
        if (jian_qie == 1) {
            adjust_key = 0;
            for (i = 0; i < myallbl.num; i++) {
                if (front_dot_end(0, myallbl.b[i].name) == E_SH_name[PHY_NO]) {
                    myallbl.deletebl(i);
                    i--;
                }
            }
            sub_struct[sub_struct_name_to_index(E_SH_name[PHY_NO])]->i0 = 0;
            sub_struct[sub_struct_name_to_index(E_SH_name[PHY_NO])]->s124 = "";
            deal_sub_struct_data();
            E_SH_name[PHY_NO] = "";
            deal_e_sh_data();
            jian_qie = 0;
        } else {
            if (NK2MessageBox::query("", tr(s_msgConfirmDelete), tr("\xca\xc7"), tr("\xb7\xf1"), this)) {   /* 是 / 否 */
                adjust_key = 0;
                for (i = 0; i < myallbl.num; i++) {
                    if (front_dot_end(0, myallbl.b[i].name) == E_SH_name[PHY_NO]) {
                        myallbl.deletebl(i);
                        i--;
                    }
                }
                sub_struct[sub_struct_name_to_index(E_SH_name[PHY_NO])]->i0 = 0;
                sub_struct[sub_struct_name_to_index(E_SH_name[PHY_NO])]->s124 = "";
                deal_sub_struct_data();
                E_SH_name[PHY_NO] = "";
                deal_e_sh_data();
            }
        }
        break;
    case 18:
        if (jian_qie == 1) {
            adjust_key = 0;
            for (i = 0; i < myallbl.num; i++) {
                if (front_dot_end(0, myallbl.b[i].name) == GAN_name[PHY_NO]) {
                    myallbl.deletebl(i);
                    i--;
                }
            }
            sub_struct[sub_struct_name_to_index(GAN_name[PHY_NO])]->i0 = 0;
            sub_struct[sub_struct_name_to_index(GAN_name[PHY_NO])]->s124 = "";
            deal_sub_struct_data();
            GAN_name[PHY_NO] = "";
            deal_gan_data();
            jian_qie = 0;
        } else {
            if (NK2MessageBox::query("", tr(s_msgConfirmDelete), tr("\xca\xc7"), tr("\xb7\xf1"), this)) {   /* 是 / 否 */
                adjust_key = 0;
                for (i = 0; i < myallbl.num; i++) {
                    if (front_dot_end(0, myallbl.b[i].name) == GAN_name[PHY_NO]) {
                        myallbl.deletebl(i);
                        i--;
                    }
                }
                sub_struct[sub_struct_name_to_index(GAN_name[PHY_NO])]->i0 = 0;
                sub_struct[sub_struct_name_to_index(GAN_name[PHY_NO])]->s124 = "";
                deal_sub_struct_data();
                GAN_name[PHY_NO] = "";
                deal_gan_data();
            }
        }
        break;
    case 19:
        if (jian_qie == 1) {
            adjust_key = 0;
            for (i = 0; i < myallbl.num; i++) {
                if (front_dot_end(0, myallbl.b[i].name) == E_GAN_name[PHY_NO]) {
                    myallbl.deletebl(i);
                    i--;
                }
            }
            sub_struct[sub_struct_name_to_index(E_GAN_name[PHY_NO])]->i0 = 0;
            sub_struct[sub_struct_name_to_index(E_GAN_name[PHY_NO])]->s124 = "";
            deal_sub_struct_data();
            E_GAN_name[PHY_NO] = "";
            deal_e_gan_data();
            jian_qie = 0;
        } else {
            if (NK2MessageBox::query("", tr(s_msgConfirmDelete), tr("\xca\xc7"), tr("\xb7\xf1"), this)) {   /* 是 / 否 */
                adjust_key = 0;
                for (i = 0; i < myallbl.num; i++) {
                    if (front_dot_end(0, myallbl.b[i].name) == E_GAN_name[PHY_NO]) {
                        myallbl.deletebl(i);
                        i--;
                    }
                }
                sub_struct[sub_struct_name_to_index(E_GAN_name[PHY_NO])]->i0 = 0;
                sub_struct[sub_struct_name_to_index(E_GAN_name[PHY_NO])]->s124 = "";
                deal_sub_struct_data();
                E_GAN_name[PHY_NO] = "";
                deal_e_gan_data();
            }
        }
        break;
    case 20:
        if (jian_qie == 1) {
            adjust_key = 0;
            for (i = 0; i < myallbl.num; i++) {
                if (front_dot_end(0, myallbl.b[i].name) == ding_zi[PHY_NO].s24) {
                    myallbl.deletebl(i);
                    i--;
                }
            }
            sub_struct[sub_struct_name_to_index(ding_zi[PHY_NO].s24)]->i0 = 0;
            sub_struct[sub_struct_name_to_index(ding_zi[PHY_NO].s24)]->s124 = "";
            deal_sub_struct_data();
            ding_zi[PHY_NO].s24 = "";
            ding_zi[PHY_NO].i0 = 0;
            deal_ding_zi_data();
            jian_qie = 0;
        } else {
            if (NK2MessageBox::query("", tr(s_msgConfirmDelete), tr("\xca\xc7"), tr("\xb7\xf1"), this)) {   /* 是 / 否 */
                adjust_key = 0;
                for (i = 0; i < myallbl.num; i++) {
                    if (front_dot_end(0, myallbl.b[i].name) == ding_zi[PHY_NO].s24) {
                        myallbl.deletebl(i);
                        i--;
                    }
                }
                sub_struct[sub_struct_name_to_index(ding_zi[PHY_NO].s24)]->i0 = 0;
                sub_struct[sub_struct_name_to_index(ding_zi[PHY_NO].s24)]->s124 = "";
                deal_sub_struct_data();
                ding_zi[PHY_NO].s24 = "";
                ding_zi[PHY_NO].i0 = 0;
                deal_ding_zi_data();
            }
        }
        break;
    case 21:
        if (jian_qie == 1) {
            adjust_key = 0;
            for (i = 0; i < myallbl.num; i++) {
                if (front_dot_end(0, myallbl.b[i].name) == hua_lun[PHY_NO].s28) {
                    myallbl.deletebl(i);
                    i--;
                }
            }
            sub_struct[sub_struct_name_to_index(hua_lun[PHY_NO].s28)]->i0 = 0;
            sub_struct[sub_struct_name_to_index(hua_lun[PHY_NO].s28)]->s124 = "";
            deal_sub_struct_data();
            hua_lun[PHY_NO].s28 = "";
            hua_lun[PHY_NO].i0 = 0;
            deal_hua_lun_data();
            jian_qie = 0;
        } else {
            if (NK2MessageBox::query("", tr(s_msgConfirmDelete), tr("\xca\xc7"), tr("\xb7\xf1"), this)) {   /* 是 / 否 */
                adjust_key = 0;
                for (i = 0; i < myallbl.num; i++) {
                    if (front_dot_end(0, myallbl.b[i].name) == hua_lun[PHY_NO].s28) {
                        myallbl.deletebl(i);
                        i--;
                    }
                }
                sub_struct[sub_struct_name_to_index(hua_lun[PHY_NO].s28)]->i0 = 0;
                sub_struct[sub_struct_name_to_index(hua_lun[PHY_NO].s28)]->s124 = "";
                deal_sub_struct_data();
                hua_lun[PHY_NO].s28 = "";
                hua_lun[PHY_NO].i0 = 0;
                deal_hua_lun_data();
            }
        }
        break;
    case 51:
        if (NK2MessageBox::query("", tr(s_msgConfirmDelete), tr("\xca\xc7"), tr("\xb7\xf1"), this)) {   /* 是 / 否 */
            gu_ding_dian[PHY_NO].i0 = 0;
            deal_gu_ding_dian();
            deal_du_liang_data();
            adjust_key = 0;
        }
        break;
    case 62:
        if (NK2MessageBox::query("", tr(s_msgConfirmDelete), tr("\xca\xc7"), tr("\xb7\xf1"), this)) {   /* 是 / 否 */
            zhu_shi[PHY_NO].s44 = "";
            zhu_shi[PHY_NO].i40 = 0;
            myallcx.deletecx(PHY_NO + 1);
            deal_zhu_shi();
            adjust_key = 0;
        }
        break;
    case 101:
    case 102:
    case 103:
    case 104:
        du_liang[PHY_NO].i0 = 0;
        deal_du_liang_data();
        adjust_key = 0;
        break;
    case 300:
        adjust_key = 0;
        fun_graph[PHY_NO].i0 = 0;
        break;
    case 1000:
        if (NK2MessageBox::query("", tr(s_msgConfirmDelete), tr("\xca\xc7"), tr("\xb7\xf1"), this)) {   /* 是 / 否 */
            zhu_shi_s[PHY_NO].i0 = 0;
            deal_zhu_shi_s_data();
            adjust_key = 0;
        }
        break;
    }
    prepareObjects();
    m_modified = 1;
    emit adjustObject(adjust_key);
}

/* A long press: with nothing selected, a menu with only 取消 (which
 * also clears the tool); on an object, 删除 or 属性. */
#ifdef NOAH_HOST_RESIZE     /* the vendor's place is for the window's on the device */
#define VLM_POPUP_AT (QPoint(m_x + 10, m_y + 20) + noahWindowShift(this))
#else
#define VLM_POPUP_AT QPoint(m_x + 10, m_y + 20)
#endif
void VLMCanvasView::procLongPress()
{
    m_pressed = 0;
    if (adjust_key == 0) {
        if (!m_popup) {
            m_popup = new QPopupMenu(this, 0);
            m_popup->setFont(font());
            m_popup->insertItem(tr("\xc8\xa1\xcf\xfb"), 0, -1);           /* 取消 */
        }
        if (m_popup->exec(VLM_POPUP_AT, 0) == 0) {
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
        int r = m_popup->exec(VLM_POPUP_AT, 0);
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
        myallbl.b[myallbl.num].text = objName + " " + texts[i];
        myallbl.b[myallbl.num].name = names[i];
        i++;
        myallbl.num++;
        if (i == n)
            return;
    }
    NK2MessageBox::warning(this, QString(""), tr(s_msgTooManyVars.latin1()),
                           QString::null, QString::null, QString::null, 0, -1);
}

/* Drag what findObject found to the pointer: m_corner 0 moves it, 1..4 is
 * the grabbed corner or end. adjust_key -1 moves the origin. */
void VLMCanvasView::adjustObject()
{
    int x = m_x;
    int y = m_y;
    int x0 = CENTRX + x - m_pressX;
    int y0 = CENTRY + y - m_pressY;
    int w, h;
    switch (adjust_key) {
    case -1:
        if (x0 < 0)
            x0 = 0;
        else if (x0 > width())
            x0 = width();
        if (y0 < 0)
            y0 = 0;
        else if (y0 > height())
            y0 = height();
        if (x0 != CENTRX || y0 != CENTRY) {
            CENTRX = x0;
            CENTRY = y0;
            m_coord->drawPixmap();
            m_pressX = x;
            m_pressY = y;
        }
        break;
    case 51:
        m_pressX = x - m_grabX;
        m_pressY = y - m_grabY;
        gu_ding_dian[PHY_NO].d8 = (m_pressX - CENTRX) * ENLARGE;
        gu_ding_dian[PHY_NO].d16 = (CENTRY - m_pressY) * ENLARGE;
        break;
    case 52: {
        if (gu_ding_dian[PHY_NO].i48 == 0)
            break;
        m_pressX = x - m_grabX;
        m_pressY = y - m_grabY;
        double px = ((m_pressX - CENTRX) * ENLARGE - gu_ding_dian[PHY_NO].d8) / ENLARGE;
        double py = ((CENTRY - m_pressY) * ENLARGE - gu_ding_dian[PHY_NO].d16) / ENLARGE;
        if (gu_ding_dian[PHY_NO].i44 == 0) {
            if (!(gu_ding_dian[PHY_NO].s92 == "0")) {
                myallbl.b[myallbl.nametoindex(gu_ding_dian[PHY_NO].s92)].value = QString::number(px / 20 * gu_ding_dian[PHY_NO].d32);
                myallbl.b[myallbl.nametoindex(gu_ding_dian[PHY_NO].s92)].s64 = myallbl.b[myallbl.nametoindex(gu_ding_dian[PHY_NO].s92)].value;
            }
            if (!(gu_ding_dian[PHY_NO].s96 == "0")) {
                myallbl.b[myallbl.nametoindex(gu_ding_dian[PHY_NO].s96)].value = QString::number(py / 20 * gu_ding_dian[PHY_NO].d32);
                myallbl.b[myallbl.nametoindex(gu_ding_dian[PHY_NO].s96)].s64 = myallbl.b[myallbl.nametoindex(gu_ding_dian[PHY_NO].s96)].value;
            }
        } else {
            if (!(gu_ding_dian[PHY_NO].s92 == "0")) {
                double r = sqrt(pow(px, 2) + pow(py, 2)) / 20;
                myallbl.b[myallbl.nametoindex(gu_ding_dian[PHY_NO].s92)].value = QString::number(r * gu_ding_dian[PHY_NO].d32);
                myallbl.b[myallbl.nametoindex(gu_ding_dian[PHY_NO].s92)].s64 = myallbl.b[myallbl.nametoindex(gu_ding_dian[PHY_NO].s92)].value;
            }
            if (!(gu_ding_dian[PHY_NO].s96 == "0")) {
                double rad = xy_to_rad(px, py);
                myallbl.b[myallbl.nametoindex(gu_ding_dian[PHY_NO].s96)].value = QString::number(rad);
                myallbl.b[myallbl.nametoindex(gu_ding_dian[PHY_NO].s96)].s64 = myallbl.b[myallbl.nametoindex(gu_ding_dian[PHY_NO].s96)].value;
            }
        }
        write_bl_back();
        break;
    }
    case 1:
        if (m_corner == 0) {
            m_pressX = x - m_grabX;
            m_pressY = y - m_grabY;
            s_obj[PHY_NO].d232 = (m_pressX - CENTRX) * ENLARGE;
            s_obj[PHY_NO].d240 = (CENTRY - m_pressY) * ENLARGE;
        } else {
            if (s_obj[PHY_NO].i0 == 3) {
                w = 0;
                h = 0;
                if (m_corner == 1) {
                    double dx = (m_pressX - x) * ENLARGE;
                    double dy = (m_pressY - y) * ENLARGE;
                    m_pressX = x;
                    m_pressY = y;
                    double nw = dx + s_obj[PHY_NO].d8;
                    double nh = dy + s_obj[PHY_NO].d16;
                    if (nw / ENLARGE > 20 && nh / ENLARGE > 5 && nw / ENLARGE < 800 && nh / ENLARGE < 600) {
                        s_obj[PHY_NO].d8 = nw;
                        s_obj[PHY_NO].d16 = nh;
                        s_obj[PHY_NO].d232 += -dx / 2;
                        s_obj[PHY_NO].d240 += dy / 2;
                        w = (int)(nw / ENLARGE);
                        h = (int)(nh / ENLARGE);
                        s_obj[PHY_NO].i384 = 1;
                        s_obj[PHY_NO].i388 = -w / 2;
                        s_obj[PHY_NO].i392 = -h / 2;
                        s_obj[PHY_NO].i396 = w - w / 2;
                        s_obj[PHY_NO].i400 = h - h / 2;
                    }
                }
                if (m_corner == 2) {
                    double dx = (x - m_pressX) * ENLARGE;
                    double dy = (m_pressY - y) * ENLARGE;
                    m_pressX = x;
                    m_pressY = y;
                    double nw = dx + s_obj[PHY_NO].d8;
                    double nh = dy + s_obj[PHY_NO].d16;
                    if (nw / ENLARGE > 20 && nh / ENLARGE > 5 && nw / ENLARGE < 800 && nh / ENLARGE < 600) {
                        s_obj[PHY_NO].d8 = nw;
                        s_obj[PHY_NO].d16 = nh;
                        s_obj[PHY_NO].d232 += dx / 2;
                        s_obj[PHY_NO].d240 += dy / 2;
                        w = (int)(nw / ENLARGE);
                        h = (int)(nh / ENLARGE);
                        s_obj[PHY_NO].i384 = 1;
                        s_obj[PHY_NO].i388 = -w / 2;
                        s_obj[PHY_NO].i392 = -h / 2;
                        s_obj[PHY_NO].i396 = w - w / 2;
                        s_obj[PHY_NO].i400 = h - h / 2;
                    }
                }
                if (m_corner == 3) {
                    double dx = (m_pressX - x) * ENLARGE;
                    double dy = (y - m_pressY) * ENLARGE;
                    m_pressX = x;
                    m_pressY = y;
                    double nw = dx + s_obj[PHY_NO].d8;
                    double nh = dy + s_obj[PHY_NO].d16;
                    if (nw / ENLARGE > 20 && nh / ENLARGE > 5 && nw / ENLARGE < 800 && nh / ENLARGE < 600) {
                        s_obj[PHY_NO].d8 = nw;
                        s_obj[PHY_NO].d16 = nh;
                        s_obj[PHY_NO].d232 += -dx / 2;
                        s_obj[PHY_NO].d240 += -dy / 2;
                        w = (int)(nw / ENLARGE);
                        h = (int)(nh / ENLARGE);
                        s_obj[PHY_NO].i384 = 1;
                        s_obj[PHY_NO].i388 = -w / 2;
                        s_obj[PHY_NO].i392 = -h / 2;
                        s_obj[PHY_NO].i396 = w - w / 2;
                        s_obj[PHY_NO].i400 = h - h / 2;
                    }
                }
                if (m_corner == 4) {
                    double dx = (x - m_pressX) * ENLARGE;
                    double dy = (y - m_pressY) * ENLARGE;
                    m_pressX = x;
                    m_pressY = y;
                    double nw = dx + s_obj[PHY_NO].d8;
                    double nh = dy + s_obj[PHY_NO].d16;
                    if (nw / ENLARGE > 20 && nh / ENLARGE > 5 && nw / ENLARGE < 800 && nh / ENLARGE < 600) {
                        s_obj[PHY_NO].d8 = nw;
                        s_obj[PHY_NO].d16 = nh;
                        s_obj[PHY_NO].d232 += dx / 2;
                        s_obj[PHY_NO].d240 += -dy / 2;
                        w = (int)(nw / ENLARGE);
                        h = (int)(nh / ENLARGE);
                        s_obj[PHY_NO].i384 = 1;
                        s_obj[PHY_NO].i388 = -w / 2;
                        s_obj[PHY_NO].i392 = -h / 2;
                        s_obj[PHY_NO].i396 = w - w / 2;
                        s_obj[PHY_NO].i400 = h - h / 2;
                    }
                }
                if (w != 0 && h != 0) {
                    bitmap[PHY_NO] = DrawBoard(w, h);
                    bitmap_flash[PHY_NO] = DrawBoard(w, h);
                    makeTransparentImg(&bitmap_flash[PHY_NO], 0.55);
                }
            }
            if (s_obj[PHY_NO].i0 == 4) {
                double dx, dy;
                w = 0;
                h = 0;
                QPoint p[3];
                if (m_corner == 1) {
                    dx = (m_pressX - x) * ENLARGE;
                    dy = (y - m_pressY) * ENLARGE;
                    m_pressX = x;
                    m_pressY = y;
                    double nw = dx + s_obj[PHY_NO].d8;
                    double nh = dy + s_obj[PHY_NO].d16;
                    if (nw / ENLARGE > 20 && nh / ENLARGE > 5 && nw / ENLARGE < 800 && nh / ENLARGE < 600) {
                        s_obj[PHY_NO].d8 = nw;
                        s_obj[PHY_NO].d16 = nh;
                        if (s_obj[PHY_NO].i76 == 0) {
                            s_obj[PHY_NO].d232 += -dx / 3;
                            s_obj[PHY_NO].d240 += dy / 3 * -2;
                        } else if (s_obj[PHY_NO].i76 == 1) {
                            s_obj[PHY_NO].d232 += dx / 3 * -2;
                            s_obj[PHY_NO].d240 += dy / 3 * -2;
                        }
                        w = (int)(s_obj[PHY_NO].d8 / ENLARGE);
                        h = (int)(s_obj[PHY_NO].d16 / ENLARGE);
                        p[0].rx() = 0;
                        p[0].ry() = 0;
                        p[1].rx() = w;
                        p[1].ry() = 0;
                        if (s_obj[PHY_NO].i76 == 0) {
                            p[2].rx() = 0;
                            p[2].ry() = h;
                        } else if (s_obj[PHY_NO].i76 == 1) {
                            p[2].rx() = w;
                            p[2].ry() = h;
                        }
                        double cx, cy;
                        sjx_zhongxin_x(w - p[0].rx(), h - p[0].ry(), w - p[1].rx(), h - p[1].ry(), w - p[2].rx(), h - p[2].ry(), &cx, &cy);
                        s_obj[PHY_NO].i384 = 1;
                        s_obj[PHY_NO].i388 = (int)(-cx);
                        s_obj[PHY_NO].i392 = (int)(-cy);
                        s_obj[PHY_NO].i396 = (int)(w - cx);
                        s_obj[PHY_NO].i400 = (int)(h - cy);
                    }
                }
                if (m_corner == 2) {
                    dx = (x - m_pressX) * ENLARGE;
                    dy = (y - m_pressY) * ENLARGE;
                    m_pressX = x;
                    m_pressY = y;
                    double nw = dx + s_obj[PHY_NO].d8;
                    double nh = dy + s_obj[PHY_NO].d16;
                    if (nw / ENLARGE > 20 && nh / ENLARGE > 5 && nw / ENLARGE < 800 && nh / ENLARGE < 600) {
                        s_obj[PHY_NO].d8 = nw;
                        s_obj[PHY_NO].d16 = nh;
                        if (s_obj[PHY_NO].i76 == 0) {
                            s_obj[PHY_NO].d232 += dx / 3 * 2;
                            s_obj[PHY_NO].d240 += dy / 3 * -2;
                        } else if (s_obj[PHY_NO].i76 == 1) {
                            s_obj[PHY_NO].d232 += dx / 3;
                            s_obj[PHY_NO].d240 += dy / 3 * -2;
                        }
                        w = (int)(s_obj[PHY_NO].d8 / ENLARGE);
                        h = (int)(s_obj[PHY_NO].d16 / ENLARGE);
                        p[0].rx() = 0;
                        p[0].ry() = 0;
                        p[1].rx() = w;
                        p[1].ry() = 0;
                        if (s_obj[PHY_NO].i76 == 0) {
                            p[2].rx() = 0;
                            p[2].ry() = h;
                        } else if (s_obj[PHY_NO].i76 == 1) {
                            p[2].rx() = w;
                            p[2].ry() = h;
                        }
                        double cx, cy;
                        sjx_zhongxin_x(w - p[0].rx(), h - p[0].ry(), w - p[1].rx(), h - p[1].ry(), w - p[2].rx(), h - p[2].ry(), &cx, &cy);
                        s_obj[PHY_NO].i384 = 1;
                        s_obj[PHY_NO].i388 = (int)(-cx);
                        s_obj[PHY_NO].i392 = (int)(-cy);
                        s_obj[PHY_NO].i396 = (int)(w - cx);
                        s_obj[PHY_NO].i400 = (int)(h - cy);
                    }
                }
                if (m_corner == 3) {
                    if (s_obj[PHY_NO].i76 == 0)
                        dx = (x - m_pressX) * ENLARGE;
                    else if (s_obj[PHY_NO].i76 == 1)
                        dx = (m_pressX - x) * ENLARGE;
                    dy = (m_pressY - y) * ENLARGE;
                    m_pressX = x;
                    m_pressY = y;
                    double nw = dx + s_obj[PHY_NO].d8;
                    double nh = dy + s_obj[PHY_NO].d16;
                    if (nw / ENLARGE > 20 && nh / ENLARGE > 5 && nw / ENLARGE < 800 && nh / ENLARGE < 600) {
                        s_obj[PHY_NO].d8 = nw;
                        s_obj[PHY_NO].d16 = nh;
                        if (s_obj[PHY_NO].i76 == 0) {
                            s_obj[PHY_NO].d232 += dx / 3 * 2;
                            s_obj[PHY_NO].d240 += dy / 3;
                        } else if (s_obj[PHY_NO].i76 == 1) {
                            s_obj[PHY_NO].d232 += dx / 3 * -2;
                            s_obj[PHY_NO].d240 += dy / 3;
                        }
                        w = (int)(s_obj[PHY_NO].d8 / ENLARGE);
                        h = (int)(s_obj[PHY_NO].d16 / ENLARGE);
                        p[0].rx() = 0;
                        p[0].ry() = 0;
                        p[1].rx() = w;
                        p[1].ry() = 0;
                        if (s_obj[PHY_NO].i76 == 0) {
                            p[2].rx() = 0;
                            p[2].ry() = h;
                        } else if (s_obj[PHY_NO].i76 == 1) {
                            p[2].rx() = w;
                            p[2].ry() = h;
                        }
                        double cx, cy;
                        sjx_zhongxin_x(w - p[0].rx(), h - p[0].ry(), w - p[1].rx(), h - p[1].ry(), w - p[2].rx(), h - p[2].ry(), &cx, &cy);
                        s_obj[PHY_NO].i384 = 1;
                        s_obj[PHY_NO].i388 = (int)(-cx);
                        s_obj[PHY_NO].i392 = (int)(-cy);
                        s_obj[PHY_NO].i396 = (int)(w - cx);
                        s_obj[PHY_NO].i400 = (int)(h - cy);
                    }
                }
                if (w != 0 && h != 0) {
                    bitmap[PHY_NO] = DrawBevel(w, h, s_obj[PHY_NO].i76);
                    bitmap_flash[PHY_NO] = DrawBevel(w, h, s_obj[PHY_NO].i76);
                    makeTransparentImg(&bitmap_flash[PHY_NO], 0.55);
                }
                double a = atan2(s_obj[PHY_NO].d16, s_obj[PHY_NO].d8);
                double deg = a * 180 / M_PI;
                if (s_obj[PHY_NO].i76 == 0)
                    s_obj[PHY_NO].d56 = deg;
                else if (s_obj[PHY_NO].i76 == 1)
                    s_obj[PHY_NO].d64 = deg;
                for (int i = 0; i < 50; i++) {
                    if (s_obj[i].i0 == 0)
                        break;
                    if (i == PHY_NO)
                        continue;
                    if (s_obj[i].i72 == PHY_NO && s_obj[i].i0 == 2) {
                        s_obj[i].i76 = s_obj[PHY_NO].i76;
                        double c, n;
                        if (s_obj[PHY_NO].i76 == 0) {
                            s_obj[i].d56 = s_obj[PHY_NO].d56;
                            c = cos(a);
                            n = sin(a);
                        } else {
                            s_obj[i].d64 = s_obj[PHY_NO].d64;
                            c = cos(a);
                            n = sin(a);
                        }
                        double bw = s_obj[i].d8;
                        double bh = s_obj[i].d16;
                        double w = (bw * c + bh * n) / ENLARGE;
                        double h = (bw * n + bh * c) / ENLARGE;
                        double x0 = -w / 2;
                        double y0 = -h / 2;
                        s_obj[i].i384 = 1;
                        s_obj[i].i388 = (int)x0;
                        s_obj[i].i392 = (int)y0;
                        s_obj[i].i396 = (int)(w + x0);
                        s_obj[i].i400 = (int)(h + y0);
                        bw = bw / ENLARGE;
                        bh = bh / ENLARGE;
                        bitmap[i] = DrawBlock(bw, bh, deg, s_obj[i].i76);
                        bitmap_flash[i] = DrawBlock(bw, bh, deg, s_obj[i].i76);
                        makeTransparentImg(&bitmap_flash[i], 0.55);
                    }
                }
            }
        }
        break;
    case 2:
        m_pressX = x - m_grabX;
        m_pressY = y - m_grabY;
        EE[PHY_NO][0] = (m_pressX - CENTRX) * ENLARGE;
        EE[PHY_NO][1] = (CENTRY - m_pressY) * ENLARGE;
        break;
    case 3:
        if (m_corner == 0) {
            m_pressX = x - m_grabX;
            m_pressY = y - m_grabY;
            double w = EA[PHY_NO][2] - EA[PHY_NO][0];
            double h = EA[PHY_NO][3] - EA[PHY_NO][1];
            EA[PHY_NO][0] = (m_pressX - CENTRX) * ENLARGE;
            EA[PHY_NO][1] = (CENTRY - m_pressY) * ENLARGE;
            EA[PHY_NO][2] = EA[PHY_NO][0] + w;
            EA[PHY_NO][3] = EA[PHY_NO][1] + h;
        }
        if (m_corner == 1) {
            m_pressX = x - m_grabX;
            m_pressY = y - m_grabY;
            EA[PHY_NO][0] = (m_pressX - CENTRX) * ENLARGE;
            EA[PHY_NO][3] = (CENTRY - m_pressY) * ENLARGE;
        }
        if (m_corner == 2) {
            m_pressX = x - m_grabX;
            m_pressY = y - m_grabY;
            EA[PHY_NO][2] = (m_pressX - CENTRX) * ENLARGE;
            EA[PHY_NO][3] = (CENTRY - m_pressY) * ENLARGE;
        }
        if (m_corner == 3) {
            m_pressX = x - m_grabX;
            m_pressY = y - m_grabY;
            EA[PHY_NO][0] = (m_pressX - CENTRX) * ENLARGE;
            EA[PHY_NO][1] = (CENTRY - m_pressY) * ENLARGE;
        }
        if (m_corner == 4) {
            m_pressX = x - m_grabX;
            m_pressY = y - m_grabY;
            EA[PHY_NO][2] = (m_pressX - CENTRX) * ENLARGE;
            EA[PHY_NO][1] = (CENTRY - m_pressY) * ENLARGE;
        }
        if (EA[PHY_NO][2] < EA[PHY_NO][0]) {
            double t = EA[PHY_NO][0];
            EA[PHY_NO][0] = EA[PHY_NO][2];
            EA[PHY_NO][2] = t;
            if (m_corner == 1)
                m_corner = 2;
            else if (m_corner == 2)
                m_corner = 1;
            if (m_corner == 3)
                m_corner = 4;
            else if (m_corner == 4)
                m_corner = 3;
        }
        if (EA[PHY_NO][3] < EA[PHY_NO][1]) {
            double t = EA[PHY_NO][1];
            EA[PHY_NO][1] = EA[PHY_NO][3];
            EA[PHY_NO][3] = t;
            if (m_corner == 1)
                m_corner = 3;
            else if (m_corner == 3)
                m_corner = 1;
            if (m_corner == 2)
                m_corner = 4;
            else if (m_corner == 4)
                m_corner = 2;
        }
        break;
    case 5:
        if (m_corner == 0) {
            m_pressX = x - m_grabX;
            m_pressY = y - m_grabY;
            double w = BA[PHY_NO][2] - BA[PHY_NO][0];
            double h = BA[PHY_NO][3] - BA[PHY_NO][1];
            BA[PHY_NO][0] = (m_pressX - CENTRX) * ENLARGE;
            BA[PHY_NO][1] = (CENTRY - m_pressY) * ENLARGE;
            BA[PHY_NO][2] = BA[PHY_NO][0] + w;
            BA[PHY_NO][3] = BA[PHY_NO][1] + h;
        }
        if (fabs(BA[PHY_NO][4]) < 5) {
            if (m_corner == 1) {
                m_pressX = x - m_grabX;
                m_pressY = y - m_grabY;
                BA[PHY_NO][0] = (m_pressX - CENTRX) * ENLARGE;
                BA[PHY_NO][3] = (CENTRY - m_pressY) * ENLARGE;
            }
            if (m_corner == 2) {
                m_pressX = x - m_grabX;
                m_pressY = y - m_grabY;
                BA[PHY_NO][2] = (m_pressX - CENTRX) * ENLARGE;
                BA[PHY_NO][3] = (CENTRY - m_pressY) * ENLARGE;
            }
            if (m_corner == 3) {
                m_pressX = x - m_grabX;
                m_pressY = y - m_grabY;
                BA[PHY_NO][0] = (m_pressX - CENTRX) * ENLARGE;
                BA[PHY_NO][1] = (CENTRY - m_pressY) * ENLARGE;
            }
            if (m_corner == 4) {
                m_pressX = x - m_grabX;
                m_pressY = y - m_grabY;
                BA[PHY_NO][2] = (m_pressX - CENTRX) * ENLARGE;
                BA[PHY_NO][1] = (CENTRY - m_pressY) * ENLARGE;
            }
            if (BA[PHY_NO][2] < BA[PHY_NO][0]) {
                double t = BA[PHY_NO][0];
                BA[PHY_NO][0] = BA[PHY_NO][2];
                BA[PHY_NO][2] = t;
                if (m_corner == 1)
                    m_corner = 2;
                else if (m_corner == 2)
                    m_corner = 1;
                if (m_corner == 3)
                    m_corner = 4;
                else if (m_corner == 4)
                    m_corner = 3;
            }
            if (BA[PHY_NO][3] < BA[PHY_NO][1]) {
                double t = BA[PHY_NO][1];
                BA[PHY_NO][1] = BA[PHY_NO][3];
                BA[PHY_NO][3] = t;
                if (m_corner == 1)
                    m_corner = 3;
                else if (m_corner == 3)
                    m_corner = 1;
                if (m_corner == 2)
                    m_corner = 4;
                else if (m_corner == 4)
                    m_corner = 2;
            }
        } else {
            if (m_corner == 1) {
                m_pressX = x - m_grabX;
                m_pressY = y - m_grabY;
                BA[PHY_NO][0] = (m_pressX - CENTRX) * ENLARGE;
                BA[PHY_NO][3] = (CENTRY - m_pressY) * ENLARGE;
                double w = fabs(BA[PHY_NO][0] - BA[PHY_NO][2]);
                double h = fabs(BA[PHY_NO][3] - BA[PHY_NO][1]);
                if (h < w)
                    w = h;
                else
                    h = w;
                BA[PHY_NO][0] = BA[PHY_NO][2] - w;
                BA[PHY_NO][3] = BA[PHY_NO][1] + h;
            }
            if (m_corner == 2) {
                m_pressX = x - m_grabX;
                m_pressY = y - m_grabY;
                BA[PHY_NO][2] = (m_pressX - CENTRX) * ENLARGE;
                BA[PHY_NO][3] = (CENTRY - m_pressY) * ENLARGE;
                double w = fabs(BA[PHY_NO][0] - BA[PHY_NO][2]);
                double h = fabs(BA[PHY_NO][3] - BA[PHY_NO][1]);
                if (h < w)
                    w = h;
                else
                    h = w;
                BA[PHY_NO][2] = BA[PHY_NO][0] + w;
                BA[PHY_NO][3] = BA[PHY_NO][1] + h;
            }
            if (m_corner == 3) {
                m_pressX = x - m_grabX;
                m_pressY = y - m_grabY;
                BA[PHY_NO][0] = (m_pressX - CENTRX) * ENLARGE;
                BA[PHY_NO][1] = (CENTRY - m_pressY) * ENLARGE;
                double w = fabs(BA[PHY_NO][0] - BA[PHY_NO][2]);
                double h = fabs(BA[PHY_NO][3] - BA[PHY_NO][1]);
                if (h < w)
                    w = h;
                else
                    h = w;
                BA[PHY_NO][0] = BA[PHY_NO][2] - w;
                BA[PHY_NO][1] = BA[PHY_NO][3] - h;
            }
            if (m_corner == 4) {
                m_pressX = x - m_grabX;
                m_pressY = y - m_grabY;
                BA[PHY_NO][2] = (m_pressX - CENTRX) * ENLARGE;
                BA[PHY_NO][1] = (CENTRY - m_pressY) * ENLARGE;
                double w = fabs(BA[PHY_NO][0] - BA[PHY_NO][2]);
                double h = fabs(BA[PHY_NO][3] - BA[PHY_NO][1]);
                if (h < w)
                    w = h;
                else
                    h = w;
                BA[PHY_NO][2] = BA[PHY_NO][0] + w;
                BA[PHY_NO][1] = BA[PHY_NO][3] - h;
            }
            if (BA[PHY_NO][2] < BA[PHY_NO][0]) {
                double t = BA[PHY_NO][0];
                BA[PHY_NO][0] = BA[PHY_NO][2];
                BA[PHY_NO][2] = t;
                if (m_corner == 1)
                    m_corner = 2;
                else if (m_corner == 2)
                    m_corner = 1;
                if (m_corner == 3)
                    m_corner = 4;
                else if (m_corner == 4)
                    m_corner = 3;
            }
            if (BA[PHY_NO][3] < BA[PHY_NO][1]) {
                double t = BA[PHY_NO][1];
                BA[PHY_NO][1] = BA[PHY_NO][3];
                BA[PHY_NO][3] = t;
                if (m_corner == 1)
                    m_corner = 3;
                else if (m_corner == 3)
                    m_corner = 1;
                if (m_corner == 2)
                    m_corner = 4;
                else if (m_corner == 4)
                    m_corner = 2;
            }
        }
        break;
    case 6:
        m_pressX = x - m_grabX;
        m_pressY = y - m_grabY;
        MMM[PHY_NO][0] = (m_pressX - CENTRX) * ENLARGE;
        MMM[PHY_NO][1] = (CENTRY - m_pressY) * ENLARGE;
        break;
    case 7:
        if (m_corner == 0) {
            m_pressX = x - m_grabX;
            m_pressY = y - m_grabY;
            double w = ZZ[PHY_NO][2] - ZZ[PHY_NO][0];
            double h = ZZ[PHY_NO][3] - ZZ[PHY_NO][1];
            ZZ[PHY_NO][0] = (m_pressX - CENTRX) * ENLARGE;
            ZZ[PHY_NO][1] = (CENTRY - m_pressY) * ENLARGE;
            ZZ[PHY_NO][2] = ZZ[PHY_NO][0] + w;
            ZZ[PHY_NO][3] = ZZ[PHY_NO][1] + h;
        }
        if (m_corner == 1) {
            m_pressX = x - m_grabX;
            m_pressY = y - m_grabY;
            ZZ[PHY_NO][0] = (m_pressX - CENTRX) * ENLARGE;
            ZZ[PHY_NO][3] = (CENTRY - m_pressY) * ENLARGE;
        }
        if (m_corner == 2) {
            m_pressX = x - m_grabX;
            m_pressY = y - m_grabY;
            ZZ[PHY_NO][2] = (m_pressX - CENTRX) * ENLARGE;
            ZZ[PHY_NO][3] = (CENTRY - m_pressY) * ENLARGE;
        }
        if (m_corner == 3) {
            m_pressX = x - m_grabX;
            m_pressY = y - m_grabY;
            ZZ[PHY_NO][0] = (m_pressX - CENTRX) * ENLARGE;
            ZZ[PHY_NO][1] = (CENTRY - m_pressY) * ENLARGE;
        }
        if (m_corner == 4) {
            m_pressX = x - m_grabX;
            m_pressY = y - m_grabY;
            ZZ[PHY_NO][2] = (m_pressX - CENTRX) * ENLARGE;
            ZZ[PHY_NO][1] = (CENTRY - m_pressY) * ENLARGE;
        }
        if (ZZ[PHY_NO][2] < ZZ[PHY_NO][0]) {
            double t = ZZ[PHY_NO][0];
            ZZ[PHY_NO][0] = ZZ[PHY_NO][2];
            ZZ[PHY_NO][2] = t;
            if (m_corner == 1)
                m_corner = 2;
            else if (m_corner == 2)
                m_corner = 1;
            if (m_corner == 3)
                m_corner = 4;
            else if (m_corner == 4)
                m_corner = 3;
        }
        if (ZZ[PHY_NO][3] < ZZ[PHY_NO][1]) {
            double t = ZZ[PHY_NO][1];
            ZZ[PHY_NO][1] = ZZ[PHY_NO][3];
            ZZ[PHY_NO][3] = t;
            if (m_corner == 1)
                m_corner = 3;
            else if (m_corner == 3)
                m_corner = 1;
            if (m_corner == 2)
                m_corner = 4;
            else if (m_corner == 4)
                m_corner = 2;
        }
        break;
    case 12:
        m_pressX = x - m_grabX;
        m_pressY = y - m_grabY;
        TH[PHY_NO][0] = (m_pressX - CENTRX) * ENLARGE;
        TH[PHY_NO][1] = (CENTRY - m_pressY) * ENLARGE;
        break;
    case 14:
        if (m_corner == 0) {
            m_pressX = x - m_grabX;
            m_pressY = y - m_grabY;
            double w = TB[PHY_NO][7] - TB[PHY_NO][5];
            double h = TB[PHY_NO][8] - TB[PHY_NO][6];
            TB[PHY_NO][5] = (m_pressX - CENTRX) * ENLARGE;
            TB[PHY_NO][6] = (CENTRY - m_pressY) * ENLARGE;
            TB[PHY_NO][7] = TB[PHY_NO][5] + w;
            TB[PHY_NO][8] = TB[PHY_NO][6] + h;
        }
        if (m_corner == 1) {
            m_pressX = x - m_grabX;
            m_pressY = y - m_grabY;
            TB[PHY_NO][5] = (m_pressX - CENTRX) * ENLARGE;
            TB[PHY_NO][6] = (CENTRY - m_pressY) * ENLARGE;
        }
        if (m_corner == 2) {
            m_pressX = x - m_grabX;
            m_pressY = y - m_grabY;
            TB[PHY_NO][7] = (m_pressX - CENTRX) * ENLARGE;
            TB[PHY_NO][8] = (CENTRY - m_pressY) * ENLARGE;
        }
        ji_suan_abc(PHY_NO);
        break;
    case 15:
        m_pressX = x - m_grabX;
        m_pressY = y - m_grabY;
        CT[PHY_NO][0] = (m_pressX - CENTRX) * ENLARGE;
        CT[PHY_NO][1] = (CENTRY - m_pressY) * ENLARGE;
        break;
    case 16:
        m_pressX = x - m_grabX;
        m_pressY = y - m_grabY;
        SH[PHY_NO][0] = (m_pressX - CENTRX) * ENLARGE;
        SH[PHY_NO][1] = (CENTRY - m_pressY) * ENLARGE;
        break;
    case 18:
        m_pressX = x - m_grabX;
        m_pressY = y - m_grabY;
        GAN[PHY_NO][0] = (m_pressX - CENTRX) * ENLARGE;
        GAN[PHY_NO][1] = (CENTRY - m_pressY) * ENLARGE;
        break;
    case 20:
        m_pressX = x - m_grabX;
        m_pressY = y - m_grabY;
        ding_zi[PHY_NO].d8 = (m_pressX - CENTRX) * ENLARGE;
        ding_zi[PHY_NO].d16 = (CENTRY - m_pressY) * ENLARGE;
        break;
    case 21:
        m_pressX = x - m_grabX;
        m_pressY = y - m_grabY;
        hua_lun[PHY_NO].d8 = (m_pressX - CENTRX) * ENLARGE;
        hua_lun[PHY_NO].d16 = (CENTRY - m_pressY) * ENLARGE;
        break;
    case 62:
        m_pressX = x - m_grabX;
        m_pressY = y - m_grabY;
        zhu_shi[PHY_NO].i0 = (int)(double)m_pressX;
        zhu_shi[PHY_NO].i4 = (int)(double)m_pressY;
        break;
    case 101:
        m_pressX = x - m_grabX;
        m_pressY = y - m_grabY;
        break;
    case 1000:
        m_pressX = x - m_grabX;
        m_pressY = y - m_grabY;
        zhu_shi_s[PHY_NO].i4 = m_pressX;
        zhu_shi_s[PHY_NO].i8 = m_pressY;
        break;
    }
}

/* What is under (x, y)? Sets adjust_key (the kind), PHY_NO (its row),
 * m_corner (the corner, 1..4, or the end of a track), m_pressX/m_pressY (where
 * it is) and m_grabX/m_grabY (where it was grabbed). Corners come first,
 * then points, bodies, links and tracks, and the large areas last;
 * returns 0 if nothing is there. A corner of a damping medium is
 * looked for twice, as in the vendor's code. */
int VLMCanvasView::findObject(int x, int y)
{
    int i, j;
    double d1, d2, d3;
    for (i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if (s_obj[i].i0 == 3) {
            if (s_obj[i].i348 + s_obj[i].i388 - 4 < x && x < s_obj[i].i348 + s_obj[i].i388 + 4
                && s_obj[i].i352 + s_obj[i].i392 - 4 < y && y < s_obj[i].i352 + s_obj[i].i392 + 4) {
                m_corner = 1;
                adjust_key = 1;
                PHY_NO = i;
                m_pressX = x;
                m_pressY = y;
                return 1;
            }
            if (s_obj[i].i348 + s_obj[i].i396 - 4 < x && x < s_obj[i].i348 + s_obj[i].i396 + 4
                && s_obj[i].i352 + s_obj[i].i392 - 4 < y && y < s_obj[i].i352 + s_obj[i].i392 + 4) {
                m_corner = 2;
                adjust_key = 1;
                PHY_NO = i;
                m_pressX = x;
                m_pressY = y;
                return 1;
            }
            if (s_obj[i].i348 + s_obj[i].i388 - 4 < x && x < s_obj[i].i348 + s_obj[i].i388 + 4
                && s_obj[i].i352 + s_obj[i].i400 - 4 < y && y < s_obj[i].i352 + s_obj[i].i400 + 4) {
                m_corner = 3;
                adjust_key = 1;
                PHY_NO = i;
                m_pressX = x;
                m_pressY = y;
                return 1;
            }
            if (s_obj[i].i348 + s_obj[i].i396 - 4 < x && x < s_obj[i].i348 + s_obj[i].i396 + 4
                && s_obj[i].i352 + s_obj[i].i400 - 4 < y && y < s_obj[i].i352 + s_obj[i].i400 + 4) {
                m_corner = 4;
                adjust_key = 1;
                PHY_NO = i;
                m_pressX = x;
                m_pressY = y;
                return 1;
            }
        } else if (s_obj[i].i0 == 4) {
            QPoint p[3];
            p[0].rx() = s_obj[i].i348 + s_obj[i].i388;
            p[0].ry() = s_obj[i].i352 + s_obj[i].i400;
            p[1].rx() = s_obj[i].i348 + s_obj[i].i396;
            p[1].ry() = s_obj[i].i352 + s_obj[i].i400;
            p[2].ry() = s_obj[i].i352 + s_obj[i].i392;
            if (s_obj[i].i76 == 0)
                p[2].rx() = s_obj[i].i348 + s_obj[i].i396;
            else if (s_obj[i].i76 == 1)
                p[2].rx() = s_obj[i].i348 + s_obj[i].i388;
            if (p[0].x() - 4 < x && x < p[0].x() + 4
                && p[0].y() - 4 < y && y < p[0].y() + 4) {
                m_corner = 1;
                adjust_key = 1;
                PHY_NO = i;
                m_pressX = x;
                m_pressY = y;
                return 1;
            }
            if (p[1].x() - 4 < x && x < p[1].x() + 4
                && p[1].y() - 4 < y && y < p[1].y() + 4) {
                m_corner = 2;
                adjust_key = 1;
                PHY_NO = i;
                m_pressX = x;
                m_pressY = y;
                return 1;
            }
            if (p[2].x() - 4 < x && x < p[2].x() + 4
                && p[2].y() - 4 < y && y < p[2].y() + 4) {
                m_corner = 3;
                adjust_key = 1;
                PHY_NO = i;
                m_pressX = x;
                m_pressY = y;
                return 1;
            }
        }
    }
    for (i = 0; i < 20; i++) {
        if (TB_name[i] == "")
            break;
        if (CENTRX + TB[i][5] / ENLARGE - 4 < x && x < CENTRX + TB[i][5] / ENLARGE + 4
            && CENTRY - TB[i][6] / ENLARGE - 4 < y && y < CENTRY - TB[i][6] / ENLARGE + 4) {
            adjust_key = 14;
            PHY_NO = i;
            m_corner = 1;
            m_pressX = (int)(CENTRX + TB[i][5] / ENLARGE);
            m_pressY = (int)(CENTRY - TB[i][6] / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            return 1;
        }
        if (CENTRX + TB[i][7] / ENLARGE - 4 < x && x < CENTRX + TB[i][7] / ENLARGE + 4
            && CENTRY - TB[i][8] / ENLARGE - 4 < y && y < CENTRY - TB[i][8] / ENLARGE + 4) {
            adjust_key = 14;
            PHY_NO = i;
            m_corner = 2;
            m_pressX = (int)(CENTRX + TB[i][7] / ENLARGE);
            m_pressY = (int)(CENTRY - TB[i][8] / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            return 1;
        }
    }
    for (i = 0; i < 20; i++) {
        if (EA_name[i] == "")
            break;
        if (CENTRX + EA[i][0] / ENLARGE - 4 < x && x < CENTRX + EA[i][0] / ENLARGE + 4
            && CENTRY - EA[i][3] / ENLARGE - 4 < y && y < CENTRY - EA[i][3] / ENLARGE + 4) {
            m_corner = 1;
            adjust_key = 3;
            PHY_NO = i;
            m_pressX = (int)(CENTRX + EA[i][0] / ENLARGE);
            m_pressY = (int)(CENTRY - EA[i][3] / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            return 1;
        }
        if (CENTRX + EA[i][2] / ENLARGE - 4 < x && x < CENTRX + EA[i][2] / ENLARGE + 4
            && CENTRY - EA[i][3] / ENLARGE - 4 < y && y < CENTRY - EA[i][3] / ENLARGE + 4) {
            m_corner = 2;
            adjust_key = 3;
            PHY_NO = i;
            m_pressX = (int)(CENTRX + EA[i][2] / ENLARGE);
            m_pressY = (int)(CENTRY - EA[i][3] / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            return 1;
        }
        if (CENTRX + EA[i][0] / ENLARGE - 4 < x && x < CENTRX + EA[i][0] / ENLARGE + 4
            && CENTRY - EA[i][1] / ENLARGE - 4 < y && y < CENTRY - EA[i][1] / ENLARGE + 4) {
            m_corner = 3;
            adjust_key = 3;
            PHY_NO = i;
            m_pressX = (int)(CENTRX + EA[i][0] / ENLARGE);
            m_pressY = (int)(CENTRY - EA[i][1] / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            return 1;
        }
        if (CENTRX + EA[i][2] / ENLARGE - 4 < x && x < CENTRX + EA[i][2] / ENLARGE + 4
            && CENTRY - EA[i][1] / ENLARGE - 4 < y && y < CENTRY - EA[i][1] / ENLARGE + 4) {
            m_corner = 4;
            adjust_key = 3;
            PHY_NO = i;
            m_pressX = (int)(CENTRX + EA[i][2] / ENLARGE);
            m_pressY = (int)(CENTRY - EA[i][1] / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            return 1;
        }
    }
    for (i = 0; i < 20; i++) {
        if (BA_name[i] == "")
            break;
        if (CENTRX + BA[i][0] / ENLARGE - 4 < x && x < CENTRX + BA[i][0] / ENLARGE + 4
            && CENTRY - BA[i][3] / ENLARGE - 4 < y && y < CENTRY - BA[i][3] / ENLARGE + 4) {
            adjust_key = 5;
            PHY_NO = i;
            m_corner = 1;
            m_pressX = (int)(CENTRX + BA[i][0] / ENLARGE);
            m_pressY = (int)(CENTRY - BA[i][3] / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            prepareObjects();
            return 1;
        }
        else if (CENTRX + BA[i][2] / ENLARGE - 4 < x && x < CENTRX + BA[i][2] / ENLARGE + 4
            && CENTRY - BA[i][3] / ENLARGE - 4 < y && y < CENTRY - BA[i][3] / ENLARGE + 4) {
            adjust_key = 5;
            PHY_NO = i;
            m_corner = 2;
            m_pressX = (int)(CENTRX + BA[i][2] / ENLARGE);
            m_pressY = (int)(CENTRY - BA[i][3] / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            prepareObjects();
            return 1;
        }
        else if (CENTRX + BA[i][0] / ENLARGE - 4 < x && x < CENTRX + BA[i][0] / ENLARGE + 4
            && CENTRY - BA[i][1] / ENLARGE - 4 < y && y < CENTRY - BA[i][1] / ENLARGE + 4) {
            adjust_key = 5;
            PHY_NO = i;
            m_corner = 3;
            m_pressX = (int)(CENTRX + BA[i][0] / ENLARGE);
            m_pressY = (int)(CENTRY - BA[i][1] / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            prepareObjects();
            return 1;
        }
        else if (CENTRX + BA[i][2] / ENLARGE - 4 < x && x < CENTRX + BA[i][2] / ENLARGE + 4
            && CENTRY - BA[i][1] / ENLARGE - 4 < y && y < CENTRY - BA[i][1] / ENLARGE + 4) {
            adjust_key = 5;
            PHY_NO = i;
            m_corner = 4;
            m_pressX = (int)(CENTRX + BA[i][2] / ENLARGE);
            m_pressY = (int)(CENTRY - BA[i][1] / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            prepareObjects();
            return 1;
        }
    }
    for (i = 0; i < 20; i++) {
        if (ZZ_name[i] == "")
            break;
        if (CENTRX + ZZ[i][0] / ENLARGE - 4 < x && x < CENTRX + ZZ[i][0] / ENLARGE + 4
            && CENTRY - ZZ[i][3] / ENLARGE - 4 < y && y < CENTRY - ZZ[i][3] / ENLARGE + 4) {
            adjust_key = 7;
            PHY_NO = i;
            m_corner = 1;
            m_pressX = (int)(CENTRX + ZZ[i][0] / ENLARGE);
            m_pressY = (int)(CENTRY - ZZ[i][3] / ENLARGE);
        }
        if (CENTRX + ZZ[i][2] / ENLARGE - 4 < x && x < CENTRX + ZZ[i][2] / ENLARGE + 4
            && CENTRY - ZZ[i][3] / ENLARGE - 4 < y && y < CENTRY - ZZ[i][3] / ENLARGE + 4) {
            adjust_key = 7;
            PHY_NO = i;
            m_corner = 2;
            m_pressX = (int)(CENTRX + ZZ[i][2] / ENLARGE);
            m_pressY = (int)(CENTRY - ZZ[i][3] / ENLARGE);
        }
        if (CENTRX + ZZ[i][0] / ENLARGE - 4 < x && x < CENTRX + ZZ[i][0] / ENLARGE + 4
            && CENTRY - ZZ[i][1] / ENLARGE - 4 < y && y < CENTRY - ZZ[i][1] / ENLARGE + 4) {
            adjust_key = 7;
            PHY_NO = i;
            m_corner = 3;
            m_pressX = (int)(CENTRX + ZZ[i][0] / ENLARGE);
            m_pressY = (int)(CENTRY - ZZ[i][1] / ENLARGE);
        }
        if (CENTRX + ZZ[i][2] / ENLARGE - 4 < x && x < CENTRX + ZZ[i][2] / ENLARGE + 4
            && CENTRY - ZZ[i][1] / ENLARGE - 4 < y && y < CENTRY - ZZ[i][1] / ENLARGE + 4) {
            adjust_key = 7;
            PHY_NO = i;
            m_corner = 4;
            m_pressX = (int)(CENTRX + ZZ[i][2] / ENLARGE);
            m_pressY = (int)(CENTRY - ZZ[i][1] / ENLARGE);
        }
        if ((CENTRX + ZZ[i][0] / ENLARGE - 4 < x && x < CENTRX + ZZ[i][0] / ENLARGE + 4
                && CENTRY - ZZ[i][3] / ENLARGE - 4 < y && y < CENTRY - ZZ[i][3] / ENLARGE + 4)
            || (CENTRX + ZZ[i][2] / ENLARGE - 4 < x && x < CENTRX + ZZ[i][2] / ENLARGE + 4
                && CENTRY - ZZ[i][3] / ENLARGE - 4 < y && y < CENTRY - ZZ[i][3] / ENLARGE + 4)
            || (CENTRX + ZZ[i][0] / ENLARGE - 4 < x && x < CENTRX + ZZ[i][0] / ENLARGE + 4
                && CENTRY - ZZ[i][1] / ENLARGE - 4 < y && y < CENTRY - ZZ[i][1] / ENLARGE + 4)
            || (CENTRX + ZZ[i][2] / ENLARGE - 4 < x && x < CENTRX + ZZ[i][2] / ENLARGE + 4
                && CENTRY - ZZ[i][1] / ENLARGE - 4 < y && y < CENTRY - ZZ[i][1] / ENLARGE + 4)) {
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            prepareObjects();
            return 1;
        }
    }
    for (i = 0; i < 20; i++) {
        if (ding_zi[i].i0 == 0)
            break;
        if (pow(x - (CENTRX + ding_zi[i].d8 / ENLARGE), 2)
                + pow(y - (CENTRY - ding_zi[i].d16 / ENLARGE), 2) <= 16) {
            adjust_key = 20;
            PHY_NO = i;
            m_pressX = (int)(CENTRX + ding_zi[i].d8 / ENLARGE);
            m_pressY = (int)(CENTRY - ding_zi[i].d16 / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            return 1;
        }
    }
    for (i = 0; i < 20; i++) {
        if (hua_lun[i].i0 == 0)
            break;
        if (pow(x - (CENTRX + hua_lun[i].d8 / ENLARGE), 2)
                + pow(y - (CENTRY - hua_lun[i].d16 / ENLARGE), 2) <= 36) {
            adjust_key = 21;
            PHY_NO = i;
            m_pressX = (int)(CENTRX + hua_lun[i].d8 / ENLARGE);
            m_pressY = (int)(CENTRY - hua_lun[i].d16 / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            return 1;
        }
    }
    for (i = 0; i < 100; i++) {
        if (gu_ding_dian[i].i0 == 0)
            break;
        if (pow(x - (CENTRX + gu_ding_dian[i].d8 / ENLARGE), 2)
                + pow(y - (CENTRY - gu_ding_dian[i].d16 / ENLARGE), 2) <= 16) {
            adjust_key = 51;
            PHY_NO = i;
            m_pressX = (int)(CENTRX + gu_ding_dian[i].d8 / ENLARGE);
            m_pressY = (int)(CENTRY - gu_ding_dian[i].d16 / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            return 1;
        }
    }
    for (i = 0; i < 100; i++) {
        if (gu_ding_dian[i].i0 == 0)
            break;
        if (gu_ding_dian[i].i48 == 0)
            continue;
        int n;
        double dx, dy;
        if (gu_ding_dian[i].i44 == 0) {
            if (gu_ding_dian[i].s92 == "0")
                dx = 0;
            else {
                n = myallbl.nametoindex(gu_ding_dian[i].s92);
                if (n < 0)
                    dx = 0;
                else
                    dx = myallbl.b[n].value.toDouble() * 20 / gu_ding_dian[i].d32;
            }
            if (gu_ding_dian[i].s96 == "0")
                dy = 0;
            else {
                n = myallbl.nametoindex(gu_ding_dian[i].s96);
                if (n < 0)
                    dy = 0;
                else
                    dy = myallbl.b[n].value.toDouble() * 20 / gu_ding_dian[i].d32;
            }
        } else {
            double l, a;
            if (gu_ding_dian[i].s92 == "0")
                l = 0;
            else {
                n = myallbl.nametoindex(gu_ding_dian[i].s92);
                if (n < 0)
                    l = 0;
                else
                    l = myallbl.b[n].value.toDouble();
            }
            if (gu_ding_dian[i].s96 == "0")
                a = 0;
            else {
                n = myallbl.nametoindex(gu_ding_dian[i].s96);
                if (n < 0)
                    a = 0;
                else
                    a = myallbl.b[n].value.toDouble();
            }
            if (l < 0) {
                dx = 0;
                dy = 0;
            } else {
                dx = l * cos(a) * 20 / gu_ding_dian[i].d32;
                dy = l * sin(a) * 20 / gu_ding_dian[i].d32;
            }
        }
        if (pow(x - (CENTRX + gu_ding_dian[i].d8 / ENLARGE + dx), 2)
                + pow(y - (CENTRY - gu_ding_dian[i].d16 / ENLARGE - dy), 2) <= 100) {
            adjust_key = 52;
            PHY_NO = i;
            m_pressX = (int)(CENTRX + gu_ding_dian[i].d8 / ENLARGE + dx);
            m_pressY = (int)(CENTRY - gu_ding_dian[i].d16 / ENLARGE - dy);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            return 1;
        }
    }
    for (i = 0; i < 20; i++) {
        if (EE_name[i] == "")
            break;
        int n = sub_struct_name_to_index(EE_name[i]);
        if (pow(x - (CENTRX + EE[i][0] / ENLARGE), 2)
                + pow(y - (CENTRY - EE[i][1] / ENLARGE), 2) <= sub_struct[n]->i24 * sub_struct[n]->i24) {
            adjust_key = 2;
            PHY_NO = i;
            m_pressX = (int)(CENTRX + EE[i][0] / ENLARGE);
            m_pressY = (int)(CENTRY - EE[i][1] / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            return 1;
        }
    }
    for (i = 0; i < 20; i++) {
        if (MMM_name[i] == "")
            break;
        int n = sub_struct_name_to_index(MMM_name[i]);
        if (pow(x - (CENTRX + MMM[i][0] / ENLARGE), 2)
                + pow(y - (CENTRY - MMM[i][1] / ENLARGE), 2) <= sub_struct[n]->i24 * sub_struct[n]->i24) {
            adjust_key = 6;
            PHY_NO = i;
            m_pressX = (int)(CENTRX + MMM[i][0] / ENLARGE);
            m_pressY = (int)(CENTRY - MMM[i][1] / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            return 1;
        }
    }
    for (i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if (s_obj[i].i0 == 3 || s_obj[i].i0 == 4)
            continue;
        if (s_obj[i].i348 + s_obj[i].i388 < x && x < s_obj[i].i348 + s_obj[i].i396
            && s_obj[i].i352 + s_obj[i].i392 < y && y < s_obj[i].i352 + s_obj[i].i400) {
            if (s_obj[i].i0 == 4 && !bevelContainsPoint(i, x, y))
 continue;

                adjust_key = 1;
                PHY_NO = i;
                m_pressX = s_obj[i].i348;
                m_pressY = s_obj[i].i352;
                m_grabX = x - m_pressX;
                m_grabY = y - m_pressY;
                return 1;
        }
    }
    for (i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if (s_obj[i].i0 == 1 || s_obj[i].i0 == 2)
            continue;
        if (s_obj[i].i348 + s_obj[i].i388 < x && x < s_obj[i].i348 + s_obj[i].i396
            && s_obj[i].i352 + s_obj[i].i392 < y && y < s_obj[i].i352 + s_obj[i].i400) {
            if (s_obj[i].i0 == 4 && !bevelContainsPoint(i, x, y))
 continue;

                adjust_key = 1;
                PHY_NO = i;
                m_pressX = s_obj[i].i348;
                m_pressY = s_obj[i].i352;
                m_grabX = x - m_pressX;
                m_grabY = y - m_pressY;
                return 1;
        }
    }
    for (i = 0; i < 20; i++) {
        if (TH_name[i] == "")
            break;
        d1 = sqrt(pow(x - s_obj[(int)TH[i][5]].i348, 2)
                  + pow(y - s_obj[(int)TH[i][5]].i352, 2));
        d2 = sqrt(pow(x - (CENTRX + TH[i][0] / ENLARGE), 2)
                  + pow(y - (CENTRY - TH[i][1] / ENLARGE), 2));
        d3 = sqrt(pow(s_obj[(int)TH[i][5]].i348 - (CENTRX + TH[i][0] / ENLARGE), 2)
                  + pow(s_obj[(int)TH[i][5]].i352 - (CENTRY - TH[i][1] / ENLARGE), 2));
        if (fabs((int)(d1 + d2) - (int)d3) <= 1
            || pow(x - (CENTRX + TH[i][0] / ENLARGE), 2)
                + pow(y - (CENTRY - TH[i][1] / ENLARGE), 2) <= 36) {
            adjust_key = 12;
            PHY_NO = i;
            m_pressX = (int)(CENTRX + TH[i][0] / ENLARGE);
            m_pressY = (int)(CENTRY - TH[i][1] / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            return 1;
        }
    }
    for (i = 0; i < 20; i++) {
        if (E_TH_name[i] == "")
            break;
        d1 = sqrt(pow(x - s_obj[(int)E_TH[i][0]].i348, 2)
                  + pow(y - s_obj[(int)E_TH[i][0]].i352, 2));
        d2 = sqrt(pow(x - s_obj[(int)E_TH[i][1]].i348, 2)
                  + pow(y - s_obj[(int)E_TH[i][1]].i352, 2));
        d3 = sqrt(pow(s_obj[(int)E_TH[i][0]].i348 - s_obj[(int)E_TH[i][1]].i348, 2)
                  + pow(s_obj[(int)E_TH[i][0]].i352 - s_obj[(int)E_TH[i][1]].i352, 2));
        if (fabs((int)(d1 + d2) - (int)d3) <= 1) {
            PHY_NO = i;
            adjust_key = 13;
            return 1;
        }
    }
    for (i = 0; i < 20; i++) {
        if (SH_name[i] == "")
            break;
        d1 = sqrt(pow(x - s_obj[(int)SH[i][5]].i348, 2)
                  + pow(y - s_obj[(int)SH[i][5]].i352, 2));
        d2 = sqrt(pow(x - (CENTRX + SH[i][0] / ENLARGE), 2)
                  + pow(y - (CENTRY - SH[i][1] / ENLARGE), 2));
        d3 = sqrt(pow(s_obj[(int)SH[i][5]].i348 - (CENTRX + SH[i][0] / ENLARGE), 2)
                  + pow(s_obj[(int)SH[i][5]].i352 - (CENTRY - SH[i][1] / ENLARGE), 2));
        if (fabs((int)(d1 + d2) - (int)d3) <= 1
            || pow(x - (CENTRX + SH[i][0] / ENLARGE), 2)
                + pow(y - (CENTRY - SH[i][1] / ENLARGE), 2) <= 36) {
            adjust_key = 16;
            PHY_NO = i;
            m_pressX = (int)(CENTRX + SH[i][0] / ENLARGE);
            m_pressY = (int)(CENTRY - SH[i][1] / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            return 1;
        }
    }
    for (i = 0; i < 20; i++) {
        if (E_SH_name[i] == "")
            break;
        if (e_sh_hua_lun[i].i80 == 0) {
            d1 = sqrt(pow(x - s_obj[(int)E_SH[i][0]].i348, 2)
                      + pow(y - s_obj[(int)E_SH[i][0]].i352, 2));
            d2 = sqrt(pow(x - s_obj[(int)E_SH[i][1]].i348, 2)
                      + pow(y - s_obj[(int)E_SH[i][1]].i352, 2));
            d3 = sqrt(pow(s_obj[(int)E_SH[i][0]].i348 - s_obj[(int)E_SH[i][1]].i348, 2)
                      + pow(s_obj[(int)E_SH[i][0]].i352 - s_obj[(int)E_SH[i][1]].i352, 2));
            if (fabs((int)(d1 + d2) - (int)d3) <= 1) {
                PHY_NO = i;
                adjust_key = 17;
                return 1;
            }
        } else {
            d1 = sqrt(pow(x - s_obj[(int)E_SH[i][0]].i348, 2)
                      + pow(y - s_obj[(int)E_SH[i][0]].i352, 2));
            d2 = sqrt(pow(x - (CENTRX + hua_lun[e_sh_hua_lun[i].i0[0]].d8 / ENLARGE), 2)
                      + pow(y - (CENTRY - hua_lun[e_sh_hua_lun[i].i0[0]].d16 / ENLARGE), 2));
            d3 = sqrt(pow(s_obj[(int)E_SH[i][0]].i348 - (CENTRX + hua_lun[e_sh_hua_lun[i].i0[0]].d8 / ENLARGE), 2)
                      + pow(s_obj[(int)E_SH[i][0]].i352 - (CENTRY - hua_lun[e_sh_hua_lun[i].i0[0]].d16 / ENLARGE), 2));
            if (fabs((int)(d1 + d2) - (int)d3) <= 1) {
                PHY_NO = i;
                adjust_key = 17;
                return 1;
            }
            for (j = 0; j < e_sh_hua_lun[i].i80 - 1; j++) {
                d1 = sqrt(pow(x - (CENTRX + hua_lun[e_sh_hua_lun[i].i0[j]].d8 / ENLARGE), 2)
                          + pow(y - (CENTRY - hua_lun[e_sh_hua_lun[i].i0[j]].d16 / ENLARGE), 2));
                d2 = sqrt(pow(x - (CENTRX + hua_lun[e_sh_hua_lun[i].i0[j + 1]].d8 / ENLARGE), 2)
                          + pow(y - (CENTRY - hua_lun[e_sh_hua_lun[i].i0[j + 1]].d16 / ENLARGE), 2));
                d3 = sqrt(pow((CENTRX + hua_lun[e_sh_hua_lun[i].i0[j]].d8 / ENLARGE) - (CENTRX + hua_lun[e_sh_hua_lun[i].i0[j + 1]].d8 / ENLARGE), 2)
                          + pow((CENTRY - hua_lun[e_sh_hua_lun[i].i0[j]].d16 / ENLARGE) - (CENTRY - hua_lun[e_sh_hua_lun[i].i0[j + 1]].d16 / ENLARGE), 2));
                if (fabs((int)(d1 + d2) - (int)d3) <= 1) {
                    PHY_NO = i;
                    adjust_key = 17;
                    return 1;
                }
            }
            d1 = sqrt(pow(x - s_obj[(int)E_SH[i][1]].i348, 2)
                      + pow(y - s_obj[(int)E_SH[i][1]].i352, 2));
            d2 = sqrt(pow(x - (CENTRX + hua_lun[e_sh_hua_lun[i].i0[e_sh_hua_lun[i].i80 - 1]].d8 / ENLARGE), 2)
                      + pow(y - (CENTRY - hua_lun[e_sh_hua_lun[i].i0[e_sh_hua_lun[i].i80 - 1]].d16 / ENLARGE), 2));
            d3 = sqrt(pow(s_obj[(int)E_SH[i][1]].i348 - (CENTRX + hua_lun[e_sh_hua_lun[i].i0[e_sh_hua_lun[i].i80 - 1]].d8 / ENLARGE), 2)
                      + pow(s_obj[(int)E_SH[i][1]].i352 - (CENTRY - hua_lun[e_sh_hua_lun[i].i0[e_sh_hua_lun[i].i80 - 1]].d16 / ENLARGE), 2));
            if (fabs((int)(d1 + d2) - (int)d3) <= 1) {
                PHY_NO = i;
                adjust_key = 17;
                return 1;
            }
        }
    }
    for (i = 0; i < 20; i++) {
        if (GAN_name[i] == "")
            break;
        d1 = sqrt(pow(x - s_obj[(int)GAN[i][5]].i348, 2)
                  + pow(y - s_obj[(int)GAN[i][5]].i352, 2));
        d2 = sqrt(pow(x - (CENTRX + GAN[i][0] / ENLARGE), 2)
                  + pow(y - (CENTRY - GAN[i][1] / ENLARGE), 2));
        d3 = sqrt(pow(s_obj[(int)GAN[i][5]].i348 - (CENTRX + GAN[i][0] / ENLARGE), 2)
                  + pow(s_obj[(int)GAN[i][5]].i352 - (CENTRY - GAN[i][1] / ENLARGE), 2));
        if (fabs((int)(d1 + d2) - (int)d3) <= 1
            || pow(x - (CENTRX + GAN[i][0] / ENLARGE), 2)
                + pow(y - (CENTRY - GAN[i][1] / ENLARGE), 2) <= 36) {
            adjust_key = 18;
            PHY_NO = i;
            m_pressX = (int)(CENTRX + GAN[i][0] / ENLARGE);
            m_pressY = (int)(CENTRY - GAN[i][1] / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            return 1;
        }
    }
    for (i = 0; i < 20; i++) {
        if (E_GAN_name[i] == "")
            break;
        d1 = sqrt(pow(x - s_obj[(int)E_GAN[i][0]].i348, 2)
                  + pow(y - s_obj[(int)E_GAN[i][0]].i352, 2));
        d2 = sqrt(pow(x - s_obj[(int)E_GAN[i][1]].i348, 2)
                  + pow(y - s_obj[(int)E_GAN[i][1]].i352, 2));
        d3 = sqrt(pow(s_obj[(int)E_GAN[i][0]].i348 - s_obj[(int)E_GAN[i][1]].i348, 2)
                  + pow(s_obj[(int)E_GAN[i][0]].i352 - s_obj[(int)E_GAN[i][1]].i352, 2));
        if (fabs((int)(d1 + d2) - (int)d3) <= 1) {
            PHY_NO = i;
            adjust_key = 19;
            return 1;
        }
    }
    for (i = 0; i < 20; i++) {
        if (TB_name[i] == "")
            break;
        d1 = sqrt(pow(x - (CENTRX + TB[i][5] / ENLARGE), 2)
                  + pow(y - (CENTRY - TB[i][6] / ENLARGE), 2));
        d2 = sqrt(pow(x - (CENTRX + TB[i][7] / ENLARGE), 2)
                  + pow(y - (CENTRY - TB[i][8] / ENLARGE), 2));
        d3 = sqrt(pow(TB[i][5] / ENLARGE - TB[i][7] / ENLARGE, 2)
                  + pow(TB[i][6] / ENLARGE - TB[i][8] / ENLARGE, 2));
        if (fabs((int)(d1 + d2) - (int)d3) <= 1) {
            adjust_key = 14;
            PHY_NO = i;
            m_pressX = (int)(CENTRX + TB[i][5] / ENLARGE);
            m_pressY = (int)(CENTRY - TB[i][6] / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            return 1;
        }
    }
    for (i = 0; i < 20; i++) {
        if (CT_name[i] == "")
            break;
        qDebug("find_ct, i:%d, X:%d, Y:%d", i, x, y);
        if (find_ct(i, x, y)) {
            qDebug("find_ct OK");
            adjust_key = 15;
            PHY_NO = i;
            m_pressX = (int)(CENTRX + CT[i][0] / ENLARGE);
            m_pressY = (int)(CENTRY - CT[i][1] / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            return 1;
        }
    }
    for (i = 0; i < 100; i++) {
        if (du_liang[i].i0 == 0)
            break;
        if (du_liang[i].i8 < x && x < du_liang[i].i8 + du_liang[i].i20
            && du_liang[i].i12 < y && y < du_liang[i].i12 + du_liang[i].i24) {
            PHY_NO = i;
            if (du_liang[i].i0 == 2)
                adjust_key = 102;
            else if (du_liang[i].i0 == 3)
                adjust_key = 103;
            else if (du_liang[i].i40 == 1)
                adjust_key = 101;
            else
                adjust_key = 104;
            m_pressX = du_liang[i].i8;
            m_pressY = du_liang[i].i12;
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            prepareObjects();
            return 1;
        }
    }
    for (i = 0; i < 100; i++) {
        if (zhu_shi[i].i40 == 0)
            break;
        if (zhu_shi[i].i0 < x && x < zhu_shi[i].i0 + zhu_shi[i].i8
            && zhu_shi[i].i4 < y && y < zhu_shi[i].i4 + zhu_shi[i].i24) {
            adjust_key = 62;
            PHY_NO = i;
            m_pressX = zhu_shi[i].i0;
            m_pressY = zhu_shi[i].i4;
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            prepareObjects();
            return 1;
        }
    }
    for (i = 0; i < 20; i++) {
        if (EA_name[i] == "")
            break;
        if (CENTRX + EA[i][0] / ENLARGE < x && x < CENTRX + EA[i][2] / ENLARGE
            && CENTRY - EA[i][3] / ENLARGE < y && y < CENTRY - EA[i][1] / ENLARGE) {
            adjust_key = 3;
            PHY_NO = i;
            m_pressX = (int)(CENTRX + EA[i][0] / ENLARGE);
            m_pressY = (int)(CENTRY - EA[i][1] / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            prepareObjects();
            return 1;
        }
    }
    for (i = 0; i < 20; i++) {
        if (ZZ_name[i] == "")
            break;
        if (CENTRX + ZZ[i][0] / ENLARGE < x && x < CENTRX + ZZ[i][2] / ENLARGE
            && CENTRY - ZZ[i][3] / ENLARGE < y && y < CENTRY - ZZ[i][1] / ENLARGE) {
            adjust_key = 7;
            PHY_NO = i;
            m_pressX = (int)(CENTRX + ZZ[i][0] / ENLARGE);
            m_pressY = (int)(CENTRY - ZZ[i][1] / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            prepareObjects();
            return 1;
        }
    }
    for (i = 0; i < 20; i++) {
        if (BA_name[i] == "")
            break;
        if (CENTRX + BA[i][0] / ENLARGE < x && x < CENTRX + BA[i][2] / ENLARGE
            && CENTRY - BA[i][3] / ENLARGE < y && y < CENTRY - BA[i][1] / ENLARGE) {
            adjust_key = 5;
            PHY_NO = i;
            m_pressX = (int)(CENTRX + BA[i][0] / ENLARGE);
            m_pressY = (int)(CENTRY - BA[i][1] / ENLARGE);
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            prepareObjects();
            return 1;
        }
    }
    for (i = 0; i < 100; i++) {
        if (zhu_shi_s[i].i0 == 0)
            break;
        if (zhu_shi_s[i].i4 < x && x < zhu_shi_s[i].i4 + zhu_shi_s[i].i12
            && zhu_shi_s[i].i8 < y && y < zhu_shi_s[i].i8 + zhu_shi_s[i].i16) {
            adjust_key = 1000;
            PHY_NO = i;
            m_pressX = zhu_shi_s[i].i4;
            m_pressY = zhu_shi_s[i].i8;
            m_grabX = x - m_pressX;
            m_grabY = y - m_pressY;
            prepareObjects();
            return 1;
        }
    }
    if (fabs(x - CENTRX) <= 8 && fabs(y - CENTRY) <= 8) {
        adjust_key = -1;
        m_pressX = CENTRX;
        m_pressY = CENTRY;
        return 1;
    }
    return 0;
}

/* A measurement of the auxiliary point under the press (VLMFuZhuPara). */
void VLMCanvasView::createFuZhuDianPara()
{
    int i;
    int x = m_x;
    int y = m_y;
    for (i = 0; i < 100; i++) {
        if (gu_ding_dian[i].i0 == 0)
            break;
        int px = (int)(CENTRX + gu_ding_dian[i].d8 / ENLARGE + 0.5);
        int py = (int)(CENTRY - gu_ding_dian[i].d16 / ENLARGE + 0.5);
        if (pow(x - px, 2) + pow(y - py, 2) <= 16) {
            creat_key = 0;
            temp_NO = i;
            for (i = 0; i < 100 && du_liang[i].i0 != 0; i++)
                ;
            if (i >= 99) {
                NK2MessageBox::warning(this, "", tr(s_msgNoMoreMeasures));
                return;
            }
            PHY_NO = i;
            VLMFuZhuPara dlg(parentWidget());
            if (dlg.exec() == 1)
                prepareObjects();
            else
                du_liang[PHY_NO].i0 = 0;
            break;
        }
    }
}

/* The angle between three objects or auxiliary points (m_kind1, m_kind2 and
 * m_kind3: 1 an object, 2 a point), pressed one after the other. */
void VLMCanvasView::createObjectAngle()
{
    int i;
    int x = m_x;
    int y = m_y;
    if (m_step == 0) {
        for (i = 0; i < 50; i++) {
            if (s_obj[i].i0 == 0)
                break;
            if (pow(x - s_obj[i].i348, 2) + pow(y - s_obj[i].i352, 2)
                <= pow(s_obj[i].i356 + 1, 2)) {
                m_kind1 = 1;
                m_step = 1;
                m_link[0] = i;
                m_fromX = x;
                m_fromY = y;
                m_pressX = x;
                m_pressY = y;
                break;
            }
        }
        if (m_step == 1)
            return;
        for (i = 0; i < 100; i++) {
            if (gu_ding_dian[i].i0 == 0)
                break;
            if (pow(x - (CENTRX + gu_ding_dian[i].d8 / ENLARGE), 2)
                + pow(y - (CENTRY - gu_ding_dian[i].d16 / ENLARGE), 2) <= 16) {
                m_kind1 = 2;
                m_step = 1;
                m_link[0] = i;
                m_fromX = x;
                m_fromY = y;
                m_pressX = x;
                m_pressY = y;
                break;
            }
        }
    } else if (m_step == 1) {
        for (i = 0; i < 50; i++) {
            if (s_obj[i].i0 == 0)
                break;
            if (pow(x - s_obj[i].i348, 2) + pow(y - s_obj[i].i352, 2)
                <= pow(s_obj[i].i356 + 1, 2)) {
                m_kind2 = 1;
                m_step = 2;
                m_link[1] = i;
                m_fromX = x;
                m_fromY = y;
                m_pressX = x;
                m_pressY = y;
                break;
            }
        }
        if (m_step == 2)
            return;
        for (i = 0; i < 100; i++) {
            if (gu_ding_dian[i].i0 == 0)
                break;
            if (pow(x - (CENTRX + gu_ding_dian[i].d8 / ENLARGE), 2)
                + pow(y - (CENTRY - gu_ding_dian[i].d16 / ENLARGE), 2) <= 16) {
                m_kind2 = 2;
                m_step = 2;
                m_link[1] = i;
                m_fromX = x;
                m_fromY = y;
                m_pressX = x;
                m_pressY = y;
                break;
            }
        }
    } else if (m_step == 2) {
        for (i = 0; i < 50; i++) {
            if (s_obj[i].i0 == 0)
                break;
            if (pow(x - s_obj[i].i348, 2) + pow(y - s_obj[i].i352, 2)
                <= pow(s_obj[i].i356 + 1, 2)) {
                m_link[2] = i;
                m_kind3 = 1;
                m_step = 0;
                for (i = 0; i < 100 && du_liang[i].i0 != 0; i++)
                    ;
                if (i < 99) {
                    PHY_NO = i;
                    du_liang[PHY_NO].i40 = m_kind1;
                    if (m_kind1 == 1)
                        du_liang[PHY_NO].s76 = s_obj[m_link[0]].s480;
                    if (m_kind1 == 2)
                        du_liang[PHY_NO].s76 = gu_ding_dian[m_link[0]].s88;
                    du_liang[PHY_NO].i48 = m_kind2;
                    if (m_kind2 == 1)
                        du_liang[PHY_NO].s80 = s_obj[m_link[1]].s480;
                    if (m_kind2 == 2)
                        du_liang[PHY_NO].s80 = gu_ding_dian[m_link[1]].s88;
                    du_liang[PHY_NO].i56 = m_kind3;
                    if (m_kind3 == 1)
                        du_liang[PHY_NO].s84 = s_obj[m_link[2]].s480;
                    if (m_kind3 == 2)
                        du_liang[PHY_NO].s84 = gu_ding_dian[m_link[2]].s88;
                    VLMAngleSetup dlg(parentWidget());
                    if (dlg.exec() == 1)
                        prepareObjects();
                    else
                        du_liang[PHY_NO].i0 = 0;
                    m_link[0] = 0;
                    m_link[1] = 0;
                    m_link[2] = 0;
                    m_kind1 = 0;
                    m_kind2 = 0;
                    m_kind3 = 0;
                    creat_key = 0;
                } else {
                    NK2MessageBox::warning(this, "", tr(s_msgNoMoreMeasures));
                    m_link[0] = 0;
                    m_link[1] = 0;
                    m_link[2] = 0;
                    m_kind1 = 0;
                    m_kind2 = 0;
                    m_kind3 = 0;
                    creat_key = 0;
                    return;
                }
                break;
            }
        }
        if (m_step == 0)
            return;
        for (i = 0; i < 100; i++) {
            if (gu_ding_dian[i].i0 == 0)
                break;
            if (pow(x - (CENTRX + gu_ding_dian[i].d8 / ENLARGE), 2)
                + pow(y - (CENTRY - gu_ding_dian[i].d16 / ENLARGE), 2) <= 16) {
                m_link[2] = i;
                m_kind3 = 2;
                m_step = 0;
                for (i = 0; i < 100 && du_liang[i].i0 != 0; i++)
                    ;
                if (i < 99) {
                    PHY_NO = i;
                    du_liang[PHY_NO].i40 = m_kind1;
                    if (m_kind1 == 1)
                        du_liang[PHY_NO].s76 = s_obj[m_link[0]].s480;
                    if (m_kind1 == 2)
                        du_liang[PHY_NO].s76 = gu_ding_dian[m_link[0]].s88;
                    du_liang[PHY_NO].i48 = m_kind2;
                    if (m_kind2 == 1)
                        du_liang[PHY_NO].s80 = s_obj[m_link[1]].s480;
                    if (m_kind2 == 2)
                        du_liang[PHY_NO].s80 = gu_ding_dian[m_link[1]].s88;
                    du_liang[PHY_NO].i56 = m_kind3;
                    if (m_kind3 == 1)
                        du_liang[PHY_NO].s84 = s_obj[m_link[2]].s480;
                    if (m_kind3 == 2)
                        du_liang[PHY_NO].s84 = gu_ding_dian[m_link[2]].s88;
                    VLMAngleSetup dlg(parentWidget());
                    if (dlg.exec() == 1)
                        prepareObjects();
                    else
                        du_liang[PHY_NO].i0 = 0;
                    m_link[0] = 0;
                    m_link[1] = 0;
                    m_link[2] = 0;
                    m_kind1 = 0;
                    m_kind2 = 0;
                    m_kind3 = 0;
                    creat_key = 0;
                } else {
                    NK2MessageBox::warning(this, "", tr(s_msgNoMoreMeasures));
                    m_link[0] = 0;
                    m_link[1] = 0;
                    m_link[2] = 0;
                    m_kind1 = 0;
                    m_kind2 = 0;
                    m_kind3 = 0;
                    creat_key = 0;
                }
                break;
            }
        }
    }
}

/* The distance between two objects or auxiliary points. */
void VLMCanvasView::createObjectDistance()
{
    int i;
    int x = m_x;
    int y = m_y;
    if (m_step == 0) {
        for (i = 0; i < 50; i++) {
            if (s_obj[i].i0 == 0)
                break;
            if (pow(x - s_obj[i].i348, 2) + pow(y - s_obj[i].i352, 2)
                <= pow(s_obj[i].i356 + 1, 2)) {
                m_kind1 = 1;
                m_step = 1;
                m_link[0] = i;
                m_fromX = x;
                m_fromY = y;
                m_pressX = x;
                m_pressY = y;
                break;
            }
        }
        if (m_step == 1)
            return;
        for (i = 0; i < 100; i++) {
            if (gu_ding_dian[i].i0 == 0)
                break;
            if (pow(x - (CENTRX + gu_ding_dian[i].d8 / ENLARGE), 2)
                + pow(y - (CENTRY - gu_ding_dian[i].d16 / ENLARGE), 2) <= 16) {
                m_kind1 = 2;
                m_step = 1;
                m_link[0] = i;
                m_fromX = x;
                m_fromY = y;
                m_pressX = x;
                m_pressY = y;
                break;
            }
        }
    } else {
        for (i = 0; i < 50; i++) {
            if (s_obj[i].i0 == 0)
                break;
            if (pow(x - s_obj[i].i348, 2) + pow(y - s_obj[i].i352, 2)
                <= pow(s_obj[i].i356 + 1, 2)) {
                m_link[1] = i;
                m_kind2 = 1;
                m_step = 0;
                for (i = 0; i < 100 && du_liang[i].i0 != 0; i++)
                    ;
                if (i < 99) {
                    PHY_NO = i;
                    du_liang[PHY_NO].i40 = m_kind1;
                    if (m_kind1 == 1)
                        du_liang[PHY_NO].s76 = s_obj[m_link[0]].s480;
                    if (m_kind1 == 2)
                        du_liang[PHY_NO].s76 = gu_ding_dian[m_link[0]].s88;
                    du_liang[PHY_NO].i48 = m_kind2;
                    if (m_kind2 == 1)
                        du_liang[PHY_NO].s80 = s_obj[m_link[1]].s480;
                    if (m_kind2 == 2)
                        du_liang[PHY_NO].s80 = gu_ding_dian[m_link[1]].s88;
                    VLMDistanceSetup dlg(parentWidget());
                    if (dlg.exec() == 1)
                        prepareObjects();
                    else
                        du_liang[PHY_NO].i0 = 0;
                    m_link[0] = 0;
                    m_link[1] = 0;
                    m_link[2] = 0;
                    m_kind1 = 0;
                    m_kind2 = 0;
                    m_kind3 = 0;
                    creat_key = 0;
                } else {
                    NK2MessageBox::warning(this, "", tr(s_msgNoMoreMeasures));
                    m_link[0] = 0;
                    m_link[1] = 0;
                    m_link[2] = 0;
                    m_kind1 = 0;
                    m_kind2 = 0;
                    m_kind3 = 0;
                    creat_key = 0;
                    return;
                }
                break;
            }
        }
        if (m_step == 0)
            return;
        for (i = 0; i < 100; i++) {
            if (gu_ding_dian[i].i0 == 0)
                break;
            if (pow(x - (CENTRX + gu_ding_dian[i].d8 / ENLARGE), 2)
                + pow(y - (CENTRY - gu_ding_dian[i].d16 / ENLARGE), 2) <= 16) {
                m_link[1] = i;
                m_kind2 = 2;
                m_step = 0;
                for (i = 0; i < 100 && du_liang[i].i0 != 0; i++)
                    ;
                if (i < 99) {
                    PHY_NO = i;
                    du_liang[PHY_NO].i40 = m_kind1;
                    if (m_kind1 == 1)
                        du_liang[PHY_NO].s76 = s_obj[m_link[0]].s480;
                    if (m_kind1 == 2)
                        du_liang[PHY_NO].s76 = gu_ding_dian[m_link[0]].s88;
                    du_liang[PHY_NO].i48 = m_kind2;
                    if (m_kind2 == 1)
                        du_liang[PHY_NO].s80 = s_obj[m_link[1]].s480;
                    if (m_kind2 == 2)
                        du_liang[PHY_NO].s80 = gu_ding_dian[m_link[1]].s88;
                    VLMDistanceSetup dlg(parentWidget());
                    if (dlg.exec() == 1)
                        prepareObjects();
                    else
                        du_liang[PHY_NO].i0 = 0;
                    m_link[0] = 0;
                    m_link[1] = 0;
                    m_link[2] = 0;
                    m_kind1 = 0;
                    m_kind2 = 0;
                    m_kind3 = 0;
                    creat_key = 0;
                } else {
                    NK2MessageBox::warning(this, "", tr(s_msgNoMoreMeasures));
                    m_link[0] = 0;
                    m_link[1] = 0;
                    m_link[2] = 0;
                    m_kind1 = 0;
                    m_kind2 = 0;
                    m_kind3 = 0;
                    creat_key = 0;
                }
                break;
            }
        }
    }
}

/* A measurement of the object under the press (VLMObjectPara). */
void VLMCanvasView::createObjectPara()
{
    int i;
    int x = m_x;
    int y = m_y;
    for (i = 0; i < 50; i++) {
        if (s_obj[i].i0 == 0)
            break;
        if (pow(x - s_obj[i].i348, 2) + pow(y - s_obj[i].i352, 2)
            <= pow(s_obj[i].i356 + 1, 2)) {
            creat_key = 0;
            temp_NO = i;
            for (i = 0; i < 100 && du_liang[i].i0 != 0; i++)
                ;
            if (i >= 99) {
                NK2MessageBox::warning(this, "", tr(s_msgNoMoreMeasures));
                return;
            }
            PHY_NO = i;
            VLMObjectPara dlg(parentWidget());
            if (dlg.exec() == 1)
                prepareObjects();
            else
                du_liang[PHY_NO].i0 = 0;
            break;
        }
    }
}

/* The dragged object's outline on the saved picture (m_pixmap204). */
void VLMCanvasView::drawMovingObject()
{
    if (m_pixmap204.isNull())
        return;

    int n, x, y, r;
    QPainter p(&m_screen);
    p.setPen(Qt::red);
    p.setBrush(Qt::NoBrush);
    switch (adjust_key) {
    case 1:
        x = (int)(CENTRX + s_obj[PHY_NO].d232 / ENLARGE);
        y = (int)(CENTRY - s_obj[PHY_NO].d240 / ENLARGE);
        if (s_obj[PHY_NO].i0 == 1)
            p.drawEllipse(x - s_obj[PHY_NO].i356, y - s_obj[PHY_NO].i356, s_obj[PHY_NO].i356 * 2, s_obj[PHY_NO].i356 * 2);
        else if (s_obj[PHY_NO].i0 == 4) {
            int x1 = x + s_obj[PHY_NO].i388;
            int y1 = y + s_obj[PHY_NO].i392;
            int x2 = x + s_obj[PHY_NO].i396;
            int y2 = y + s_obj[PHY_NO].i400;
            QPointArray pa(3);
            pa[0] = QPoint(x1, y2);
            pa[1] = QPoint(x2, y2);
            if (s_obj[PHY_NO].i76 == 0)
                pa[2] = QPoint(x2, y1);
            else if (s_obj[PHY_NO].i76 == 1)
                pa[2] = QPoint(x1, y1);
            p.drawPolygon(pa, false, 0, 3);
        } else
            p.drawRect(x + s_obj[PHY_NO].i388, y + s_obj[PHY_NO].i392,
                       s_obj[PHY_NO].i396 - s_obj[PHY_NO].i388, s_obj[PHY_NO].i400 - s_obj[PHY_NO].i392);
        break;
    case 2:
        x = (int)(CENTRX + EE[PHY_NO][0] / ENLARGE);
        y = (int)(CENTRY - EE[PHY_NO][1] / ENLARGE);
        n = sub_struct_name_to_index(EE_name[PHY_NO]);
        r = sub_struct[n]->i24;
        p.drawEllipse(x - r, y - r, r * 2, r * 2);
        break;
    case 3:
        p.drawRect((int)(CENTRX + EA[PHY_NO][0] / ENLARGE), (int)(CENTRY - EA[PHY_NO][1] / ENLARGE),
                   (int)(CENTRX + EA[PHY_NO][2] / ENLARGE) - (int)(CENTRX + EA[PHY_NO][0] / ENLARGE),
                   (int)(CENTRY - EA[PHY_NO][3] / ENLARGE) - (int)(CENTRY - EA[PHY_NO][1] / ENLARGE));
        break;
    case 5:
        p.drawRect((int)(CENTRX + BA[PHY_NO][0] / ENLARGE), (int)(CENTRY - BA[PHY_NO][1] / ENLARGE),
                   (int)(CENTRX + BA[PHY_NO][2] / ENLARGE) - (int)(CENTRX + BA[PHY_NO][0] / ENLARGE),
                   (int)(CENTRY - BA[PHY_NO][3] / ENLARGE) - (int)(CENTRY - BA[PHY_NO][1] / ENLARGE));
        break;
    case 6:
        x = (int)(CENTRX + MMM[PHY_NO][0] / ENLARGE);
        y = (int)(CENTRY - MMM[PHY_NO][1] / ENLARGE);
        n = sub_struct_name_to_index(MMM_name[PHY_NO]);
        r = sub_struct[n]->i24;
        p.drawEllipse(x - r, y - r, r * 2, r * 2);
        break;
    case 7:
        p.drawRect((int)(CENTRX + ZZ[PHY_NO][0] / ENLARGE), (int)(CENTRY - ZZ[PHY_NO][1] / ENLARGE),
                   (int)(CENTRX + ZZ[PHY_NO][2] / ENLARGE) - (int)(CENTRX + ZZ[PHY_NO][0] / ENLARGE),
                   (int)(CENTRY - ZZ[PHY_NO][3] / ENLARGE) - (int)(CENTRY - ZZ[PHY_NO][1] / ENLARGE));
        break;
    case 12:
        p.drawLine((int)(CENTRX + TH[PHY_NO][0] / ENLARGE), (int)(CENTRY - TH[PHY_NO][1] / ENLARGE),
                   s_obj[(int)TH[PHY_NO][5]].i348, s_obj[(int)TH[PHY_NO][5]].i352);
        break;
    case 14:
        p.drawLine((int)(CENTRX + TB[PHY_NO][5] / ENLARGE), (int)(CENTRY - TB[PHY_NO][6] / ENLARGE),
                   (int)(CENTRX + TB[PHY_NO][7] / ENLARGE), (int)(CENTRY - TB[PHY_NO][8] / ENLARGE));
        break;
    case 15:
        r = (int)(CT[PHY_NO][4] / ENLARGE);
        p.drawArc((int)(CENTRX + CT[PHY_NO][0] / ENLARGE - r), (int)(CENTRY - CT[PHY_NO][1] / ENLARGE - r), r * 2, r * 2,
                  (int)(CT[PHY_NO][2] * (180 / M_PI) * 16), (int)((CT[PHY_NO][3] - CT[PHY_NO][2]) * (180 / M_PI) * 16));
        break;
    case 16:
        p.drawLine((int)(CENTRX + SH[PHY_NO][0] / ENLARGE), (int)(CENTRY - SH[PHY_NO][1] / ENLARGE),
                   s_obj[(int)SH[PHY_NO][5]].i348, s_obj[(int)SH[PHY_NO][5]].i352);
        break;
    case 18:
        p.drawLine((int)(CENTRX + GAN[PHY_NO][0] / ENLARGE), (int)(CENTRY - GAN[PHY_NO][1] / ENLARGE),
                   s_obj[(int)GAN[PHY_NO][5]].i348, s_obj[(int)GAN[PHY_NO][5]].i352);
        break;
    case 20:
        x = (int)(CENTRX + ding_zi[PHY_NO].d8 / ENLARGE);
        y = (int)(CENTRY - ding_zi[PHY_NO].d16 / ENLARGE);
        n = sub_struct_name_to_index(ding_zi[PHY_NO].s24);
        r = sub_struct[n]->i24;
        p.drawEllipse(x - r / 2, y - r / 2, r, r);
        break;
    case 21:
        x = (int)(CENTRX + hua_lun[PHY_NO].d8 / ENLARGE);
        y = (int)(CENTRY - hua_lun[PHY_NO].d16 / ENLARGE);
        n = sub_struct_name_to_index(hua_lun[PHY_NO].s28);
        r = sub_struct[n]->i24;
        p.drawEllipse(x - r, y - r, r * 2, r * 2);
        break;
    case 51:
        x = (int)(CENTRX + gu_ding_dian[PHY_NO].d8 / ENLARGE);
        y = (int)(CENTRY - gu_ding_dian[PHY_NO].d16 / ENLARGE);
        p.drawEllipse(x - 4, y - 4, 8, 8);
        break;
    case 62: {
        QFont f;
        f.setPointSize(zhu_shi[PHY_NO].i32);
        QFontMetrics fm(f);
        p.drawRect(zhu_shi[PHY_NO].i0, zhu_shi[PHY_NO].i4, zhu_shi[PHY_NO].i8, fm.height());
        break;
    }
    case 101:
    case 102:
    case 103:
    case 104: {
#ifdef __mips__
        char buf[20];           // 14 digits and more (dialog: 10 at most) write behind the end
#else
        char buf[100];
#endif
        QFont f;
        f.setPointSize(12);
        QFontMetrics fm(f);
        gcvt(du_liang[PHY_NO].d32, abs(text_out_bit), buf);
        x = m_x - m_grabX;
        y = m_y - m_grabY;
        int w = fm.width(du_liang[PHY_NO].s68 + buf);
        p.drawRect(x, y, w, fm.height());
        break;
    }
    case 1000:
        p.drawRect(zhu_shi_s[PHY_NO].i4, zhu_shi_s[PHY_NO].i8, zhu_shi_s[PHY_NO].i12, zhu_shi_s[PHY_NO].i16);
        break;
    }
    p.end();
    bitBlt(this, 0, 0, &m_screen, 0, 0, -1, -1, CopyROP, false);
    m_screen = m_pixmap204;
}

/* Delete a moving object, unless something hangs on it or lies on it. The
 * variables of the object go too; jian_qie (cut) skips the question. */
void VLMCanvasView::delete_s_obj(int no)
{
    int i;
    for (i = 0; TH_name[i] != ""; i++) {
        if (TH[i][5] == no) {
            NK2MessageBox::warning(this, "", tr(s_msgDeleteLinksFirst));
            return;
        }
    }
    for (i = 0; E_TH_name[i] != ""; i++) {
        if (E_TH[i][0] == no || E_TH[i][1] == no) {
            NK2MessageBox::warning(this, "", tr(s_msgDeleteLinksFirst));
            return;
        }
    }
    for (i = 0; SH_name[i] != ""; i++) {
        if (SH[i][5] == no) {
            NK2MessageBox::warning(this, "", tr(s_msgDeleteLinksFirst));
            return;
        }
    }
    for (i = 0; E_SH_name[i] != ""; i++) {
        if (E_SH[i][0] == no || E_SH[i][1] == no) {
            NK2MessageBox::warning(this, "", tr(s_msgDeleteLinksFirst));
            return;
        }
    }
    for (i = 0; GAN_name[i] != ""; i++) {
        if (GAN[i][5] == no) {
            NK2MessageBox::warning(this, "", tr(s_msgDeleteLinksFirst));
            return;
        }
    }
    for (i = 0; E_GAN_name[i] != ""; i++) {
        if (E_GAN[i][0] == no || E_GAN[i][1] == no) {
            NK2MessageBox::warning(this, "", tr(s_msgDeleteLinksFirst));
            return;
        }
    }
    for (i = 0; i < 50; i++) {
        if (s_obj[i].d264 == 0)
            break;
        if (s_obj[i].i0 == 2 && s_obj[i].i72 == no) {
            if (s_obj[no].i0 == 3)
                NK2MessageBox::warning(this, "", tr("\xc4\xfa\xb1\xd8\xd0\xeb\xcf\xc8\xc9\xbe\xb3\xfd\xb7\xc5\xd4\xda\xd5\xe2\xb8\xf6\xc6\xbd\xb0\xe5\xc9\xcf\xb5\xc4\xc4\xbe\xbf\xe9!"));   /* 您必须先删除放在这个平板上的木块! */
            else if (s_obj[no].i0 == 4)
                NK2MessageBox::warning(this, "", tr("\xc4\xfa\xb1\xd8\xd0\xeb\xcf\xc8\xc9\xbe\xb3\xfd\xb7\xc5\xd4\xda\xd5\xe2\xb8\xf6\xd0\xb1\xc3\xe6\xc9\xcf\xb5\xc4\xc4\xbe\xbf\xe9!"));   /* 您必须先删除放在这个斜面上的木块! */
            return;
        }
    }
    if (jian_qie == 1) {
        adjust_key = 0;
        s_obj[no].d264 = 0;
        s_obj[no].i0 = 0;
        for (i = 0; i < myallbl.num; i++) {
            if (front_dot_end(0, myallbl.b[i].name) == s_obj[no].s480) {
                myallbl.deletebl(i);
                i--;
            }
        }
        deal_th_data();
        deal_e_th_data();
        deal_sh_data();
        deal_e_sh_data();
        deal_gan_data();
        deal_e_gan_data();
        DealObjData();
        deal_du_liang_data();
        jian_qie = 0;
    } else {
        if (!NK2MessageBox::query("", tr("\xc8\xb7\xb6\xa8\xc9\xbe\xb3\xfd\xd1\xa1\xb6\xa8\xb5\xc4\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xa3\xbf"), tr("\xca\xc7"), tr("\xb7\xf1"), this))   /* 确定删除选定的运动对象？ / 是 / 否 */
            return;
        adjust_key = 0;
        s_obj[no].d264 = 0;
        s_obj[no].i0 = 0;
        for (i = 0; i < myallbl.num; i++) {
            if (front_dot_end(0, myallbl.b[i].name) == s_obj[no].s480) {
                myallbl.deletebl(i);
                i--;
            }
        }
        deal_th_data();
        deal_e_th_data();
        deal_sh_data();
        deal_e_sh_data();
        deal_gan_data();
        deal_e_gan_data();
        DealObjData();
        deal_du_liang_data();
    }
}

/* 多行注释: a multi-line note. */
void VLMCanvasView::createDuo_Zhu()
{
    int i;
    for (i = 0; i < 100 && zhu_shi_s[i].i0 != 0; i++)
        ;
    if (i >= 98) {
        NK2MessageBox::warning(this, "", tr(s_msgNoMoreObjects));
        return;
    }
    zhu_shi_s[i].i0 = 0;
    zhu_shi_s[i].l48.clear();
    zhu_shi_s[i].i4 = m_x;
    zhu_shi_s[i].i8 = m_y;
    zhu_shi_s[i].i24 = 0xffffff;
    if (gndcolor == 0xffffff)
        zhu_shi_s[i].i24 = 0;
    PHY_NO = i;
    zhu_shi_s_no++;
    zhu_shi_s[i].s52 = tr("\xb6\xe0\xd0\xd0\xd7\xa2\xca\xcd") + QString::number(zhu_shi_s_no);   /* 多行注释 */
    creat_key = 0;
    vlmSportObjectSet dlg((E_CREATE_KEY)1000, (THINGTYPE)0, parentWidget(), "vlmSportObjectSetMainWin");
    if (dlg.exec() == 1) {
        prepareObjects();
    } else {
        zhu_shi_s[PHY_NO].i0 = 0;
    }
}

/* 辅助点: an auxiliary point. */
void VLMCanvasView::createFuZhu()
{
    int i;
    for (i = 0; i < 100 && gu_ding_dian[i].i0 != 0; i++)
        ;
    if (i >= 99) {
        NK2MessageBox::warning(this, "", tr(s_msgNoMoreObjects));
        return;
    }
    double x = (m_x - CENTRX) * ENLARGE;
    double y = (CENTRY - m_y) * ENLARGE;
    gu_ding_dian[i].d8 = x;
    gu_ding_dian[i].d16 = y;
    PHY_NO = i;
    gu_ding_dian_no++;
    gu_ding_dian[i].s88 = tr("\xb8\xa8\xd6\xfa\xb5\xe3") + QString::number(gu_ding_dian_no);   /* 辅助点 */
    creat_key = 0;
    vlmSportObjectSet dlg((E_CREATE_KEY)51, (THINGTYPE)0, parentWidget(), "vlmSportObjectSetMainWin");
    if (dlg.exec() == 1) {
        prepareObjects();
    } else {
        gu_ding_dian[PHY_NO].i0 = 0;
    }
}

/* 动态注释: a note whose text a program can change; each has a program of its
 * own after the main one (myallcx). */
void VLMCanvasView::createDong_Zhu()
{
    int i;
    for (i = 0; i < 100 && zhu_shi[i].i40 != 0; i++)
        ;
    if (i >= 99) {
        NK2MessageBox::warning(this, "", tr(s_msgNoMoreObjects));
        return;
    }
    PHY_NO = i;
    zhu_shi_no++;
    zhu_shi[i].s52 = tr("\xd7\xa2\xca\xcd") + QString::number(zhu_shi_no);   /* 注释 */
    zhu_shi[PHY_NO].i0 = m_x;
    zhu_shi[PHY_NO].i4 = m_y;
    zhu_shi[PHY_NO].i20 = 0xffffff;
    if (gndcolor == 0xffffff)
        zhu_shi[PHY_NO].i20 = 0;
    creat_key = 0;
    vlmSportObjectSet dlg((E_CREATE_KEY)62, (THINGTYPE)0, parentWidget(), "vlmSportObjectSetMainWin");
    if (dlg.exec() == 1) {
        for (i = 0; i < 100 && zhu_shi[i].i40 != 0; i++)
            ;
        myallcx.num = i + 1;
        prepareObjects();
    } else {
        zhu_shi[PHY_NO].i40 = 0;
    }
}

/* 引力质心: a gravitation centre at the press position. */
void VLMCanvasView::createYinLi()
{
    int i;
    for (i = 0; i < 20 && MMM_name[i] != ""; i++)
        ;
    if (i >= 19) {
        NK2MessageBox::warning(this, "", tr(s_msgNoMoreObjects));
        return;
    }
    PHY_NO = i;
    do {
        MMM_no++;
        MMM_name[PHY_NO] = tr("\xd2\xfd\xc1\xa6\xd6\xca\xd0\xc4") + QString::number(MMM_no);   /* 引力质心 */
    } while (sub_struct_name_to_index(MMM_name[PHY_NO]) != -1);
    double x = (m_x - CENTRX) * ENLARGE;
    double y = (CENTRY - m_y) * ENLARGE;
    MMM[PHY_NO][0] = x;
    MMM[PHY_NO][1] = y;
    sub_struct[sub_struct_count] = new SUB_STRUCT;
    sub_struct[sub_struct_count]->i0 = creat_key;
    sub_struct[sub_struct_count]->i4 = 1;
    sub_struct[sub_struct_count]->i8 = 1;
    sub_struct[sub_struct_count]->s124 = MMM_name[PHY_NO];
    sub_struct[sub_struct_count]->i12 = 1;
    sub_struct[sub_struct_count]->i16 = 1;
    sub_struct[sub_struct_count]->i20 = 1;
    sub_struct[sub_struct_count]->i24 = 10;
    sub_struct[sub_struct_count]->i28 = qRgb(128, 64, 64);
    sub_struct[sub_struct_count]->i32 = qRgb(243, 243, 210);
    sub_struct[sub_struct_count]->i36 = qRgb(128, 64, 64);
    setSubStructFont(sub_struct_count);
    sub_struct_count++;
    creat_key = 0;
    vlmSportObjectSet dlg(E_CREATE_YINLI, (THINGTYPE)0, parentWidget(), "vlmSportObjectSetMainWin");
    if (dlg.exec() == 1) {
        QStringList texts, names;
        dlg.getValbList(texts, names);
        addMyAllBl(E_CREATE_YINLI, MMM_name[PHY_NO], texts, names);
        prepareObjects();
    } else {
        MMM_name[PHY_NO] = "";
        delSubStructData();
        deal_MMM_data();
    }
}

/* 运动对象, 滑块, 平板, 斜面 (obj_type 1..4) at the press position. A 滑块
 * must be put on a 平板 or on a 斜面 that carries none yet. */
void VLMCanvasView::createBall()
{
    int i, j;
    int on = -1;
    if (obj_type == 2) {
        int n = -1;
        for (i = 0; i < 50; i++) {
            if (s_obj[i].i0 == 0)
                break;
            if (s_obj[i].i348 + s_obj[i].i388 < m_x && m_x < s_obj[i].i348 + s_obj[i].i396
                && s_obj[i].i352 + s_obj[i].i392 < m_y && m_y < s_obj[i].i352 + s_obj[i].i400
                && s_obj[i].i0 == 3) {
                n = i;
                break;
            }
            if (s_obj[i].i0 == 4 && bevelContainsPoint(i, m_x, m_y)) {
                for (j = 0; j < 50; j++) {
                    if (s_obj[j].i0 == 0)
                        break;
                    if (s_obj[j].i72 == i && s_obj[j].i0 == 2) {
                        NK2MessageBox::warning(this, "", tr("\xd0\xb1\xc3\xe6\xc9\xcf\xd6\xbb\xc4\xdc\xb7\xc5\xd2\xbb\xb8\xf6\xbb\xac\xbf\xe9!"));   /* 斜面上只能放一个滑块! */
                        creat_key = 0;
                        adjust_key = 0;
                        return;
                    }
                }
                if (j != -1) {
                    n = i;
                    break;
                }
            }
        }
        if (n == -1)
            return;
        on = n;
    }
    for (i = 0; i < 50 && s_obj[i].i0 != 0; i++)
        ;
    if (i < 49) {
        PHY_NO = i;
again:
        s_obj_no++;
        QString no = QString::number(s_obj_no);
        s_obj[PHY_NO].i0 = obj_type;
        s_obj[PHY_NO].i360 = 0xff00;
        s_obj[PHY_NO].i364[0] = 0;
        s_obj[PHY_NO].i364[1] = 255;
        s_obj[PHY_NO].i364[2] = 0;
        switch (obj_type) {
        case 1:
            s_obj[PHY_NO].s480 = tr("\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3") + no;   /* 运动对象 */
            break;
        case 2:
            s_obj[PHY_NO].s480 = tr("\xbb\xac\xbf\xe9") + no;   /* 滑块 */
            s_obj[PHY_NO].i72 = on;
            break;
        case 3:
            s_obj[PHY_NO].s480 = tr("\xc6\xbd\xb0\xe5") + no;   /* 平板 */
            break;
        case 4:
            s_obj[PHY_NO].s480 = tr("\xd0\xb1\xc3\xe6") + no;   /* 斜面 */
            break;
        }
        for (i = 0; i < 50; i++) {
            if (s_obj[i].i0 == 0)
                break;
            if (i == PHY_NO)
                continue;
            if (s_obj[PHY_NO].s480 == s_obj[i].s480)
                goto again;
        }
        if (sub_struct_name_to_index(s_obj[PHY_NO].s480) != -1)
            goto again;
        double x = (m_x - CENTRX) * ENLARGE;
        double y = (CENTRY - m_y) * ENLARGE;
        s_obj[PHY_NO].d264 = 1;
        s_obj[PHY_NO].d232 = x;
        s_obj[PHY_NO].d240 = y;
        s_obj[PHY_NO].i116 = 1;
        s_obj[PHY_NO].i120 = 1;
        if (obj_type == 1)
            s_obj[PHY_NO].d288 = 10 * ENLARGE;
        else if (obj_type == 2) {
            s_obj[PHY_NO].d8 = 16 * ENLARGE;
            s_obj[PHY_NO].d16 = 16 * ENLARGE;
        } else if (obj_type == 3) {
            s_obj[PHY_NO].d8 = 160 * ENLARGE;
            s_obj[PHY_NO].d16 = 8 * ENLARGE;
        } else if (obj_type == 4) {
            s_obj[PHY_NO].d16 = 60 * ENLARGE;
            s_obj[PHY_NO].d56 = 30;
        }
        creat_key = 0;
        vlmSportObjectSet dlg(E_CREATE_BALL, (THINGTYPE)obj_type, parentWidget(), "vlmSportObjectSetMainWin");
        if (dlg.exec() == 1) {
            QStringList texts, names;
            dlg.getValbList(texts, names);
            addMyAllBl(E_CREATE_BALL, s_obj[PHY_NO].s480, texts, names);
            set_sh_e_sh();
            prepareObjects();
        } else {
            s_obj[PHY_NO].i0 = 0;
        }
    } else
        NK2MessageBox::warning(this, "", tr(s_msgNoMoreObjects));
}

/* Nobody calls the next three (createBall handles the four types itself);
 * the names are ours. */
void VLMCanvasView::createHuaKuai()
{
    createBall();
}

void VLMCanvasView::createPingBan()
{
    createBall();
}

void VLMCanvasView::createXieMian()
{
    createBall();
}

/* 点电荷: a point charge at the press position; the field lines and the
 * equipotential lines are redrawn when they are on. */
void VLMCanvasView::createDianHe()
{
    int i;
    for (i = 0; i < 20 && EE_name[i] != ""; i++)
        ;
    if (i >= 19) {
        NK2MessageBox::warning(this, "", tr(s_msgNoMoreObjects));
        return;
    }
    PHY_NO = i;
    do {
        ee_no++;
        EE_name[PHY_NO] = tr("\xb5\xe3\xb5\xe7\xba\xc9") + QString::number(ee_no);   /* 点电荷 */
    } while (sub_struct_name_to_index(EE_name[PHY_NO]) != -1);
    double x = (m_x - CENTRX) * ENLARGE;
    double y = (CENTRY - m_y) * ENLARGE;
    EE[PHY_NO][0] = x;
    EE[PHY_NO][1] = y;
    sub_struct[sub_struct_count] = new SUB_STRUCT;
    sub_struct[sub_struct_count]->i0 = creat_key;
    sub_struct[sub_struct_count]->i4 = 1;
    sub_struct[sub_struct_count]->i8 = 1;
    sub_struct[sub_struct_count]->s124 = EE_name[PHY_NO];
    sub_struct[sub_struct_count]->i12 = 1;
    sub_struct[sub_struct_count]->i16 = 1;
    sub_struct[sub_struct_count]->i20 = 0;
    sub_struct[sub_struct_count]->i24 = 10;
    sub_struct[sub_struct_count]->i28 = qRgb(0, 0, 160);
    sub_struct[sub_struct_count]->i32 = qRgb(216, 237, 239);
    sub_struct[sub_struct_count]->i36 = qRgb(0, 0, 160);
    setSubStructFont(sub_struct_count);
    sub_struct_count++;
    creat_key = 0;
    vlmSportObjectSet dlg(E_CREATE_DIANHE, (THINGTYPE)0, parentWidget(), "vlmSportObjectSetMainWin");
    if (dlg.exec() == 1) {
        QStringList texts, names;
        dlg.getValbList(texts, names);
        addMyAllBl(E_CREATE_DIANHE, EE_name[PHY_NO], texts, names);
        prepareObjects();
        if (dian_li_xian[0] == 1) {
            drawElectricPowerLine();
            repaint(false);
        }
        if (deng_shi_mian[0] == 1) {
            drawEqualForceFace();
            repaint(false);
        }
    } else {
        EE_name[PHY_NO] = "";
        delSubStructData();
        deal_ee_data();
    }
}

/* 圆弧轨道: a circular track; the first press is the centre, the second a
 * point of the circle. The table is searched one row too far (21), as the
 * vendor does. */
void VLMCanvasView::createYuan_Gui()
{
    double x = (m_x - CENTRX) * ENLARGE;
    double y = (CENTRY - m_y) * ENLARGE;
    if (m_step == 0) {
        m_startX = x;
        m_startY = y;
        m_step = 1;
        m_pressX = m_x;
        m_pressY = m_y;
    } else {
        m_endX = x;
        m_endY = y;
        m_step = 0;
        if (m_startX != m_endX || m_startY != m_endY) {
            int i;
            for (i = 0; i < 21 && CT_name[i] != ""; i++)
                ;
            if (i >= 19) {
                NK2MessageBox::warning(this, "", tr(s_msgNoMoreObjects));
                return;
            }
            PHY_NO = i;
            do {
                ct_no++;
                CT_name[PHY_NO] = tr("\xd4\xb2\xbb\xa1\xb9\xec\xb5\xc0") + QString::number(ct_no);   /* 圆弧轨道 */
            } while (sub_struct_name_to_index(CT_name[PHY_NO]) != -1);
            double r = sqrt(pow(m_startX - m_endX, 2) + pow(m_startY - m_endY, 2));
            CT[PHY_NO][0] = m_startX;
            CT[PHY_NO][1] = m_startY;
            CT[PHY_NO][2] = 0;
            CT[PHY_NO][3] = 2 * M_PI;
            CT[PHY_NO][4] = r;
            m_startX = 0;
            m_endX = 0;
            m_startY = 0;
            m_endY = 0;
            sub_struct[sub_struct_count] = new SUB_STRUCT;
            sub_struct[sub_struct_count]->i0 = creat_key;
            sub_struct[sub_struct_count]->i4 = 1;
            sub_struct[sub_struct_count]->i8 = 1;
            sub_struct[sub_struct_count]->s124 = CT_name[PHY_NO];
            sub_struct[sub_struct_count]->i12 = 2;
            sub_struct[sub_struct_count]->i28 = qRgb(250, 250, 150);
            setSubStructFont(sub_struct_count);
            sub_struct_count++;
            creat_key = 0;
            vlmSportObjectSet dlg(E_CREATE_YUAN_GUI, (THINGTYPE)0, parentWidget(), "vlmSportObjectSetMainWin");
            if (dlg.exec() == 1) {
                QStringList texts, names;
                dlg.getValbList(texts, names);
                addMyAllBl(E_CREATE_YUAN_GUI, CT_name[PHY_NO], texts, names);
                prepareObjects();
            } else {
                CT_name[PHY_NO] = "";
                delSubStructData();
                deal_ct_data();
            }
        } else {
            m_startX = 0;
            m_endX = 0;
            m_startY = 0;
            m_endY = 0;
        }
    }
}

/* 直线轨道: a straight track between two presses, stored left end first. */
void VLMCanvasView::createZhi_Gui()
{
    double x = (m_x - CENTRX) * ENLARGE;
    double y = (CENTRY - m_y) * ENLARGE;
    if (m_step == 0) {
        m_startX = x;
        m_startY = y;
        m_step = 1;
        m_pressX = m_x;
        m_pressY = m_y;
    } else {
        m_endX = x;
        m_endY = y;
        m_step = 0;
        if (m_startX != m_endX || m_startY != m_endY) {
            int i;
            for (i = 0; i < 21 && TB_name[i] != ""; i++)
                ;
            if (i >= 19) {
                NK2MessageBox::warning(this, "", tr(s_msgNoMoreObjects));
                return;
            }
            PHY_NO = i;
            do {
                tb_no++;
                TB_name[PHY_NO] = tr("\xd6\xb1\xcf\xdf\xb9\xec\xb5\xc0") + QString::number(tb_no);   /* 直线轨道 */
            } while (sub_struct_name_to_index(TB_name[PHY_NO]) != -1);
            TB[PHY_NO][5] = m_startX;
            TB[PHY_NO][6] = m_startY;
            TB[PHY_NO][7] = m_endX;
            TB[PHY_NO][8] = m_endY;
            m_startX = 0;
            m_endX = 0;
            m_startY = 0;
            m_endY = 0;
            if (TB[PHY_NO][7] <= TB[PHY_NO][5]) {
                double t = TB[PHY_NO][7];
                TB[PHY_NO][7] = TB[PHY_NO][5];
                TB[PHY_NO][5] = t;
                t = TB[PHY_NO][8];
                TB[PHY_NO][8] = TB[PHY_NO][6];
                TB[PHY_NO][6] = t;
            }
            sub_struct[sub_struct_count] = new SUB_STRUCT;
            sub_struct[sub_struct_count]->i0 = creat_key;
            sub_struct[sub_struct_count]->i4 = 1;
            sub_struct[sub_struct_count]->i8 = 1;
            sub_struct[sub_struct_count]->s124 = TB_name[PHY_NO];
            sub_struct[sub_struct_count]->i12 = 2;
            sub_struct[sub_struct_count]->i28 = qRgb(250, 250, 150);
            setSubStructFont(sub_struct_count);
            sub_struct_count++;
            creat_key = 0;
            vlmSportObjectSet dlg(E_CREATE_ZHI_GUI, (THINGTYPE)0, parentWidget(), "vlmSportObjectSetMainWin");
            if (dlg.exec() == 1) {
                QStringList texts, names;
                dlg.getValbList(texts, names);
                addMyAllBl(E_CREATE_ZHI_GUI, TB_name[PHY_NO], texts, names);
                prepareObjects();
            } else {
                TB_name[PHY_NO] = "";
                delSubStructData();
                deal_tb_data();
            }
        } else {
            m_startX = 0;
            m_endX = 0;
            m_startY = 0;
            m_endY = 0;
        }
    }
}

/* 连接刚杆: a rod between two objects. */
void VLMCanvasView::createLian_Gan()
{
    int i;
    int mx = m_x;
    int my = m_y;
    if (m_step == 0) {
        for (i = 0; i < 50; i++) {
            if (s_obj[i].i0 == 0)
                break;
            if (s_obj[i].i0 == 3 || s_obj[i].i0 == 4)
                continue;
            if (s_obj[i].i348 + s_obj[i].i388 < mx && mx < s_obj[i].i348 + s_obj[i].i396
                && s_obj[i].i352 + s_obj[i].i392 < my && my < s_obj[i].i352 + s_obj[i].i400) {
                m_link[0] = i;
                m_step = 1;
                m_pressX = m_x;
                m_pressY = m_y;
                break;
            }
        }
    } else {
        for (i = 0; i < 50; i++) {
            if (s_obj[i].i0 == 0)
                break;
            if (s_obj[i].i0 == 3 || s_obj[i].i0 == 4)
                continue;
            if (s_obj[i].i348 + s_obj[i].i388 < mx && mx < s_obj[i].i348 + s_obj[i].i396
                && s_obj[i].i352 + s_obj[i].i392 < my && my < s_obj[i].i352 + s_obj[i].i400) {
                if (m_link[0] == i)
                    continue;
                m_link[1] = i;
                m_step = 0;
                for (i = 0; i < 20 && E_GAN_name[i] != ""; i++)
                    ;
                if (i >= 19)
                    NK2MessageBox::warning(this, "", tr(s_msgNoMoreObjects));
                else {
                    PHY_NO = i;
                    do {
                        e_gan_no++;
                        E_GAN_name[PHY_NO] = tr("\xc1\xac\xbd\xd3\xb8\xd5\xb8\xcb") + QString::number(e_gan_no);   /* 连接刚杆 */
                    } while (sub_struct_name_to_index(E_GAN_name[PHY_NO]) != -1);
                    double l = sqrt(pow(s_obj[m_link[1]].d232 - s_obj[m_link[0]].d232, 2)
                                    + pow(s_obj[m_link[1]].d240 - s_obj[m_link[0]].d240, 2));
                    E_GAN[PHY_NO][0] = m_link[0];
                    E_GAN[PHY_NO][1] = m_link[1];
                    E_GAN[PHY_NO][2] = l;
                    sub_struct[sub_struct_count] = new SUB_STRUCT;
                    sub_struct[sub_struct_count]->i0 = creat_key;
                    sub_struct[sub_struct_count]->i4 = 1;
                    sub_struct[sub_struct_count]->i8 = 1;
                    sub_struct[sub_struct_count]->s124 = E_GAN_name[PHY_NO];
                    sub_struct[sub_struct_count]->i16 = 2;
                    sub_struct[sub_struct_count]->i32 = qRgb(240, 240, 210);
                    setSubStructFont(sub_struct_count);
                    sub_struct_count++;
                    creat_key = 0;
                    vlmSportObjectSet dlg(E_CREATE_LIAN_GAN, (THINGTYPE)0, parentWidget(), "vlmSportObjectSetMainWin");
                    if (dlg.exec() == 1) {
                        QStringList texts, names;
                        dlg.getValbList(texts, names);
                        addMyAllBl(E_CREATE_LIAN_GAN, E_GAN_name[PHY_NO], texts, names);
                        prepareObjects();
                    } else {
                        E_GAN_name[PHY_NO] = "";
                        delSubStructData();
                        deal_e_gan_data();
                    }
                    m_link[0] = 0;
                    m_link[1] = 0;
                }
                return;
            }
        }
    }
}

/* 悬挂刚杆: a rod from the object of the first press to the fixed point of
 * the second. */
void VLMCanvasView::createXuan_Gan()
{
    int i;
    int mx = m_x;
    int my = m_y;
    if (m_step == 0) {
        for (i = 0; i < 50; i++) {
            if (s_obj[i].i0 == 0)
                break;
            if (s_obj[i].i0 == 3 || s_obj[i].i0 == 4)
                continue;
            if (s_obj[i].i348 + s_obj[i].i388 < mx && mx < s_obj[i].i348 + s_obj[i].i396
                && s_obj[i].i352 + s_obj[i].i392 < my && my < s_obj[i].i352 + s_obj[i].i400) {
                m_link[0] = i;
                m_step = 1;
                m_pressX = m_x;
                m_pressY = m_y;
                break;
            }
        }
    } else {
        m_step = 0;
        for (i = 0; i < 20 && GAN_name[i] != ""; i++)
            ;
        if (i >= 19) {
            NK2MessageBox::warning(this, "", tr(s_msgNoMoreObjects));
            return;
        }
        PHY_NO = i;
        do {
            gan_no++;
            GAN_name[PHY_NO] = tr("\xd0\xfc\xb9\xd2\xb8\xd5\xb8\xcb") + QString::number(gan_no);   /* 悬挂刚杆 */
        } while (sub_struct_name_to_index(GAN_name[PHY_NO]) != -1);
        double x = (m_x - CENTRX) * ENLARGE;
        double y = (CENTRY - m_y) * ENLARGE;
        double l = sqrt(pow(x - s_obj[m_link[0]].d232, 2)
                        + pow(y - s_obj[m_link[0]].d240, 2));
        GAN[PHY_NO][0] = x;
        GAN[PHY_NO][1] = y;
        GAN[PHY_NO][5] = m_link[0];
        GAN[PHY_NO][2] = l;
        sub_struct[sub_struct_count] = new SUB_STRUCT;
        sub_struct[sub_struct_count]->i0 = creat_key;
        sub_struct[sub_struct_count]->i4 = 1;
        sub_struct[sub_struct_count]->i8 = 1;
        sub_struct[sub_struct_count]->s124 = GAN_name[PHY_NO];
        sub_struct[sub_struct_count]->i12 = 4;
        sub_struct[sub_struct_count]->i16 = 2;
        sub_struct[sub_struct_count]->i28 = qRgb(240, 240, 210);
        sub_struct[sub_struct_count]->i32 = qRgb(240, 240, 210);
        setSubStructFont(sub_struct_count);
        sub_struct_count++;
        creat_key = 0;
        vlmSportObjectSet dlg(E_CREATE_XUAN_GAN, (THINGTYPE)0, parentWidget(), "vlmSportObjectSetMainWin");
        if (dlg.exec() == 1) {
            QStringList texts, names;
            dlg.getValbList(texts, names);
            addMyAllBl(E_CREATE_XUAN_GAN, GAN_name[PHY_NO], texts, names);
            prepareObjects();
        } else {
            GAN_name[PHY_NO] = "";
            delSubStructData();
            deal_gan_data();
        }
        m_link[0] = 0;
        m_link[1] = 0;
    }
}

/* 连接细绳: a rope from one object to another, over the pulleys pressed in
 * between (m_link: the object, the pulleys, the other object). */
void VLMCanvasView::createLian_Xing()
{
    int i;
    int mx = m_x;
    int my = m_y;
    if (m_step == 0) {
        for (i = 0; i < 50; i++) {
            if (s_obj[i].i0 == 0)
                break;
            if (s_obj[i].i0 == 3 || s_obj[i].i0 == 4)
                continue;
            if (s_obj[i].i348 + s_obj[i].i388 < mx && mx < s_obj[i].i348 + s_obj[i].i396
                && s_obj[i].i352 + s_obj[i].i392 < my && my < s_obj[i].i352 + s_obj[i].i400) {
                m_link[0] = i;
                m_step = 1;
                m_pressX = m_x;
                m_pressY = m_y;
                break;
            }
        }
    } else {
        for (i = 0; i < 20; i++) {
            if (hua_lun[i].i0 == 0)
                break;
            if (m_step >= 2) {
                int j;
                for (j = 1; j < m_step; j++) {
                    if (m_link[j] == i)
                        break;
                }
                if (j != m_step)
                    continue;
            }
            if (pow(mx - (CENTRX + hua_lun[i].d8 / ENLARGE), 2)
                    + pow(my - (CENTRY - hua_lun[i].d16 / ENLARGE), 2) <= 36) {
                m_link[m_step] = i;
                m_step++;
                return;
            }
        }
        for (i = 0; i < 50; i++) {
            if (s_obj[i].i0 == 0)
                break;
            if (s_obj[i].i0 == 3 || s_obj[i].i0 == 4)
                continue;
            if (s_obj[i].i348 + s_obj[i].i388 < mx && mx < s_obj[i].i348 + s_obj[i].i396
                && s_obj[i].i352 + s_obj[i].i392 < my && my < s_obj[i].i352 + s_obj[i].i400) {
                if (m_link[0] == i)
                    continue;
                m_link[m_step] = i;
                for (i = 0; i < 20 && E_SH_name[i] != ""; i++)
                    ;
                if (i >= 19) {
                    NK2MessageBox::warning(this, "", tr(s_msgNoMoreObjects));
                    return;
                }
                PHY_NO = i;
                do {
                    e_sh_no++;
                    E_SH_name[PHY_NO] = tr("\xc1\xac\xbd\xd3\xcf\xb8\xc9\xfe") + QString::number(e_sh_no);   /* 连接细绳 */
                } while (sub_struct_name_to_index(E_SH_name[PHY_NO]) != -1);
                E_SH[PHY_NO][0] = m_link[0];
                E_SH[PHY_NO][1] = m_link[m_step];
                if (m_step >= 2) {
                    for (i = 0; i < m_step - 1; i++)
                        e_sh_hua_lun[PHY_NO].i0[i] = m_link[i + 1];
                    e_sh_hua_lun[PHY_NO].i80 = m_step - 1;
                }
                double l = 0;
                if (e_sh_hua_lun[PHY_NO].i80 == 0) {
                    double dx = s_obj[(int)E_SH[PHY_NO][0]].d152 - s_obj[(int)E_SH[PHY_NO][1]].d152;
                    double dy = s_obj[(int)E_SH[PHY_NO][0]].d160 - s_obj[(int)E_SH[PHY_NO][1]].d160;
                    l = sqrt(pow(dx, 2) + pow(dy, 2));
                }
                if (e_sh_hua_lun[PHY_NO].i80 > 0) {
                    double dx = s_obj[(int)E_SH[PHY_NO][0]].d152 - hua_lun[e_sh_hua_lun[PHY_NO].i0[0]].d8;
                    double dy = s_obj[(int)E_SH[PHY_NO][0]].d160 - hua_lun[e_sh_hua_lun[PHY_NO].i0[0]].d16;
                    l += sqrt(pow(dx, 2) + pow(dy, 2));
                    for (i = 0; i < e_sh_hua_lun[PHY_NO].i80 - 1; i++) {
                        int p0 = e_sh_hua_lun[PHY_NO].i0[i];
                        int p1 = e_sh_hua_lun[PHY_NO].i0[i + 1];
                        double dx = hua_lun[p0].d8 - hua_lun[p1].d8;
                        double dy = hua_lun[p0].d16 - hua_lun[p1].d16;
                        l += sqrt(pow(dx, 2) + pow(dy, 2));
                    }
                    int q = (int)E_SH[PHY_NO][1];
                    int e = e_sh_hua_lun[PHY_NO].i0[e_sh_hua_lun[PHY_NO].i80 - 1];
                    double ex = s_obj[q].d152 - hua_lun[e].d8;
                    double ey = s_obj[q].d160 - hua_lun[e].d16;
                    l += sqrt(pow(ex, 2) + pow(ey, 2));
                }
                E_SH[PHY_NO][2] = l;
                sub_struct[sub_struct_count] = new SUB_STRUCT;
                sub_struct[sub_struct_count]->i0 = creat_key;
                sub_struct[sub_struct_count]->i4 = 1;
                sub_struct[sub_struct_count]->i8 = 1;
                sub_struct[sub_struct_count]->s124 = E_SH_name[PHY_NO];
                sub_struct[sub_struct_count]->i16 = 1;
                sub_struct[sub_struct_count]->i32 = qRgb(210, 210, 210);
                setSubStructFont(sub_struct_count);
                sub_struct_count++;
                creat_key = 0;
                vlmSportObjectSet dlg(E_CREATE_LIAN_XING, (THINGTYPE)0, parentWidget(), "vlmSportObjectSetMainWin");
                if (dlg.exec() == 1) {
                    QStringList texts, names;
                    dlg.getValbList(texts, names);
                    addMyAllBl(E_CREATE_LIAN_XING, E_SH_name[PHY_NO], texts, names);
                    prepareObjects();
                } else {
                    E_SH_name[PHY_NO] = "";
                    delSubStructData();
                    deal_e_sh_data();
                }
                m_step = 0;
                m_link[0] = 0;
                m_link[1] = 0;
                return;
            }
        }
    }
}

/* 悬挂细绳: a rope from an object to a fixed point. */
void VLMCanvasView::createXuan_Xing()
{
    int i;
    int mx = m_x;
    int my = m_y;
    if (m_step == 0) {
        for (i = 0; i < 50; i++) {
            if (s_obj[i].i0 == 0)
                break;
            if (s_obj[i].i0 == 3 || s_obj[i].i0 == 4)
                continue;
            if (s_obj[i].i348 + s_obj[i].i388 < mx && mx < s_obj[i].i348 + s_obj[i].i396
                && s_obj[i].i352 + s_obj[i].i392 < my && my < s_obj[i].i352 + s_obj[i].i400) {
                m_link[0] = i;
                m_step = 1;
                m_pressX = m_x;
                m_pressY = m_y;
                break;
            }
        }
    } else {
        m_step = 0;
        for (i = 0; i < 20 && SH_name[i] != ""; i++)
            ;
        if (i >= 19) {
            NK2MessageBox::warning(this, "", tr(s_msgNoMoreObjects));
            return;
        }
        PHY_NO = i;
        do {
            sh_no++;
            SH_name[PHY_NO] = tr("\xd0\xfc\xb9\xd2\xcf\xb8\xc9\xfe") + QString::number(sh_no);   /* 悬挂细绳 */
        } while (sub_struct_name_to_index(SH_name[PHY_NO]) != -1);
        double x = (m_x - CENTRX) * ENLARGE;
        double y = (CENTRY - m_y) * ENLARGE;
        qDebug("ENLARGE: %f, xy(%f,%f), mouseXY(%d,%d), CXY(%d,%d)", ENLARGE, x, y, m_x, m_y, CENTRX, CENTRY);
        double l = sqrt(pow(x - s_obj[m_link[0]].d232, 2)
                        + pow(y - s_obj[m_link[0]].d240, 2));
        SH[PHY_NO][0] = x;
        SH[PHY_NO][1] = y;
        SH[PHY_NO][5] = m_link[0];
        SH[PHY_NO][2] = l;
        sub_struct[sub_struct_count] = new SUB_STRUCT;
        sub_struct[sub_struct_count]->i0 = creat_key;
        sub_struct[sub_struct_count]->i4 = 1;
        sub_struct[sub_struct_count]->i8 = 1;
        sub_struct[sub_struct_count]->s124 = SH_name[PHY_NO];
        sub_struct[sub_struct_count]->i12 = 4;
        sub_struct[sub_struct_count]->i16 = 1;
        sub_struct[sub_struct_count]->i28 = qRgb(210, 210, 210);
        sub_struct[sub_struct_count]->i32 = qRgb(210, 210, 210);
        setSubStructFont(sub_struct_count);
        sub_struct_count++;
        creat_key = 0;
        qDebug("1 s_obj0, x0y0:(%f,%f)", s_obj[0].d232, s_obj[0].d240);
        vlmSportObjectSet dlg(E_CREATE_XUAN_XING, (THINGTYPE)0, parentWidget(), "vlmSportObjectSetMainWin");
        if (dlg.exec() == 1) {
            qDebug("2 s_obj0, x0y0:(%f,%f)", s_obj[0].d232, s_obj[0].d240);
            QStringList texts, names;
            dlg.getValbList(texts, names);
            addMyAllBl(E_CREATE_XUAN_XING, SH_name[PHY_NO], texts, names);
            prepareObjects();
        } else {
            SH_name[PHY_NO] = "";
            delSubStructData();
            deal_sh_data();
        }
        m_link[0] = 0;
        m_link[1] = 0;
    }
}

/* 连接弹簧: a spring between two objects. */
void VLMCanvasView::createLian_Tan()
{
    int i;
    int mx = m_x;
    int my = m_y;
    if (m_step == 0) {
        for (i = 0; i < 50; i++) {
            if (s_obj[i].i0 == 0)
                break;
            if (s_obj[i].i0 == 3 || s_obj[i].i0 == 4)
                continue;
            if (s_obj[i].i348 + s_obj[i].i388 < mx && mx < s_obj[i].i348 + s_obj[i].i396
                && s_obj[i].i352 + s_obj[i].i392 < my && my < s_obj[i].i352 + s_obj[i].i400) {
                m_link[0] = i;
                m_step = 1;
                m_pressX = m_x;
                m_pressY = m_y;
                break;
            }
        }
    } else {
        for (i = 0; i < 50; i++) {
            if (s_obj[i].i0 == 0)
                break;
            if (s_obj[i].i0 == 3 || s_obj[i].i0 == 4)
                continue;
            if (s_obj[i].i348 + s_obj[i].i388 < mx && mx < s_obj[i].i348 + s_obj[i].i396
                && s_obj[i].i352 + s_obj[i].i392 < my && my < s_obj[i].i352 + s_obj[i].i400) {
                if (m_link[0] == i)
                    continue;
                m_link[1] = i;
                m_step = 0;
                for (i = 0; i < 20 && E_TH_name[i] != ""; i++)
                    ;
                if (i >= 19) {
                    NK2MessageBox::warning(this, "", tr(s_msgNoMoreObjects));
                    return;
                }
                PHY_NO = i;
                do {
                    e_th_no++;
                    E_TH_name[PHY_NO] = tr("\xc1\xac\xbd\xd3\xb5\xaf\xbb\xc9") + QString::number(e_th_no);   /* 连接弹簧 */
                } while (sub_struct_name_to_index(E_TH_name[PHY_NO]) != -1);
                double l = sqrt(pow(s_obj[m_link[1]].d232 - s_obj[m_link[0]].d232, 2)
                                + pow(s_obj[m_link[1]].d240 - s_obj[m_link[0]].d240, 2));
                E_TH[PHY_NO][0] = m_link[0];
                E_TH[PHY_NO][1] = m_link[1];
                E_TH[PHY_NO][2] = l;
                sub_struct[sub_struct_count] = new SUB_STRUCT;
                sub_struct[sub_struct_count]->i0 = creat_key;
                sub_struct[sub_struct_count]->i4 = 1;
                sub_struct[sub_struct_count]->i8 = 1;
                sub_struct[sub_struct_count]->s124 = E_TH_name[PHY_NO];
                sub_struct[sub_struct_count]->i12 = 0;
                sub_struct[sub_struct_count]->i16 = 1;
                sub_struct[sub_struct_count]->i20 = 10;
                sub_struct[sub_struct_count]->i24 = 5;
                sub_struct[sub_struct_count]->i28 = qRgb(0, 0, 0);
                sub_struct[sub_struct_count]->i32 = qRgb(180, 180, 250);
                setSubStructFont(sub_struct_count);
                sub_struct_count++;
                creat_key = 0;
                vlmSportObjectSet dlg(E_CREATE_LIAN_TAN, (THINGTYPE)0, parentWidget(), "vlmSportObjectSetMainWin");
                if (dlg.exec() == 1) {
                    QStringList texts, names;
                    dlg.getValbList(texts, names);
                    addMyAllBl(E_CREATE_LIAN_TAN, E_TH_name[PHY_NO], texts, names);
                    prepareObjects();
                } else {
                    E_TH_name[PHY_NO] = "";
                    delSubStructData();
                    deal_e_th_data();
                }
                m_link[0] = 0;
                m_link[1] = 0;
                return;
            }
        }
    }
}

/* 悬挂弹簧: a spring from an object to a fixed point. */
void VLMCanvasView::createXuan_Tan()
{
    qDebug("createXuan_Tan() order:%d", m_step);
    int i;
    if (m_step == 0) {
        for (i = 0; i < 50; i++) {
            if (s_obj[i].i0 == 0)
                break;
            if (s_obj[i].i0 == 3 || s_obj[i].i0 == 4)
                continue;
            if (s_obj[i].i348 + s_obj[i].i388 < m_x && m_x < s_obj[i].i348 + s_obj[i].i396
                && s_obj[i].i352 + s_obj[i].i392 < m_y && m_y < s_obj[i].i352 + s_obj[i].i400) {
                m_link[0] = i;
                m_step = 1;
                m_pressX = m_x;
                m_pressY = m_y;
                break;
            }
        }
    } else {
        m_step = 0;
        for (i = 0; i < 20 && TH_name[i] != ""; i++)
            ;
        if (i >= 19) {
            NK2MessageBox::warning(this, "", tr(s_msgNoMoreObjects));
            return;
        }
        PHY_NO = i;
        do {
            th_no++;
            TH_name[PHY_NO] = tr("\xd0\xfc\xb9\xd2\xb5\xaf\xbb\xc9") + QString::number(th_no);   /* 悬挂弹簧 */
        } while (sub_struct_name_to_index(TH_name[PHY_NO]) != -1);
        double x = (m_x - CENTRX) * ENLARGE;
        double y = (CENTRY - m_y) * ENLARGE;
        double l = sqrt(pow(x - s_obj[m_link[0]].d232, 2)
                        + pow(y - s_obj[m_link[0]].d240, 2));
        TH[PHY_NO][0] = x;
        TH[PHY_NO][1] = y;
        TH[PHY_NO][5] = m_link[0];
        TH[PHY_NO][2] = l;
        sub_struct[sub_struct_count] = new SUB_STRUCT;
        sub_struct[sub_struct_count]->i0 = creat_key;
        sub_struct[sub_struct_count]->i4 = 1;
        sub_struct[sub_struct_count]->i8 = 1;
        sub_struct[sub_struct_count]->s124 = TH_name[PHY_NO];
        sub_struct[sub_struct_count]->i12 = 4;
        sub_struct[sub_struct_count]->i16 = 1;
        sub_struct[sub_struct_count]->i20 = 10;
        sub_struct[sub_struct_count]->i24 = 5;
        sub_struct[sub_struct_count]->i28 = qRgb(160, 160, 250);
        sub_struct[sub_struct_count]->i32 = qRgb(180, 180, 250);
        setSubStructFont(sub_struct_count);
        sub_struct_count++;
        creat_key = 0;
        vlmSportObjectSet dlg(E_CREATE_XUAN_TAN, (THINGTYPE)0, parentWidget(), "vlmSportObjectSetMainWin");
        if (dlg.exec() == 1) {
            QStringList texts, names;
            dlg.getValbList(texts, names);
            addMyAllBl(E_CREATE_XUAN_TAN, TH_name[PHY_NO], texts, names);
            prepareObjects();
        } else {
            TH_name[PHY_NO] = "";
            delSubStructData();
            deal_th_data();
        }
        m_link[0] = 0;
        m_link[1] = 0;
    }
}

/* 滑轮: a pulley at the press position. */
void VLMCanvasView::createHuaLun()
{
    int i;
    for (i = 0; i < 20 && hua_lun[i].i0 != 0; i++)
        ;
    if (i >= 19) {
        NK2MessageBox::warning(this, "", tr(s_msgNoMoreObjects));
        return;
    }
    PHY_NO = i;
    do {
        hua_lun_no++;
        hua_lun[PHY_NO].s28 = tr("\xbb\xac\xc2\xd6") + QString::number(hua_lun_no);   /* 滑轮 */
    } while (sub_struct_name_to_index(hua_lun[PHY_NO].s28) != -1);
    hua_lun[PHY_NO].s28 = tr("\xbb\xac\xc2\xd6") + QString::number(hua_lun_no);   /* 滑轮 */
    hua_lun[PHY_NO].d8 = (m_x - CENTRX) * ENLARGE;
    hua_lun[PHY_NO].d16 = (CENTRY - m_y) * ENLARGE;
    sub_struct[sub_struct_count] = new SUB_STRUCT;
    sub_struct[sub_struct_count]->i0 = creat_key;
    sub_struct[sub_struct_count]->i4 = 1;
    sub_struct[sub_struct_count]->i8 = 1;
    sub_struct[sub_struct_count]->s124 = hua_lun[PHY_NO].s28;
    sub_struct[sub_struct_count]->i12 = 1;
    sub_struct[sub_struct_count]->i16 = 1;
    sub_struct[sub_struct_count]->i24 = 6;
    sub_struct[sub_struct_count]->i28 = qRgb(245, 242, 180);
    sub_struct[sub_struct_count]->i32 = qRgb(216, 237, 239);
    setSubStructFont(sub_struct_count);
    sub_struct_count++;
    creat_key = 0;
    vlmSportObjectSet dlg(E_CREATE_HUALUN, (THINGTYPE)0, parentWidget(), "vlmSportObjectSetMainWin");
    if (dlg.exec() == 1) {
        QStringList texts, names;
        dlg.getValbList(texts, names);
        addMyAllBl(E_CREATE_HUALUN, hua_lun[PHY_NO].s28, texts, names);
        prepareObjects();
    } else {
        hua_lun[PHY_NO].i0 = 0;
    }
}

/* 钉子: a nail at the press position. */
void VLMCanvasView::createDingZhi()
{
    int i;
    for (i = 0; i < 20 && ding_zi[i].i0 != 0; i++)
        ;
    if (i >= 19) {
        NK2MessageBox::warning(this, "", tr(s_msgNoMoreObjects));
        return;
    }
    PHY_NO = i;
    do {
        ding_zi_no++;
        ding_zi[PHY_NO].s24 = tr("\xb6\xa4\xd7\xd3") + QString::number(ding_zi_no);   /* 钉子 */
    } while (sub_struct_name_to_index(ding_zi[PHY_NO].s24) != -1);
    ding_zi[PHY_NO].s24 = tr("\xb6\xa4\xd7\xd3") + QString::number(ding_zi_no);   /* 钉子 */
    ding_zi[PHY_NO].d8 = (m_x - CENTRX) * ENLARGE;
    ding_zi[PHY_NO].d16 = (CENTRY - m_y) * ENLARGE;
    sub_struct[sub_struct_count] = new SUB_STRUCT;
    sub_struct[sub_struct_count]->i0 = creat_key;
    sub_struct[sub_struct_count]->i4 = 1;
    sub_struct[sub_struct_count]->i8 = 1;
    sub_struct[sub_struct_count]->s124 = ding_zi[PHY_NO].s24;
    sub_struct[sub_struct_count]->i12 = 1;
    sub_struct[sub_struct_count]->i16 = 1;
    sub_struct[sub_struct_count]->i20 = 1;
    sub_struct[sub_struct_count]->i24 = 10;
    sub_struct[sub_struct_count]->i28 = qRgb(0, 0, 160);
    sub_struct[sub_struct_count]->i32 = qRgb(216, 237, 239);
    sub_struct[sub_struct_count]->i36 = qRgb(0, 64, 128);
    setSubStructFont(sub_struct_count);
    sub_struct_count++;
    creat_key = 0;
    vlmSportObjectSet dlg(E_CREATE_DINGZHI, (THINGTYPE)0, parentWidget(), "vlmSportObjectSetMainWin");
    if (dlg.exec() == 1) {
        QStringList texts, names;
        dlg.getValbList(texts, names);
        addMyAllBl(E_CREATE_DINGZHI, ding_zi[PHY_NO].s24, texts, names);
        prepareObjects();
    } else {
        ding_zi[PHY_NO].i0 = 0;
    }
}

/* 阻尼介质: a damping medium, given by two corners. */
void VLMCanvasView::createJieZhi()
{
    double x = (m_x - CENTRX) * ENLARGE;
    double y = (CENTRY - m_y) * ENLARGE;
    if (m_step == 0) {
        m_step = 1;
        m_startX = x;
        m_startY = y;
        m_pressX = m_x;
        m_pressY = m_y;
    } else {
        m_step = 0;
        m_endX = x;
        m_endY = y;
        if (m_endX < m_startX) {
            double t = m_startX;
            m_startX = m_endX;
            m_endX = t;
        }
        if (m_startY > m_endY) {
            double t = m_startY;
            m_startY = m_endY;
            m_endY = t;
        }
        int i;
        for (i = 0; i < 20 && ZZ_name[i] != ""; i++)
            ;
        if (i >= 19) {
            NK2MessageBox::warning(this, "", tr(s_msgNoMoreObjects));
            return;
        }
        PHY_NO = i;
        do {
            zz_no++;
            ZZ_name[PHY_NO] = tr("\xd7\xe8\xc4\xe1\xbd\xe9\xd6\xca") + QString::number(zz_no);   /* 阻尼介质 */
        } while (sub_struct_name_to_index(ZZ_name[PHY_NO]) != -1);
        ZZ[PHY_NO][0] = m_startX;
        ZZ[PHY_NO][1] = m_startY;
        ZZ[PHY_NO][2] = m_endX;
        ZZ[PHY_NO][3] = m_endY;
        ZZ[PHY_NO][6] = 0;
        sub_struct[sub_struct_count] = new SUB_STRUCT;
        sub_struct[sub_struct_count]->i0 = creat_key;
        sub_struct[sub_struct_count]->i4 = 1;
        sub_struct[sub_struct_count]->i8 = 1;
        sub_struct[sub_struct_count]->s124 = ZZ_name[PHY_NO];
        sub_struct[sub_struct_count]->i12 = 1;
        sub_struct[sub_struct_count]->i16 = 0;
        sub_struct[sub_struct_count]->i20 = 1;
        sub_struct[sub_struct_count]->i24 = 10;
        sub_struct[sub_struct_count]->i28 = qRgb(225, 208, 0);
        sub_struct[sub_struct_count]->i32 = qRgb(128, 128, 128);
        sub_struct[sub_struct_count]->i36 = qRgb(192, 192, 192);
        setSubStructFont(sub_struct_count);
        sub_struct_count++;
        creat_key = 0;
        m_startX = 0;
        m_endX = 0;
        m_startY = 0;
        m_endY = 0;
        vlmSportObjectSet dlg(E_CREATE_JIEZHI, (THINGTYPE)0, parentWidget(), "vlmSportObjectSetMainWin");
        if (dlg.exec() == 1) {
            QStringList texts, names;
            dlg.getValbList(texts, names);
            addMyAllBl(E_CREATE_JIEZHI, ZZ_name[PHY_NO], texts, names);
            prepareObjects();
        } else {
            ZZ_name[PHY_NO] = "";
            delSubStructData();
            deal_zz_data();
        }
    }
}

/* 磁场: a uniform magnetic field, given by two corners. */
void VLMCanvasView::createChiChang()
{
    double x = (m_x - CENTRX) * ENLARGE;
    double y = (CENTRY - m_y) * ENLARGE;
    if (m_step == 0) {
        m_step = 1;
        m_startX = x;
        m_startY = y;
        m_pressX = m_x;
        m_pressY = m_y;
    } else {
        m_step = 0;
        m_endX = x;
        m_endY = y;
        if (m_endX < m_startX) {
            double t = m_startX;
            m_startX = m_endX;
            m_endX = t;
        }
        if (m_startY > m_endY) {
            double t = m_startY;
            m_startY = m_endY;
            m_endY = t;
        }
        int i;
        for (i = 0; i < 20 && BA_name[i] != ""; i++)
            ;
        if (i >= 19) {
            NK2MessageBox::warning(this, "", tr(s_msgNoMoreObjects));
            return;
        }
        PHY_NO = i;
        do {
            ba_no++;
            BA_name[PHY_NO] = tr("\xb4\xc5\xb3\xa1") + QString::number(ba_no);   /* 磁场 */
        } while (sub_struct_name_to_index(BA_name[PHY_NO]) != -1);
        BA[PHY_NO][0] = m_startX;
        BA[PHY_NO][1] = m_startY;
        BA[PHY_NO][2] = m_endX;
        BA[PHY_NO][3] = m_endY;
        sub_struct[sub_struct_count] = new SUB_STRUCT;
        sub_struct[sub_struct_count]->i0 = creat_key;
        sub_struct[sub_struct_count]->i4 = 1;
        sub_struct[sub_struct_count]->i8 = 1;
        sub_struct[sub_struct_count]->s124 = BA_name[PHY_NO];
        sub_struct[sub_struct_count]->i12 = 1;
        sub_struct[sub_struct_count]->i16 = 1;
        sub_struct[sub_struct_count]->i20 = 1;
        sub_struct[sub_struct_count]->i24 = 10;
        sub_struct[sub_struct_count]->i28 = qRgb(160, 250, 160);
        sub_struct[sub_struct_count]->i32 = qRgb(200, 200, 200);
        sub_struct[sub_struct_count]->i36 = qRgb(0, 0, 0);
        setSubStructFont(sub_struct_count);
        sub_struct_count++;
        creat_key = 0;
        m_startX = 0;
        m_endX = 0;
        m_startY = 0;
        m_endY = 0;
        vlmSportObjectSet dlg(E_CREATE_CHICHANG, (THINGTYPE)0, parentWidget(), "vlmSportObjectSetMainWin");
        if (dlg.exec() == 1) {
            QStringList texts, names;
            dlg.getValbList(texts, names);
            addMyAllBl(E_CREATE_CHICHANG, BA_name[PHY_NO], texts, names);
            prepareObjects();
        } else {
            BA_name[PHY_NO] = "";
            delSubStructData();
            deal_ba_data();
        }
    }
}

/* 电场: a uniform electric field; the first press is one corner, the second
 * the other. */
void VLMCanvasView::createDianChang()
{
    double x = (m_x - CENTRX) * ENLARGE;
    double y = (CENTRY - m_y) * ENLARGE;
    if (m_step == 0) {
        m_step = 1;
        m_startX = x;
        m_startY = y;
        m_pressX = m_x;
        m_pressY = m_y;
    } else {
        m_step = 0;
        m_endX = x;
        m_endY = y;
        if (m_endX < m_startX) {
            double t = m_startX;
            m_startX = m_endX;
            m_endX = t;
        }
        if (m_startY > m_endY) {
            double t = m_startY;
            m_startY = m_endY;
            m_endY = t;
        }
        int i;
        for (i = 0; i < 20 && EA_name[i] != ""; i++)
            ;
        if (i >= 19) {
            NK2MessageBox::warning(this, "", tr(s_msgNoMoreObjects));
            return;
        }
        if (sub_struct_count >= 999) {
            NK2MessageBox::warning(this, "", tr("\xc4\xfa\xd2\xd1\xbe\xad\xb4\xb4\xbd\xa8\xc1\xcb\xcc\xab\xb6\xe0\xb5\xc4\xb6\xd4\xcf\xf3\xa1\xa3"));   /* 您已经创建了太多的对象。 */
            return;
        }
        PHY_NO = i;
        do {
            ea_no++;
            EA_name[PHY_NO] = tr("\xb5\xe7\xb3\xa1") + QString::number(ea_no);   /* 电场 */
        } while (sub_struct_name_to_index(EA_name[PHY_NO]) != -1);
        EA[PHY_NO][0] = m_startX;
        EA[PHY_NO][1] = m_startY;
        EA[PHY_NO][2] = m_endX;
        EA[PHY_NO][3] = m_endY;
        sub_struct[sub_struct_count] = new SUB_STRUCT;
        sub_struct[sub_struct_count]->i0 = creat_key;
        sub_struct[sub_struct_count]->i4 = 1;
        sub_struct[sub_struct_count]->i8 = 1;
        sub_struct[sub_struct_count]->s124 = EA_name[PHY_NO];
        sub_struct[sub_struct_count]->i12 = 1;
        sub_struct[sub_struct_count]->i16 = 1;
        sub_struct[sub_struct_count]->i20 = 1;
        sub_struct[sub_struct_count]->i24 = 10;
        sub_struct[sub_struct_count]->i28 = qRgb(160, 160, 250);
        sub_struct[sub_struct_count]->i32 = qRgb(180, 180, 250);
        sub_struct[sub_struct_count]->i36 = qRgb(120, 250, 120);
        setSubStructFont(sub_struct_count);
        sub_struct_count++;
        creat_key = 0;
        m_startX = 0;
        m_endX = 0;
        m_startY = 0;
        m_endY = 0;
        vlmSportObjectSet dlg(E_CREATE_DIANCHANG, (THINGTYPE)0, parentWidget(), "vlmSportObjectSetMainWin");
        if (dlg.exec() == 1) {
            QStringList texts, names;
            dlg.getValbList(texts, names);
            addMyAllBl(E_CREATE_DIANCHANG, EA_name[PHY_NO], texts, names);
            prepareObjects();
        } else {
            EA_name[PHY_NO] = "";
            delSubStructData();
            deal_ea_data();
        }
    }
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
        m_pressX = m_x;
        m_pressY = m_y;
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
    m_corner = 0;
    if (start_key != 0 || PHY_t != 0.0)
        return;
    m_pressed = 1;
    if (!m_editable)
        return;
    if (creat_key == 0) {
        creating_key = 0;
        creat_key = 0;
        initLianData();
        if (adjust_key == -1) {
            m_pressX = m_x;
            m_pressY = m_y;
        } else if (findObject(m_x, m_y) != 0) {
            if (adjust_key == 1)
                obj_type = s_obj[PHY_NO].i0;
            else
                obj_type = 0;
            prepareObjects();
            m_pressX = m_x;
            m_pressY = m_y;
#ifdef NOAH_RIGHT_CLICK          /* a right click: the long press at once */
            if (e->button() == RightButton && adjust_key != -1 && adjust_key != 52) {
                procLongPress();
                return;
            }
#endif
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
