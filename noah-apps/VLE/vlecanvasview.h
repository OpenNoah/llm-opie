/* vlecanvasview.h: the experiment canvas widget. */
#ifndef VLECANVASVIEW_H
#define VLECANVASVIEW_H

#include "nk2pub.h"
#include <qwidget.h>
#include <qstring.h>
#include <qcolor.h>
#include <qpixmap.h>
#include "nk2mp3.h"
#include "vledraw.h"

class QTimer;
class QPopupMenu;
class QPaintEvent;
class QMouseEvent;
class QStringList;

enum E_CREATE_KEY {
    E_KEY_1 = 1,        /* createDianZhu */
    E_KEY_2 = 2,        /* createDianYuan */
    E_KEY_4 = 4,        /* createShuZiFuTeBiao */
    E_KEY_5 = 5,        /* createShuZiAnPeiBiao */
    E_KEY_6 = 6,        /* createDengPao */
    E_KEY_7 = 7,        /* createDanDanKaiGuan */
    E_KEY_8 = 8,        /* createBaoXianShi */
    E_KEY_12 = 12,      /* createBianZhuQi */
    E_KEY_13 = 13,      /* createDianZhuShi */
    E_KEY_14 = 14,      /* createBianZhuXiang */
    E_KEY_21 = 21,      /* createGanDianChi */
    E_KEY_22 = 22,      /* createXuDianChi */
    E_KEY_23 = 23,      /* createGanDianChiZhu */
    E_KEY_24 = 24,      /* createXuDianChiZhu */
    E_KEY_25 = 25,      /* createDianChi9V */
    E_KEY_41 = 41,      /* createPuTongFuTeBiao */
    E_KEY_51 = 51,      /* createPuTongAnPeiBiao */
    E_KEY_52 = 52,      /* createDianLiuJi */
    E_KEY_53 = 53,      /* createShuZiOuMuBiao */
    E_KEY_54 = 54,      /* createWanYongBiao */
    E_KEY_55 = 55,      /* createWeiAnBiao */
    E_KEY_61 = 61,      /* createXinHaoDeng */
    E_KEY_62 = 62,      /* createDianLing */
    E_KEY_71 = 71,      /* createDanShuangKaiGuan */
    E_KEY_81 = 81,      /* createJiDianQi */
    E_KEY_82 = 82,      /* createErJiGuan */
    E_KEY_83 = 83,      /* createDaoXian */
    E_KEY_84 = 84,      /* createShuiWeiJi */
    E_KEY_85 = 85,      /* createWenDuJi */
    E_KEY_91 = 91,      /* createXianQuanChiTie */
    E_KEY_92 = 92,      /* createChiLiXian */
    E_KEY_93 = 93,      /* createJiuLiuFaDianJi */
    E_KEY_94 = 94,      /* createZhiLiuDianDongJi */
    E_KEY_95 = 95,      /* createZhiLiuFaDianJi */
    E_KEY_1000 = 1000,  /* createZhuShi */
    E_KEY_2000 = 2000,  /* createHeiHeZi */
    E_KEY_3000 = 3000,  /* createQuXian */
    E_KEY_4000 = 4000,  /* createTuPian */
    E_KEY_NONE = 0          /* the default (the vendor's creat_key init) */
};

class VLECanvasView : public QWidget
{
    Q_OBJECT
public:
    VLECanvasView(QWidget* parent = 0, const char* name = 0, uint wflags = 0);
    ~VLECanvasView();

    void run();               /* @0x5255b0 (32 B) — m_timer->start(50, FALSE) */
    void stop();              /* @0x525590 (32 B) — m_timer->stop() */
    void setBackgroundColor(const QColor&);  /* @0x526a64 (56 B) — the virtual override */
    QColor backgroundColor() const;  /* @0x5255d0 (72 B) — the BY-VALUE hider of
                                        QWidget's const QColor& version (the
                                        Q_PROPERTY READ pair — qwidget.h:92 —
                                        the sret convention proves the by-value
                                        return: a0 = &ret, a1 = this) */
    int createObject();
    int findHeiHeZi(int x, int y);
    int findObject(int x, int y);
    int find_obj_to_move(int x, int y);
        /* @0x5244e4 (3836 B): what a click grabs (wire point, wire
         * segment, note, components, pictures) and the drag setup;
         * adjust_key = 0 on a miss */
    void find_dianxian_xy(int n, int end);
        /* @0x5237d8 (3216 B): dianxian_x/y = the position of wire n's
         * end terminal (end 1 or 2) */
    int do_creat_dianxian(int x, int y);
        /* @0x52f660 (5936 B): findObject's wire tool (start a wire on a
         * free slot / end it on a terminal / add a bend point) */
    void moveHuaPian();
    void moveCiTie();
    void moveOther();
    void moveShuiWeiJiYeMian();
    void moveWenDuJiYeMian();
    void repairObject();
    void do_found_lian2();
    void turnObject();
    void openHeiHeZi();       /* @0x5253e0 (304 B) — IDENTICAL */
    void toCreateHeiHeZi();
    void changePictureOrSymbol();
    void update_t();          /* @0x52f464 (508 B) — the clock/elapsed update (matches; only rodata addresses differ) */
    void saveToFile(const QString& listFile, const char* blobFile);
    void openFromFile(const QString& listFile, const char* blobFile);
    int createJiuLiuFaDianJi();
    int createErJiGuan();
    int createQuXian();
    void do_found_lian1(int x, int y);
    void readDataList(QStringList& list);
    void saveDataList(QStringList& list);   /* @0x535b4c (48964 B) — PARTIAL (refm=443) */
    void emptyHook1();
    void emptyHook2();
    void haveAdjustedObject();
    void update_v();          /* @0x542114 (12604 B) — the voltage update (implemented;
                                 toCreateObject and procTiming call it) */

    int createDaoXian();         /* @0x532a48 (1276 B) — type 83 */
    int createChiLiXian();       /* @0x534af4 (1276 B) — type 92 */
    int createDanShuangKaiGuan();/* @0x52e4f0 (1460 B) — fact_ddszkg, key 71 */
    int createShuZiAnPeiBiao();  /* @0x54d91c (2640 B) — type 5 */
    int createPuTongAnPeiBiao(); /* @0x550060 (2332 B) — fact_06_3abiao, key 51 */
    int createDianZhu();         /* @0x548b64 (2136 B) — type 1 */
    int createDianYuan();        /* @0x5493bc (2148 B) — type 2 */
    int createXuDianChi();       /* @0x54acf0 (2108 B) — type 22 */
    int createGanDianChi();      /* @0x54bd9c (2120 B) — type 21 */
    int createDianZhuShi();      /* @0x5479f4 (2164 B) */
    int createShuZiFuTeBiao();   /* @0x54cecc (3152 B) */
    int createDengPao();         /* @0x5534e4 (2632 B) */
    int createDanDanKaiGuan();
    int createBaoXianShi();      /* @0x533770 (1216 B) */
    int createBianZhuQi();       /* @0x548268 (2300 B) */
    int createBianZhuXiang();    /* @0x55097c (2140 B) */
    int createGanDianChiZhu();   /* @0x54b52c (2160 B) */
    int createXuDianChiZhu();    /* @0x54a474 (2172 B) */
    int createDianChi9V();       /* @0x549c20 (2132 B) */
    int createPuTongFuTeBiao();  /* @0x54f740 (2336 B) */
    int createDianLiuJi();       /* @0x54ed84 (2492 B) */
    int createShuZiOuMuBiao();   /* @0x54c5ec (2272 B) */
    int createWanYongBiao();     /* @0x52ef50 (1300 B) */
    int createWeiAnBiao();       /* @0x54e36c (2584 B) */
    int createXinHaoDeng();      /* @0x552c74 (2160 B) */
    int createDianLing();        /* @0x552404 (2160 B) */
    int createJiDianQi();        /* @0x532f44 (996 B) */
    int createShuiWeiJi();       /* @0x551aec (2328 B) */
    int createWenDuJi();         /* @0x5511d8 (2324 B) */
    int createXianQuanChiTie();  /* @0x534ff0 (1336 B) */
    int createZhiLiuDianDongJi();/* @0x534608 (1260 B) */
    int createZhiLiuFaDianJi();  /* @0x53411c (1260 B) */
    int createZhuShi();          /* @0x53259c (1196 B) */
    int createHeiHeZi();         /* @0x532328 (628 B) */
    int createTuPian();          /* @0x5319e0 (1572 B) */

    void mousePressEvent(QMouseEvent*);
    void mouseReleaseEvent(QMouseEvent*);
    void mouseMoveEvent(QMouseEvent*);

public slots:
    void newProject();
    void procLongPress();
    void procObjectAttribute();
    void redraw();
    void doing();             /* @0x527DE4 (932 B) — the solve run (IDENTICAL) */
    void setKey(E_CREATE_KEY);

private slots:
    void procTiming();
    void loadOriginalImage(); /* @0x5549b0 (15512 B) — the component bitmaps */
    void toCreateObject();    /* @0x554380 (264 B) — implemented */

signals:
    void stepRepaint();       /* @0x5c2b6c (32 B) — the moc activate body */
    void adjustObject(int);   /* @0x5c2b48 (36 B) — the moc activate body */

public:
    void initGlobalVar();     /* @0x525510 (128 B) — implemented (the 4 memsets) */
    void initUI();
    void initPopupMenu();     /* @0x528D2C (2824 B) — the long-press menu builder (IDENTICAL) */
    void deleteObject();

protected:
    void paintEvent(QPaintEvent*);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent*);
#endif

private:
    friend class VLEMainWindow;   /* reads/clears m_bgFlag (the modified flag) */
    QPixmap m_screen;      /* +156 */
    QPixmap m_back;        /* +172 */
    QPixmap m_original;    /* +188 */
    QTimer* m_pressTimer;
    QPopupMenu* m_popMenu;
    int     m_bgFlag;      /* +212: in effect the "modified" flag.
                              VLEMainWindow::saveCurrentFile asks to save when
                              it is set; procSave clears it and the
                              variable/program editors set it */
    VLEDraw m_draw;        /* +216 — 304 B (QObject 36 + 268 reserve — the placeholder locks it) */
    QTimer* m_timer;       /* +520 */
    NK2Mp3  m_mp3;         /* +524 — 52 B */
    int     m_ciLiXianNum; /* +576 the cut-line objects (type 92) */
    int     m_faDianJiNum; /* +580 the generators and motors (93..95) */
    int     m_x, m_y;      /* +584 the last mouse position */
    int     m_pressX, m_pressY;  /* +592 where the press started */
    char    m_pressed;     /* +600 the stylus is down */
    bool    m_dragGraph;   /* +601 a function graph is being dragged */
    int     m_curGraph;    /* +604 its index */
    QRgb    m_bgColor;     /* +608 */
    float   m_clock;       /* +612 the start of the elapsed-time clock */
};

#endif /* VLECANVASVIEW_H */
