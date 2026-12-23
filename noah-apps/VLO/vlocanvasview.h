#ifndef VLOCANVASVIEW_H
#define VLOCANVASVIEW_H

/* VLOCanvasView: the 光学实验室 work area (vendor TU 0x537360..0x5502D0,
 * static initialiser 0x539EBC, moc code at 0x561AC0). A 320x214
 * QWidget below the title bar: it holds the utensils (g_utensilList),
 * creates them with the tool box's key, moves and edits them with the
 * pen, traces the rays (VLOKernel) and plays the animations.
 *
 * Object layout (468 B; QWidget ends at +156):
 *   +156 m_createFunc[19]   the create functions, by UTENSIL_TYPE
 *   +308 QPixmap m_buffer   what paintEvent shows (320x240)
 *   +324 QPixmap m_backup   m_buffer without the drag feedback
 *   +340 QTimer* m_longPressTimer  -> procLongPress()
 *   +344 QPopupMenu* m_popup
 *   +348 QTimer* m_timer           -> procTiming()
 *   +352 long m_bLoading    set while utensils are read back; createObject
 *                           then keeps their colour and line width
 *   +356 QStringList m_clipList    the copied utensil (saveDataToStringList)
 *   +360 QValueList<QImage> m_clipImages
 *   +364 VLOCoordItem* m_coordItem
 *   +368 int    m_iCurX, +372 m_iCurY       the pen now
 *   +376 int    m_iPressX, +380 m_iPressY   where the pen went down
 *   +384 long m_bPressed
 *   +388 long m_bAutoRun    动态运行
 *   +392 long m_bPlaying
 *   +396 long m_bPaused
 *   +400 long m_bModified   asks to save on new/open/close
 *   +404 long m_bLongPressed  long press on empty space: crosshair
 *   +408 VLOWhiteScreenWidget* m_wsWidget[10]  by white screen id - 1
 *   +448 VLODongHuaPro* m_dhPro
 *   +452 VLODotLampHouseWidget* m_dotWidget
 *   +456 int, +460 int, +464 bool  (see initVar) */

#include <qwidget.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qstringlist.h>
#include <qvaluelist.h>
#include "vlodefs.h"
#include "nk2pub.h"

class QTimer;
class QPainter;
class QPaintEvent;
class QMouseEvent;
class QPopupMenu;
class VLOUtensil;
class VLOCoordItem;
class VLODotLampHouse;
class VLOWhiteScreenWidget;
class VLODongHuaPro;
class VLODotLampHouseWidget;
struct VLOPoint;

/* An animation step list entry (g_utensilStruct; 72 B, built by
 * animationPlay, advanced by startToPlayAnimation). The names of the
 * progress fields are provisional. */
struct utensil_struct
{
    VLOUtensil* pUtensil;   /* +0  the moved or rotated utensil */
    int    part;            /* +4  the part moved (0: the whole utensil) */
    VLOUtensil* pAlong;     /* +8  the guide line of a move */
    int    moveWay;         /* +12 */
    int    moveSpeed;       /* +16 1..10 */
    int    rotateWay;       /* +20 */
    double startAngle;      /* +24 */
    double endAngle;        /* +32 */
    int    rotateSpeed;     /* +40 */
    int    moved;           /* +44 distance moved so far */
    int    dx;              /* +48 offset applied so far */
    int    dy;              /* +52 */
    double rotated;         /* +56 degrees turned so far */
    bool   bRotate;         /* +64 */
};

extern bool gbShowDotWidget;
extern double gDotlampHouseHeightRate;
extern QList<utensil_struct> g_utensilStruct;
extern QList<VLOUtensil> g_utensilDHList;

class VLOCanvasView : public QWidget
{
    Q_OBJECT
public:
    void initVar();
    long judgeShowHideDotWidget();
    void hideDotLampHouseWidget();
    void showWhiteScreenWidget(int i);
    void hideWhiteScreenWidget();
    long getShowHideWSWidget(int i);
    bool getAutoRunFlag();
    long findObject(int x, int y);
    void createWhiteWidget();
    void stop();
    void pause();
    void play();
    void showDotLampHouseWidget();
    void readyToCreateObject();
    long createObject();
    void drawMovingObject();
    void drawRelatingX(QPainter& p, VLODotLampHouse* d, const VLOPoint& pt, long b);
    void drawImaging(QPainter& p);
    void initPopupMenu();
    VLOUtensil* createProtractor();
    VLOUtensil* createLineSegment();
    VLOUtensil* createButton();
    VLOUtensil* createWhiteScreen();
    VLOUtensil* createLightObject();
    VLOUtensil* createLightBeam();
    VLOUtensil* createRay();
    VLOUtensil* createDotLampHouse();
    VLOUtensil* createPlaneMirror();
    VLOUtensil* createConcaveMirror();
    VLOUtensil* createConvexMirror();
    VLOUtensil* createIdealConcave();
    VLOUtensil* createIdealConvex();
    VLOUtensil* createRealConcave();
    VLOUtensil* createRealConvex();
    VLOUtensil* createTriMedium();
    VLOUtensil* createSquMedium();
    void copy();
    VLOUtensil* createNote();
    QString getUtensilName();
    void redraw();
    void setAutoRun(long b);
    void deleteObject(long ask);
    void cut();
    void paste();
    void haveAdjustedObject();
    void toCreateObject();
#ifdef NOAH_HOST_PORT
    void sizeForTap();
#endif
    void toAdjustObject();
    void initUI();
    void findDHUtensil(VLOUtensil* u);
    void saveToFile(const QString& file, const char* res);
    VLOCanvasView(QWidget* parent = 0, const char* name = 0, WFlags f = 0);
    void openFromFile(const QString& file, const char* res);
    ~VLOCanvasView();

protected:
    void paintEvent(QPaintEvent* e);
    void mouseMoveEvent(QMouseEvent* e);
    void mouseReleaseEvent(QMouseEvent* e);
    void mousePressEvent(QMouseEvent* e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent* e);
#endif

public slots:
    /* the vendor's moc order */
    void newProject();
    void procLongPress();
    void procObjectAttribute();
    void procTiming();
    void setKey(UTENSIL_TYPE t);
    void expSetupChanged();
    void procExperimentSetup();
    void createDHButton();
    void closeWidget();
    void adjustPro();
    void showDotLampHouseRealPic();
    void hideDotLampHouseRealPic();
    void detectWhiteScreenImaging();
    void showWarningNL();
    void showWarningPart();
    void showWarningAlong();
    void showWarningRotate();
    void animationPlay();
    void startToPlayAnimation();

private slots:
    void toDeleteObject();

signals:
    void played();
    void stopped();
    void mousePressed();
    void copied();

public:
    VLOUtensil* (VLOCanvasView::*m_createFunc[UT_COUNT])();   /* +156 */
    QPixmap       m_buffer;          /* +308 */
    QPixmap       m_backup;          /* +324 */
    QTimer*       m_longPressTimer;  /* +340 */
    QPopupMenu*   m_popup;           /* +344 */
    QTimer*       m_timer;           /* +348 */
    long          m_bLoading;        /* +352 */
    QStringList   m_clipList;        /* +356 */
    QValueList<QImage> m_clipImages; /* +360 */
    VLOCoordItem* m_coordItem;       /* +364 */
    /* Plain ints in the vendor (each addressed on its own; calls build QPoints). */
    int           m_iCurX;           /* +368 */
    int           m_iCurY;           /* +372 */
    int           m_iPressX;         /* +376 */
    int           m_iPressY;         /* +380 */
    long          m_bPressed;        /* +384 */
    long          m_bAutoRun;        /* +388 */
    long          m_bPlaying;        /* +392 */
    long          m_bPaused;         /* +396 */
    long          m_bModified;       /* +400 */
    long          m_bLongPressed;    /* +404 */
    VLOWhiteScreenWidget* m_wsWidget[10];   /* +408 */
    VLODongHuaPro* m_dhPro;          /* +448 */
    VLODotLampHouseWidget* m_dotWidget;     /* +452 */
    long          m_bWarned;         /* +456 a DongHua pick warning is pending */
    QTimer*       m_animTimer;       /* +460 animation (startToPlayAnimation) */
    bool          m_b464;            /* +464 */
};

/* Uncalled vendor helper of this TU (no caller, so no dynamic symbol;
 * the name is ours): the coordinate on the line p1-p2 at v. */
int vloLineCoord(void* unused, QPoint p1, QPoint p2, int v, bool byX);

#endif /* VLOCANVASVIEW_H */
