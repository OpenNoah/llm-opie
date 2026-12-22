/* vlmcanvasview.cpp -- VLMCanvasView, the editing and simulation canvas
 * (vendor unit @0x580254..0x5be1c4; static initialiser @0x5a5cf4). See
 * vlmcanvasview.h for the layout.
 *
 * Written so far: what the canvas needs to come up (the constructor,
 * initUI, newProject, initGlobalVar, initLianData, prepareObjects,
 * paintEvent, the destructor), setKey, redrawAll and the accessors that
 * forward to VLMCoordItem. The editing, simulation and create* functions
 * follow. Functions are in the vendor's order. */

#include "vlmcanvasview.h"
#include "vlmcoorditem.h"
#include "vlmpainter.h"
#include "vlmkernel.h"
#include "vlmrealtimedata.h"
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
    m_i324 = 0;
    m_i328 = 0;
    m_i332 = 0;
    m_i724 = 0;
    m_i728 = 0;
    m_i732 = 0;
    m_d272 = 0;
    m_d280 = 0;
    m_d288 = 0;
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
    if (m_obj244) {
        delete m_obj244;
        m_obj244 = 0;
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

void VLMCanvasView::redrawAll()
{
    m_coord->draw();
    prepareObjects();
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
      m_obj244(0), m_timer(0), m_obj252(0)
{
    initUI();
}
