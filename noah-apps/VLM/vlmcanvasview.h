#ifndef VLMCANVASVIEW_H
#define VLMCANVASVIEW_H

#include <qwidget.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qcolor.h>
#include <qstring.h>
#include <qstringlist.h>
#include "vlmdraw.h"
#include "nk2pub.h"

class QTimer;
class QPopupMenu;
class QPaintEvent;
class QResizeEvent;
class QMouseEvent;
class VLMCoordItem;

enum BACKGROUND_PIXMAP_STYLE { BGPIX_STYLE0, BGPIX_STYLE1, BGPIX_STYLE2 };

/* The object kinds the toolbox creates (creat_key; the toolbox's
 * OBJECT_CREATE_VALUES). Other keys: 51 辅助点, 62 动态注释, 1000 多行注释,
 * 60 实时数据, 101..104 the measurements. Names are ours. */
enum E_CREATE_KEY {
    E_CREATE_NONE = 0,
    E_CREATE_BALL = 1,        /* s_obj: 运动对象, 滑块, 平板, 斜面 */
    E_CREATE_DIANHE = 2,      /* EE: point charge */
    E_CREATE_DIANCHANG = 3,   /* EA: uniform electric field */
    E_CREATE_CHICHANG = 5,    /* BA: uniform magnetic field */
    E_CREATE_YINLI = 6,       /* MMM: gravitation */
    E_CREATE_JIEZHI = 7,      /* ZZ: damping medium */
    E_CREATE_XUAN_TAN = 12,   /* TH: hanging spring */
    E_CREATE_LIAN_TAN = 13,   /* E_TH: connecting spring */
    E_CREATE_ZHI_GUI = 14,    /* TB: straight track */
    E_CREATE_YUAN_GUI = 15,   /* CT: circular track */
    E_CREATE_XUAN_XING = 16,  /* SH: hanging rope */
    E_CREATE_LIAN_XING = 17,  /* E_SH: connecting rope */
    E_CREATE_XUAN_GAN = 18,   /* GAN: hanging rod */
    E_CREATE_LIAN_GAN = 19,   /* E_GAN: connecting rod */
    E_CREATE_DINGZHI = 20,    /* ding_zi: nail */
    E_CREATE_HUALUN = 21      /* hua_lun: pulley */
};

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
 *   +244 QPopupMenu*   m_popup      the long-press menu (procLongPress)
 *   +252 QObject*      deleted by the destructor; no writer in the unit
 *   +248 QTimer*       m_timer      the simulation tick -> procTiming
 *   +256..             the editing state (initLianData, initGlobalVar) */
class VLMCanvasView : public QWidget
{
    Q_OBJECT

public:
    VLMCanvasView(QWidget* parent = 0, const char* name = 0, WFlags f = 0);
    ~VLMCanvasView();

    void initLianData();
    int  bevelContainsPoint(int, int, int);
    int  bevelContainsPoint(int no, QPoint p);
    void unused1();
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
    void haveAdjustedObject();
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
    void createHuaKuai();
    void createPingBan();
    void createXieMian();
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
    QPopupMenu* m_popup;             /* +244 the long-press menu */
    QTimer*  m_timer;                /* +248 */
    QObject* m_obj252;               /* +252 */
    int      m_x;                    /* +256 the last mouse position */
    int      m_y;                    /* +260 */
    char     m_pressed;              /* +264 a press not yet released */
    char     m_editable;             /* +265 1 after initGlobalVar: editing allowed */
    char     m_reserved266[2];
    int      m_corner;               /* +268 the grabbed corner or end of an area, 1..4; 0 the whole */
    double   m_startX;               /* +272..+300 zeroed by initLianData: */
    double   m_startY;               /*   the start point of a link or field */
    double   m_endX;                 /*   in model units (x, y) */
    double   m_endY;
    int      m_pressX;               /* +304 the press / last drag position */
    int      m_pressY;
    int      m_grabX;                /* +312 where the object was grabbed */
    int      m_grabY;
    char     m_step;                 /* +320 points of the link so far */
    char     m_reserved321[3];
    int      m_link[100];            /* +324 the object, then pulleys */
    int      m_kind1;                /* +724 a measurement's ends: 1 object, 2 point */
    int      m_kind2;
    int      m_kind3;
    char     m_reserved736[1124 - 736];
    int      m_fromX;                /* +1124 a measurement's start point */
    int      m_fromY;
    char     m_reserved1132[1144 - 1132];
    int      m_pauseRequest;         /* +1144 set by the interpreter: pause */
    char     m_reserved1148[1152 - 1148];
};

#endif /* VLMCANVASVIEW_H */
