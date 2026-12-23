/* vlccanvasview.h: VLCCanvasView, the 320x214 canvas (600 B). It creates, selects, moves and
 * deletes the objects, loads and saves the experiment, and runs it on a 60 ms timer. */
#ifndef VLCCANVASVIEW_H
#define VLCCANVASVIEW_H

#include "vlcdefs.h"
#include "vlcdraw.h"
#include "vlcpub.h"
#include <qwidget.h>
#include <qpixmap.h>
#include <qstringlist.h>

class QTimer;
class QPopupMenu;
class vlcCaseAttr;

class VLCCanvasView : public QWidget
{
    Q_OBJECT
public:
    VLCCanvasView(QWidget* parent = 0, const char* name = 0, uint wflags = 0);
    ~VLCCanvasView();

    void setBackgroundColor(const QColor&);
    QColor backgroundColor() const;

    void play();
    void pause();
    void stop();
    void deleteObject();
    void reloadImages();
    void redrawAll();
    void openFromFile(const QString& listFile, const char* resFile);
    void saveToFile(const QString& listFile, const char* resFile);
    void setRqGaiZi(int rq, double x1, double y1, double x2, double y2, int no);

public slots:
    void newProject();
    void procLongPress();
    void procObjectAttribute();
    void procTiming();
    void setKey(E_CREATE_KEY, OBJECT_MODEL_NO);
    void keepOn();

signals:
    void stoped();

protected slots:
    int  loadConfigData();

protected:
    void paintEvent(QPaintEvent*);
    void mousePressEvent(QMouseEvent*);
    void mouseMoveEvent(QMouseEvent*);
    void mouseReleaseEvent(QMouseEvent*);

private:
    friend class VLCMainWindow;   /* m_modified */

    void initUI();
    void initGlobalVar();
    void initPopupMenu();
    void redraw(long);
    void drawRestingObjects();
    void drawMovingObject();
    void prepar();
    int  execScript(int);
    void set_rq_bitmap();
    void set_rq_buble_and_deposit();
    void saveDataList();
    void readDataList();

    int  findObject(int x, int y);
    int  findControlButton(int x, int y);
    int  findButtonObject(int x, int y);
    void toCreateObject();
    void toAdjustObject();
    void adjustObject();
    void adjustRongQi();
    void adjustUnfinishedDaoGuan();
    QString set_can_draw_dg(int dg, int dk, const QString& name);

    void createObject();
    void createShiGuan();
    void createShaoBei();
    void createZhuiXingPing();
    void createYuanDiShaoPing();
    void createPingDiShaoPing();
    void createYingZhiBoLiGuan();
    void createJiQiPing();
    void createUXingGanZaoGuan();
    void createZhengFaMing();
    void createGuangKouPing();
    void createXiKouPing();
    void createJiaoTouDiGuan();
    void createSuanShiDiDingGuan();
    void createJianShiDiDingGuan();
    void createLouDou();
    void createChangJingLouDou();
    void createFenYiLouDou();
    void createShuiCao();
    void createTieJiaTai();
    void createJiuJingDeng();
    void createWenDuJi();
    void createBoLiBang();
    void createMuKuai();
    void createTuPian();
    void createZhuShi();
    void createDaoGuan();
    void createButton();
    void createQuXian();

    /* the items of the long-press menu */
    void procDianRan();
    void procXiMie();
    void procQingDao();
    void procSaiZi();
    void procLuZhi();
    void procShiMianWang();
    void procTianJiaYp();
    void procTieJia();
    void procTieQuan();

    VLCDraw      m_draw;         /* +160 */
    QPixmap      m_screen;       /* +464 what is shown */
    QPixmap      m_back;         /* +480 the objects without the moving one */
    QPixmap      m_original;     /* +496 m_screen before a move */
    QTimer*      m_pressTimer;   /* +512 the long press */
    QPopupMenu*  m_popMenu;      /* +516 */
    QTimer*      m_timer;        /* +520 the clock, 60 ms */
    vlcCaseAttr* m_caseAttr;     /* +524 a container's open properties dialog */
    int          m_modified;     /* +528 */
    int          m_keepOn;       /* +532 go on running after the press */
    int          m_pressX, m_pressY;   /* +536 */
    int          m_daoGuanDoing; /* +544 1: the tube's second end is not set yet */
    int          m_moveX, m_moveY;     /* +548 */
    int          m_offsetX, m_offsetY; /* +556 the press inside the object */
    int          m_oldW, m_oldH, m_oldX, m_oldY;   /* +564 an object's size and place when a resize starts */
    bool         m_saved;        /* +580 play() saved the state for stop() */
    QStringList  m_dataList;     /* +584 the saved experiment */
    int          m_adjustKey, m_adjustNo;   /* +588 the selection when play() started */
#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent(QResizeEvent*);
#endif
};

#endif /* VLCCANVASVIEW_H */
