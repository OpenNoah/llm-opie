#ifndef VLMCANVASVIEW_H
#define VLMCANVASVIEW_H

#include <qwidget.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qcolor.h>
#include <qstring.h>
#include <qstringlist.h>
#include "vlmdraw.h"

class QTimer;
class QPaintEvent;
class QResizeEvent;
class QMouseEvent;
class VLMCoordItem;

enum BACKGROUND_PIXMAP_STYLE { BGPIX_STYLE0, BGPIX_STYLE1, BGPIX_STYLE2 };

/* The object kinds the toolbox creates (the values are the toolbox's
 * OBJECT_CREATE_VALUES); named when the create* functions are written. */
enum E_CREATE_KEY { E_CREATE_KEY_NONE };

/* The object pictures, loaded by the create functions (vendor .bss
 * 0x6de830 / 0x6de8f8; constructed by this unit's static initialiser). */
extern QImage bitmap[50];
extern QImage bitmap_flash[50];

/* VLMCanvasView: the editing and simulation canvas (vendor unit
 * @0x580254..0x5be1c4, vlmcanvasview.cpp; static initialiser @0x5a5cf4).
 * A QWidget of 1152 B (VLMMainWindow::initUI's operator new):
 *   +156 VLMCoordItem* m_coord      the background, grids and axes
 *   +160 VLMDraw       m_draw       renders the model
 *   +172 QPixmap       m_screen     what paintEvent blits
 *   +188 QPixmap       m_runPixmap  the running frame (start_key == 1)
 *   +204 QPixmap       m_pixmap204
 *   +220 int           m_modified   the unsaved-changes flag
 *   +224 QImage*       m_objImage   the objects (m_draw.preparDraw())
 *   +228 int           m_i228
 *   +232/+236 QImage*  m_image232, m_image236  painted under m_objImage
 *   +240 QTimer*       m_longPressTimer  -> procLongPress
 *   +244/+252 QObject* deleted by the destructor; no writer in the unit
 *   +248 QTimer*       m_timer      the simulation tick -> procTiming
 *   +256..             the editing state (initLianData, initGlobalVar);
 *                      named as the functions that use it are written.
 * Return types of the methods not yet reconstructed are provisional. */
class VLMCanvasView : public QWidget
{
    Q_OBJECT

public:
    VLMCanvasView(QWidget* parent = 0, const char* name = 0, WFlags f = 0);
    ~VLMCanvasView();

    void initLianData();
    int  bevelContainsPoint(int, int, int);
    QString getObjectName(E_CREATE_KEY, int);
    void DealObjData();
    void delSubStructData();
    QColor backgroundColor() const;
    void pause();
    void keepOn();
    double coordScale();
    void setCoordScale(double);
    QPixmap backgroundPixmap() const;
    void setBackgroundPixmap(const QPixmap&, BACKGROUND_PIXMAP_STYLE);
    virtual void setBackgroundColor(const QColor&);
    void moveObject();
    void prepareObjects();
    int  haveAdjustedObject();
    void procZhuButtonClicked();
    void createExperimentData();
    void redrawAll();
    void stop();
    void play();
    void setSubStructFont(int);
    void adjustObject();
    int  findObject(int, int);
    void createFuZhuDianPara();
    void createObjectAngle();
    void createObjectDistance();
    void createObjectPara();
    void drawEqualForceFace();
    void drawElectricPowerLine();
    void initGlobalVar();
    void initUI();
    void drawMovingObject();
    void delete_s_obj(int);
    void deleteObject();
    void addMyAllBl(int, const QString&, const QStringList&, const QStringList&);
    void createDuo_Zhu();
    void createFuZhu();
    void createDong_Zhu();
    void createYinLi();
    void createBall();
    void createDianHe();
    void createYuan_Gui();
    void createZhi_Gui();
    void createLian_Gan();
    void createXuan_Gan();
    void createLian_Xing();
    void createXuan_Xing();
    void createLian_Tan();
    void createXuan_Tan();
    void createHuaLun();
    void createDingZhi();
    void createJieZhi();
    void createChiChang();
    void createDianChang();
    void createObject();
    void toCreateObject();

public slots:
    void newProject();
    void procLongPress();
    void procObjectAttribute();
    void procTiming();
    void setKey(int, int, int);

signals:
    void stoped();
    void paused();
    void stepRepaint();
    void adjustObject(int);

protected:
    void paintEvent(QPaintEvent*);
    void resizeEvent(QResizeEvent*);
    void mouseDoubleClickEvent(QMouseEvent*);
    void mouseMoveEvent(QMouseEvent*);
    void mouseReleaseEvent(QMouseEvent*);
    void mousePressEvent(QMouseEvent*);

public:
    VLMCoordItem* m_coord;           /* +156 */
    VLMDraw  m_draw;                 /* +160 */
    QPixmap  m_screen;               /* +172 */
    QPixmap  m_runPixmap;            /* +188 */
    QPixmap  m_pixmap204;            /* +204 */
    int      m_modified;             /* +220 */
    QImage*  m_objImage;             /* +224 */
    int      m_i228;                 /* +228 */
    QImage*  m_image232;             /* +232 */
    QImage*  m_image236;             /* +236 */
    QTimer*  m_longPressTimer;       /* +240 */
    QObject* m_obj244;               /* +244 */
    QTimer*  m_timer;                /* +248 */
    QObject* m_obj252;               /* +252 */
    char     m_reserved256[9];       /* +256 */
    char     m_c265;                 /* +265 1 after initGlobalVar */
    char     m_reserved266[6];
    double   m_d272;                 /* +272..+300 zeroed by initLianData */
    double   m_d280;
    double   m_d288;
    double   m_d296;
    char     m_reserved304[16];
    char     m_c320;                 /* +320 */
    char     m_reserved321[3];
    int      m_i324;                 /* +324 */
    int      m_i328;
    int      m_i332;
    char     m_reserved336[724 - 336];
    int      m_i724;                 /* +724 */
    int      m_i728;
    int      m_i732;
    char     m_reserved736[1152 - 736];
};

#endif /* VLMCANVASVIEW_H */
