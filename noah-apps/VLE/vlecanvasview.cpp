/* vlecanvasview.cpp: the experiment canvas: placing, moving, wiring and
 * deleting components, their property dialogs, and the experiment file. */
#include "vlallbl.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif
#include "vlecanvasview.h"
#include "vledraw.h"
#include <qpixmap.h>
#include <qtimer.h>
#include <qpaintdevice.h>   /* bitBlt */
/* (the former <qpaintevent.h>/<qmouseevent.h> includes named headers that
 * Qt 2.3 does not have; gcc 4.1 -MMD skipped them silently. QPaintEvent and
 * QMouseEvent come from qevent.h via qwidget.h.) */
#include <qstringlist.h>  /* QStringList (saveToFile/openFromFile's lists) */
#include <qimage.h>       /* QImage (the blob load/save) */
#include <qpe/noahrootfs.h>
#include <qpopupmenu.h>
#include "vlpainter.h"    /* VLPainter : QPainter (do_found_lian1's wire) */
#include <qpen.h>         /* QPen (the wire pen) */
#include "nk2messagebox.h" /* NK2MessageBox::warning (createQuXian's full path) */
#include "vleprogramwnd.h"  /* VLEProgramWnd::error (doing) */
#include "vleheihezi.h"      /* toCreateHeiHeZi */
#include "vleinputpassword.h" /* openHeiHeZi */
#include "vlecellset.h"      /* procObjectAttribute's dialogs */
#include "vledianzu.h"
#include "vleyibiao.h"
#include "vleoutwin.h"
#include "vlebaoxiansi.h"
#include "vlejidianqi.h"
#include "vlexianquancitie.h"
#include "vleqiegecilixian.h"
#include "vlefadianji.h"
#include "vlenoteedit.h"
#include "vlebulbchoice.h"     /* createDengPao */
#include "vleyibiaopan.h"      /* the meter create* */
#include "vlnmfilebrowser.h"   /* createTuPian */
#include "vlcanvasdata.h"
#include "vlfact.h"
#include <string.h>   /* memset (initGlobalVar) */
#include <stdio.h>    /* fopen/fread/fwrite/fclose/fseek/ftell/remove */
#include <stdlib.h>   /* malloc/free */
#include <qtextcodec.h> /* procTiming's GBK file name */
#include <math.h>
#include <time.h>     /* clock (update_t) */


void new_all_data();   /* defined after fact_dcjdq (below) */


/* dingyibl — @0x5927EC (91592 B): REAL since 2026-12-18, in vlcal.cpp
 * (the vendor's interpreter TU). The callers ignore its result. */
void dingyibl(int i, int type);   /* vlcal.cpp */

/* fact_two_obj: FtoObj[200] (vlcanvasdata.h) @0x7677C8 (62400 B = 200 × 312) — the two-object
                             fact array (repairObject/turnObject's — the
                             per-entry fields: state@8, ?@16 — the model round) */
int dianxian_lian1;       /* @0x648378 (4 B) — zeroed by do_found_lian2 +
                             newProject's tail + openFromFile */
int first_do;             /* @0x648354 (4 B) — openFromFile sets 1 */
extern QString PICS_PATH;   /* vlfile.cpp @0x648498 — the vendor's single
                             global. Ours had a SECOND, never-written
                             QString here (PICS_PATH) for the same
                             address, so bitmap_path was just "obj/"
                             (2026-12-18). Readers: initUI (below),
                             vleXiangLabel::vlDrawBianZuXiang, vleYiBiao::C1,
                             vleYiBiaoPan::choiceType. */
QString bitmap_path;           /* .bss @0x6483B0 (4 B — PICS_PATH + "obj/"
                             (initUI step 3); loadOriginalImage's object-dir
                             prefix — the 0x5549EC+ region reads it) */
/* Five file-scope messages, built by this file's static initializer
 * (0x559E24..0x559EB0) with QString(const char*). Only the delete query
 * is used (deleteObject); the other four are unused vendor globals. */
static QString s_msgDeviceFull("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xd5\xe2\xd6\xd6\xc6\xf7\xbc\xfe\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb!");
    /* 0x6483B8 ← 实验室中的这种器件已经用完了! @0x5D1B40 (unused) */
static QString s_msgVarOverflow("\xb1\xe4\xc1\xbf\xca\xfd\xc1\xbf\xd2\xe7\xb3\xf6!");
    /* 0x6483BC ← 变量数量溢出! @0x5D1B60 (unused) */
static QString s_msgMeasureFull("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb6\xc8\xc1\xbf\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb!");
    /* 0x6483C0 ← 实验室中的度量已经用完了! @0x5D1B70 (unused) */
static QString s_msgDeleteQuery("\xc8\xb7\xb6\xa8\xc9\xbe\xb3\xfd\xcb\xf9\xd1\xa1\xb5\xc4\xb6\xd4\xcf\xf3\xc2\xf0\xa3\xbf");
    /* 0x6483C4 ← 确定删除所选的对象吗？ @0x5D1B8C (deleteObject) */
static QString s_msgMustDeleteLinks("\xc4\xfa\xb1\xd8\xd0\xeb\xcf\xc8\xc9\xbe\xb3\xfd\xd3\xeb\xb4\xcb\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xcf\xe0\xc1\xac\xb5\xc4\xb5\xaf\xbb\xc9\xa3\xac\xc9\xfe\xd7\xd3\xba\xcd\xc1\xac\xb8\xcb!");
    /* 0x6483C8 ← 您必须先删除与此运动对象相连的弹簧，绳子和连杆! @0x5D1BA4 (unused) */
int ddszkg_station;
int dot_x;                /* @0x648360 (4 B) — the wire's first point */
int dot_y;                /* @0x648364 (4 B) */
int old_x;                /* @0x648368 (4 B) — the previous point */
int old_y;                /* @0x64836C (4 B) */
int d_x;                  /* @0x648370 (4 B) — the drag delta x (haveAdjustedObject's G1: the case paths store raw584 - d_x; the move family shares it) */
int d_y;                  /* @0x648374 (4 B) — the drag delta y (G2 — raw588 - d_y) */
int moving;
int make_heihezi;         /* @0x648380 (4 B) — createHeiHeZi's claim flag */
int heihezi_x1;           /* @0x648384 (4 B) — createHeiHeZi's point (raw584) */
int heihezi_y1;           /* @0x648388 (4 B) — (raw588) */
int moving_huapian;        /* @0x64838C (4 B) — mousePress zeroes; the
                             mouseMove/findObject/mouseRelease users;
                             mousePress's post-findObject timer gate
                             (nonzero → no timer) */
int moving_yemian;        /* @0x648394 (4 B) — same trio + mouseRelease */
int moving_citie;        /* @0x64839C (4 B) — same trio + mouseRelease */
int adjust_yemian;
int adjust_huapian;            /* @0x648390 (4 B) — the hdbzq scan's found
                             index (the just_obj_no twin; the type-12
                             滑动变阻器) */
int adjust_citie;            /* @0x6483A0 (4 B) — the type-91 (线圈与磁铁)
                             scan's found index */
int adjust_citie_y;              /* @0x6483A4 (4 B) — the type-91 scan's found y */
int dianxian_x;
int dianxian_y;                 /* @0x6483AC (4 B) — the wire-anchor Y (the
                             [gp-24432] slot → here) */


void deal_heihezi_data();
void auto_make_dotxy();
void fact_to_obj();
int found_first_jie(int n);
int make_dlk_link();
void write_hls();
void write_answer();
int make_dlk_apart();
void deal_dianxian_data();
void deal_fact_dcjdq_data();
void deal_fact_06_3abiao_data();
void deal_fact_3_15vbiao_data();
void deal_fact_hdbzq_data();
void deal_fact_ddszkg_data();
void deal_zhu_shi_s_data();


void make_fun_graph_bitmap(int i);
void prepar_fun_graph(int i);

void fact_to_obj();
int make_dlk_link();
void NK2_Write_hls();   /* @0x58C024 (28 B) — calls write_hls */
void NK2_HLS_fun();
void write_answer();
int make_dlk_apart();   /* @0x5C7228 (176 B) — implemented (returns 0) */
int runcx(int);         /* vlcal.cpp @0x5ACE28 — doing's poll loop */
extern int errortype;   /* vlcal.cpp @0x725BA0..A8 — runcx's error triple */
extern int errorbh;
extern int errorhs;
                                 /* @0x7FCAA8 (16008 B = 4002 ints — the write_hls
                           24-B-entry builder: +0..7 = the header (never
                           written by write_hls), then n_anon 24-B anon
                           entries {id, anon+24, id+1, anon+28, id+2,
                           anon+32} (phase 3), then n_wire 8-B wire
                           entries {counter, wire+824} (phase 4). Max
                           usage = 8+24×500+8×500 = 16008 B; the vendor's
                           real allocation is UNKNOWN (stripped) — sized
                           to the max usage. */


void write_hls();       /* @0x5C4AD4 (1664 B) — defined below */


/* The element types are GUESSES (int — the sizes are 4-divisible; the
 * memset doesn't care; the HLS/wire rounds will retype as needed). */

VLECanvasView::VLECanvasView(QWidget* parent, const char* name, uint wflags)
    : QWidget(parent, name, wflags),  /* @0x5596ac — the 3-param QWidget ctor */
      m_popMenu(0),     /* @0x55971c — in the init list: between the QPixmaps */
      m_bgFlag(0)      /* @0x559720    and VLEDraw's ctor (declaration order) */
{
    /* The member ctors run in declaration order (QPixmap×3 @+156/+172/+188,
     * VLEDraw @+216, NK2Mp3 @+524 — all automatic here). m_pressTimer and
     * m_timer are not zeroed: initUI() creates both QTimers before any use
     * (the old belt-and-braces zeroing removed 2026-12-18). */
    initUI();          /* @0x55975c→0x559208 */
}

VLECanvasView::~VLECanvasView()
{
    stop();
    if (m_timer) {
        delete m_timer;   /* @0x5258d4-4900 */
        m_timer = 0;
    }
    if (m_pressTimer) {
        delete m_pressTimer;  /* @0x525904-4930 */
        m_pressTimer = 0;
    }
    if (m_popMenu) {
        delete m_popMenu;  /* @0x525934-4960 */
        m_popMenu = 0;
    }
    free_all_data();      /* @0x525964 */
}

void VLECanvasView::run()
{
    m_timer->start(50, FALSE);
}

void VLECanvasView::stop()
{
    /* @0x525590 (32 B — EXACT): m_timer->stop() (tail jr — no null check;
     * the vendor relies on initUI having set the timer). */
    m_timer->stop();
}

void VLECanvasView::paintEvent(QPaintEvent*)
{
    bitBlt(this, 0, 0, &m_screen, 0, 0, -1, -1, Qt::CopyROP, FALSE);
    if (!m_back.isNull()) {
        m_screen = m_back;
        m_back.resize(0, 0);   /* inside the test, as in the vendor (2026-12-18) */
    }
}

void VLECanvasView::setBackgroundColor(const QColor& c)
{
    m_bgColor = c.rgb() & 0x00FFFFFF;
    m_bgFlag = 1;
    redraw();
}

QColor VLECanvasView::backgroundColor() const
{
    return QColor(m_bgColor, (uint)-1);
}


void VLECanvasView::initGlobalVar()
{
    memset(answer, 0, sizeof(answer));   /* 4008 */
    memset(over, 0, sizeof(over));       /* 2004 */
    memset(b, 0, sizeof(b));             /* 4008 */
    memset(a, 0, sizeof(a));             /* 2008008 */
}

void VLECanvasView::initUI()
{
    setFixedSize(320, 214);
    new_all_data();
    bitmap_path = PICS_PATH + "obj/";
    show_sign = 0;
    QFont f = font();
    f.setPointSize(12);
    setFont(f);
    QTimer* t204 = new QTimer(this, 0);
    m_pressTimer = t204;                          /* +204 — the QTimer* */
    connect(t204, "2timeout()", this, "1procLongPress()");
    m_timer = new QTimer(this, 0);
    connect(m_timer, "2timeout()", this, "1procTiming()");
    connect(&m_draw, "2doing()", this, "1doing()");
    setBackgroundMode(NoBackground);
    newProject();
    QTimer::singleShot(50, this, "1loadOriginalImage()");
}

#ifdef NOAH_HOST_RESIZE
/* Host resize: the off-screen image follows the widget (the circuit
 * keeps its coordinates; more or less of the board shows). */
void VLECanvasView::resizeEvent(QResizeEvent*)
{
    if (m_screen.isNull() || m_screen.size() == size())
        return;
    m_screen.resize(width(), height());
    redraw();
}
#endif

void VLECanvasView::newProject()
{
    stop();
    m_screen.resize(width(), height());
    m_bgColor = 0xff7d7d7d;
    m_ciLiXianNum = 0;     /* +576 (the machine's order: before the resizes) */
    m_faDianJiNum = 0;     /* +580 */
    m_back.resize(0, 0);
    m_original.resize(0, 0);
    m_clock = 0;
    m_dragGraph = 0;
    free_all_data();
    new_all_data();
    {
        int jon = just_obj_no;
        dianxian_lian1 = 0;                /* [gp-32036] → 0x648378 */
        dianxian[jon].w816 = 0;     /* dianxian[jon]+816, before
                                              auto_make_dotxy (Ghidra) */
        auto_make_dotxy();
    }
    m_original.resize(0, 0);               /* the SECOND resize (the tail) */
    first_do = 1;                          /* [gp-30136] → 0x648354 */
    m_bgFlag = 0;
    redraw();
    initGlobalVar();
    run();
    stepRepaint();                         /* the tail call — the signal */
}

void VLECanvasView::procLongPress()
{
    adjustObject(adjust_key);
    m_pressed = 0;             /* +600 — before initPopupMenu */
    initPopupMenu();
    {
        int x = m_x;  /* +584 raw584 */
        int y = m_y;  /* +588 raw588 */
        QPoint pt(x + 10, y + 20);
#ifdef NOAH_HOST_RESIZE
        pt += noahWindowShift(this);    /* the vendor's is for its device place */
#endif
        switch (m_popMenu->exec(pt, 0)) {   /* other ids: nothing */
        case 0:
            stop();
            deleteObject();
            run();
            break;
        case 1:
            repairObject();
            break;
        case 2:
            procObjectAttribute();
            break;
        case 3:
            creat_key = 0;
            dianxian_lian1 = 0;
            dianxian[just_obj_no].w816 = 0;   /* dianxian[jon]+816 */
            auto_make_dotxy();
            m_original.resize(0, 0);
            redraw();
            break;
        case 4: {
            fact_two_obj[just_obj_no].w16 = 0;                         /* +16 */
            need_redo = 1;
            redraw();
            m_bgFlag = 1;
            break;
        }
        case 5: {
            fact_ddszkg[just_obj_no].w20 = 1;                         /* +20 */
            need_redo = 1;
            redraw();
            m_bgFlag = 1;
            break;
        }
        case 6: {
            fact_ddszkg[just_obj_no].w20 = 2;                         /* +20 */
            need_redo = 1;
            redraw();
            m_bgFlag = 1;
            break;
        }
        case 7:
            if (adjust_key == 7) {
                fact_two_obj[just_obj_no].w16 = 1;                     /* +16 */
            } else if (adjust_key == 71) {
                fact_ddszkg[just_obj_no].w20 = 0;                     /* +20 */
            }
            need_redo = 1;
            redraw();
            m_bgFlag = 1;
            break;
        case 8:
            turnObject();
            break;
        }
    }
}

#define GBK_QUXIAO_MENU   "\xc8\xa1\xcf\xfb"           /* 取消 @0x5CDD28 */
#define GBK_SHANCHU_MENU  "\xc9\xbe\xb3\xfd"           /* 删除 @0x5CEC94 */
#define GBK_SHUXING_MENU  "\xca\xf4\xd0\xd4"           /* 属性 @0x5CDF2C */
#define GBK_DAKAI_MENU    "\xb4\xf2\xbf\xaa"           /* 打开 @0x5D0E24 */
#define GBK_XIUFU_MENU    "\xd0\xde\xb8\xb4"           /* 修复 @0x5D0E54 */
#define GBK_FANZHUAN_MENU "\xb7\xad\xd7\xaa"           /* 翻转 @0x5D0ECC */
#define GBK_DAKAIHEZI     "\xb4\xf2\xbf\xaa\xba\xd0\xd7\xd3" /* 打开盒子 @0x5D1028 */
#define GBK_XIANGZUOBIHE  "\xcf\xf2\xd7\xf3\xb1\xd5\xba\xcf" /* 向左闭合 @0x5D1034 */
#define GBK_XIANGYOUBIHE  "\xcf\xf2\xd3\xd2\xb1\xd5\xba\xcf" /* 向右闭合 @0x5D1040 */
#define GBK_BIHE_MENU     "\xb1\xd5\xba\xcf"           /* 闭合 @0x5D1044 (= the 向右闭合 tail!) */

void VLECanvasView::initPopupMenu()
{
    /* m_popMenu is used directly everywhere: the vendor re-reads +208
     * before each call (IDENTICAL since 2026-12-18; a cached local
     * changed the register allocation). */
    if (!m_popMenu) {             /* +208 — the QPopupMenu* */
        m_popMenu = new QPopupMenu(this, 0);
        m_popMenu->setFont(font());   /* the fnt(+104) temp — the virtual setFont */
    }
    m_popMenu->clear();               /* QMenuData::clear — the +188 secondary base */

    if (dianxian_lian1 == 1) {
        m_popMenu->insertItem(tr(GBK_QUXIAO_MENU), 3, -1);
        return;
    }
    if (adjust_key == 2000) {
        m_popMenu->insertItem(tr(GBK_DAKAIHEZI), 0, -1);
        return;
    }
    if (adjust_key == 7) {
        if (fact_two_obj[just_obj_no].w16 == 1)           /* the +16 state field: 1 → 闭合 */
            m_popMenu->insertItem(tr(GBK_BIHE_MENU), 4, -1);
        else
            m_popMenu->insertItem(tr(GBK_DAKAI_MENU), 7, -1);
    } else if (adjust_key == 71) {
        int v = fact_ddszkg[just_obj_no].w20;            /* the +20 state field */
        if (v == 0) {
            m_popMenu->insertItem(tr(GBK_XIANGZUOBIHE), 5, -1);
            m_popMenu->insertItem(tr(GBK_XIANGYOUBIHE), 6, -1);
        } else if (v == 1) {
            m_popMenu->insertItem(tr(GBK_DAKAI_MENU), 7, -1);
            m_popMenu->insertItem(tr(GBK_XIANGYOUBIHE), 6, -1);
        } else {
            m_popMenu->insertItem(tr(GBK_DAKAI_MENU), 7, -1);
            m_popMenu->insertItem(tr(GBK_XIANGZUOBIHE), 5, -1);
        }
    }
    /* The jump table @0x5d1d40 (84 entries, objdump 2026-12-18): the
     * 翻转 cases FALL THROUGH into 删除, so every object gets 删除.
     * Ours broke after 翻转 (those types had no delete item) and
     * special-cased 删除 for 7/71. */
    switch (adjust_key) {
    case 1: case 2: case 6: case 7: case 8:
    case 13: case 14: case 21: case 22: case 23:
    case 24: case 25: case 61: case 62: case 82:
    case 83:
        m_popMenu->insertItem(tr(GBK_FANZHUAN_MENU), 8, -1);
        /* fall through */
    default:
        m_popMenu->insertItem(tr(GBK_SHANCHU_MENU), 0, -1);
    }

    if (adjust_key == 6 || adjust_key == 8)
        m_popMenu->insertItem(tr(GBK_XIUFU_MENU), 1, -1);
    switch (adjust_key) {
    case -1: case 7: case 54: case 71:
    case 82: case 83: case 84: case 85:
    case 94: case 2000: case 4000:
        break;
    default:
        m_popMenu->insertItem(tr(GBK_SHUXING_MENU), 2, -1);
    }
}


/* The variable sweep, written out once per family in the vendor (it
 * uses the function's one QString local). The macro is ours. */
#define DELETE_VARIABLES_OF(objname)                                        \
    for (int v = 0; v < myallbl.num; v++) {                                 \
        s = myallbl.b[v].s40.left(myallbl.b[v].s40.find(" "));              \
        if (s == (objname)) {                                               \
            for (int g = 0; g < 10; g++) {                                  \
                if (fun_graph[g].inUse == 0)    /* +68 inUse */         \
                    break;                                                  \
                for (int m = 0; m < 5; m++)         /* +128 xName[m] */     \
                    if (fun_graph[g].xName[m]       \
                        == myallbl.b[v].name) {                             \
                        fun_graph[g].runState = 0; /* +84 runState */      \
                        break;                                              \
                    }                                                       \
                for (int m = 0; m < 5; m++)         /* +148 yName[m] */     \
                    if (fun_graph[g].yName[m]       \
                        == myallbl.b[v].name) {                             \
                        fun_graph[g].runState = 0;                         \
                        break;                                              \
                    }                                                       \
            }                                                               \
            for (int u = v; u < myallbl.num - 1; u++) {                     \
                myallbl.b[u].i4 = myallbl.b[u + 1].i4;                      \
                myallbl.b[u].i8 = myallbl.b[u + 1].i8;                      \
                myallbl.b[u].name = myallbl.b[u + 1].name;                  \
                myallbl.b[u].text = myallbl.b[u + 1].text;                  \
                myallbl.b[u].value = myallbl.b[u + 1].value;                \
                myallbl.b[u].s64 = myallbl.b[u + 1].s64;                    \
                myallbl.b[u].s40 = myallbl.b[u + 1].s40;                    \
            }                                                               \
            myallbl.b[myallbl.num - 1].name = "";                           \
            myallbl.b[myallbl.num - 1].text = "";                           \
            myallbl.b[myallbl.num - 1].value = "0";                         \
            myallbl.b[myallbl.num - 1].s64 = "0";                           \
            myallbl.b[myallbl.num - 1].s40 = "";                            \
            v--;                                                            \
            myallbl.num--;                                                  \
        }                                                                   \
    }
/* Free every wire with either end on one of the listed terminal ids. */
void VLECanvasView::deleteObject()
{
    QString s;
    m_bgFlag = 1;
    if (adjust_dianxian_key == 1) {
        if (NK2MessageBox::query(QString(""), tr(s_msgDeleteQuery.latin1()),
                                 tr("\xca\xc7"), tr("\xb7\xf1"), this, 0)) {
            dianxian[adjust_dianxian_no].mode = 0;
            deal_dianxian_data();
            adjust_dianxian_key = 0;
            doing();
        }
        return;
    }
    if (adjust_key > 0) {
        if (!NK2MessageBox::query(QString(""), tr(s_msgDeleteQuery.latin1()),
                                  tr("\xca\xc7"), tr("\xb7\xf1"), this, 0))
            return;
    }
    int k;
    switch (adjust_key) {
    case 12:                            /* 滑动变阻器 (fact_hdbzq, 224 B) */
        for (k = 0; k < 500; k++) {
            if (dianxian[k].mode == 0)
                break;
            if (dianxian[k].w8 == fact_hdbzq[just_obj_no].w96
                || dianxian[k].w8 == fact_hdbzq[just_obj_no].w124
                || dianxian[k].w8 == fact_hdbzq[just_obj_no].w128
                || dianxian[k].w8 == fact_hdbzq[just_obj_no].w156
                || dianxian[k].w12 == fact_hdbzq[just_obj_no].w96
                || dianxian[k].w12 == fact_hdbzq[just_obj_no].w124
                || dianxian[k].w12 == fact_hdbzq[just_obj_no].w128
                || dianxian[k].w12 == fact_hdbzq[just_obj_no].w156) {
                dianxian[k].mode = 0;
                deal_dianxian_data();
                k--;
            }
        }
        fact_hdbzq[just_obj_no].w12 = 0;
        DELETE_VARIABLES_OF(fact_hdbzq[just_obj_no].name);
        deal_fact_hdbzq_data();
        break;
    case 41:                            /* 伏特表 (fact_3_15vbiao, 144 B) */
        for (k = 0; k < 500; k++) {
            if (dianxian[k].mode == 0)
                break;
            if (dianxian[k].w8 == fact_3_15vbiao[just_obj_no].w40
                || dianxian[k].w8 == fact_3_15vbiao[just_obj_no].w64
                || dianxian[k].w8 == fact_3_15vbiao[just_obj_no].w76
                || dianxian[k].w12 == fact_3_15vbiao[just_obj_no].w40
                || dianxian[k].w12 == fact_3_15vbiao[just_obj_no].w64
                || dianxian[k].w12 == fact_3_15vbiao[just_obj_no].w76) {
                dianxian[k].mode = 0;
                deal_dianxian_data();
                k--;
            }
        }
        fact_3_15vbiao[just_obj_no].w32 = 0;
        DELETE_VARIABLES_OF(fact_3_15vbiao[just_obj_no].name);
        deal_fact_3_15vbiao_data();
        break;
    case 51:                            /* 电流表 (fact_06_3abiao, 144 B) */
        for (k = 0; k < 500; k++) {
            if (dianxian[k].mode == 0)
                break;
            if (dianxian[k].w8 == fact_06_3abiao[just_obj_no].w40
                || dianxian[k].w8 == fact_06_3abiao[just_obj_no].w64
                || dianxian[k].w8 == fact_06_3abiao[just_obj_no].w76
                || dianxian[k].w12 == fact_06_3abiao[just_obj_no].w40
                || dianxian[k].w12 == fact_06_3abiao[just_obj_no].w64
                || dianxian[k].w12 == fact_06_3abiao[just_obj_no].w76) {
                dianxian[k].mode = 0;
                deal_dianxian_data();
                k--;
            }
        }
        fact_06_3abiao[just_obj_no].w32 = 0;
        DELETE_VARIABLES_OF(fact_06_3abiao[just_obj_no].name);
        deal_fact_06_3abiao_data();
        break;
    case 1: case 2:
    case 4: case 5: case 6: case 7: case 8:
    case 13: case 14:
    case 21: case 22: case 23: case 24: case 25:
    case 52: case 53: case 54: case 55:
    case 61: case 62:
    case 82: case 83: case 84: case 85:
    case 91: case 92: case 93: case 94: case 95:
        for (k = 0; k < 500; k++) {
            if (dianxian[k].mode == 0)
                break;
            if (dianxian[k].w8 == fact_two_obj[just_obj_no].jd[0]
                || dianxian[k].w8 == fact_two_obj[just_obj_no].jd[1]
                || dianxian[k].w12 == fact_two_obj[just_obj_no].jd[0]
                || dianxian[k].w12 == fact_two_obj[just_obj_no].jd[1]) {
                dianxian[k].mode = 0;
                deal_dianxian_data();
                k--;
            }
        }
        fact_two_obj[just_obj_no].flag = 0;
        DELETE_VARIABLES_OF(fact_two_obj[just_obj_no].name);
        deal_fact_two_obj_data();
        break;
    case 71:                            /* fact_ddszkg, 104 B */
        for (k = 0; k < 500; k++) {
            if (dianxian[k].mode == 0)
                break;
            if (dianxian[k].w8 == fact_ddszkg[just_obj_no].w24
                || dianxian[k].w8 == fact_ddszkg[just_obj_no].w36
                || dianxian[k].w8 == fact_ddszkg[just_obj_no].w56
                || dianxian[k].w12 == fact_ddszkg[just_obj_no].w24
                || dianxian[k].w12 == fact_ddszkg[just_obj_no].w36
                || dianxian[k].w12 == fact_ddszkg[just_obj_no].w56) {
                dianxian[k].mode = 0;
                deal_dianxian_data();
                k--;
            }
        }
        fact_ddszkg[just_obj_no].w12 = 0;
        deal_fact_ddszkg_data();
        break;
    case 81:                            /* fact_dcjdq, 136 B */
        for (k = 0; k < 500; k++) {
            if (dianxian[k].mode == 0)
                break;
            if (dianxian[k].w8 == fact_dcjdq[just_obj_no].w40
                || dianxian[k].w8 == fact_dcjdq[just_obj_no].w52
                || dianxian[k].w8 == fact_dcjdq[just_obj_no].w68
                || dianxian[k].w8 == fact_dcjdq[just_obj_no].w80
                || dianxian[k].w12 == fact_dcjdq[just_obj_no].w40
                || dianxian[k].w12 == fact_dcjdq[just_obj_no].w52
                || dianxian[k].w12 == fact_dcjdq[just_obj_no].w68
                || dianxian[k].w12 == fact_dcjdq[just_obj_no].w80) {
                dianxian[k].mode = 0;
                deal_dianxian_data();
                k--;
            }
        }
        fact_dcjdq[just_obj_no].w12 = 0;
        deal_fact_dcjdq_data();
        break;
    case 1000:                          /* a note */
        zhu_shi_s[just_obj_no].flag = 0;
        deal_zhu_shi_s_data();
        break;
    case 2000:                          /* the black box */
        openHeiHeZi();
        break;
    case 4000:                          /* a picture */
        pic[just_obj_no].flag = 0;
        deal_pic_data();
        break;
    }
    switch (adjust_key) {
    case 92:
        m_ciLiXianNum--;
        break;
    case 93:
    case 94:
    case 95:
        m_faDianJiNum--;
        break;
    }
    adjust_key = 0;
    doing();
    emit adjustObject(adjust_key);
}

void VLECanvasView::procObjectAttribute()
{
    qDebug("[%s:%d]%s", "vlecanvasview.cpp", 1303, "procObjectAttribute");
    stop();
    vleCellSet* cs = 0;
    vleDianZu*  dz = 0;
    vleYiBiao*  yb = 0;
    vleOutWin*  ow = 0;
    int r = 0;
    switch (adjust_key) {
    case 1:     /* 普通电阻 */
        dz = new vleDianZu(DZ_PUTONG, parentWidget(), 0, 0);
        break;
    case 12:    /* 滑动变阻器 */
        dz = new vleDianZu(DZ_HUADONG, parentWidget(), 0, 0);
        break;
    case 13:    /* 电阻丝 */
        dz = new vleDianZu(DZ_SI, parentWidget(), 0, 0);
        break;
    case 14:    /* 变阻箱 */
        dz = new vleDianZu(DZ_XIANG, parentWidget(), 0, 0);
        break;
    case 2:
        cs = new vleCellSet(CELL_WUXIAN, parentWidget(), 0);
        break;
    case 21:
        cs = new vleCellSet(CELL_GAN_1V5, parentWidget(), 0);
        break;
    case 22:
        cs = new vleCellSet(CELL_XU, parentWidget(), 0);
        break;
    case 23:
        cs = new vleCellSet(CELL_GAN_GROUP, parentWidget(), 0);
        break;
    case 24:
        cs = new vleCellSet(CELL_XU_GROUP, parentWidget(), 0);
        break;
    case 25:
        cs = new vleCellSet(CELL_9V, parentWidget(), 0);
        break;
    case 4:
        yb = new vleYiBiao(YB_SHUZI_FUTEBIAO, parentWidget(), 0);
        break;
    case 5:
        yb = new vleYiBiao(YB_SHUZI_ANPEIBIAO, parentWidget(), 0);
        break;
    case 41:
        yb = new vleYiBiao(YB_FUTEBIAO, parentWidget(), 0);
        break;
    case 51:
        yb = new vleYiBiao(YB_ANPEIBIAO, parentWidget(), 0);
        break;
    case 52:
        yb = new vleYiBiao(YB_LINGMINDIANLIUJI, parentWidget(), 0);
        break;
    case 53:
        yb = new vleYiBiao(YB_SHUZI_OUMUBIAO, parentWidget(), 0);
        break;
    case 55:
        yb = new vleYiBiao(YB_WEIANBIAO, parentWidget(), 0);
        break;
    case 6:
        ow = new vleOutWin(OUT_DIANDENG, parentWidget(), 0);
        break;
    case 61:
        ow = new vleOutWin(OUT_XINHAODENG, parentWidget(), 0);
        break;
    case 62:
        ow = new vleOutWin(OUT_DIANLING, parentWidget(), 0);
        break;
    case 8: {
        vleBaoXianSi d(parentWidget(), 0);
        r = d.exec();
        break;
    }
    case 81: {
        vleJiDianQi d(parentWidget(), 0);
        r = d.exec();
        break;
    }
    case 91: {
        vleXianQuanCiTie d(parentWidget(), 0);
        r = d.exec();
        break;
    }
    case 92: {
        vleQieGeCiLiXian d(parentWidget(), 0);
        r = d.exec();
        break;
    }
    case 93: {
        vleFaDianJi d(JIAOLIU_FADIANJI, parentWidget(), 0);
        r = d.exec();
        break;
    }
    case 95: {
        vleFaDianJi d(ZHILIU_FADIANJI, parentWidget(), 0);
        r = d.exec();
        break;
    }
    case 1000: {
        vleNoteEdit d(parentWidget(), "");
        r = d.exec();
        break;
    }
    default:
        run();
        return;
    }
    if (cs) {
        r = cs->exec();
        delete cs;
    }
    if (dz) {
        r = dz->exec();
        delete dz;
    }
    if (yb) {
        r = yb->exec();
        delete yb;
    }
    if (ow) {
        r = ow->exec();
        delete ow;
    }
    if (r == 1) {
        m_bgFlag = 1;
        doing();
    }
    run();
}

extern QString DATA_PATH;   /* vlfile.cpp */
void VLECanvasView::procTiming()
{
    update_t();
    if ((dianxian_lian1 == 1 || m_pressed == 1)
        && moving_huapian == 0 && moving_citie == 0 && moving_yemian == 0)
        return;
    if (m_ciLiXianNum > 0)
        redraw();
    if (m_faDianJiNum > 0)
        need_redo = 1;
    update_v();
    for (int k = 0; k < 100; k++) {
        if (zhu_shi_s[k].flag == 0)
            break;
        if (zhu_shi_s[k].b52 != 0) {
            need_redo = 1;
            break;
        }
    }
    int i;
    if (need_redo == 1) {
        doing();
    } else {
        for (i = 0; i < 200; i++) {
            if (fact_two_obj[i].flag == 0)
                break;
            if (fabs(fact_two_obj[i].d304) > 1e7
                && (fact_two_obj[i].type == 2 || fact_two_obj[i].type == 21
                    || fact_two_obj[i].type == 22 || fact_two_obj[i].type == 23
                    || fact_two_obj[i].type == 24 || fact_two_obj[i].type == 25)) {
                QString msg("");
                switch (fact_two_obj[i].type) {
                case 2:
                    msg = tr("\xc4\xfa\xca\xb9\xb5\xe7\xd4\xb4\xb6\xcc\xc2\xb7\xc1\xcb\xa3\xa1");
                    break;      /* 您使电源短路了！ @0x5D1A60 */
                case 21:
                    msg = tr("\xc4\xfa\xca\xb9\xb8\xc9\xb5\xe7\xb3\xd8\xb6\xcc\xc2\xb7\xc1\xcb\xa3\xa1");
                    break;      /* 您使干电池短路了！ @0x5D1A74 */
                case 22:
                    msg = tr("\xc4\xfa\xca\xb9\xd0\xee\xb5\xe7\xb3\xd8\xb6\xcc\xc2\xb7\xc1\xcb\xa3\xa1");
                    break;      /* 您使蓄电池短路了！ @0x5D1A88 */
                case 23:
                    msg = tr("\xc4\xfa\xca\xb9\xb8\xc9\xb5\xe7\xb3\xd8\xd7\xe9\xb6\xcc\xc2\xb7\xc1\xcb\xa3\xa1");
                    break;      /* 您使干电池组短路了！ @0x5D1A9C */
                case 24:
                    msg = tr("\xc4\xfa\xca\xb9\xd0\xee\xb5\xe7\xb3\xd8\xd7\xe9\xb6\xcc\xc2\xb7\xc1\xcb\xa3\xa1");
                    break;      /* 您使蓄电池组短路了！ @0x5D1AB4 */
                case 25:
                    msg = tr("\xc4\xfa\xca\xb9" "9V" "\xb5\xe7\xb3\xd8\xb6\xcc\xc2\xb7\xc1\xcb\xa3\xa1");
                    break;      /* 您使9V电池短路了！ @0x5D1ACC */
                }
                if (msg != "" && need_redo != -1) {
                    need_redo = -1;
                    NK2MessageBox::warning(this, QString(""), msg,
                                           QString::null, QString::null,
                                           QString::null, 0, -1);
                }
            }
        }
    }
    for (i = 0; i < 200; i++) {
        if (fact_two_obj[i].flag == 0)
            break;
        if (fact_two_obj[i].type == 62 && fact_two_obj[i].d256 != 0.0
            && fact_two_obj[i].d256 - 0.001 <= fabs(fact_two_obj[i].d304)) {
            static QString bell = DATA_PATH + "bell.mp3";
            if (m_mp3.currentFile() != bell) {
                QCString s = QTextCodec::codecForName("GBK", 0)->fromUnicode(bell);
                m_mp3.play(s.data(), 0);
            }
            need_redo = 1;
            goto coils;
        }
    }
    m_mp3.stop();
coils:
    for (i = 0; i < 200; i++) {
        if (fact_two_obj[i].flag == 0)
            break;
        if (fact_two_obj[i].type == 91 && fabs(fact_two_obj[i].d240) > 1e-05) {
            fact_two_obj[i].d240 = 0.0;
            need_redo = 1;
        }
    }
}

void VLECanvasView::redraw()
{
    m_screen.fill(backgroundColor());
    m_draw.redraw(m_screen);
    repaint(0, 0, width(), height(), FALSE);
}

void VLECanvasView::doing()
{
    need_redo = 0;
    fact_to_obj();
    make_dlk_link();
    NK2_Write_hls();
    J = I;
    NK2_HLS_fun();
    write_answer();
    make_dlk_apart();
    redraw();
    while (!runcx(0)) {
        qDebug("runcx error");
        if (errortype == 100) {
            NK2MessageBox::warning(this, "",
                tr("\xc7\xeb\xcf\xc8\xb1\xa3\xb4\xe6,\xb5\xb1\xc7\xb0\xb5\xc4\xca\xb5\xd1\xe9\xa1\xa3"),
                                         /* 请先保存,当前的实验。 */
                QString::null, QString::null, QString::null, 0, -1);
            return;
        }
        m_timer->stop();
        if (VLEProgramWnd::error(errorbh, errorhs, this) == 0) {
            m_timer->start(50, FALSE);
            return;
        }
        m_timer->start(50, FALSE);
    }
}

void VLECanvasView::setKey(E_CREATE_KEY key)
{
    qDebug("ick: %d", (int)key);
    if (key == creat_key)
        return;
    if (creat_key == -1) {
        int jon = just_obj_no;
        dianxian_lian1 = 0;
        dianxian[jon].w816 = 0;
        creat_key = 0;
        m_original.resize(0, 0);
        auto_make_dotxy();
        redraw();
    }
    creat_key = key;
}

void VLECanvasView::loadOriginalImage()
{
    bmp_dianzu.load(bitmap_path + "putongdianzu1.bmp", 0);
    makeImageTransparent(bmp_dianzu, 0xffffff);
    bmp_hdbzq.load(bitmap_path + "huadongbianzuqi1.bmp", 0);
    makeImageTransparent(bmp_hdbzq, 0xffffff);
    bmp_hk.load(bitmap_path + "huakuai.bmp", 0);
    makeImageTransparent(bmp_hk, 0xffffff);
    bmp_dianzusi.load(bitmap_path + "dianzusi1.bmp", 0);
    makeImageTransparent(bmp_dianzusi, 0xffffff);
    bmp_bianzuxiang.load(bitmap_path + "bianzuxiang.bmp", 0);
    makeImageTransparent(bmp_bianzuxiang, 0xffffff);
    bmp_gandianchi.load(bitmap_path + "gandianchi1.bmp", 0);
    makeImageTransparent(bmp_gandianchi, 0xffffff);
    bmp_xudianchi.load(bitmap_path + "xudianchi.bmp", 0);
    makeImageTransparent(bmp_xudianchi, 0xffffff);
    bmp_gandianchizu.load(bitmap_path + "guandianchizu.bmp", 0);
    makeImageTransparent(bmp_gandianchizu, 0xffffff);
    bmp_xudianchizu.load(bitmap_path + "xudianchizu.bmp", 0);
    makeImageTransparent(bmp_xudianchizu, 0xffffff);
    bmp_9vdianchi.load(bitmap_path + "9Vdianchi.bmp", 0);
    makeImageTransparent(bmp_9vdianchi, 0xffffff);
    bmp_dianyuan.load(bitmap_path + "chaojidianyuan1.bmp", 0);
    makeImageTransparent(bmp_dianyuan, 0xffffff);
    bmp_3_15ya.load(bitmap_path + "3_15vdyb.bmp", 0);
    makeImageTransparent(bmp_3_15ya, 0xffffff);
    bmp_3_15ya2.load(bitmap_path + "3_15vdyb2.bmp", 0);
    makeImageTransparent(bmp_3_15ya2, 0xffffff);
    bmp_06_3liu.load(bitmap_path + "06_3adlb.bmp", 0);
    makeImageTransparent(bmp_06_3liu, 0xffffff);
    bmp_06_3liu2.load(bitmap_path + "06_3adlb2.bmp", 0);
    makeImageTransparent(bmp_06_3liu2, 0xffffff);
    bmp_dianliuji.load(bitmap_path + "lingmindianniuji1.bmp", 0);
    makeImageTransparent(bmp_dianliuji, 0xffffff);
    bmp_dianliuji2.load(bitmap_path + "lingmindianniuji2.bmp", 0);
    makeImageTransparent(bmp_dianliuji2, 0xffffff);
    bmp_dianyabiao.load(bitmap_path + "dianyabiao00.bmp", 0);
    makeImageTransparent(bmp_dianyabiao, 0xffffff);
    bmp_dianyabiao2.load(bitmap_path + "dianyabiao01.bmp", 0);
    makeImageTransparent(bmp_dianyabiao2, 0xffffff);
    bmp_dianliubiao.load(bitmap_path + "dianniubiao00.bmp", 0);
    makeImageTransparent(bmp_dianliubiao, 0xffffff);
    bmp_dianliubiao2.load(bitmap_path + "dianniubiao01.bmp", 0);
    makeImageTransparent(bmp_dianliubiao2, 0xffffff);
    bmp_oumubiao.load(bitmap_path + "oumubiao00.bmp", 0);
    makeImageTransparent(bmp_oumubiao, 0xffffff);
    bmp_wanyongbiao.load(bitmap_path + "wanyb.bmp", 0);
    makeImageTransparent(bmp_wanyongbiao, 0xffffff);
    bmp_haoanbiao.load(bitmap_path + "haoanbiao1.bmp", 0);
    makeImageTransparent(bmp_haoanbiao, 0xffffff);
    bmp_haoanbiao2.load(bitmap_path + "haoanbiao2.bmp", 0);
    makeImageTransparent(bmp_haoanbiao2, 0xffffff);
    bmp_ddkg0.load(bitmap_path + "kaiguan_1open.bmp", 0);
    makeImageTransparent(bmp_ddkg0, 0xffffff);
    bmp_ddkg1.load(bitmap_path + "kaiguan_1close.bmp", 0);
    makeImageTransparent(bmp_ddkg1, 0xffffff);
    bmp_shdkg0.load(bitmap_path + "ddszkg_k.bmp", 0);
    makeImageTransparent(bmp_shdkg0, 0xffffff);
    bmp_shdkg1.load(bitmap_path + "ddszkg_z.bmp", 0);
    makeImageTransparent(bmp_shdkg1, 0xffffff);
    bmp_shdkg2.load(bitmap_path + "ddszkg_y.bmp", 0);
    makeImageTransparent(bmp_shdkg2, 0xffffff);
    bmp_xinhaodeng.load(bitmap_path + "xinhaodeng1.bmp", 0);
    makeImageTransparent(bmp_xinhaodeng, 0xffffff);
    bmp_xinhaodeng_cheng.load(bitmap_path + "xinhaodeng_orange.bmp", 0);
    makeImageTransparent(bmp_xinhaodeng_cheng, 0xffffff);
    bmp_xinhaodeng_hong.load(bitmap_path + "xinhaodeng_red.bmp", 0);
    makeImageTransparent(bmp_xinhaodeng_hong, 0xffffff);
    bmp_xinhaodeng_huang.load(bitmap_path + "xinhaodeng_yellow.bmp", 0);
    makeImageTransparent(bmp_xinhaodeng_huang, 0xffffff);
    bmp_xinhaodeng_lan.load(bitmap_path + "xinhaodeng_blue.bmp", 0);
    makeImageTransparent(bmp_xinhaodeng_lan, 0xffffff);
    bmp_xinhaodeng_lv.load(bitmap_path + "xinhaodeng_green.bmp", 0);
    makeImageTransparent(bmp_xinhaodeng_lv, 0xffffff);
    bmp_xinhaodeng_qing.load(bitmap_path + "xinhaodeng_cyan .bmp", 0);
    makeImageTransparent(bmp_xinhaodeng_qing, 0xffffff);
    bmp_xinhaodeng_zi.load(bitmap_path + "xinhaodeng_purple.bmp", 0);
    makeImageTransparent(bmp_xinhaodeng_zi, 0xffffff);
    bmp_dianling.load(bitmap_path + "dl_bz.bmp", 0);
    makeImageTransparent(bmp_dianling, 0xffffff);
    bmp_dianling1.load(bitmap_path + "dl_bz1.bmp", 0);
    makeImageTransparent(bmp_dianling1, 0xffffff);
    bmp_baoxiansi0.load(bitmap_path + "fuze1.bmp", 0);
    makeImageTransparent(bmp_baoxiansi0, 0xffffff);
    bmp_baoxiansi1.load(bitmap_path + "fuze2.bmp", 0);
    makeImageTransparent(bmp_baoxiansi1, 0xffffff);
    bmp_erjiguan.load(bitmap_path + "erjiguan1.bmp", 0);
    makeImageTransparent(bmp_erjiguan, 0xffffff);
    bmp_dcjdq0.load(bitmap_path + "jdq_k.bmp", 0);
    makeImageTransparent(bmp_dcjdq0, 0xffffff);
    bmp_dcjdq1.load(bitmap_path + "jdq_h.bmp", 0);
    makeImageTransparent(bmp_dcjdq1, 0xffffff);
    bmp_yinchuxian.load(bitmap_path + "yincx.bmp", 0);
    makeImageTransparent(bmp_yinchuxian, 0xffffff);
    bmp_shuiweiji.load(bitmap_path + "shuiweiji.bmp", 0);
    makeImageTransparent(bmp_shuiweiji, 0xffffff);
    bmp_swjyemian.load(bitmap_path + "shuiweiji_yimian.bmp", 0);
    makeImageTransparent(bmp_swjyemian, 0xffffff);
    bmp_wenduji.load(bitmap_path + "wenduji.bmp", 0);
    makeImageTransparent(bmp_wenduji, 0xffffff);
    bmp_xianquan0.load(bitmap_path + "xianquan0.bmp", 0);
    makeImageTransparent(bmp_xianquan0, 0xffffff);
    bmp_xianquan1.load(bitmap_path + "xianquan1.bmp", 0);
    makeImageTransparent(bmp_xianquan1, 0xffffff);
    bmp_citie0.load(bitmap_path + "citie0.bmp", 0);
    makeImageTransparent(bmp_citie0, 0xffffff);
    bmp_citie1.load(bitmap_path + "citie1.bmp", 0);
    makeImageTransparent(bmp_citie1, 0xffffff);
    bmp_qiege0.load(bitmap_path + "qiege0.bmp", 0);
    makeImageTransparent(bmp_qiege0, 0xffffff);
    bmp_qiege1.load(bitmap_path + "qiege1.bmp", 0);
    makeImageTransparent(bmp_qiege1, 0xffffff);
    bmp_jinshugan.load(bitmap_path + "jinshugan.bmp", 0);
    makeImageTransparent(bmp_jinshugan, 0xffffff);
    bmp_djctn.load(bitmap_path + "djct_n.bmp", 0);
    makeImageTransparent(bmp_djctn, 0xffffff);
    bmp_djcts.load(bitmap_path + "djct_s.bmp", 0);
    makeImageTransparent(bmp_djcts, 0xffffff);
    QString name;
    for (int i = 0; i < 11; i++) {
        name = bitmap_path + "deng" + QString::number(i + 1) + ".bmp";
        bmp_deng[i].load(name, 0);
        makeImageTransparent(bmp_deng[i], 0xffffff);
    }
}

void VLECanvasView::toCreateObject()
{
    stop();
    adjust_key = creat_key;
    just_obj_no = -1;
    if (!createObject()) {
        adjust_key = 0;
        run();
        return;
    }
    doing();
    update_v();
    m_bgFlag = 1;
    auto_make_dotxy();
    redraw();
    run();
}

void VLECanvasView::repairObject()
{
    /* 312-B records (0x138); ours used a 1248-B stride and cleared the
     * wrong record (2026-12-18). A switch with two identical cases: the
     * vendor keeps two separate tails (2026-12-19, identical). */
    switch (adjust_key) {
    case 6:
        m_bgFlag = 1;               /* +212 */
        fact_two_obj[just_obj_no].w16 = 0;  /* +16 */
        doing();
        break;
    case 8:
        m_bgFlag = 1;
        fact_two_obj[just_obj_no].w16 = 0;
        doing();
        break;
    }
}

void VLECanvasView::do_found_lian2()
{
    dianxian[just_obj_no].w824 = ++jie_dot_no;
    dianxian[just_obj_no].mode = 1;
    dianxian[just_obj_no].w4 = 0xff9696fa;
    dianxian_lian1 = 0;
    m_original.resize(0, 0);
}

void VLECanvasView::turnObject()
{
    /* A switch (the vendor's jump table over keys 0..83); just_obj_no
     * is re-read before every call (2026-12-19). */
    switch (adjust_key) {
    case 22: case 24:
        /* the state swap 1 <-> 3 and the turn triple */
        auto_make_dotxy();
        switch (fact_two_obj[just_obj_no].flag) {
        case 1:
            fact_two_obj[just_obj_no].flag = 3;
            break;
        case 3:
            fact_two_obj[just_obj_no].flag = 1;
            break;
        }
        makeFactImageTurn_90(just_obj_no);
        makeFactImageTurn_180(just_obj_no);
        makeFactImageTurn_90(just_obj_no);
        break;
    case 1: case 2: case 6: case 7: case 8: case 13: case 14:
    case 21: case 23: case 25: case 61: case 62: case 82: case 83:
        /* the state cycle 1 -> 3 -> 5 -> 7 -> 1 and the turn pair */
        auto_make_dotxy();
        if (fact_two_obj[just_obj_no].flag == 1)
            fact_two_obj[just_obj_no].flag = 3;
        else if (fact_two_obj[just_obj_no].flag == 3)
            fact_two_obj[just_obj_no].flag = 5;
        else if (fact_two_obj[just_obj_no].flag == 5)
            fact_two_obj[just_obj_no].flag = 7;
        else if (fact_two_obj[just_obj_no].flag == 7)
            fact_two_obj[just_obj_no].flag = 1;
        makeFactImageTurn_90(just_obj_no);
        makeFactImageTurn_180(just_obj_no);
        break;
    default:
        return;     /* every other key: no redraw, no flag */
    }
    redraw();
    m_bgFlag = 1;                        /* this+212 */
}

/* heihezi[] record access as rows of 7 words (+0 flag, +4..+16 the
 * rectangle, +20 colour, +24 the password QString). */

/* @0x5253E0. A box without a password is removed at once; otherwise
 * vleInputPassword asks for it and removes the box on a match. */
void VLECanvasView::openHeiHeZi()
{
    if (heihezi[just_obj_no].s24 == "") {
        heihezi[just_obj_no].w0 = 0;
        deal_heihezi_data();
    } else {
        vleInputPassword dlg(this, 0);
        dlg.exec();
    }
}

/* @0x531580. Claims the first free heihezi slot for the rectangle from
 * (heihezi_x1, heihezi_y1) to the current point (+584/+588). Boxes
 * narrower or lower than 5 px are refused with a warning. Otherwise
 * vleHeiHeZi (parented to our parent widget) sets the colour and
 * password; cancelling it frees the slot again. */
void VLECanvasView::toCreateHeiHeZi()
{
    if (m_x == heihezi_x1)
        return;
    if (m_y == heihezi_y1)
        return;
    int i;
    for (i = 0; i < 100; i++)
        if (heihezi[i].w0 == 0)
            break;
    if (i != 100) {
        heihezi[i].w0 = 1;
        if (heihezi_x1 < m_x)     /* if/else (fits the vendor's */
            heihezi[i].w4 = heihezi_x1;           /* blocks better than ?:) */
        else
            heihezi[i].w4 = m_x;
        if (heihezi_y1 < m_y)
            heihezi[i].w8 = heihezi_y1;
        else
            heihezi[i].w8 = m_y;
        heihezi[i].w12 = (int)fabs((double)(m_x - heihezi_x1));
        heihezi[i].w16 = (int)fabs((double)(m_y - heihezi_y1));
        if (heihezi[i].w12 < 5 || heihezi[i].w16 < 5) {
            NK2MessageBox::warning(this, QString(""),
                tr("\xc4\xfa\xb4\xb4\xbd\xa8\xb5\xc4\xba\xda\xba\xd0\xd7\xd3\xcc\xab\xd0\xa1,\xb4\xb4\xbd\xa8\xce\xde\xd0\xa7"),
                                          /* 您创建的黑盒子太小,创建无效 */
                QString::null, QString::null, QString::null, 0, -1);
            just_obj_no = -1;
            heihezi[i].w0 = 0;
            make_heihezi = 0;
            creat_key = 0;
            return;
        }
        just_obj_no = i;
        vleHeiHeZi dlg(parentWidget(), 0);
        if (dlg.exec() == 0) {
            just_obj_no = -1;
            heihezi[i].w0 = 0;
        }
    }
    make_heihezi = 0;
    creat_key = 0;
}

/* A double at byte offset o of an int-array record. */
#define UV_D(r, o) (*(double*)((char*)(r) + (o)))

void VLECanvasView::update_v()
{
    /* @0x542114 (12604 B). Copies the solved circuit values into the
     * program variables bound to them. A variable's s40 is
     * "<object name> <property>"; for every placed object whose name
     * matches, its value becomes QString::number(x) ('g', 6) of:
     *
     * - two-terminal objects (fact_two_obj, 200 x 312 B, live when
     *   r[2] != 0), by type r[1] (a jump table over 0..62): voltage
     *   from the end potentials at +288/+296, current +304, and power
     *   (any other property) as their product. Types 1/6/13/14/61/62
     *   use |V|*|I|; 52/55 negate the current. Type 4 always gives
     *   +296 - +288 and type 5 always -(+304), whatever the property.
     * - the two meters (fact_3_15vbiao/fact_06_3abiao, 200 x 144 B,
     *   live when r[8] != 0): when |+104 - +112| < 1e-10 the voltage is
     *   +96 - +88 and the resistance +16 alone, else +112 - +88 over
     *   +16 + +24; current = V/R, power = V*V/R.
     * - rheostats (fact_hdbzq, 50 x 224 B, live when r[3] != 0): 左/右
     *   电压/电流/电阻 from +160/+192, +184/+216 and the resistances
     *   +64/+72; a current through a resistance < 1e-10 is "0". Any
     *   other property is the power; "0" when both resistances are
     *   < 1e-10, (V1 + V2)^2 / (R1 + R2) when one is, and
     *   |V1|^2/R1 + |V2|^2/R2 otherwise.
     *
     * Checked against the disassembly only; nothing runs it. */
    update_t();
    QString s;
    for (int j = 0; j < 200; j++) {
        if (fact_two_obj[j].flag == 0)
            break;   /* a terminated scan: beqz 0x5421B0 → 0x542490 (corrected 2026-12-20, was continue) */
        for (int i = 0; i < myallbl.num; i++) {
            s = myallbl.b[i].s40;
            int k = s.find(" ");
            if (k == -1)
                continue;
            QString name = s.left(k);
            QString prop = s.right(s.length() - k - 1);
            if (name == fact_two_obj[j].name) {
                switch (fact_two_obj[j].type) {
                case 1: case 13: case 14: case 61: case 62:
                    if (prop == tr("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(fact_two_obj[j].d288 - fact_two_obj[j].d296);
                    else if (prop == tr("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number(fact_two_obj[j].d304);
                    else
                        myallbl.b[i].value = QString::number(fabs(fact_two_obj[j].d288 - fact_two_obj[j].d296) * fabs(fact_two_obj[j].d304));
                    break;
                case 6:
                    if (prop == tr("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(fact_two_obj[j].d288 - fact_two_obj[j].d296);
                    else if (prop == tr("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number(fact_two_obj[j].d304);
                    else
                        myallbl.b[i].value = QString::number(fabs(fact_two_obj[j].d288 - fact_two_obj[j].d296) * fabs(fact_two_obj[j].d304));
                    break;
                case 2: case 21: case 22: case 23: case 24: case 25: case 53:
                    if (prop == tr("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(fact_two_obj[j].d296 - fact_two_obj[j].d288);
                    else if (prop == tr("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number(fact_two_obj[j].d304);
                    else
                        myallbl.b[i].value = QString::number((fact_two_obj[j].d296 - fact_two_obj[j].d288) * fact_two_obj[j].d304);
                    break;
                case 52: case 55:
                    if (prop == tr("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(fact_two_obj[j].d296 - fact_two_obj[j].d288);
                    else if (prop == tr("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number(-fact_two_obj[j].d304);
                    else
                        myallbl.b[i].value = QString::number(-(fact_two_obj[j].d296 - fact_two_obj[j].d288) * fact_two_obj[j].d304);
                    break;
                case 5:
                    myallbl.b[i].value = QString::number(-fact_two_obj[j].d304);
                    break;
                case 4:
                    myallbl.b[i].value = QString::number(fact_two_obj[j].d296 - fact_two_obj[j].d288);
                    break;
                }
            }
        }
    }
    for (int j = 0; j < 200; j++) {
        if (fact_3_15vbiao[j].w32 == 0)
            break;   /* a terminated scan: beqz 0x5424A4 → 0x5427FC (corrected 2026-12-20, was continue) */
        for (int i = 0; i < myallbl.num; i++) {
            s = myallbl.b[i].s40;
            int k = s.find(" ");
            if (k == -1)
                continue;
            QString name = s.left(k);
            QString prop = s.right(s.length() - k - 1);
            if (name == fact_3_15vbiao[j].name) {
                if (fabs(fact_3_15vbiao[j].d104 - fact_3_15vbiao[j].d112) < 1e-10) {
                    if (prop == tr("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(fact_3_15vbiao[j].d96 - fact_3_15vbiao[j].d88);
                    else if (prop == tr("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number((fact_3_15vbiao[j].d96 - fact_3_15vbiao[j].d88) / fact_3_15vbiao[j].d16);
                    else
                        myallbl.b[i].value = QString::number((fact_3_15vbiao[j].d96 - fact_3_15vbiao[j].d88) * (fact_3_15vbiao[j].d96 - fact_3_15vbiao[j].d88) / fact_3_15vbiao[j].d16);
                } else {
                    if (prop == tr("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(fact_3_15vbiao[j].d112 - fact_3_15vbiao[j].d88);
                    else if (prop == tr("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number((fact_3_15vbiao[j].d112 - fact_3_15vbiao[j].d88) / (fact_3_15vbiao[j].d16 + fact_3_15vbiao[j].d24));
                    else
                        myallbl.b[i].value = QString::number((fact_3_15vbiao[j].d112 - fact_3_15vbiao[j].d88) * (fact_3_15vbiao[j].d112 - fact_3_15vbiao[j].d88) / (fact_3_15vbiao[j].d16 + fact_3_15vbiao[j].d24));
                }
            }
        }
    }
    for (int j = 0; j < 200; j++) {
        if (fact_06_3abiao[j].w32 == 0)
            break;   /* a terminated scan: beqz 0x542810 → 0x542B68 (corrected 2026-12-20, was continue) */
        for (int i = 0; i < myallbl.num; i++) {
            s = myallbl.b[i].s40;
            int k = s.find(" ");
            if (k == -1)
                continue;
            QString name = s.left(k);
            QString prop = s.right(s.length() - k - 1);
            if (name == fact_06_3abiao[j].name) {
                if (fabs(fact_06_3abiao[j].d104 - fact_06_3abiao[j].d112) < 1e-10) {
                    if (prop == tr("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(fact_06_3abiao[j].d96 - fact_06_3abiao[j].d88);
                    else if (prop == tr("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number((fact_06_3abiao[j].d96 - fact_06_3abiao[j].d88) / fact_06_3abiao[j].d16);
                    else
                        myallbl.b[i].value = QString::number((fact_06_3abiao[j].d96 - fact_06_3abiao[j].d88) * (fact_06_3abiao[j].d96 - fact_06_3abiao[j].d88) / fact_06_3abiao[j].d16);
                } else {
                    if (prop == tr("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(fact_06_3abiao[j].d112 - fact_06_3abiao[j].d88);
                    else if (prop == tr("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number((fact_06_3abiao[j].d112 - fact_06_3abiao[j].d88) / (fact_06_3abiao[j].d16 + fact_06_3abiao[j].d24));
                    else
                        myallbl.b[i].value = QString::number((fact_06_3abiao[j].d112 - fact_06_3abiao[j].d88) * (fact_06_3abiao[j].d112 - fact_06_3abiao[j].d88) / (fact_06_3abiao[j].d16 + fact_06_3abiao[j].d24));
                }
            }
        }
    }
    for (int j = 0; j < 50; j++) {
        if (fact_hdbzq[j].w12 == 0)
            break;   /* a terminated scan: beqz 0x542B7C → 0x544BC8 (corrected 2026-12-20, was continue) */
        for (int i = 0; i < myallbl.num; i++) {
            s = myallbl.b[i].s40;
            int k = s.find(" ");
            if (k == -1)
                continue;
            QString name = s.left(k);
            QString prop = s.right(s.length() - k - 1);
            if (name == fact_hdbzq[j].name) {
                if (prop == tr("\xd7\xf3\xb5\xe7\xd1\xb9"))
                    myallbl.b[i].value = QString::number(fact_hdbzq[j].d192 - fact_hdbzq[j].d160);
                else if (prop == tr("\xd7\xf3\xb5\xe7\xc1\xf7")) {
                    if (fact_hdbzq[j].d64 < 1e-10)
                        myallbl.b[i].value = "0";
                    else
                        myallbl.b[i].value = QString::number((fact_hdbzq[j].d192 - fact_hdbzq[j].d160) / fact_hdbzq[j].d64);
                } else if (prop == tr("\xd7\xf3\xb5\xe7\xd7\xe8"))
                    myallbl.b[i].value = QString::number(fact_hdbzq[j].d64);
                else if (prop == tr("\xd3\xd2\xb5\xe7\xd1\xb9"))
                    myallbl.b[i].value = QString::number(fact_hdbzq[j].d216 - fact_hdbzq[j].d184);
                else if (prop == tr("\xd3\xd2\xb5\xe7\xc1\xf7")) {
                    if (fact_hdbzq[j].d72 < 1e-10)
                        myallbl.b[i].value = "0";
                    else
                        myallbl.b[i].value = QString::number((fact_hdbzq[j].d216 - fact_hdbzq[j].d184) / fact_hdbzq[j].d72);
                } else if (prop == tr("\xd3\xd2\xb5\xe7\xd7\xe8"))
                    myallbl.b[i].value = QString::number(fact_hdbzq[j].d72);
                else if (fact_hdbzq[j].d64 < 1e-10 && fact_hdbzq[j].d72 < 1e-10)
                    myallbl.b[i].value = "0";
                else if (fact_hdbzq[j].d64 < 1e-10 || fact_hdbzq[j].d72 < 1e-10)
                    myallbl.b[i].value = QString::number(
                        (fact_hdbzq[j].d192 - fact_hdbzq[j].d160 + fact_hdbzq[j].d216 - fact_hdbzq[j].d184)
                        * (fact_hdbzq[j].d192 - fact_hdbzq[j].d160 + fact_hdbzq[j].d216 - fact_hdbzq[j].d184)
                        / (fact_hdbzq[j].d64 + fact_hdbzq[j].d72));
                else {
                    double a = fabs(fact_hdbzq[j].d192 - fact_hdbzq[j].d160);
                    double b = fabs(fact_hdbzq[j].d216 - fact_hdbzq[j].d184);
                    myallbl.b[i].value = QString::number(a * a / fact_hdbzq[j].d64 + b * b / fact_hdbzq[j].d72);
                }
            }
        }
    }
}

#undef UV_D

/* NOAH_RIGHT_CLICK (builds with a mouse, e.g. host-native ones): a right
 * click opens the long-press menu at once (procLongPress) instead of
 * starting its 300 ms timer; the press logic before it (the object under
 * the pointer) is the same for every button. */
void VLECanvasView::mousePressEvent(QMouseEvent* e)
{
    QWidget::mousePressEvent(e);
    if (!e)
        return;
    int x = e->x();
    m_x = x;     /* +584 raw584 */
    int y = e->y();
    m_y = y;     /* +588 raw588 */
    moving_huapian = 0;
    moving_citie = 0;
    moving_yemian = 0;
    moving = 0;
    adjust_dianxian_key = 0;
    adjust_dianxian_no = 0;
    m_pressed = 1;          /* +600 the BYTE */
    adjust_key = 0;
    int hh = findHeiHeZi(x, y);
    if (hh >= 0) {
        if (creat_key == 0) {
            adjust_key = 2000;
            just_obj_no = hh;
            m_pressX = m_x;   /* +592 */
            m_pressY = m_y;   /* +596 */
#ifdef NOAH_RIGHT_CLICK
            if (e->button() == RightButton) {    /* the long press at once */
                procLongPress();
                return;
            }
#endif
            m_pressTimer->start(300, true);
        }
        return;
    }
    if (!(creat_key == -1 || creat_key == 0)) {
        /* the vendor's (unsigned)(creat_key + 1) < 2: -1 takes the
         * findObject path too (2026-12-18; ours returned for -1) */
        if (creat_key == 2000)
            toCreateObject();              /* the tail call */
        return;
    }
    if (findObject(m_x,
                   m_y) == 0)
        return;                            /* the miss */
    if (dianxian_lian1 != 1) {
        if (adjust_key == -1)
            auto_make_dotxy();
        redraw();
    }
    if (moving_huapian || moving_yemian || moving_citie)
        return;
    if (adjust_key == 0 && dianxian_lian1 != 1)
        return;
    m_pressX = m_x;  /* +592 */
    m_pressY = m_y;  /* +596 */
#ifdef NOAH_RIGHT_CLICK
    if (e->button() == RightButton) {    /* the long press at once */
        procLongPress();
        return;
    }
#endif
    m_pressTimer->start(300, true);
}

void VLECanvasView::mouseReleaseEvent(QMouseEvent* e)
{
    QWidget::mouseReleaseEvent(e);
    if (!e)
        return;
    m_pressTimer->stop();
    m_x = e->x();     /* +584 raw584 */
    m_y = e->y();     /* +588 raw588 */
    int ck = creat_key;
    moving_huapian = 0;
    moving_citie = 0;
    moving_yemian = 0;
    if (ck != -1 && ck != 0 && ck != 2000)
        toCreateObject();
    else if (ck == 2000 && make_heihezi == 1)
        toCreateHeiHeZi();
    else if (adjust_key != 0 && m_pressed == 1 &&
             moving == m_pressed)
        haveAdjustedObject();
    m_pressed = 0;               /* +600 = 0 */
    adjustObject(adjust_key);
    if (dianxian_lian1 == 0)
        redraw();
    if (adjust_key == 54) {
        if (m_x > fact_two_obj[just_obj_no].x - 26 && m_x < fact_two_obj[just_obj_no].x + 14 && m_y > fact_two_obj[just_obj_no].y + 18 && m_y < fact_two_obj[just_obj_no].y + 58) {   /* +24 */
            moving = 0;
            fact_two_obj[just_obj_no].d256 -= 1.0;
            if (fact_two_obj[just_obj_no].d256 < -0.5)
                fact_two_obj[just_obj_no].d256 = 7.0;
            doing();                            /* the tail */
        }
    }
}

void VLECanvasView::mouseMoveEvent(QMouseEvent* e)
{
    QWidget::mouseMoveEvent(e);
    if (!e)
        return;
    int x = e->x();
    m_x = x;                   /* +584 raw584 */
    int y = e->y();
    m_y = y;                   /* +588 raw588 */
    if (m_pressTimer->isActive() &&
        fabs((double)(m_pressX - x)) <= 2.0 &&   /* +592 */
        fabs((double)(m_pressY - y)) <= 2.0)     /* +596 */
        return;                            /* within the threshold */
    m_pressTimer->stop();
    for (int i = 0; i < 10; i++) {
        if (fun_graph[i].inUse == 0)      /* +68 inUse */
            break;
        if (i == m_curGraph && m_dragGraph != 0) {   /* +604, byte601 */
            int dx = m_x - old_x;
            int dy = m_y - old_y;
            old_x = m_x;
            old_y = m_y;
            fun_graph[i].originX += (float)dx;
            fun_graph[i].originY += (float)dy;
            make_fun_graph_bitmap(i);
            m_draw.redrawFunGraph(m_screen);
            QRect r = rect();
            repaint(0, 0, r.width(), r.height(), FALSE);
            return;
        }
    }
    if (make_heihezi == 1 && m_pressed == 1) {
        /* a. THE HHZ RECTANGLE PREVIEW: */
        m_back = m_screen;
        VLPainter painter(&m_screen);
        {
            QPen pen(Qt::black, 1, Qt::DashLine);
            painter.setPen(pen);
        }                                   /* ~pen */
        painter.setBrush(Qt::NoBrush);
        old_x = m_x;
        old_y = m_y;
        painter.Rectangle(heihezi_x1, heihezi_y1,
                          m_x,
                          m_y);
        painter.end();
        QRect r = rect();
        repaint(0, 0, r.width(), r.height(), FALSE);
        return;                             /* ~painter at scope exit */
    }
    if (moving_huapian == 1) {
        m_bgFlag = 1;
        moveHuaPian();
        return;
    }
    if (moving_yemian == 1) {
        int type = fact_two_obj[adjust_yemian].type;                      /* +4 */
        if (type == 84) {
            m_bgFlag = 1;
            moveShuiWeiJiYeMian();
            return;
        }
        if (type == 85) {
            m_bgFlag = 1;
            moveWenDuJiYeMian();
            return;
        }
        /* else falls to d */
    }
    if (moving_citie == 1) {
        m_bgFlag = 1;
        moveCiTie();
        return;
    }
    if (dianxian_lian1 == 1) {
        /* e. THE WIRE PREVIEW: */
        m_back = m_screen;
        VLPainter painter(&m_screen);
        QColor c(150, 150, 250);
        {
            QPen pen(c, 2, Qt::SolidLine);
            painter.setPen(pen);
        }                                   /* ~pen */
        painter.drawLine(dot_x, dot_y,
                         m_x,
                         m_y);
        old_x = m_x;
        old_y = m_y;
        painter.end();
        m_original = m_screen;
        QRect r = rect();
        repaint(0, 0, r.width(), r.height(), FALSE);
        m_bgFlag = 1;
        return;                             /* ~painter at scope exit */
    }
    if (m_pressed == 1 && moving == m_pressed) {
        m_bgFlag = moving;
        moveOther();
    }
}

int VLECanvasView::findHeiHeZi(int x, int y)
{
    for (int i = 0; i < 100; i++) {
        if (heihezi[i].w0 == 0)         /* the first free entry ends the scan */
            return -1;
        if (heihezi[i].w4 < x && x < heihezi[i].w4 + heihezi[i].w12 &&
            heihezi[i].w8 < y && y < heihezi[i].w8 + heihezi[i].w16)
            return i;
    }
    return -1;
}

#define GBK_MAXNODE_MSG \
    "\xd2\xd1\xb3\xac\xb9\xfd\xd7\xee\xb4\xf3\xbd\xda\xb5\xe3\xca\xfd" \
    "\xa3\xac\xb5\xe7\xcf\xdf\xb4\xb4\xbd\xa8\xce\xde\xd0\xa7" \
    /* 已超过最大节点数，电线创建无效 @0x5D1138 */

int VLECanvasView::findObject(int x, int y)
{
#ifdef NOAH_HOST_PORT
    /* Not while a wire is drawn: just_obj_no is its index then, and a hit here
     * would make the next terminal finish an older wire in its place. */
    if (dianxian_lian1 != 1) {
#endif
    /* --- SECTION 1: the hdbzq scan (the show_sign branch) --- */
    {
        int cnt;
        for (cnt = 0; cnt < 50; cnt++) {
            if (fact_hdbzq[cnt].w12 == 0)
                break;
            if (show_sign == 0) {
                int a0 = (int)(float)(fact_hdbzq[cnt].d40 * 93.0);
                /* 2 px wider on each side than for show_sign 1 */
                if (fact_hdbzq[cnt].w4 + (a0 - 53) / 2 - 2 < x
                    && x < fact_hdbzq[cnt].w4 + (a0 - 39) / 2 + 2
                    && fact_hdbzq[cnt].w8 - 17 < y && y < fact_hdbzq[cnt].w8 - 2) {
                    moving_huapian = 1;
                    adjust_key = 12;
                    adjust_huapian = cnt;
                    just_obj_no = cnt;
                    return 1;
                }
            } else if (show_sign == 1) {
                int a0 = (int)(float)(fact_hdbzq[cnt].d40 * 60.0);
                if (fact_hdbzq[cnt].w4 + (a0 - 37) / 2 < x
                    && x < fact_hdbzq[cnt].w4 + (a0 - 25) / 2
                    && fact_hdbzq[cnt].w8 - 11 < y && y < fact_hdbzq[cnt].w8 + 2) {
                    moving_huapian = 1;
                    adjust_key = 12;
                    adjust_huapian = cnt;
                    just_obj_no = cnt;
                    return 1;
                }
            }
        }
    }
    /* --- SECTION 2: the type-84 scan --- */
    {
        int cnt;
        for (cnt = 0; cnt < 200; cnt++) {
            if (fact_two_obj[cnt].flag == 0)                    /* +8, the flag */
                break;
            if (fact_two_obj[cnt].type == 84 && fact_two_obj[cnt].x - 25 < x && x < fact_two_obj[cnt].x + 25) {
                double val = (double)fact_two_obj[cnt].y + fact_two_obj[cnt].d264;
                if (val - 2.0 < (double)y && (double)y < val + 2.0) {
                    moving_yemian = 1;
                    adjust_key = 84;
                    adjust_yemian = cnt;
                    just_obj_no = cnt;
                    return 1;
                }
            }
        }
    }
    {
        int cnt;
        for (cnt = 0; cnt < 200; cnt++) {
            if (fact_two_obj[cnt].flag == 0)
                break;
            if (fact_two_obj[cnt].type == 85 && fact_two_obj[cnt].x - 11 < x && x < fact_two_obj[cnt].x - 2) {   /* the quirk box */
                double val = (double)fact_two_obj[cnt].y + fact_two_obj[cnt].d264;
                if (val - 4.0 < (double)y && (double)y < val + 4.0) {
                    moving_yemian = 1;
                    adjust_key = 85;
                    adjust_yemian = cnt;
                    just_obj_no = cnt;
                    return 1;
                }
            }
        }
    }
    {
        int cnt;
        for (cnt = 0; cnt < 200; cnt++) {
            if (fact_two_obj[cnt].flag == 0)
                break;
            if (fact_two_obj[cnt].type == 91 && fact_two_obj[cnt].x - 16 < x && x < fact_two_obj[cnt].x + 4 &&
                (double)fact_two_obj[cnt].y - fact_two_obj[cnt].d256 < (double)y &&
                y < fact_two_obj[cnt].y - 22) {
                moving_citie = 1;
                adjust_citie_y = y;
                adjust_key = 91;
                adjust_citie = cnt;
                just_obj_no = cnt;
                return 1;
            }
        }
    }
#ifdef NOAH_HOST_PORT
    }
#endif
    if (creat_key != -1)
        return find_obj_to_move(x, y);
    int ret = do_creat_dianxian(x, y);
    if (ret == 1)
        return 1;
    if (ret == 2) {
        need_redo = 1;
        creat_key = 0;
        return 1;
    }
    if (ret == -1) {
        /* THE WIRE-CLEANUP: */
        creat_key = 0;
        int j = just_obj_no;
        dianxian_lian1 = 0;
        dianxian[j].w816 = 0;
        auto_make_dotxy();                      /* (the a0 setup DEAD) */
        m_original.resize(0, 0);
        redraw();
        NK2MessageBox::message("", tr(GBK_MAXNODE_MSG),
                               QString::null, 0, 0);   /* QString("") + the null ref */
    }
    return find_obj_to_move(x, y);
}


/* The distance between (ax, ay) and (bx, by). */
#define FOTM_DIST(ax, ay, bx, by) \
    sqrt((double)((ax) - (bx)) * (double)((ax) - (bx)) \
         + (double)((ay) - (by)) * (double)((ay) - (by)))

int VLECanvasView::find_obj_to_move(int x, int y)
{
    double d1, d2, d3;
    int x1, y1, x2, y2;
    int i, j;

    for (i = 0; i < 500; i++) {
        if (dianxian[i].mode == 0)
            break;
        if (dianxian[i].mode == 1 || dianxian[i].mode == 4) {
            for (j = 0; j < dianxian[i].w816; j++) {
                if (x > dianxian[i].pt[j][0] - 9 && x < dianxian[i].pt[j][0] + 9
                    && y > dianxian[i].pt[j][1] - 9 && y < dianxian[i].pt[j][1] + 9) {
                    adjust_dianxian_key = 1;
                    adjust_dianxian_no = i;
                    moving = 1;
                    adjust_key = -1;
                    just_obj_no = j;
                    return 1;
                }
            }
        }
    }

    for (i = 0; i < 500; i++) {
        if (dianxian[i].mode == 0)
            break;
        if (dianxian[i].mode == 1 || dianxian[i].mode == 4) {
            if (dianxian[i].w816 == 0) {
                find_dianxian_xy(i, 1);
                x1 = dianxian_x;
                y1 = dianxian_y;
                find_dianxian_xy(i, 2);
                x2 = dianxian_x;
                y2 = dianxian_y;
                d1 = FOTM_DIST(x1, y1, x2, y2);
                d2 = FOTM_DIST(x, y, x1, y1);
                d3 = FOTM_DIST(x, y, x2, y2);
                if (fabs((int)d1 - (d2 + d3)) <= 1.0) {
                    adjust_dianxian_key = 1;
                    adjust_dianxian_no = i;
                    adjust_key = -1;
                    return 1;
                }
            } else if (dianxian[i].mode == 1) {
                find_dianxian_xy(i, 1);
                x1 = dianxian_x;
                y1 = dianxian_y;
                x2 = dianxian[i].pt[0][0];
                y2 = dianxian[i].pt[0][1];
                d1 = FOTM_DIST(x1, y1, x2, y2);
                d2 = FOTM_DIST(x, y, x1, y1);
                d3 = FOTM_DIST(x, y, x2, y2);
                if (fabs((int)d1 - (d2 + d3)) <= 1.0) {
                    adjust_dianxian_key = 1;
                    adjust_dianxian_no = i;
                    adjust_key = -1;
                    return 1;
                }
                find_dianxian_xy(i, 2);
                x1 = dianxian_x;
                x2 = dianxian[i].pt[dianxian[i].w816 - 1][0];
                y1 = dianxian_y;
                y2 = dianxian[i].pt[dianxian[i].w816 - 1][1];
                d1 = FOTM_DIST(x1, y1, x2, y2);
                d2 = FOTM_DIST(x, y, x1, y1);
                d3 = FOTM_DIST(x, y, x2, y2);
                if (fabs((int)d1 - (d2 + d3)) <= 1.0) {
                    adjust_dianxian_key = 1;
                    adjust_dianxian_no = i;
                    adjust_key = -1;
                    return 1;
                }
                for (j = 0; j < 100; j++) {
                    if (j >= dianxian[i].w816 - 1)
                        break;
                    x1 = dianxian[i].pt[j][0];
                    y1 = dianxian[i].pt[j][1];
                    x2 = dianxian[i].pt[j + 1][0];
                    y2 = dianxian[i].pt[j + 1][1];
                    d1 = FOTM_DIST(x1, y1, x2, y2);
                    d2 = FOTM_DIST(x, y, x1, y1);
                    d3 = FOTM_DIST(x, y, x2, y2);
                    if (fabs((int)d1 - (d2 + d3)) <= 1.0) {
                        adjust_dianxian_key = 1;
                        adjust_dianxian_no = i;
                        adjust_key = -1;
                        return 1;
                    }
                }
            }
        }
    }

    for (i = 0; i < 100; i++) {
        if (zhu_shi_s[i].flag == 0)
            break;
        if (x > zhu_shi_s[i].x && x < zhu_shi_s[i].x + zhu_shi_s[i].w12
            && y > zhu_shi_s[i].y && y < zhu_shi_s[i].y + zhu_shi_s[i].w16) {
            adjust_key = 1000;
            just_obj_no = i;
            d_x = x - zhu_shi_s[i].x;
            d_y = y - zhu_shi_s[i].y;
            moving = 1;
            old_x = x;
            old_y = y;
            return 1;
        }
    }

    for (i = 0; i < 200; i++) {
        if (fact_two_obj[i].flag == 0)
            break;
        if (fact_two_obj[i].flag != 93 && fact_two_obj[i].flag != 94 && fact_two_obj[i].flag != 95)
            break;
        if (x > fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]
            && x < fact_two_obj[i].x + fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]
            && y > fact_two_obj[i].y - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1]
            && y < fact_two_obj[i].y + fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1]) {
            adjust_key = fact_two_obj[i].type;
            just_obj_no = i;
            d_x = x - fact_two_obj[i].x;
            d_y = y - fact_two_obj[i].y;
            moving = 1;
            old_x = x;
            old_y = y;
            return 1;
        }
    }

    for (i = 0; i < 200; i++) {
        if (fact_06_3abiao[i].w32 == 0)
            break;
        if (x > fact_06_3abiao[i].w4 - 30
            && x < fact_06_3abiao[i].w4 + 27
            && y > fact_06_3abiao[i].w8 - 30
            && y < fact_06_3abiao[i].w8 + 27) {
            adjust_key = 51;
            just_obj_no = i;
            d_x = x - fact_06_3abiao[i].w4;
            d_y = y - fact_06_3abiao[i].w8;
            moving = 1;
            old_x = x;
            old_y = y;
            return 1;
        }
    }

    for (i = 0; i < 200; i++) {
        if (fact_3_15vbiao[i].w32 == 0)
            break;
        if (x > fact_3_15vbiao[i].w4 - 30
            && x < fact_3_15vbiao[i].w4 + 27
            && y > fact_3_15vbiao[i].w8 - 30
            && y < fact_3_15vbiao[i].w8 + 27) {
            old_y = y;
            adjust_key = 41;
            just_obj_no = i;
            d_x = x - fact_3_15vbiao[i].w4;
            d_y = y - fact_3_15vbiao[i].w8;
            moving = 1;
            old_x = x;
            return 1;
        }
    }

    for (i = 0; i < 50; i++) {
        if (fact_hdbzq[i].w12 == 0)
            break;
        if (x > fact_hdbzq[i].w4 - 48 && x < fact_hdbzq[i].w4 + 48
            && y > fact_hdbzq[i].w8 - 19
            && y < fact_hdbzq[i].w8 + 19) {
            adjust_key = 12;
            just_obj_no = i;
            d_x = x - fact_hdbzq[i].w4;
            d_y = y - fact_hdbzq[i].w8;
            moving = 1;
            old_x = x;
            old_y = y;
            return 1;
        }
    }

    for (i = 0; i < 50; i++) {
        if (fact_dcjdq[i].w12 == 0)
            break;
        if (x > fact_dcjdq[i].w4 - 21 && x < fact_dcjdq[i].w4 + 21
            && y > fact_dcjdq[i].w8 - 14
            && y < fact_dcjdq[i].w8 + 14) {
            adjust_key = 81;
            just_obj_no = i;
            d_x = x - fact_dcjdq[i].w4;
            d_y = y - fact_dcjdq[i].w8;
            moving = 1;
            old_x = x;
            old_y = y;
            return 1;
        }
    }

    for (i = 0; i < 50; i++) {
        if (fact_ddszkg[i].w12 == 0)
            break;
        if (x > fact_ddszkg[i].w4 - 26 && x < fact_ddszkg[i].w4 + 26
            && y > fact_ddszkg[i].w8 - 17
            && y < fact_ddszkg[i].w8 + 17) {
            adjust_key = 71;
            just_obj_no = i;
            d_x = x - fact_ddszkg[i].w4;
            d_y = y - fact_ddszkg[i].w8;
            old_x = x;
            old_y = y;
            moving = 1;
            if (y < fact_ddszkg[i].w8 - 10)
                ddszkg_station = 0;
            else if (x < fact_ddszkg[i].w4)
                ddszkg_station = 1;
            else
                ddszkg_station = 2;
            return 1;
        }
    }

    for (i = 0; i < 200; i++) {
        if (fact_two_obj[i].flag == 0)
            break;
        if (fact_two_obj[i].flag == 91 || fact_two_obj[i].flag == 92)
            break;
        if (x > fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]
            && x < fact_two_obj[i].x + fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]
            && y > fact_two_obj[i].y - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1]
            && y < fact_two_obj[i].y + fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1]) {
            adjust_key = fact_two_obj[i].type;
            just_obj_no = i;
            d_x = x - fact_two_obj[i].x;
            d_y = y - fact_two_obj[i].y;
            moving = 1;
            old_x = x;
            old_y = y;
            return 1;
        }
    }

    for (i = 0; i < 200; i++) {
        if (fact_two_obj[i].flag == 0)
            break;
        if (x > fact_two_obj[i].x - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]
            && x < fact_two_obj[i].x + fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][0]
            && y > fact_two_obj[i].y - fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1]
            && y < fact_two_obj[i].y + fact_two_obj[i].pt3[fact_two_obj[i].flag - 1][1]) {
            adjust_key = fact_two_obj[i].type;
            just_obj_no = i;
            d_x = x - fact_two_obj[i].x;
            d_y = y - fact_two_obj[i].y;
            moving = 1;
            old_x = x;
            old_y = y;
            return 1;
        }
    }

    for (i = 0; i < 200; i++) {
        if (pic[i].flag == 0)
            break;
        if (x > pic[i].x - pic[i].img->width() / 2
            && x < pic[i].x + pic[i].img->width() / 2
            && y > pic[i].y - pic[i].img->height() / 2
            && y < pic[i].y + pic[i].img->height() / 2) {
            adjust_key = 4000;
            just_obj_no = i;
            d_x = x - pic[i].x;
            d_y = y - pic[i].y;
            moving = 1;
            old_x = x;
            old_y = y;
            return 1;
        }
    }

    adjust_key = 0;
    return 0;
}

#undef FOTM_DIST

/* The terminal scans below (find_dianxian_xy, do_creat_dianxian) are
 * written out inline, as in the vendor. */


/* find_dianxian_xy: look up the terminal whose id is ID and set x, y to
 * its position (origin + offset), then go to DONE. Falls through to
 * DONE when no terminal has that id. fact_two_obj uses its last pair
 * (k = flag - 1, no show_sign shift). */
#define FDX_SCAN(ID, DONE) \
    for (i = 0; i < 200; i++) { \
        if (fact_two_obj[i].flag == 0) \
            break; \
        if ((ID) == fact_two_obj[i].jd[0]) { \
            x = fact_two_obj[i].x + fact_two_obj[i].pt1[fact_two_obj[i].flag - 1][0]; \
            y = fact_two_obj[i].y + fact_two_obj[i].pt1[fact_two_obj[i].flag - 1][1]; \
            goto DONE; \
        } \
        if ((ID) == fact_two_obj[i].jd[1]) { \
            x = fact_two_obj[i].x + fact_two_obj[i].pt2[fact_two_obj[i].flag - 1][0]; \
            y = fact_two_obj[i].y + fact_two_obj[i].pt2[fact_two_obj[i].flag - 1][1]; \
            goto DONE; \
        } \
    } \
    for (i = 0; i < 50; i++) {              /* 104 B */ \
        if (fact_ddszkg[i].w12 == 0) \
            break; \
        if ((ID) == fact_ddszkg[i].w24) { \
            x = fact_ddszkg[i].w4 + fact_ddszkg[i].w28; \
            y = fact_ddszkg[i].w8 + fact_ddszkg[i].w32; \
            goto DONE; \
        } \
        if ((ID) == fact_ddszkg[i].w36) { \
            x = fact_ddszkg[i].w4 + fact_ddszkg[i].w40; \
            y = fact_ddszkg[i].w8 + fact_ddszkg[i].w44; \
            goto DONE; \
        } \
        if ((ID) == fact_ddszkg[i].w56) { \
            x = fact_ddszkg[i].w4 + fact_ddszkg[i].w60; \
            y = fact_ddszkg[i].w8 + fact_ddszkg[i].w64; \
            goto DONE; \
        } \
    } \
    for (i = 0; i < 50; i++) {              /* 136 B */ \
        if (fact_dcjdq[i].w12 == 0) \
            break; \
        if ((ID) == fact_dcjdq[i].w40) { \
            x = fact_dcjdq[i].w4 + fact_dcjdq[i].w44; \
            y = fact_dcjdq[i].w8 + fact_dcjdq[i].w48; \
            goto DONE; \
        } \
        if ((ID) == fact_dcjdq[i].w52) { \
            x = fact_dcjdq[i].w4 + fact_dcjdq[i].w56; \
            y = fact_dcjdq[i].w8 + fact_dcjdq[i].w60; \
            goto DONE; \
        } \
        if ((ID) == fact_dcjdq[i].w68) { \
            x = fact_dcjdq[i].w4 + fact_dcjdq[i].w72; \
            y = fact_dcjdq[i].w8 + fact_dcjdq[i].w76; \
            goto DONE; \
        } \
        if ((ID) == fact_dcjdq[i].w80) { \
            x = fact_dcjdq[i].w4 + fact_dcjdq[i].w84; \
            y = fact_dcjdq[i].w8 + fact_dcjdq[i].w88; \
            goto DONE; \
        } \
    } \
    for (i = 0; i < 50; i++) {              /* 224 B */ \
        if (fact_hdbzq[i].w12 == 0) \
            break; \
        if ((ID) == fact_hdbzq[i].w96) { \
            x = fact_hdbzq[i].w4 + fact_hdbzq[i].w100; \
            y = fact_hdbzq[i].w8 + fact_hdbzq[i].w104; \
            goto DONE; \
        } \
        if ((ID) == fact_hdbzq[i].w124) { \
            x = fact_hdbzq[i].w4 + fact_hdbzq[i].w116; \
            y = fact_hdbzq[i].w8 + fact_hdbzq[i].w120; \
            goto DONE; \
        } \
        if ((ID) == fact_hdbzq[i].w128) { \
            x = fact_hdbzq[i].w4 + fact_hdbzq[i].w132; \
            y = fact_hdbzq[i].w8 + fact_hdbzq[i].w136; \
            goto DONE; \
        } \
        if ((ID) == fact_hdbzq[i].w156) { \
            x = fact_hdbzq[i].w4 + fact_hdbzq[i].w148; \
            y = fact_hdbzq[i].w8 + fact_hdbzq[i].w152; \
            goto DONE; \
        } \
    } \
    for (i = 0; i < 200; i++) {             /* 144 B */ \
        if (fact_3_15vbiao[i].w32 == 0) \
            break; \
        if ((ID) == fact_3_15vbiao[i].w40) { \
            x = fact_3_15vbiao[i].w4 + fact_3_15vbiao[i].w44; \
            y = fact_3_15vbiao[i].w8 + fact_3_15vbiao[i].w48; \
            goto DONE; \
        } \
        if ((ID) == fact_3_15vbiao[i].w64) { \
            x = fact_3_15vbiao[i].w4 + fact_3_15vbiao[i].w68; \
            y = fact_3_15vbiao[i].w8 + fact_3_15vbiao[i].w72; \
            goto DONE; \
        } \
        if ((ID) == fact_3_15vbiao[i].w76) { \
            x = fact_3_15vbiao[i].w4 + fact_3_15vbiao[i].w80; \
            y = fact_3_15vbiao[i].w8 + fact_3_15vbiao[i].w84; \
            goto DONE; \
        } \
    } \
    for (i = 0; i < 200; i++) {             /* 144 B */ \
        if (fact_06_3abiao[i].w32 == 0) \
            break; \
        if ((ID) == fact_06_3abiao[i].w40) { \
            x = fact_06_3abiao[i].w4 + fact_06_3abiao[i].w44; \
            y = fact_06_3abiao[i].w8 + fact_06_3abiao[i].w48; \
            goto DONE; \
        } \
        if ((ID) == fact_06_3abiao[i].w64) { \
            x = fact_06_3abiao[i].w4 + fact_06_3abiao[i].w68; \
            y = fact_06_3abiao[i].w8 + fact_06_3abiao[i].w72; \
            goto DONE; \
        } \
        if ((ID) == fact_06_3abiao[i].w76) { \
            x = fact_06_3abiao[i].w4 + fact_06_3abiao[i].w80; \
            y = fact_06_3abiao[i].w8 + fact_06_3abiao[i].w84; \
            goto DONE; \
        } \
    }

void VLECanvasView::find_dianxian_xy(int n, int end)
{
    /* @0x5237D8 (3216 B): set dianxian_x/dianxian_y to the position of
     * wire n's first (end == 1, id at +8) or second (end == 2, id at
     * +12) terminal. find_obj_to_move uses it to hit-test wires. Any
     * other end returns without storing.
     *
     * Vendor quirk, kept: x and y are not initialised. When no terminal
     * has the id, the stores write whatever the registers hold; in the
     * vendor build that is the wire record's address and the last
     * scan's index. */
    int i, x, y;
    if (end == 1) {
        FDX_SCAN(dianxian[n].w8, done1)
    done1:
        dianxian_x = x;
        dianxian_y = y;
    } else if (end == 2) {
        FDX_SCAN(dianxian[n].w12, done2)
    done2:
        dianxian_x = x;
        dianxian_y = y;
    }
}

#undef FDX_SCAN

/* The no-free-wire message (the Phase B exhaustion path — @0x5D111C,
 * 25 B — the ASCII '!' tail \x21, NOT the fullwidth ！): */
#define GBK_DAOXIAN_QUANYONG \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xbc\xcf\xdf" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\x21" \
    /* 实验室中的导线已经用完了! @0x5D111C */

/* A click within 5 px of terminal (px, py), strict on both sides. */
#define DCD_HIT(px, py) \
    (x > (px) - 6 && x < (px) + 6 && y > (py) - 6 && y < (py) + 6)

/* Phase A: the click hit terminal ID; it becomes the wire's second end.
 * A different terminal from the first end completes the wire. */
#define DCD_END2(ID) \
    { \
        dianxian[just_obj_no].w12 = (ID); \
        if (dianxian[just_obj_no].w8 != dianxian[just_obj_no].w12) { \
            do_found_lian2(); \
            return 2; \
        } \
        return 1; \
    }

/* Phase B: the click hit terminal ID; it becomes the new wire's first
 * end. */
#define DCD_END1(ID) \
    { \
        dianxian[just_obj_no].w8 = (ID); \
        do_found_lian1(x, y); \
        return 1; \
    }

#define DCD_SCAN(HIT) \
    for (i = 0; i < 200; i++) { \
        if (fact_two_obj[i].flag == 0) \
            break; \
        k = fact_two_obj[i].flag - 1 + ss; \
        if (DCD_HIT(fact_two_obj[i].x + fact_two_obj[i].pt1[k][0], \
                    fact_two_obj[i].y + fact_two_obj[i].pt1[k][1])) \
            HIT(fact_two_obj[i].jd[0]) \
        if (DCD_HIT(fact_two_obj[i].x + fact_two_obj[i].pt2[k][0], \
                    fact_two_obj[i].y + fact_two_obj[i].pt2[k][1])) \
            HIT(fact_two_obj[i].jd[1]) \
    } \
    for (i = 0; i < 50; i++) {              /* 104 B */ \
        if (fact_ddszkg[i].w12 == 0) \
            break; \
        if (DCD_HIT(fact_ddszkg[i].w4 + fact_ddszkg[i].w28, \
                    fact_ddszkg[i].w8 + fact_ddszkg[i].w32)) \
            HIT(fact_ddszkg[i].w24) \
        if (DCD_HIT(fact_ddszkg[i].w4 + fact_ddszkg[i].w40, \
                    fact_ddszkg[i].w8 + fact_ddszkg[i].w44)) \
            HIT(fact_ddszkg[i].w36) \
        if (DCD_HIT(fact_ddszkg[i].w4 + fact_ddszkg[i].w60, \
                    fact_ddszkg[i].w8 + fact_ddszkg[i].w64)) \
            HIT(fact_ddszkg[i].w56) \
    } \
    for (i = 0; i < 50; i++) {              /* 136 B */ \
        if (fact_dcjdq[i].w12 == 0) \
            break; \
        if (DCD_HIT(fact_dcjdq[i].w4 + fact_dcjdq[i].w44, \
                    fact_dcjdq[i].w8 + fact_dcjdq[i].w48)) \
            HIT(fact_dcjdq[i].w40) \
        if (DCD_HIT(fact_dcjdq[i].w4 + fact_dcjdq[i].w56, \
                    fact_dcjdq[i].w8 + fact_dcjdq[i].w60)) \
            HIT(fact_dcjdq[i].w52) \
        if (DCD_HIT(fact_dcjdq[i].w4 + fact_dcjdq[i].w72, \
                    fact_dcjdq[i].w8 + fact_dcjdq[i].w76)) \
            HIT(fact_dcjdq[i].w68) \
        if (DCD_HIT(fact_dcjdq[i].w4 + fact_dcjdq[i].w84, \
                    fact_dcjdq[i].w8 + fact_dcjdq[i].w88)) \
            HIT(fact_dcjdq[i].w80) \
    } \
    for (i = 0; i < 50; i++) {              /* 224 B */ \
        if (fact_hdbzq[i].w12 == 0) \
            break; \
        if (DCD_HIT(fact_hdbzq[i].w4 + fact_hdbzq[i].w100, \
                    fact_hdbzq[i].w8 + fact_hdbzq[i].w104)) \
            HIT(fact_hdbzq[i].w96) \
        if (DCD_HIT(fact_hdbzq[i].w4 + fact_hdbzq[i].w116, \
                    fact_hdbzq[i].w8 + fact_hdbzq[i].w120)) \
            HIT(fact_hdbzq[i].w124) \
        if (DCD_HIT(fact_hdbzq[i].w4 + fact_hdbzq[i].w132, \
                    fact_hdbzq[i].w8 + fact_hdbzq[i].w136)) \
            HIT(fact_hdbzq[i].w128) \
        if (DCD_HIT(fact_hdbzq[i].w4 + fact_hdbzq[i].w148, \
                    fact_hdbzq[i].w8 + fact_hdbzq[i].w152)) \
            HIT(fact_hdbzq[i].w156) \
    } \
    for (i = 0; i < 200; i++) {             /* 144 B */ \
        if (fact_3_15vbiao[i].w32 == 0) \
            break; \
        if (DCD_HIT(fact_3_15vbiao[i].w4 + fact_3_15vbiao[i].w44, \
                    fact_3_15vbiao[i].w8 + fact_3_15vbiao[i].w48)) \
            HIT(fact_3_15vbiao[i].w40) \
        if (DCD_HIT(fact_3_15vbiao[i].w4 + fact_3_15vbiao[i].w68, \
                    fact_3_15vbiao[i].w8 + fact_3_15vbiao[i].w72)) \
            HIT(fact_3_15vbiao[i].w64) \
        if (DCD_HIT(fact_3_15vbiao[i].w4 + fact_3_15vbiao[i].w80, \
                    fact_3_15vbiao[i].w8 + fact_3_15vbiao[i].w84)) \
            HIT(fact_3_15vbiao[i].w76) \
    } \
    for (i = 0; i < 200; i++) {             /* 144 B */ \
        if (fact_06_3abiao[i].w32 == 0) \
            break; \
        if (DCD_HIT(fact_06_3abiao[i].w4 + fact_06_3abiao[i].w44, \
                    fact_06_3abiao[i].w8 + fact_06_3abiao[i].w48)) \
            HIT(fact_06_3abiao[i].w40) \
        if (DCD_HIT(fact_06_3abiao[i].w4 + fact_06_3abiao[i].w68, \
                    fact_06_3abiao[i].w8 + fact_06_3abiao[i].w72)) \
            HIT(fact_06_3abiao[i].w64) \
        if (DCD_HIT(fact_06_3abiao[i].w4 + fact_06_3abiao[i].w80, \
                    fact_06_3abiao[i].w8 + fact_06_3abiao[i].w84)) \
            HIT(fact_06_3abiao[i].w76) \
    }

int VLECanvasView::do_creat_dianxian(int x, int y)
{
    /* @0x52F660 (5936 B): findObject's wire tool. Returns 1 (handled),
     * 2 (wire completed), 0 (ignored or no free wire) or -1 (too many
     * bend points; findObject shows the message).
     *
     * dianxian_lian1 == 0, starting a wire: take the first wire record
     * whose mode (+820) is 0. A free slot at index 498 or 499 counts as
     * none, as does no free slot at all (vendor limit, kept): show
     * "实验室中的导线已经用完了!" and return 0. Otherwise just_obj_no =
     * the slot; a click on a terminal sets the wire's first end (+8)
     * and do_found_lian1 starts the drag (returns 1); a click
     * elsewhere returns 0.
     *
     * dianxian_lian1 != 0, a wire in progress: a click on a terminal
     * sets the second end (+12); if it differs from the first end,
     * do_found_lian2 completes the wire (returns 2), otherwise returns
     * 1. A click elsewhere adds a bend point: with 99 or more points
     * already, the wire is abandoned (mode, lian1 and the count reset,
     * m_original emptied) and -1 is returned; otherwise the count
     * (+816) is incremented, the point stored at +16 + 8 * count and
     * do_found_lian1 continues the drag (returns 1).
     *
     * The 848-B wire record: +8/+12 the end terminal ids, +16 up to 100
     * (x, y) points, +816 the point count, +820 the mode. */
    int ss = show_sign != 0;
    int i, k;
    if (dianxian_lian1 == 0) {
        for (i = 0; i < 500; i++)
            if (dianxian[i].mode == 0)
                break;
        if (i >= 498) {
            NK2MessageBox::warning(this, QString(""),
                tr(GBK_DAOXIAN_QUANYONG),
                QString::null, QString::null, QString::null, 0, -1);
            return 0;
        }
        just_obj_no = i;
        DCD_SCAN(DCD_END1)
        return 0;
    }
    DCD_SCAN(DCD_END2)
    k = dianxian[just_obj_no].w816;
    if (k >= 99) {
        dianxian[just_obj_no].w816 = 0;
        dianxian[just_obj_no].mode = 0;
        dianxian_lian1 = 0;
        m_original.resize(0, 0);
        return -1;
    }
    dianxian[just_obj_no].pt[k][0] = x;
    dianxian[just_obj_no].w816 = k + 1;
    dianxian[just_obj_no].pt[k][1] = y;
    do_found_lian1(x, y);
    return 1;
}

#undef DCD_SCAN
#undef DCD_END1
#undef DCD_END2
#undef DCD_HIT

void VLECanvasView::moveCiTie()
{
    int y = m_y;                         /* raw588 */
    double old = fact_two_obj[adjust_citie].d256;
    fact_two_obj[adjust_citie].d256 = old - (double)(y - adjust_citie_y);
    if (fact_two_obj[adjust_citie].d256 > 97.5)
        fact_two_obj[adjust_citie].d256 = 97.0;
    else if (fact_two_obj[adjust_citie].d256 < 60.0)
        fact_two_obj[adjust_citie].d256 = 60.0;
    fact_two_obj[adjust_citie].d240 = -(fact_two_obj[adjust_citie].d256 - (double)(int)old)
                              * fact_two_obj[adjust_citie].d264
                              * fact_two_obj[adjust_citie].d272 / 200.0;
    adjust_citie_y = y;
    fact_to_obj();
    make_dlk_link();
    NK2_Write_hls();
    J = I;
    NK2_HLS_fun();
    write_answer();
    make_dlk_apart();
    redraw();
}

void VLECanvasView::moveWenDuJiYeMian()
{
    fact_two_obj[adjust_yemian].d264 = (double)(m_y - fact_two_obj[adjust_yemian].y);      /* +264 = raw588 - [+24] */
    if (fact_two_obj[adjust_yemian].d264 > 46.0)
        fact_two_obj[adjust_yemian].d264 = 46.0;
    else if (fact_two_obj[adjust_yemian].d264 < -45.0)
        fact_two_obj[adjust_yemian].d264 = -45.0;
    if (fact_two_obj[adjust_yemian].d256 < fact_two_obj[adjust_yemian].d264)
        fact_two_obj[adjust_yemian].w16 = 1;                                     /* +16 */
    else
        fact_two_obj[adjust_yemian].w16 = 0;
    fact_to_obj();
    make_dlk_link();
    NK2_Write_hls();
    J = I;
    NK2_HLS_fun();
    write_answer();
    make_dlk_apart();
    redraw();
}

void VLECanvasView::moveShuiWeiJiYeMian()
{
    fact_two_obj[adjust_yemian].d264 = (double)(m_y - fact_two_obj[adjust_yemian].y);      /* +264 = raw588 - [+24] */
    if (fact_two_obj[adjust_yemian].d264 > 34.0)
        fact_two_obj[adjust_yemian].d264 = 34.0;
    else if (fact_two_obj[adjust_yemian].d264 < -19.0)
        fact_two_obj[adjust_yemian].d264 = -19.0;
    if (fact_two_obj[adjust_yemian].d256 + 1.0 < fact_two_obj[adjust_yemian].d264)   /* 1.0 @0x5CD3B0 (fixed 2026-12-19) */
        fact_two_obj[adjust_yemian].w16 = 1;                                     /* +16 */
    else
        fact_two_obj[adjust_yemian].w16 = 0;
    fact_to_obj();
    make_dlk_link();
    NK2_Write_hls();
    J = I;
    NK2_HLS_fun();
    write_answer();
    make_dlk_apart();
    redraw();
}

void VLECanvasView::moveHuaPian()
{
    float f = (float)(int)(((double)(float)m_x
                            - ((double)(float)fact_hdbzq[adjust_huapian].w4 - 23.0)) / 46.0 * 100.0)
              / 100.0f;
    double v;
    if (f < 0.0f)
        v = 0.0;
    else if (1.0f < f)
        v = 1.0;                      /* @0x5CD3B0 (fixed 2026-12-19; was the
                                         neighbouring 0.00857 @0x5CD2B0) */
    else
        v = f;
    fact_hdbzq[adjust_huapian].d40 = v;
    fact_to_obj();
    make_dlk_link();
    NK2_Write_hls();
    J = I;
    NK2_HLS_fun();
    write_answer();
    make_dlk_apart();
    redraw();
}

void VLECanvasView::moveOther()
{
    if (adjust_key == -1) {
        if (adjust_dianxian_key == 1)
            dianxian[adjust_dianxian_no].pt[just_obj_no][0] =
                m_x;
        dianxian[adjust_dianxian_no].pt[just_obj_no][1] =
            m_y;
        redraw();
        return;
    }
    m_back = m_screen;
    VLPainter painter(&m_screen);
    QColor c(0, 255, 255);   /* cyan; the inline ctor is just setRgb */
    painter.setPen(c);
    painter.setBrush(Qt::NoBrush);
    switch (adjust_key) {
    case 1: case 2:
    case 4: case 5: case 6: case 7: case 8:
    case 13: case 14:
    case 21: case 22: case 23: case 24: case 25:
    case 52: case 53: case 54: case 55:
    case 61: case 62:
    case 82: case 83: case 84: case 85:
    case 91: case 92: case 93: case 94: case 95:
    {
        int k = fact_two_obj[just_obj_no].flag - 1;   /* a separate statement: the */
        painter.Rectangle(                    /* vendor keeps the -1 unfolded */
            (old_x - d_x) - fact_two_obj[just_obj_no].pt3[k][0],
            (old_y - d_y) - fact_two_obj[just_obj_no].pt3[k][1],
            (old_x - d_x) + fact_two_obj[just_obj_no].pt3[k][0],
            (old_y - d_y) + fact_two_obj[just_obj_no].pt3[k][1]);
        k = fact_two_obj[just_obj_no].flag - 1;
        painter.Rectangle(
            (m_x - d_x) - fact_two_obj[just_obj_no].pt3[k][0],
            (m_y - d_y) - fact_two_obj[just_obj_no].pt3[k][1],
            (m_x - d_x) + fact_two_obj[just_obj_no].pt3[k][0],
            (m_y - d_y) + fact_two_obj[just_obj_no].pt3[k][1]);
    }
        old_x = m_x;
        old_y = m_y;
        break;
    case 12:
        painter.Rectangle((old_x - d_x) - 48, (old_y - d_y) - 19,
                          (old_x - d_x) + 48, (old_y - d_y) + 19);
        painter.Rectangle((m_x - d_x) - 48, (m_y - d_y) - 19,
                          (m_x - d_x) + 48, (m_y - d_y) + 19);
        old_x = m_x;
        old_y = m_y;
        break;
    case 41: case 51:
        painter.Rectangle((old_x - d_x) - 30, (old_y - d_y) - 27,
                          (old_x - d_x) + 30, (old_y - d_y) + 27);
        painter.Rectangle((m_x - d_x) - 30, (m_y - d_y) - 27,
                          (m_x - d_x) + 30, (m_y - d_y) + 27);
        old_x = m_x;
        old_y = m_y;
        break;
    case 71:
        painter.Rectangle((old_x - d_x) - 26, (old_y - d_y) - 17,
                          (old_x - d_x) + 26, (old_y - d_y) + 17);
        painter.Rectangle((m_x - d_x) - 26, (m_y - d_y) - 17,
                          (m_x - d_x) + 26, (m_y - d_y) + 17);
        old_x = m_x;
        old_y = m_y;
        break;
    case 81:
        painter.Rectangle((old_x - d_x) - 21, (old_y - d_y) - 14,
                          (old_x - d_x) + 21, (old_y - d_y) + 14);
        painter.Rectangle((m_x - d_x) - 21, (m_y - d_y) - 14,
                          (m_x - d_x) + 21, (m_y - d_y) + 14);
        old_x = m_x;
        old_y = m_y;
        break;
    case 1000:
        painter.Rectangle(old_x - d_x, old_y - d_y,
                          (old_x - d_x) + zhu_shi_s[just_obj_no].w12,
                          (old_y - d_y) + zhu_shi_s[just_obj_no].w16);
        painter.Rectangle(m_x - d_x, m_y - d_y,
                          (m_x - d_x) + zhu_shi_s[just_obj_no].w12,
                          (m_y - d_y) + zhu_shi_s[just_obj_no].w16);
        old_x = m_x;
        old_y = m_y;
        break;
    case 4000: {
        painter.Rectangle((old_x - d_x) - pic[just_obj_no].img->width() / 2,
                          (old_y - d_y) - pic[just_obj_no].img->height() / 2,
                          (old_x - d_x) + pic[just_obj_no].img->width() / 2,
                          (old_y - d_y) + pic[just_obj_no].img->height() / 2);
        painter.Rectangle((m_x - d_x) - pic[just_obj_no].img->width() / 2,
                          (m_y - d_y) - pic[just_obj_no].img->height() / 2,
                          (m_x - d_x) + pic[just_obj_no].img->width() / 2,
                          (m_y - d_y) + pic[just_obj_no].img->height() / 2);
        old_x = m_x;
        old_y = m_y;
        break;
    }
    default:
        break;
    }
    painter.end();
    QRect r = rect();
    repaint(0, 0, r.width(), r.height(), FALSE);
}

int VLECanvasView::createObject()
{
    switch (creat_key) {
    case E_KEY_1:     return createDianZhu();
    case E_KEY_2:     return createDianYuan();
    case E_KEY_4:     return createShuZiFuTeBiao();
    case E_KEY_5:     return createShuZiAnPeiBiao();
    case E_KEY_6:     return createDengPao();
    case E_KEY_7:     return createDanDanKaiGuan();
    case E_KEY_8:     return createBaoXianShi();
    case E_KEY_12:    return createBianZhuQi();
    case E_KEY_13:    return createDianZhuShi();
    case E_KEY_14:    return createBianZhuXiang();
    case E_KEY_21:    return createGanDianChi();
    case E_KEY_22:    return createXuDianChi();
    case E_KEY_23:    return createGanDianChiZhu();
    case E_KEY_24:    return createXuDianChiZhu();
    case E_KEY_25:    return createDianChi9V();
    case E_KEY_41:    return createPuTongFuTeBiao();
    case E_KEY_51:    return createPuTongAnPeiBiao();
    case E_KEY_52:    return createDianLiuJi();
    case E_KEY_53:    return createShuZiOuMuBiao();
    case E_KEY_54:    return createWanYongBiao();
    case E_KEY_55:    return createWeiAnBiao();
    case E_KEY_61:    return createXinHaoDeng();
    case E_KEY_62:    return createDianLing();
    case E_KEY_71:    return createDanShuangKaiGuan();
    case E_KEY_81:    return createJiDianQi();
    case E_KEY_82:    return createErJiGuan();
    case E_KEY_83:    return createDaoXian();
    case E_KEY_84:    return createShuiWeiJi();
    case E_KEY_85:    return createWenDuJi();
    case E_KEY_91:    return createXianQuanChiTie();
    case E_KEY_92:    return createChiLiXian();
    case E_KEY_93:    return createJiuLiuFaDianJi();
    case E_KEY_94:    return createZhiLiuDianDongJi();
    case E_KEY_95:    return createZhiLiuFaDianJi();
    case E_KEY_1000:  return createZhuShi();
    case E_KEY_2000:  return createHeiHeZi();
    case E_KEY_3000:  return createQuXian();
    case E_KEY_4000:  return createTuPian();
    default: return 0;  /* @0x5540e8 — move v0,zero; jr ra */
    }
    return 0;
}


int judge_name(const QString&);

#define GBK_DIANZHUSI \
    "\xb5\xe7\xd7\xe8\xcb\xbf" /* 电阻丝 @0x5CEB28 — the resistance wire name */

#define GBK_DIANZHUSI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xe7\xd7\xe8\xcb\xbf" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的电阻丝已经用完了。 @0x5D1398 (已经用完了) */

int VLECanvasView::createDianZhuShi()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_DIANZHUSI_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 13;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 17;
    fact_two_obj[i].pt3[0][1] = 5;
    fact_two_obj[i].pt3[1][0] = 17;
    fact_two_obj[i].pt3[1][1] = 5;
    fact_two_obj[i].pt3[2][0] = 5;
    fact_two_obj[i].pt3[2][1] = 17;
    fact_two_obj[i].pt3[3][0] = 5;
    fact_two_obj[i].pt3[3][1] = 17;
    fact_two_obj[i].pt3[4][0] = 17;
    fact_two_obj[i].pt3[4][1] = 5;
    fact_two_obj[i].pt3[5][0] = 17;
    fact_two_obj[i].pt3[5][1] = 5;
    fact_two_obj[i].pt3[6][0] = 5;
    fact_two_obj[i].pt3[6][1] = 17;
    fact_two_obj[i].pt3[7][0] = 5;
    fact_two_obj[i].pt3[7][1] = 17;
    fact_two_obj[i].pt1[0][0] = -14;
    fact_two_obj[i].pt1[1][0] = -14;
    fact_two_obj[i].pt1[0][1] = 1;
    fact_two_obj[i].pt2[0][0] = 13;
    fact_two_obj[i].pt2[0][1] = 1;
    fact_two_obj[i].pt1[1][1] = 1;
    fact_two_obj[i].pt2[1][0] = 13;
    fact_two_obj[i].pt2[1][1] = 1;
    int n = 1;
    while (1) {
        if (!judge_name(tr(GBK_DIANZHUSI) + QString::number(n, 10)))
            break;
        n++;
    }
    fact_two_obj[i].name = tr(GBK_DIANZHUSI) + QString::number(n, 10);
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].w16 = 0;
    fact_two_obj[i].d232 = 1.0;
    fact_two_obj[i].flag = 1;
    fact_two_obj[i].d264 = 1.0;
    fact_two_obj[i].d256 = 1e-6;
    just_obj_no = i;
    fact_two_obj[i].d272 = 1e-6;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
#define GBK_DIANZU \
    "\xb5\xe7\xd7\xe8" /* 电阻 */

#define GBK_DIANZU_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xe7\xd7\xe8\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的电阻已经用完了。 */

int VLECanvasView::createDianZhu()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_DIANZU_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 1;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 14;
    fact_two_obj[i].pt3[0][1] = 5;
    fact_two_obj[i].pt3[1][0] = 14;
    fact_two_obj[i].pt3[1][1] = 5;
    fact_two_obj[i].pt3[2][0] = 5;
    fact_two_obj[i].pt3[2][1] = 15;
    fact_two_obj[i].pt3[3][0] = 5;
    fact_two_obj[i].pt3[3][1] = 15;
    fact_two_obj[i].pt3[4][0] = 14;
    fact_two_obj[i].pt3[4][1] = 5;
    fact_two_obj[i].pt3[5][0] = 14;
    fact_two_obj[i].pt3[5][1] = 5;
    fact_two_obj[i].pt3[6][0] = 5;
    fact_two_obj[i].pt3[6][1] = 15;
    fact_two_obj[i].pt3[7][0] = 5;
    fact_two_obj[i].pt3[7][1] = 15;
    fact_two_obj[i].pt1[0][0] = -15;
    fact_two_obj[i].pt1[0][1] = 0;
    fact_two_obj[i].pt2[0][0] = 14;
    fact_two_obj[i].pt2[0][1] = 0;
    fact_two_obj[i].pt1[1][0] = -15;
    fact_two_obj[i].pt1[1][1] = 0;
    fact_two_obj[i].pt2[1][0] = 14;
    fact_two_obj[i].pt2[1][1] = 0;
    int n = 1;
    while (1) {
        if (!judge_name(tr(GBK_DIANZU) + QString::number(n, 10)))
            break;
        n++;
    }
    fact_two_obj[i].name = tr(GBK_DIANZU) + QString::number(n, 10);
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].d240 = 0.0;
    fact_two_obj[i].flag = 1;
    just_obj_no = i;
    fact_two_obj[i].w16 = 0;
    fact_two_obj[i].d232 = 1.0;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
#define GBK_DIANYUAN \
    "\xb5\xe7\xd4\xb4" /* 电源 */

#define GBK_DIANYUAN_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xe7\xd4\xb4\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的电源已经用完了。 */

int VLECanvasView::createDianYuan()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_DIANYUAN_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 2;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 20;
    fact_two_obj[i].pt3[0][1] = 18;
    fact_two_obj[i].pt3[1][0] = 20;
    fact_two_obj[i].pt3[1][1] = 18;
    fact_two_obj[i].pt3[2][0] = 18;
    fact_two_obj[i].pt3[2][1] = 20;
    fact_two_obj[i].pt3[3][0] = 18;
    fact_two_obj[i].pt3[3][1] = 20;
    fact_two_obj[i].pt3[4][0] = 20;
    fact_two_obj[i].pt3[4][1] = 18;
    fact_two_obj[i].pt3[5][0] = 20;
    fact_two_obj[i].pt3[5][1] = 18;
    fact_two_obj[i].pt3[6][0] = 18;
    fact_two_obj[i].pt3[6][1] = 20;
    fact_two_obj[i].pt3[7][0] = 18;
    fact_two_obj[i].pt3[7][1] = 20;
    fact_two_obj[i].pt1[0][0] = -15;
    fact_two_obj[i].pt1[0][1] = -17;
    fact_two_obj[i].pt2[0][0] = 13;
    fact_two_obj[i].pt2[0][1] = -17;
    fact_two_obj[i].pt1[1][0] = -12;
    fact_two_obj[i].pt1[1][1] = 0;
    fact_two_obj[i].pt2[1][0] = 11;
    fact_two_obj[i].pt2[1][1] = 0;
    int n = 1;
    while (1) {
        if (!judge_name(tr(GBK_DIANYUAN) + QString::number(n, 10)))
            break;
        n++;
    }
    fact_two_obj[i].name = tr(GBK_DIANYUAN) + QString::number(n, 10);
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].w16 = 0;
    fact_two_obj[i].flag = 1;
    fact_two_obj[i].d240 = 1.0;
    fact_two_obj[i].d232 = 0.0;
    just_obj_no = i;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
int VLECanvasView::createShuZiFuTeBiao()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xca\xfd\xd7\xd6\xb7\xfc\xcc\xd8\xb1\xed"
               "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 4;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    int n = 1;
    fact_two_obj[i].pt3[0][0] = 18;
    fact_two_obj[i].pt3[1][0] = 18;
    fact_two_obj[i].pt3[0][1] = 17;
    fact_two_obj[i].pt3[1][1] = 17;
    while (1) {
        if (!judge_name(tr("\xca\xfd\xd7\xd6\xb7\xfc\xcc\xd8\xb1\xed") + QString::number(n, 10)))
            break;
        n++;
    }
    fact_two_obj[i].name = tr("\xca\xfd\xd7\xd6\xb7\xfc\xcc\xd8\xb1\xed") + QString::number(n, 10);
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].w16 = 0;
    fact_two_obj[i].d232 = 100000000.0;
    just_obj_no = i;
    fact_two_obj[i].d240 = 0.0;
    vleYiBiaoPan dlg(YB_SHUZI_FUTEBIAO, parentWidget(), 0);
    if (dlg.exec() != 1) {
        fact_two_obj[i].flag = 0;
        adjust_key = 0;
        adjustObject(0);
    } else {
        fact_two_obj[i].flag = dlg.getType();
        QImage* img = new QImage;
        bmp_fact_two_obj[i] = img;
        if (fact_two_obj[i].flag == 1) {
            fact_two_obj[i].pt1[0][0] = -8;
            fact_two_obj[i].pt2[0][0] = 9;
            fact_two_obj[i].pt2[1][0] = 9;
            fact_two_obj[i].pt1[0][1] = 15;
            fact_two_obj[i].pt2[0][1] = 15;
            fact_two_obj[i].pt1[1][0] = -8;
            fact_two_obj[i].pt1[1][1] = 15;
            fact_two_obj[i].pt2[1][1] = 15;
            *img = bmp_dianyabiao.copy();
        } else if (fact_two_obj[i].flag == 2) {
            fact_two_obj[i].pt1[0][0] = 9;
            fact_two_obj[i].pt1[0][1] = 15;
            fact_two_obj[i].pt2[0][0] = -8;
            fact_two_obj[i].pt2[0][1] = 15;
            fact_two_obj[i].pt1[1][0] = 9;
            fact_two_obj[i].pt2[1][0] = -8;
            fact_two_obj[i].pt2[2][0] = -8;
            fact_two_obj[i].pt1[2][0] = 9;
            fact_two_obj[i].pt1[1][1] = 15;
            fact_two_obj[i].pt2[1][1] = 15;
            fact_two_obj[i].pt1[2][1] = 15;
            fact_two_obj[i].pt2[2][1] = 15;
            *img = bmp_dianyabiao2.copy();
        }
        dingyibl(i, creat_key);
    }
    creat_key = 0;
    return 1;
}

int VLECanvasView::createShuZiAnPeiBiao()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xca\xfd\xd7\xd6\xb0\xb2\xc5\xe0\xb1\xed\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    int n = 1;
    fact_two_obj[i].type = 5;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 18;
    fact_two_obj[i].pt3[1][0] = 18;
    fact_two_obj[i].pt3[0][1] = 17;
    fact_two_obj[i].pt3[1][1] = 17;
    while (1) {
        if (!judge_name(tr("\xca\xfd\xd7\xd6\xb0\xb2\xc5\xe0\xb1\xed") + QString::number(n, 10)))
            break;
        n++;
    }
    fact_two_obj[i].name = tr("\xca\xfd\xd7\xd6\xb0\xb2\xc5\xe0\xb1\xed") + QString::number(n, 10);
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].w16 = 0;
    fact_two_obj[i].d232 = 1e-50;
    just_obj_no = i;
    fact_two_obj[i].d240 = 0.0;
    vleYiBiaoPan dlg(YB_SHUZI_ANPEIBIAO, parentWidget(), 0);
    if (dlg.exec() != 1) {
        fact_two_obj[i].flag = 0;
        adjust_key = 0;
        adjustObject(0);
    } else {
        fact_two_obj[i].flag = dlg.getType();
        QImage* img = new QImage;
        bmp_fact_two_obj[i] = img;
        if (fact_two_obj[i].flag == 1) {
            fact_two_obj[i].pt1[0][0] = -8;
            fact_two_obj[i].pt2[0][0] = 9;
            fact_two_obj[i].pt1[1][0] = -8;
            fact_two_obj[i].pt2[1][0] = 9;
            fact_two_obj[i].pt1[0][1] = 15;
            fact_two_obj[i].pt2[0][1] = 15;
            fact_two_obj[i].pt1[1][1] = 15;
            fact_two_obj[i].pt2[1][1] = 15;
            *img = bmp_dianliubiao.copy();
        } else if (fact_two_obj[i].flag == 2) {
            fact_two_obj[i].pt1[0][0] = 9;
            fact_two_obj[i].pt1[0][1] = 15;
            fact_two_obj[i].pt2[0][0] = -8;
            fact_two_obj[i].pt2[0][1] = 15;
            fact_two_obj[i].pt1[1][0] = 9;
            fact_two_obj[i].pt2[1][0] = -8;
            fact_two_obj[i].pt2[2][0] = -8;
            fact_two_obj[i].pt1[1][1] = 15;
            fact_two_obj[i].pt2[1][1] = 15;
            fact_two_obj[i].pt1[2][0] = 9;
            fact_two_obj[i].pt1[2][1] = 15;
            fact_two_obj[i].pt2[2][1] = 15;
            *img = bmp_dianliubiao2.copy();
        }
        dingyibl(i, creat_key);
    }
    creat_key = 0;
    return 1;
}

int VLECanvasView::createDengPao()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {                    /* the last two records stay spare */
        NK2MessageBox::warning(this, QString(""),
            tr("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xe7\xb5\xc6"
               "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 6;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 10;
    fact_two_obj[i].pt3[0][1] = 10;
    fact_two_obj[i].pt3[1][0] = 10;
    fact_two_obj[i].pt3[1][1] = 10;
    fact_two_obj[i].pt3[2][0] = 10;
    fact_two_obj[i].pt3[2][1] = 10;
    fact_two_obj[i].pt3[3][0] = 10;
    fact_two_obj[i].pt3[3][1] = 10;
    fact_two_obj[i].pt3[4][0] = 10;
    fact_two_obj[i].pt3[4][1] = 10;
    fact_two_obj[i].pt3[5][0] = 10;
    fact_two_obj[i].pt3[5][1] = 10;
    fact_two_obj[i].pt3[6][0] = 10;
    fact_two_obj[i].pt3[6][1] = 10;
    fact_two_obj[i].pt3[7][0] = 10;     /* statement order picked for the store schedule */
    fact_two_obj[i].pt3[7][1] = 10;
    fact_two_obj[i].pt1[0][0] = -7;
    fact_two_obj[i].pt1[0][1] = 4;
    fact_two_obj[i].pt2[0][0] = 9;
    fact_two_obj[i].pt2[0][1] = 4;
    fact_two_obj[i].pt1[1][0] = -12;
    fact_two_obj[i].pt1[1][1] = 0;
    fact_two_obj[i].pt2[1][0] = 12;
    fact_two_obj[i].pt2[1][1] = 0;
    int n = 1;
    while (1) {
        if (!judge_name(tr("\xb5\xe7\xb5\xc6") + QString::number(n, 10)))
            break;
        n++;
    }                                               /* 电灯 */
    fact_two_obj[i].name = tr("\xb5\xe7\xb5\xc6") + QString::number(n, 10);
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].d232 = 10.0;
    fact_two_obj[i].d256 = 10.0;
    fact_two_obj[i].flag = 1;
    fact_two_obj[i].d248 = 1.5;
    fact_two_obj[i].d272 = 10.0;
    fact_two_obj[i].d264 = 8.0;
    just_obj_no = i;
    fact_two_obj[i].w16 = 0;
    QImage* img = new QImage;
    bmp_fact_two_obj[i] = img;
    *img = bmp_deng[0].copy();
    vleBulbChoice dlg(parentWidget(), 0);
    if (dlg.exec() != 1) {
        QImage* q = bmp_fact_two_obj[i];
        if (q) {
            delete q;
            bmp_fact_two_obj[i] = 0;
        }
        fact_two_obj[i].flag = 0;
        adjust_key = 0;
        adjustObject(0);
    } else {
        make_fact_two_obj_pic(i);
        dingyibl(i, creat_key);
    }
    creat_key = 0;
    return 1;
}
#define GBK_DANDANKAIGUAN \
    "\xb5\xa5\xb5\xb6\xb5\xa5\xd6\xc0\xbf\xaa\xb9\xd8" /* 单刀单掷开关 @0x5D10E4 — the SPST switch name */

#define GBK_DANDANKAIGUAN_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xa5\xb5\xb6\xb5\xa5\xd6\xc0\xbf\xaa\xb9\xd8" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的单刀单掷开关已经用完了。 @0x5D10C0 (已经用完了) */

int VLECanvasView::createDanDanKaiGuan()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_DANDANKAIGUAN_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 7;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 23;
    fact_two_obj[i].pt3[0][1] = 14;
    fact_two_obj[i].pt3[1][0] = 23;
    fact_two_obj[i].pt3[1][1] = 14;
    fact_two_obj[i].pt3[2][0] = 14;
    fact_two_obj[i].pt3[2][1] = 23;
    fact_two_obj[i].pt3[3][0] = 14;
    fact_two_obj[i].pt3[3][1] = 23;
    fact_two_obj[i].pt3[4][0] = 23;
    fact_two_obj[i].pt3[4][1] = 14;
    fact_two_obj[i].pt3[5][0] = 23;
    fact_two_obj[i].pt3[5][1] = 14;
    fact_two_obj[i].pt3[6][0] = 14;
    fact_two_obj[i].pt3[6][1] = 23;
    fact_two_obj[i].pt3[7][0] = 14;
    fact_two_obj[i].pt3[7][1] = 23;
    fact_two_obj[i].pt1[0][0] = -18;
    fact_two_obj[i].pt1[0][1] = 8;
    fact_two_obj[i].pt2[0][0] = 16;
    fact_two_obj[i].pt2[0][1] = 8;
    fact_two_obj[i].pt1[1][0] = -18;
    fact_two_obj[i].pt1[1][1] = 8;
    fact_two_obj[i].pt2[1][0] = 16;
    fact_two_obj[i].pt2[1][1] = 8;
    fact_two_obj[i].name = tr(GBK_DANDANKAIGUAN);
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].flag = 1;
    fact_two_obj[i].w16 = 1;
    fact_two_obj[i].d232 = 1e-80;
    just_obj_no = i;
    creat_key = 0;
    bmp_fact_two_obj[i] = new QImage;
    return 1;
}
#define GBK_BAOXIANSHI \
    "\xb1\xa3\xcf\xd5\xcb\xbf" /* 保险丝 @0x5CE9B8 — the fuse name */

#define GBK_BAOXIANSHI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb1\xa3\xcf\xd5\xcb\xbf" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的保险丝已经用完了。 @0x5D1270 */

int VLECanvasView::createBaoXianShi()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_BAOXIANSHI_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 8;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 17;
    fact_two_obj[i].pt3[0][1] = 3;
    fact_two_obj[i].pt3[1][0] = 17;
    fact_two_obj[i].pt3[1][1] = 3;
    fact_two_obj[i].pt3[2][0] = 3;
    fact_two_obj[i].pt3[2][1] = 18;
    fact_two_obj[i].pt3[3][0] = 3;
    fact_two_obj[i].pt3[3][1] = 18;
    fact_two_obj[i].pt3[4][0] = 17;
    fact_two_obj[i].pt3[4][1] = 3;
    fact_two_obj[i].pt3[5][0] = 17;
    fact_two_obj[i].pt3[5][1] = 18;
    fact_two_obj[i].pt3[6][0] = 3;
    fact_two_obj[i].pt3[6][1] = 18;
    fact_two_obj[i].pt3[7][0] = 3;
    fact_two_obj[i].pt3[7][1] = 18;
    fact_two_obj[i].pt1[0][0] = -14;
    fact_two_obj[i].pt1[0][1] = 0;
    fact_two_obj[i].pt2[0][0] = 14;
    fact_two_obj[i].pt2[0][1] = 0;
    fact_two_obj[i].pt1[1][0] = -14;
    fact_two_obj[i].pt1[1][1] = 0;
    fact_two_obj[i].pt2[1][0] = 14;
    fact_two_obj[i].pt2[1][1] = 0;
    fact_two_obj[i].name = tr(GBK_BAOXIANSHI);
    int jd = jie_dot_no;
    fact_two_obj[i].d248 = 1.0;
    fact_two_obj[i].jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    fact_two_obj[i].jd[2] = jd + 3;
    fact_two_obj[i].flag = 1;
    fact_two_obj[i].d232 = 1e-80;
    just_obj_no = i;
    fact_two_obj[i].w16 = 0;
    creat_key = 0;
    fact_two_obj[i].jd[0] = jd + 1;
    bmp_fact_two_obj[i] = new QImage;   /* a blank picture */
    return 1;
}
#define GBK_HDBZQ \
    "\xbf\xc9\xb1\xe4\xb5\xe7\xd7\xe8" /* 可变电阻 @0x5D13DC — the variable-resistor name */

#define GBK_HDBZQ_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xbb\xac\xb6\xaf\xb1\xe4\xd7\xe8\xc6\xf7" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的滑动变阻器已经用完了。 @0x5D13B8 — NOTE the vendor's
     * wording split: the DISPLAY name is 可变电阻 but the message says
     * 滑动变阻器 (the array's name) — transcribed literally */


int VLECanvasView::createBianZhuQi()
{
    int i;
    for (i = 0; i < 50; i++)
        if (fact_hdbzq[i].w12 == 0)
            break;
    if (i >= 49) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_HDBZQ_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_hdbzq[i].w4 = m_x;
    int n = 1;
    fact_hdbzq[i].w8 = m_y;
    while (1) {
        if (!judge_name(tr(GBK_HDBZQ) + QString::number(n, 10)))
            break;
        n++;
    }
    fact_hdbzq[i].name = tr(GBK_HDBZQ) + QString::number(n, 10);
    fact_hdbzq[i].w96 = ++jie_dot_no;
    int k;
    fact_hdbzq[i].w108 = ++jie_dot_no;
    fact_hdbzq[i].w80 = ++jie_dot_no;
    fact_hdbzq[i].w112 = ++jie_dot_no;
    fact_hdbzq[i].w124 = ++jie_dot_no;
    fact_hdbzq[i].w84 = ++jie_dot_no;
    fact_hdbzq[i].w128 = ++jie_dot_no;
    fact_hdbzq[i].w140 = ++jie_dot_no;
    fact_hdbzq[i].w88 = ++jie_dot_no;
    fact_hdbzq[i].w144 = ++jie_dot_no;
    fact_hdbzq[i].w156 = ++jie_dot_no;
    fact_hdbzq[i].w92 = ++jie_dot_no;
    fact_hdbzq[i].d40 = 0.5;
    fact_hdbzq[i].d24 = 50.0;
    for (k = 0; k < 500; k++)
        if (dianxian[k].mode == 0)
            break;
    /* never true: the scan stops at 500 (vendor bug; the last wires
     * then land at dianxian[500] and up) */
    if (k > 500) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_DAOXIAN_QUANYONG),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    dianxian[k].w8 = fact_hdbzq[i].w108;
    dianxian[k].mode = 2;
    dianxian[k + 1].w8 = fact_hdbzq[i].w112;
    dianxian[k].w12 = fact_hdbzq[i].w144;
    dianxian[k + 1].mode = 2;
    dianxian[k + 2].mode = 2;
    dianxian[k + 1].w12 = fact_hdbzq[i].w144;
    dianxian[k].w824 = ++jie_dot_no;
    dianxian[k + 1].w824 = ++jie_dot_no;
    dianxian[k + 2].w12 = fact_hdbzq[i].w144;
    dianxian[k + 2].w8 = fact_hdbzq[i].w140;
    dianxian[k + 2].w824 = ++jie_dot_no;
    fact_hdbzq[i].w12 = 1;
    just_obj_no = i;
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
#define GBK_DANSHUANGKAIGUAN \
    "\xb5\xa5\xb5\xb6\xcb\xab\xd6\xc0\xbf\xaa\xb9\xd8" /* 单刀双掷开关 @0x5D109C */

#define GBK_DANSHUANGKAIGUAN_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xa5\xb5\xb6\xcb\xab\xd6\xc0\xbf\xaa\xb9\xd8\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的单刀双掷开关已经用完了。 @0x5D1078 */

#define GBK_QIJIAN_YONGWAN \
    "\xc6\xf7\xbc\xfe\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" /* 器件已经用完了。 @0x5D10AC */


int VLECanvasView::createDanShuangKaiGuan()
{
    int i;
    for (i = 0; i < 50; i++)
        if (fact_ddszkg[i].w12 == 0)
            break;
    if (i >= 49) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_DANSHUANGKAIGUAN_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_ddszkg[i].w4 = m_x;
    fact_ddszkg[i].w8 = m_y;
    fact_ddszkg[i].name = tr(GBK_DANSHUANGKAIGUAN);
    fact_ddszkg[i].w24 = ++jie_dot_no;
    fact_ddszkg[i].w36 = ++jie_dot_no;
    fact_ddszkg[i].w20 = 0;
    fact_ddszkg[i].w48 = ++jie_dot_no;
    fact_ddszkg[i].w52 = ++jie_dot_no;
    fact_ddszkg[i].w56 = ++jie_dot_no;
    int k;
    fact_ddszkg[i].w68 = ++jie_dot_no;
    for (k = 0; k < 500; k++)
        if (dianxian[k].mode == 0)
            break;
    if (k >= 496) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_QIJIAN_YONGWAN),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    dianxian[k].w8 = fact_ddszkg[i].w36;
    dianxian[k].w12 = fact_ddszkg[i].w52;
    dianxian[k].mode = 2;
    dianxian[k].w824 = ++jie_dot_no;
    just_obj_no = i;
    creat_key = 0;
    fact_ddszkg[i].w12 = 1;
    return 1;
}
#define GBK_BIANZHUXIANG \
    "\xb1\xe4\xd7\xe8\xcf\xe4" /* 变阻箱 @0x5CEB30 — the resistance box name */

#define GBK_BIANZHUXIANG_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb1\xe4\xd7\xe8\xcf\xe4" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的变阻箱已经用完了。 @0x5D15A4 (已经用完了) */

int VLECanvasView::createBianZhuXiang()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_BIANZHUXIANG_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 14;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 21;
    fact_two_obj[i].pt3[0][1] = 16;
    fact_two_obj[i].pt3[1][0] = 21;
    fact_two_obj[i].pt3[1][1] = 16;
    fact_two_obj[i].pt3[2][0] = 16;
    fact_two_obj[i].pt3[2][1] = 21;
    fact_two_obj[i].pt3[3][0] = 16;
    fact_two_obj[i].pt3[3][1] = 21;
    fact_two_obj[i].pt3[4][0] = 21;
    fact_two_obj[i].pt3[4][1] = 16;
    fact_two_obj[i].pt3[5][0] = 21;
    fact_two_obj[i].pt3[5][1] = 16;
    fact_two_obj[i].pt3[6][0] = 16;
    fact_two_obj[i].pt3[6][1] = 21;
    fact_two_obj[i].pt3[7][0] = 16;
    fact_two_obj[i].pt3[7][1] = 21;
    fact_two_obj[i].pt1[0][0] = -19;
    fact_two_obj[i].pt1[1][0] = 0;
    fact_two_obj[i].pt1[0][1] = -7;
    fact_two_obj[i].pt2[0][0] = -19;
    fact_two_obj[i].pt2[0][1] = 8;
    int n = 1;
    fact_two_obj[i].pt1[1][1] = -15;
    fact_two_obj[i].pt2[1][0] = 0;
    fact_two_obj[i].pt2[1][1] = 15;
    while (1) {
        if (!judge_name(tr(GBK_BIANZHUXIANG) + QString::number(n, 10)))
            break;
        n++;
    }
    fact_two_obj[i].name = tr(GBK_BIANZHUXIANG) + QString::number(n, 10);
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].flag = 1;
    just_obj_no = i;
    fact_two_obj[i].w16 = 0;
    fact_two_obj[i].d232 = 9999.99;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
#define GBK_GANDIANCHIZHU \
    "\xb8\xc9\xb5\xe7\xb3\xd8\xd7\xe9" /* 干电池组 @0x5CDEB4 — the dry-battery-pack name */

#define GBK_GANDIANCHIZU_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb8\xc9\xb5\xe7\xb3\xd8" \
    "\xd7\xe9\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的干电池组已经用完了。 @0x5D148C (已经用完了, not 使用完了) */

int VLECanvasView::createGanDianChiZhu()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_GANDIANCHIZU_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 23;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 23;
    fact_two_obj[i].pt3[0][1] = 9;
    fact_two_obj[i].pt3[1][0] = 23;
    fact_two_obj[i].pt2[0][0] = 24;
    fact_two_obj[i].pt3[1][1] = 9;
    int n = 1;
    fact_two_obj[i].pt3[2][0] = 9;
    fact_two_obj[i].pt3[3][0] = 9;
    fact_two_obj[i].pt3[3][1] = 24;
    fact_two_obj[i].pt3[4][0] = 23;
    fact_two_obj[i].pt3[4][1] = 9;
    fact_two_obj[i].pt3[5][0] = 23;
    fact_two_obj[i].pt3[5][1] = 9;
    fact_two_obj[i].pt3[6][0] = 9;
    fact_two_obj[i].pt3[2][1] = 24;
    fact_two_obj[i].pt3[7][0] = 9;
    fact_two_obj[i].pt3[6][1] = 24;
    fact_two_obj[i].pt3[7][1] = 24;
    fact_two_obj[i].pt1[0][0] = -24;
    fact_two_obj[i].pt1[0][1] = 0;
    fact_two_obj[i].pt2[0][1] = 0;
    fact_two_obj[i].pt1[1][0] = -24;
    fact_two_obj[i].pt2[1][0] = 24;
    fact_two_obj[i].pt1[1][1] = 0;
    fact_two_obj[i].pt2[1][1] = 0;
    while (1) {
        if (!judge_name(tr(GBK_GANDIANCHIZHU) + QString::number(n, 10)))
            break;
        n++;
    }
    fact_two_obj[i].name = tr(GBK_GANDIANCHIZHU) + QString::number(n, 10);
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].flag = 1;
    fact_two_obj[i].w16 = 0;
    fact_two_obj[i].d240 = 6.0;
    fact_two_obj[i].d256 = 4.0;
    fact_two_obj[i].d264 = 0.0;
    fact_two_obj[i].d232 = 0.0;
    just_obj_no = i;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
#define GBK_GANDIANCHI \
    "\xb8\xc9\xb5\xe7\xb3\xd8" /* 干电池 */

#define GBK_GANDIANCHI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb8\xc9\xb5\xe7\xb3\xd8\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的干电池已经用完了。 */

int VLECanvasView::createGanDianChi()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_GANDIANCHI_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 21;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 21;
    fact_two_obj[i].pt3[0][1] = 6;
    fact_two_obj[i].pt3[1][0] = 21;
    fact_two_obj[i].pt3[1][1] = 6;
    fact_two_obj[i].pt3[2][0] = 6;
    fact_two_obj[i].pt3[2][1] = 21;
    fact_two_obj[i].pt3[3][0] = 6;
    fact_two_obj[i].pt3[3][1] = 21;
    fact_two_obj[i].pt3[4][0] = 21;
    fact_two_obj[i].pt3[4][1] = 6;
    fact_two_obj[i].pt3[5][0] = 21;
    fact_two_obj[i].pt3[5][1] = 6;
    fact_two_obj[i].pt3[6][0] = 6;
    fact_two_obj[i].pt3[6][1] = 21;
    fact_two_obj[i].pt3[7][0] = 6;
    fact_two_obj[i].pt3[7][1] = 21;
    fact_two_obj[i].pt1[0][0] = -22;
    fact_two_obj[i].pt1[0][1] = 0;
    fact_two_obj[i].pt2[0][0] = 21;
    fact_two_obj[i].pt2[0][1] = 0;
    fact_two_obj[i].pt1[1][0] = -22;
    fact_two_obj[i].pt1[1][1] = 0;
    fact_two_obj[i].pt2[1][0] = 21;
    fact_two_obj[i].pt2[1][1] = 0;
    int n = 1;
    while (1) {
        if (!judge_name(tr(GBK_GANDIANCHI) + QString::number(n, 10)))
            break;
        n++;
    }
    fact_two_obj[i].name = tr(GBK_GANDIANCHI) + QString::number(n, 10);
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].w16 = 0;
    fact_two_obj[i].flag = 1;
    fact_two_obj[i].d240 = 1.5;
    fact_two_obj[i].d232 = 0.0;
    just_obj_no = i;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
#define GBK_XUDIANCHIZHU \
    "\xd0\xee\xb5\xe7\xb3\xd8\xd7\xe9" /* 蓄电池组 @0x5CDEC0 — the storage-battery-pack name */

#define GBK_XUDIANCHIZHU_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xd0\xee\xb5\xe7\xb3\xd8" \
    "\xd7\xe9\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的蓄电池组已经用完了。 @0x5D144C (已经用完了) */

int VLECanvasView::createXuDianChiZhu()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_XUDIANCHIZHU_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 24;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 25;
    fact_two_obj[i].pt3[0][1] = 24;
    fact_two_obj[i].pt3[1][0] = 25;
    fact_two_obj[i].pt3[1][1] = 24;
    fact_two_obj[i].pt3[2][0] = 25;
    fact_two_obj[i].pt3[2][1] = 24;
    fact_two_obj[i].pt3[3][0] = 25;
    fact_two_obj[i].pt3[3][1] = 24;
    fact_two_obj[i].pt3[4][0] = 25;
    fact_two_obj[i].pt3[4][1] = 24;
    fact_two_obj[i].pt3[5][0] = 25;
    fact_two_obj[i].pt3[5][1] = 24;
    fact_two_obj[i].pt3[6][0] = 25;
    fact_two_obj[i].pt3[7][0] = 25;
    fact_two_obj[i].pt3[6][1] = 24;
    fact_two_obj[i].pt3[7][1] = 24;
    fact_two_obj[i].pt1[0][0] = -17;
    fact_two_obj[i].pt1[0][1] = -13;
    fact_two_obj[i].pt1[1][1] = 0;
    fact_two_obj[i].pt2[0][0] = 15;
    fact_two_obj[i].pt2[0][1] = -21;
    fact_two_obj[i].pt1[1][0] = -17;
    fact_two_obj[i].pt2[1][0] = 17;
    fact_two_obj[i].pt2[1][1] = 0;
    int n = 1;
    while (1) {
        if (!judge_name(tr(GBK_XUDIANCHIZHU) + QString::number(n, 10)))
            break;
        n++;
    }
    fact_two_obj[i].name = tr(GBK_XUDIANCHIZHU) + QString::number(n, 10);
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].flag = 1;
    fact_two_obj[i].d240 = 6.0;
    fact_two_obj[i].w16 = 0;
    fact_two_obj[i].d256 = 3.0;
    fact_two_obj[i].d264 = 0.0;
    fact_two_obj[i].d232 = 0.0;
    just_obj_no = i;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
#define GBK_XUDIANCHI \
    "\xd0\xee\xb5\xe7\xb3\xd8" /* 蓄电池 */

#define GBK_XUDIANCHI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xd0\xee\xb5\xe7\xb3\xd8\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的蓄电池已经用完了。 */

int VLECanvasView::createXuDianChi()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_XUDIANCHI_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 22;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 20;
    fact_two_obj[i].pt3[0][1] = 19;
    fact_two_obj[i].pt3[1][0] = 20;
    fact_two_obj[i].pt3[1][1] = 19;
    fact_two_obj[i].pt3[2][0] = 20;
    fact_two_obj[i].pt3[2][1] = 19;
    fact_two_obj[i].pt3[3][0] = 20;
    fact_two_obj[i].pt3[3][1] = 19;
    fact_two_obj[i].pt1[0][0] = -16;
    fact_two_obj[i].pt1[0][1] = -18;
    fact_two_obj[i].pt2[0][0] = 12;
    fact_two_obj[i].pt2[0][1] = -16;
    fact_two_obj[i].pt1[1][0] = -6;
    fact_two_obj[i].pt1[1][1] = 0;
    fact_two_obj[i].pt2[1][0] = 6;
    fact_two_obj[i].pt2[1][1] = 0;
    int n = 1;
    while (1) {
        if (!judge_name(tr(GBK_XUDIANCHI) + QString::number(n, 10)))
            break;
        n++;
    }
    fact_two_obj[i].name = tr(GBK_XUDIANCHI) + QString::number(n, 10);
    int jd = jie_dot_no;
    fact_two_obj[i].d240 = 2.0;
    fact_two_obj[i].jd[0] = jd + 1;
    fact_two_obj[i].jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    fact_two_obj[i].jd[2] = jd + 3;
    fact_two_obj[i].flag = 1;
    just_obj_no = i;
    fact_two_obj[i].w16 = 0;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
#define GBK_DIANCHI9V \
    "\xbe\xc5\xb7\xfc\xb5\xe7\xb3\xd8" /* 九伏电池 @0x5D1440 — the 9-volt battery name */

#define GBK_DIANCHI9V_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xbe\xc5\xb7\xfc\xb5\xe7\xb3\xd8" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的九伏电池已经用完了。 @0x5D1420 (已经用完了) */

int VLECanvasView::createDianChi9V()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_DIANCHI9V_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 25;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 10;
    fact_two_obj[i].pt3[0][1] = 20;
    fact_two_obj[i].pt3[1][0] = 10;
    fact_two_obj[i].pt3[1][1] = 20;
    fact_two_obj[i].pt3[2][0] = 20;
    fact_two_obj[i].pt3[2][1] = 10;
    fact_two_obj[i].pt3[3][0] = 20;
    fact_two_obj[i].pt3[3][1] = 10;
    fact_two_obj[i].pt3[4][0] = 10;
    fact_two_obj[i].pt3[4][1] = 20;
    fact_two_obj[i].pt3[5][0] = 10;
    fact_two_obj[i].pt3[5][1] = 20;
    fact_two_obj[i].pt3[6][0] = 20;
    fact_two_obj[i].pt3[6][1] = 10;
    fact_two_obj[i].pt3[7][0] = 20;
    fact_two_obj[i].pt3[7][1] = 10;
    fact_two_obj[i].pt1[0][0] = -4;
    fact_two_obj[i].pt1[0][1] = -17;
    fact_two_obj[i].pt2[0][0] = 4;
    fact_two_obj[i].pt2[0][1] = -17;
    fact_two_obj[i].pt1[1][0] = -4;
    int n = 1;
    fact_two_obj[i].pt1[1][1] = 0;
    fact_two_obj[i].pt2[1][0] = 4;
    fact_two_obj[i].pt2[1][1] = 0;
    while (1) {
        if (!judge_name(tr(GBK_DIANCHI9V) + QString::number(n, 10)))
            break;
        n++;
    }
    fact_two_obj[i].name = tr(GBK_DIANCHI9V) + QString::number(n, 10);
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].flag = 1;
    just_obj_no = i;
    fact_two_obj[i].w16 = 0;
    fact_two_obj[i].d240 = 9.0;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
int VLECanvasView::createPuTongFuTeBiao()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_3_15vbiao[i].w32 == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb7\xfc\xcc\xd8\xb1\xed"
               "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    int n;
    fact_3_15vbiao[i].w4 = m_x;
    fact_3_15vbiao[i].w8 = m_y;
    for (n = 1; judge_name(tr("\xb7\xfc\xcc\xd8\xb1\xed") + QString::number(n, 10)); n++)
        ;
    fact_3_15vbiao[i].name = tr("\xb7\xfc\xcc\xd8\xb1\xed") + QString::number(n, 10);
    fact_3_15vbiao[i].w40 = ++jie_dot_no;
    fact_3_15vbiao[i].w52 = ++jie_dot_no;
    int j;
    fact_3_15vbiao[i].w120 = ++jie_dot_no;
    fact_3_15vbiao[i].w64 = ++jie_dot_no;
    fact_3_15vbiao[i].w76 = ++jie_dot_no;
    fact_3_15vbiao[i].w124 = ++jie_dot_no;
    for (j = 0; j < 500; j++)
        if (dianxian[j].mode == 0)
            break;
    /* never true, see createBianZhuQi */
    if (j > 500) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_DAOXIAN_QUANYONG),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    dianxian[j].mode = 2;
    dianxian[j].w8 = fact_3_15vbiao[i].w52;
    dianxian[j].w12 = fact_3_15vbiao[i].w64;
    just_obj_no = i;
    dianxian[j].w824 = ++jie_dot_no;
    vleYiBiaoPan dlg(YB_FUTEBIAO, parentWidget(), 0);
    if (dlg.exec() == 1) {
        fact_3_15vbiao[i].w32 = dlg.getType();
        initPuTongFuTeBiaoJieXianZhu(i);
        fact_3_15vbiao[i].w36 = 4;
        dingyibl(i, creat_key);
    } else {
        adjust_key = 0;
#ifdef NOAH_HOST_PORT
        dianxian[j].mode = 0;           /* its hidden wire */
#endif
        fact_3_15vbiao[i].w32 = 0;
        adjustObject(0);
    }
    creat_key = 0;
    return 1;
}
int VLECanvasView::createPuTongAnPeiBiao()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_06_3abiao[i].w32 == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb0\xb2\xc5\xe0\xb1\xed\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    int n;
    fact_06_3abiao[i].w4 = m_x;
    fact_06_3abiao[i].w8 = m_y;
    for (n = 1; judge_name(tr("\xb0\xb2\xc5\xe0\xb1\xed") + QString::number(n, 10)); n++)
        ;
    fact_06_3abiao[i].name = tr("\xb0\xb2\xc5\xe0\xb1\xed") + QString::number(n, 10);
    fact_06_3abiao[i].w40 = ++jie_dot_no;
    int j;
    fact_06_3abiao[i].w52 = ++jie_dot_no;
    fact_06_3abiao[i].w120 = ++jie_dot_no;
    fact_06_3abiao[i].w64 = ++jie_dot_no;
    fact_06_3abiao[i].w76 = ++jie_dot_no;
    fact_06_3abiao[i].w124 = ++jie_dot_no;
    for (j = 0; j < 500; j++)
        if (dianxian[j].mode == 0)
            break;
    /* never true, see createBianZhuQi */
    if (j > 500) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_DAOXIAN_QUANYONG),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    dianxian[j].w8 = fact_06_3abiao[i].w52;
    dianxian[j].mode = 2;
    dianxian[j].w12 = fact_06_3abiao[i].w64;
    just_obj_no = i;
    dianxian[j].w824 = ++jie_dot_no;
    vleYiBiaoPan dlg(YB_ANPEIBIAO, parentWidget(), 0);
    if (dlg.exec() == 1) {
        fact_06_3abiao[i].w32 = dlg.getType();
        initPuTongAnPeiBiaoJieXianZhu(i);
        dingyibl(i, creat_key);
    } else {
        adjust_key = 0;
#ifdef NOAH_HOST_PORT
        dianxian[j].mode = 0;           /* its hidden wire */
#endif
        fact_06_3abiao[i].w32 = 0;
        adjustObject(0);
    }
    creat_key = 0;
    return 1;
}
int VLECanvasView::createDianLiuJi()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xc1\xe9\xc3\xf4\xb5\xe7\xc1\xf7\xbc\xc6"
               "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    int n = 1;
    fact_two_obj[i].type = 52;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 30;
    fact_two_obj[i].pt3[1][0] = 30;
    fact_two_obj[i].pt3[0][1] = 27;
    fact_two_obj[i].pt3[1][1] = 27;
    while (1) {
        if (!judge_name(tr("\xc1\xe9\xc3\xf4\xb5\xe7\xc1\xf7\xbc\xc6") + QString::number(n, 10)))
            break;
        n++;
    }
    fact_two_obj[i].name = tr("\xc1\xe9\xc3\xf4\xb5\xe7\xc1\xf7\xbc\xc6") + QString::number(n, 10);
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].d232 = 95.0;
    fact_two_obj[i].d256 = 1.0;
    just_obj_no = i;
    fact_two_obj[i].w16 = 0;
    vleYiBiaoPan dlg(YB_LINGMINDIANLIUJI, parentWidget(), 0);
    if (dlg.exec() == 1) {
        fact_two_obj[i].flag = dlg.getType();
        if (fact_two_obj[i].flag == 1) {
            fact_two_obj[i].pt1[0][0] = -18;
            fact_two_obj[i].pt1[0][1] = 25;
            fact_two_obj[i].pt2[0][0] = 17;
            fact_two_obj[i].pt2[0][1] = 25;
            fact_two_obj[i].pt1[1][0] = -18;
            fact_two_obj[i].pt1[1][1] = 25;
            fact_two_obj[i].pt2[1][0] = 17;
            fact_two_obj[i].pt2[1][1] = 25;
        } else if (fact_two_obj[i].flag == 2) {
            fact_two_obj[i].pt1[0][0] = 17;
            fact_two_obj[i].pt1[0][1] = 25;
            fact_two_obj[i].pt2[0][0] = -18;
            fact_two_obj[i].pt2[0][1] = 25;
            fact_two_obj[i].pt1[1][0] = 17;
            fact_two_obj[i].pt1[1][1] = 25;
            fact_two_obj[i].pt1[2][0] = 17;
            fact_two_obj[i].pt2[1][0] = -18;
            fact_two_obj[i].pt2[1][1] = 25;
            fact_two_obj[i].pt1[2][1] = 25;
            fact_two_obj[i].pt2[2][0] = -18;
            fact_two_obj[i].pt2[2][1] = 25;
        }
        dingyibl(i, creat_key);
        bmp_fact_two_obj[i] = new QImage;
    } else {
        adjust_key = 0;
        fact_two_obj[i].flag = 0;
        adjustObject(0);
    }
    creat_key = 0;
    return 1;
}
#define GBK_SHUZIOUMUBIAO \
    "\xca\xfd\xd7\xd6\xc5\xb7\xc4\xb7\xb1\xed" /* 数字欧姆表 @0x5CE12C — the digital ohmmeter name */

#define GBK_SHUZIOUMUBIAO_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xca\xfd\xd7\xd6\xc5\xb7\xc4\xb7\xb1\xed" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的数字欧姆表已经用完了。 @0x5D14D4 (已经用完了) */

int VLECanvasView::createShuZiOuMuBiao()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_SHUZIOUMUBIAO_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 53;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 18;
    fact_two_obj[i].pt3[0][1] = 17;
    fact_two_obj[i].pt1[0][0] = -8;
    fact_two_obj[i].pt1[0][1] = 15;
    fact_two_obj[i].pt2[0][0] = 9;
    fact_two_obj[i].pt2[0][1] = 15;
    fact_two_obj[i].pt1[1][0] = -8;
    fact_two_obj[i].pt1[1][1] = 15;
    fact_two_obj[i].pt2[1][0] = 9;
    fact_two_obj[i].pt2[1][1] = 15;
    int n = 1;
    while (1) {
        if (!judge_name(tr(GBK_SHUZIOUMUBIAO) + QString::number(n, 10)))
            break;
        n++;
    }
    fact_two_obj[i].name = tr(GBK_SHUZIOUMUBIAO) + QString::number(n, 10);
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].flag = 1;
    fact_two_obj[i].d240 = 1.0;
    just_obj_no = i;
    fact_two_obj[i].w16 = 0;
    fact_two_obj[i].d232 = 10.0;
    QImage* img = new QImage;
    bmp_fact_two_obj[i] = img;
    *img = bmp_oumubiao.copy();
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
#define GBK_WANYONGBIAO \
    "\xcd\xf2\xd3\xc3\xb1\xed" /* 万用表 @0x5D1114 — the multimeter name */

#define GBK_WANYONGBIAO_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xcd\xf2\xd3\xc3\xb1\xed" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的万用表已经用完了。 @0x5D10F4 */

int VLECanvasView::createWanYongBiao()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_WANYONGBIAO_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 54;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 78;
    fact_two_obj[i].pt3[0][1] = 80;
    fact_two_obj[i].pt3[1][0] = 78;
    fact_two_obj[i].pt3[1][1] = 80;
    fact_two_obj[i].pt3[2][0] = 78;
    fact_two_obj[i].pt3[2][1] = 80;
    fact_two_obj[i].pt3[3][0] = 78;
    fact_two_obj[i].pt3[3][1] = 80;
    fact_two_obj[i].pt3[4][0] = 78;
    fact_two_obj[i].pt3[4][1] = 80;
    fact_two_obj[i].pt3[5][0] = 78;
    fact_two_obj[i].pt3[5][1] = 80;
    fact_two_obj[i].pt3[6][0] = 78;
    fact_two_obj[i].pt3[6][1] = 80;
    fact_two_obj[i].pt3[7][0] = 78;
    fact_two_obj[i].pt3[7][1] = 80;
    fact_two_obj[i].pt1[0][0] = 74;
    fact_two_obj[i].pt1[0][1] = 33;
    fact_two_obj[i].pt2[0][0] = 74;
    fact_two_obj[i].pt2[0][1] = 60;
    fact_two_obj[i].pt1[1][0] = 74;
    fact_two_obj[i].pt1[1][1] = 33;
    fact_two_obj[i].pt2[1][0] = 74;
    fact_two_obj[i].pt2[1][1] = 60;
    fact_two_obj[i].name = tr(GBK_WANYONGBIAO);
    int jd = jie_dot_no;
    fact_two_obj[i].d256 = 6.0;
    fact_two_obj[i].flag = 1;
    fact_two_obj[i].d240 = 0.0;
    fact_two_obj[i].jd[1] = jd + 2;
    fact_two_obj[i].d232 = 0.0;
    jie_dot_no = jd + 3;
    fact_two_obj[i].jd[2] = jd + 3;
    fact_two_obj[i].w16 = 1;
    just_obj_no = i;
    fact_two_obj[i].jd[0] = jd + 1;
    creat_key = 0;
    QImage* img = new QImage;
    bmp_fact_two_obj[i] = img;
    *img = bmp_wanyongbiao.copy();
    return 1;
}
int VLECanvasView::createWeiAnBiao()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xc1\xe9\xc3\xf4\xb5\xe7\xc1\xf7\xbc\xc6"
               "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 55;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].pt3[1][1] = 27;
    fact_two_obj[i].pt3[0][0] = 30;
    fact_two_obj[i].pt3[0][1] = 27;
    fact_two_obj[i].pt3[1][0] = 30;
    fact_two_obj[i].y = m_y;
    int n = 1;
    while (1) {
        if (!judge_name(tr("\xce\xa2\xb0\xb2\xb1\xed") + QString::number(n, 10)))
            break;
        n++;
    }
    fact_two_obj[i].name = tr("\xce\xa2\xb0\xb2\xb1\xed") + QString::number(n, 10);
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].d240 = 0.0;
    fact_two_obj[i].d232 = 100.0;
    fact_two_obj[i].d256 = 1.0;
    just_obj_no = i;
    vleYiBiaoPan dlg(YB_WEIANBIAO, parentWidget(), 0);
    if (dlg.exec() != 1) {
        fact_two_obj[i].flag = 0;
        adjust_key = 0;
        adjustObject(0);
    } else {
        fact_two_obj[i].flag = dlg.getType();
        initWeiAnBiaoJieXianZhu(i);
        QImage* img = new QImage;
        bmp_fact_two_obj[i] = img;
        if (fact_two_obj[i].flag == 1)
            *img = bmp_haoanbiao.copy();
        else if (fact_two_obj[i].flag == 2)
            *img = bmp_haoanbiao2.copy();
        dingyibl(i, creat_key);
    }
    creat_key = 0;
    return 1;
}
#define GBK_XINHAODENG \
    "\xd0\xc5\xba\xc5\xb5\xc6" /* 信号灯 @0x5D1658 — the signal lamp name */

#define GBK_XINHAODENG_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xd0\xc5\xba\xc5\xb5\xc6" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的信号灯已经用完了。 @0x5D1638 (已经用完了) */

int VLECanvasView::createXinHaoDeng()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_XINHAODENG_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 61;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 20;
    fact_two_obj[i].pt3[0][1] = 9;
    fact_two_obj[i].pt3[1][0] = 20;
    fact_two_obj[i].pt3[1][1] = 9;
    fact_two_obj[i].pt3[2][0] = 9;
    fact_two_obj[i].pt3[2][1] = 20;
    fact_two_obj[i].pt3[3][0] = 9;
    fact_two_obj[i].pt3[3][1] = 20;
    fact_two_obj[i].pt3[4][0] = 20;
    fact_two_obj[i].pt3[4][1] = 9;
    fact_two_obj[i].pt3[5][0] = 20;
    fact_two_obj[i].pt3[5][1] = 9;
    fact_two_obj[i].pt3[6][0] = 9;
    fact_two_obj[i].pt3[6][1] = 20;
    fact_two_obj[i].pt3[7][0] = 9;
    fact_two_obj[i].pt3[7][1] = 20;
    fact_two_obj[i].pt1[0][0] = -20;
    fact_two_obj[i].pt1[0][1] = 0;
    fact_two_obj[i].pt2[0][0] = 20;
    fact_two_obj[i].pt2[0][1] = 0;
    fact_two_obj[i].pt1[1][0] = -12;
    fact_two_obj[i].pt1[1][1] = 0;
    fact_two_obj[i].pt2[1][0] = 10;
    fact_two_obj[i].pt2[1][1] = 0;
    int n = 1;
    while (1) {
        if (!judge_name(tr(GBK_XINHAODENG) + QString::number(n, 10)))
            break;
        n++;
    }
    fact_two_obj[i].name = tr(GBK_XINHAODENG) + QString::number(n, 10);
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].flag = 1;
    fact_two_obj[i].w16 = 0;
    fact_two_obj[i].d232 = 1.0;
    fact_two_obj[i].d256 = 0.1;
    fact_two_obj[i].d264 = 1.0;
    just_obj_no = i;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}

#define GBK_DIANLING \
    "\xb5\xe7\xc1\xe5" /* 电铃 @0x5D1630 — the electric bell name */

#define GBK_DIANLING_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xe7\xc1\xe5" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的电铃已经用完了。 @0x5D1614 */

int VLECanvasView::createDianLing()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_DIANLING_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 62;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 21;
    fact_two_obj[i].pt3[0][1] = 22;
    fact_two_obj[i].pt3[1][0] = 21;
    fact_two_obj[i].pt3[1][1] = 22;
    fact_two_obj[i].pt3[2][0] = 22;
    fact_two_obj[i].pt3[2][1] = 21;
    fact_two_obj[i].pt3[3][0] = 22;
    fact_two_obj[i].pt3[3][1] = 21;
    fact_two_obj[i].pt3[4][0] = 21;
    fact_two_obj[i].pt3[4][1] = 22;
    fact_two_obj[i].pt3[5][0] = 21;
    fact_two_obj[i].pt3[5][1] = 22;
    fact_two_obj[i].pt3[6][0] = 22;
    fact_two_obj[i].pt3[6][1] = 21;
    fact_two_obj[i].pt3[7][0] = 22;
    fact_two_obj[i].pt3[7][1] = 21;
    fact_two_obj[i].pt1[0][0] = -14;
    fact_two_obj[i].pt1[0][1] = -19;
    fact_two_obj[i].pt2[0][0] = 15;
    fact_two_obj[i].pt2[0][1] = -19;
    fact_two_obj[i].pt1[1][0] = -9;
    fact_two_obj[i].pt1[1][1] = 0;
    fact_two_obj[i].pt2[1][0] = 8;
    fact_two_obj[i].pt2[1][1] = 0;
    int n = 1;
    while (1) {
        if (!judge_name(tr(GBK_DIANLING) + QString::number(n, 10)))
            break;
        n++;
    }
    fact_two_obj[i].name = tr(GBK_DIANLING) + QString::number(n, 10);
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].flag = 1;
    fact_two_obj[i].w16 = 0;
    fact_two_obj[i].d232 = 20.0;
    fact_two_obj[i].d256 = 0.5;
    just_obj_no = i;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}


#define GBK_DIANCI_JIDIANQI \
    "\xb5\xe7\xb4\xc5\xbc\xcc\xb5\xe7\xc6\xf7" /* 电磁继电器 @0x5CE9FC */

#define GBK_DIANCI_JIDIANQI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xe7\xb4\xc5\xbc\xcc" \
    "\xb5\xe7\xc6\xf7\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb" \
    "\xa1\xa3" /* 实验室中的电磁继电器已经用完了。 @0x5D1244 */


int VLECanvasView::createJiDianQi()
{
    int i;
    for (i = 0; i < 50; i++)
        if (fact_dcjdq[i].w12 == 0)
            break;
    if (i >= 49) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_DIANCI_JIDIANQI_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_dcjdq[i].w4 = m_x;
    fact_dcjdq[i].w8 = m_y;
    fact_dcjdq[i].name = tr(GBK_DIANCI_JIDIANQI);
    just_obj_no = i;
    fact_dcjdq[i].w40 = ++jie_dot_no;
    fact_dcjdq[i].w52 = ++jie_dot_no;
    fact_dcjdq[i].w64 = ++jie_dot_no;
    fact_dcjdq[i].w68 = ++jie_dot_no;
    fact_dcjdq[i].w80 = ++jie_dot_no;
    fact_dcjdq[i].w92 = ++jie_dot_no;
    fact_dcjdq[i].d24 = 1.0;
    fact_dcjdq[i].w20 = 0;
    fact_dcjdq[i].d32 = 0.1;
    fact_dcjdq[i].w12 = 1;
    creat_key = 0;
    return 1;
}
#define GBK_SHUIWEIJI \
    "\xcb\xae\xce\xbb\xbc\xc6" /* 水位计 @0x5D160C — the water-level gauge name */

#define GBK_SHUIWEIJI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xcb\xae\xce\xbb\xbc\xc6" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的水位计已经用完了。 @0x5D15EC (已经用完了) */

int VLECanvasView::createShuiWeiJi()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 199) {                    /* vendor: 199 here, not 198 */
        NK2MessageBox::warning(this, QString(""), tr(GBK_SHUIWEIJI_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    int n = 1;
    while (1) {
        if (!judge_name(tr(GBK_SHUIWEIJI) + QString::number(n, 10)))
            break;
        n++;
    }
    fact_two_obj[i].name = tr(GBK_SHUIWEIJI) + QString::number(n, 10);
    /* vendor: the type and palette stores follow the name (after the
     * judge_name loop); only x/y come before it */
    fact_two_obj[i].type = 84;
    fact_two_obj[i].pt3[0][0] = 26;
    fact_two_obj[i].pt3[0][1] = 36;
    fact_two_obj[i].pt3[1][0] = 26;
    fact_two_obj[i].pt3[1][1] = 36;
    fact_two_obj[i].pt3[2][0] = 36;
    fact_two_obj[i].pt3[2][1] = 26;
    fact_two_obj[i].pt3[3][0] = 36;
    fact_two_obj[i].pt3[3][1] = 26;
    fact_two_obj[i].pt3[4][0] = 26;
    fact_two_obj[i].pt3[4][1] = 36;
    fact_two_obj[i].pt3[5][0] = 26;
    fact_two_obj[i].pt3[5][1] = 26;
    fact_two_obj[i].pt3[6][0] = 36;
    fact_two_obj[i].pt3[6][1] = 26;
    fact_two_obj[i].pt3[7][0] = 36;
    fact_two_obj[i].pt3[7][1] = 26;
    fact_two_obj[i].pt1[0][0] = -11;
    fact_two_obj[i].pt1[0][1] = -34;
    fact_two_obj[i].pt2[0][0] = 11;
    fact_two_obj[i].pt2[0][1] = -34;
    fact_two_obj[i].pt1[1][0] = -11;
    fact_two_obj[i].pt1[1][1] = -34;
    fact_two_obj[i].pt2[1][0] = 11;
    fact_two_obj[i].pt2[1][1] = -34;
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].flag = 1;
    fact_two_obj[i].w16 = 1;
    fact_two_obj[i].d232 = 1e-80;
    fact_two_obj[i].d256 = 2.0;
    fact_two_obj[i].d264 = 9.0;
    just_obj_no = i;
    creat_key = 0;
    QImage* img = new QImage;
    bmp_fact_two_obj[i] = img;
    *img = bmp_shuiweiji.copy();
    return 1;
}
#define GBK_WENDUJI \
    "\xce\xc2\xb6\xc8\xbc\xc6" /* 温度计 @0x5D15E4 — the thermometer name */

#define GBK_WENDUJI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xce\xc2\xb6\xc8\xbc\xc6" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的温度计已经用完了。 @0x5D15C4 (已经用完了) */

int VLECanvasView::createWenDuJi()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 199) {                    /* vendor: 199 here, not 198 */
        NK2MessageBox::warning(this, QString(""), tr(GBK_WENDUJI_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    int n = 1;
    while (1) {
        if (!judge_name(tr(GBK_WENDUJI) + QString::number(n, 10)))
            break;
        n++;
    }
    fact_two_obj[i].name = tr(GBK_WENDUJI) + QString::number(n, 10);
    /* vendor: the type and palette stores follow the name (after the
     * judge_name loop); only x/y come before it */
    fact_two_obj[i].type = 85;
    fact_two_obj[i].pt3[0][0] = 26;
    fact_two_obj[i].pt3[0][1] = 69;
    fact_two_obj[i].pt3[1][0] = 26;
    fact_two_obj[i].pt3[1][1] = 69;
    fact_two_obj[i].pt3[2][0] = 69;
    fact_two_obj[i].pt3[2][1] = 26;
    fact_two_obj[i].pt3[3][0] = 69;
    fact_two_obj[i].pt3[3][1] = 26;
    fact_two_obj[i].pt3[4][0] = 26;
    fact_two_obj[i].pt3[4][1] = 69;
    fact_two_obj[i].pt3[5][0] = 26;
    fact_two_obj[i].pt3[5][1] = 26;
    fact_two_obj[i].pt3[6][0] = 69;
    fact_two_obj[i].pt3[6][1] = 26;
    fact_two_obj[i].pt3[7][0] = 69;
    fact_two_obj[i].pt3[7][1] = 26;
    fact_two_obj[i].pt1[0][0] = 26;
    fact_two_obj[i].pt1[0][1] = -55;
    fact_two_obj[i].pt2[0][0] = 26;
    fact_two_obj[i].pt2[0][1] = 57;
    fact_two_obj[i].pt1[1][0] = 26;
    fact_two_obj[i].pt1[1][1] = -55;
    fact_two_obj[i].pt2[1][0] = 26;
    fact_two_obj[i].pt2[1][1] = 57;
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].flag = 1;
    fact_two_obj[i].w16 = 1;
    fact_two_obj[i].d232 = 1e-80;
    fact_two_obj[i].d256 = -15.0;
    fact_two_obj[i].d264 = 25.0;
    just_obj_no = i;
    creat_key = 0;
    QImage* img = new QImage;
    bmp_fact_two_obj[i] = img;
    *img = bmp_wenduji.copy();
    return 1;
}
#define GBK_XIANQUAN_CHITIE \
    "\xcf\xdf\xc8\xa6\xd3\xeb\xb4\xc5\xcc\xfa" /* 线圈与磁铁 @0x5CE6C0 — the coil-and-magnet name */

#define GBK_XIANQUAN_CHITIE_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xcf\xdf\xc8\xa6\xba\xcd\xb4\xc5\xcc\xfa" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中线圈和磁铁已经用完了。 @0x5D12CC — note: 实验室中 (no 的)
     * and 和 (not 与) — the vendor's literal wording */

int VLECanvasView::createXianQuanChiTie()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_XIANQUAN_CHITIE_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 91;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 22;
    fact_two_obj[i].pt3[0][1] = 22;
    fact_two_obj[i].pt3[1][0] = 22;
    fact_two_obj[i].pt3[1][1] = 22;
    fact_two_obj[i].pt3[2][0] = 22;
    fact_two_obj[i].pt3[2][1] = 22;
    fact_two_obj[i].pt3[3][0] = 22;
    fact_two_obj[i].pt3[3][1] = 22;
    fact_two_obj[i].pt3[4][0] = 22;
    fact_two_obj[i].pt3[4][1] = 22;
    fact_two_obj[i].pt3[5][0] = 22;
    fact_two_obj[i].pt3[5][1] = 22;
    fact_two_obj[i].pt3[6][0] = 22;
    fact_two_obj[i].pt3[6][1] = 22;
    fact_two_obj[i].pt3[7][0] = 22;
    fact_two_obj[i].pt3[7][1] = 22;
    fact_two_obj[i].pt1[0][0] = 20;
    fact_two_obj[i].pt1[0][1] = -15;
    fact_two_obj[i].pt2[0][0] = 20;
    fact_two_obj[i].pt2[0][1] = 11;
    fact_two_obj[i].pt1[1][0] = 20;
    fact_two_obj[i].pt1[1][1] = -15;
    fact_two_obj[i].pt2[1][0] = 20;
    fact_two_obj[i].pt2[1][1] = 11;
    fact_two_obj[i].name = tr(GBK_XIANQUAN_CHITIE);
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].w16 = 0;
    fact_two_obj[i].flag = 1;
    fact_two_obj[i].d240 = 0.0;
    fact_two_obj[i].d232 = 1.0;
    fact_two_obj[i].d264 = 6.0;
    fact_two_obj[i].d256 = 98.0;
    just_obj_no = i;
    fact_two_obj[i].d272 = 6.0;
    creat_key = 0;
    QImage* img = new QImage;
    bmp_fact_two_obj[i] = img;
    *img = bmp_xianquan0.copy();
    return 1;
}
#define GBK_DEVICE_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xc6\xf7\xbc\xfe" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"

#define GBK_ZHILIU_DIANDONGJI \
    "\xd6\xb1\xc1\xf7\xb5\xe7\xb6\xaf\xbb\xfa" /* 直流电动机 @0x5D12AC */

int VLECanvasView::createZhiLiuDianDongJi()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_DEVICE_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 94;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 41;
    fact_two_obj[i].pt3[0][1] = 28;
    fact_two_obj[i].pt3[1][0] = 41;
    fact_two_obj[i].pt3[1][1] = 28;
    fact_two_obj[i].pt3[2][0] = 41;
    fact_two_obj[i].pt3[2][1] = 28;
    fact_two_obj[i].pt3[3][0] = 41;
    fact_two_obj[i].pt3[3][1] = 28;
    fact_two_obj[i].pt3[4][0] = 41;
    fact_two_obj[i].pt3[4][1] = 28;
    fact_two_obj[i].pt3[5][0] = 41;
    fact_two_obj[i].pt3[5][1] = 28;
    fact_two_obj[i].pt3[6][0] = 41;
    fact_two_obj[i].pt3[6][1] = 28;
    fact_two_obj[i].pt3[7][0] = 41;
    fact_two_obj[i].pt3[7][1] = 28;
    fact_two_obj[i].pt1[0][0] = 1;
    fact_two_obj[i].pt1[0][1] = 36;
    fact_two_obj[i].pt2[0][0] = -6;
    fact_two_obj[i].pt2[0][1] = 47;
    fact_two_obj[i].pt1[1][0] = 1;
    fact_two_obj[i].pt1[1][1] = 36;
    fact_two_obj[i].pt2[1][0] = -6;
    fact_two_obj[i].pt2[1][1] = 47;
    fact_two_obj[i].name = tr(GBK_ZHILIU_DIANDONGJI);
    int jd = jie_dot_no;
    fact_two_obj[i].jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    fact_two_obj[i].flag = 1;
    fact_two_obj[i].d232 = 1.0;
    fact_two_obj[i].d272 = 0.0;
    fact_two_obj[i].w16 = 0;
    fact_two_obj[i].d240 = 0.0;
    fact_two_obj[i].jd[2] = jd + 3;
    fact_two_obj[i].d256 = 0.0;
    fact_two_obj[i].d264 = 5.0;
    fact_two_obj[i].jd[0] = jd + 1;
    just_obj_no = i;
    creat_key = 0;
    QImage* img = new QImage;           /* a blank picture */
    m_faDianJiNum++;                  /* +580 */
    bmp_fact_two_obj[i] = img;
    return 1;
}

#define GBK_ZHILIU_FADIANJI \
    "\xd6\xb1\xc1\xf7\xb7\xa2\xb5\xe7\xbb\xfa" /* 直流发电机 @0x5CE904 */

int VLECanvasView::createZhiLiuFaDianJi()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_DEVICE_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 95;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 41;
    fact_two_obj[i].pt3[0][1] = 28;
    fact_two_obj[i].pt3[1][0] = 41;
    fact_two_obj[i].pt3[1][1] = 28;
    fact_two_obj[i].pt3[2][0] = 41;
    fact_two_obj[i].pt3[2][1] = 28;
    fact_two_obj[i].pt3[3][0] = 41;
    fact_two_obj[i].pt3[3][1] = 28;
    fact_two_obj[i].pt3[4][0] = 41;
    fact_two_obj[i].pt3[4][1] = 28;
    fact_two_obj[i].pt3[5][0] = 41;
    fact_two_obj[i].pt3[5][1] = 28;
    fact_two_obj[i].pt3[6][0] = 41;
    fact_two_obj[i].pt3[6][1] = 28;
    fact_two_obj[i].pt1[0][0] = 1;
    fact_two_obj[i].pt3[7][0] = 41;
    fact_two_obj[i].pt3[7][1] = 28;
    fact_two_obj[i].pt1[1][0] = 1;
    fact_two_obj[i].pt1[0][1] = 36;
    fact_two_obj[i].pt2[0][0] = -6;
    fact_two_obj[i].pt2[0][1] = 47;
    fact_two_obj[i].pt1[1][1] = 36;
    fact_two_obj[i].pt2[1][0] = -6;
    fact_two_obj[i].pt2[1][1] = 47;
    fact_two_obj[i].name = tr(GBK_ZHILIU_FADIANJI);
    fact_two_obj[i].w16 = 0;
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].d240 = 0.0;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].flag = 1;
    fact_two_obj[i].d256 = 0.0;
    fact_two_obj[i].d264 = 5.0;
    fact_two_obj[i].d232 = 1.0;
    fact_two_obj[i].d272 = 5.0;
    just_obj_no = i;
    creat_key = 0;
    QImage* img = new QImage;
    m_faDianJiNum++;
    bmp_fact_two_obj[i] = img;
    return 1;
}
int VLECanvasView::createZhuShi()
{
    int i;
    for (i = 0; i < 100; i++)
        if (zhu_shi_s[i].flag == 0)
            break;
    if (i >= 98) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xc4\xfa\xd2\xd1\xbe\xad\xca\xb9\xd3\xc3\xcd\xea\xc1\xcb" "100"
               "\xb8\xf6\xd7\xa2\xca\xcd\xbf\xf0\xa1\xa3"),   /* 您已经使用完了100个注释筐。 (sic) */
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    zhu_shi_s[i].flag = 0;
    zhu_shi_s[i].lines.clear();
    zhu_shi_s[i].x = m_x;
    zhu_shi_s[i].y = m_y;
    just_obj_no = i;
    vleNoteEdit dlg(parentWidget(), "");
    dlg.exec();
    creat_key = 0;
    return 1;
}

#define GBK_JIULIUFADIANJI \
    "\xbd\xbb\xc1\xf7\xb7\xa2\xb5\xe7\xbb\xfa" /* 交流发电机 @0x5CE8F8 */


#define GBK_ERJI_GUAN \
    "\xb6\xfe\xbc\xab\xb9\xdc" /* 二极管 @0x5D1268 — the diode name */

#define GBK_ERJI_GUAN_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb6\xfe\xbc\xab" \
    "\xb9\xdc\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb" \
    "\xa1\xa3" /* 实验室中的二极管已经用完了。 @0x5D121C */

#define GBK_HEIHEZI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xba\xda\xba\xd0" \
    "\xd7\xd3\xd2\xd1\xbe\xad\xca\xb9\xd3\xc3\xcd\xea\xc1\xcb" \
    "\xa1\xa3" /* 实验中的黑盒子已经使用完了。 @0x5D11E0 */

int VLECanvasView::createHeiHeZi()
{
    int i;
    for (i = 0; i < 100; i++)
        if (heihezi[i].w0 == 0)       /* the in-use flag */
            break;
    if (i >= 100) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_HEIHEZI_FULL),
                               QString::null, QString::null, QString::null,
                               0, -1);
        return 0;   /* traced 2026-12-18 (0x5324DC: move v0,zero) */
    }
    make_heihezi = 1;
    heihezi_x1 = m_x;      /* +584 — raw */
    heihezi_y1 = m_y;      /* +588 — raw */
    old_x = m_x;
    old_y = m_y;
    return 1;
}
extern QString VLE_PICTURE_DIR;   /* vlfile.cpp, 0x6484AC */
int VLECanvasView::createTuPian()
{
    int i;
    for (i = 0; i < 200; i++)
        if (pic[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xc4\xfa\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0"
               "\xb5\xc4\xcd\xbc\xc6\xac\xb6\xd4\xcf\xf3\xa1\xa3"),   /* 您已经用完了实验室中的图片对象。 */
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    NMFileBrowser* fb = new NMFileBrowser(this, 0, TRUE, 0);
    fb->setMultiSelection(FALSE);
    fb->changeCaption(tr("\xd1\xa1\xd4\xf1\xcd\xbc\xc6\xac"));   /* 选择图片 */
    fb->setDir(VLE_PICTURE_DIR);
    fb->setNameFilter(QString("*.bmp;*.png;*.gif;*.jpg"));
    if (fb->exec(FALSE) == 1) {
        QString path = ((NMFileItem*)fb->selectedItem())->getFilePath();
        QImage* img = new QImage;
        pic[i].img = img;
        img->load(path, 0);
        pic[i].flag = 1;
        pic[i].x = m_x;
        pic[i].y = m_y;
        just_obj_no = i;
    } else {
        adjust_key = 0;
        adjustObject(0);
    }
    delete fb;
    creat_key = 0;
    return 1;
}

void VLECanvasView::changePictureOrSymbol()
{
    if (show_sign == 0)
        show_sign = 1;
    else
        show_sign = 0;
    for (int i = 0; i < 200; i++) {
        if (fact_two_obj[i].flag == 0)   /* +8 */
            break;
        make_fact_two_obj_pic(i);
    }
    redraw();   /* the tail @0x526884 */
}

void VLECanvasView::update_t()
{
    /* @0x52f464 (508 B). The program clock: dt = (clock() - the float
     * base at this+612) / 1000000.0f (de+7132 = 0x5D1BDC; the earlier
     * "2.0f" note read 0x5D1BD8), i.e. seconds. dt is added to the time
     * variable myallbl.b[0] (its value text, via toDouble and
     * QString::number 'g' 6) and to the double at +376 of every live
     * fun_graph record (flag +68, at most 10). Then the base becomes
     * the new clock() and stepRepaint() is emitted. The vendor's
     * a0 = fun_graph+3908 is the loop's end pointer. Checked against
     * the disassembly only. */
    float now = (float)clock();
    float dt = (now - m_clock) / 1000000.0f;
    myallbl.b[0].value = QString::number(myallbl.b[0].value.toDouble() + dt);
    for (int n = 0; n < 10; n++) {
        if (fun_graph[n].inUse == 0)
            break;
        fun_graph[n].t += dt;
    }
    m_clock = now;
    stepRepaint();
}

void VLECanvasView::haveAdjustedObject()
{
    /* @0x5233a8 (908 B). Clamps the pen position into the canvas, then
     * moves the object that adjust_key selects to it (minus d_x/d_y). Keys
     * that are not listed do nothing. An older note here called the
     * 41/51/1000/4000 cases unreachable: it misread the branch at 0x523438,
     * and all of them are live (keys >= 86 go to 0x5234a8). */
   /* +584 — raw584 */
   /* +588 — raw588 */
    moving = 0;
    if (m_x <= 0) m_x = 10;
    if (m_y <= 0) m_y = 10;
    if (m_x >= width()) m_x = width() - 10;     /* crect @+76 */
    if (m_y >= height()) m_y = height() - 10;
    switch (adjust_key) {
    case 81:
        fact_dcjdq[just_obj_no].w4 = m_x - d_x;
        fact_dcjdq[just_obj_no].w8 = m_y - d_y;
        break;
    case 1000:
        zhu_shi_s[just_obj_no].x = m_x - d_x;
        zhu_shi_s[just_obj_no].y = m_y - d_y;
        break;
    case 4000:
        pic[just_obj_no].x = m_x - d_x;
        pic[just_obj_no].y = m_y - d_y;
        break;
    case 1: case 2: case 4: case 5: case 6: case 7: case 8:
    case 13: case 14: case 21: case 22: case 23: case 24: case 25:
    case 52: case 53: case 54: case 55: case 61: case 62:
    case 82: case 83: case 84: case 85:
    case 91: case 92: case 93: case 94: case 95:
        fact_two_obj[just_obj_no].x = m_x - d_x;
        fact_two_obj[just_obj_no].y = m_y - d_y;
        break;
    case 12:
        fact_hdbzq[just_obj_no].w4 = m_x - d_x;
        fact_hdbzq[just_obj_no].w8 = m_y - d_y;
        break;
    case 41:
        fact_3_15vbiao[just_obj_no].w4 = m_x - d_x;
        fact_3_15vbiao[just_obj_no].w8 = m_y - d_y;
        break;
    case 51:
        fact_06_3abiao[just_obj_no].w4 = m_x - d_x;
        fact_06_3abiao[just_obj_no].w8 = m_y - d_y;
        break;
    case 71:
        fact_ddszkg[just_obj_no].w4 = m_x - d_x;
        fact_ddszkg[just_obj_no].w8 = m_y - d_y;
        break;
    }
}

/* The VLStorage pair — defined in vlfile.cpp (the VLStorage round —
 * saveDataToFile @0x464860 1108/1096, readDataFromFile @0x46583C
 * 2416/2060 — both reconstructed there; the externs here link). */
void readDataFromFile(const QString& path, QStringList& list);
void saveDataToFile(const QString& path, QStringList& list);

void VLECanvasView::saveToFile(const QString& listFile, const char* blobFile)
{
    if (blobFile) {
        FILE* f1 = fopen(NOAH_PATH_C( blobFile ), "wb");
        long size = 0;
        char tmp[16] = "/tmp/tmpimg.png";
        if (f1) {
            for (int i = 0; i < 200; i++) {
                if (pic[i].flag == 0)
                    break;
                pic[i].img->save(QString(tmp), "PNG");
                FILE* f2 = fopen(NOAH_PATH_C( tmp ), "rb");
                if (!f2)
                    break;
                fseek(f2, 0, SEEK_END);
                size = ftell(f2);
                fseek(f2, 0, SEEK_SET);
                unsigned char* buf = (unsigned char*)malloc(size);
                if (!buf)
                    break;
                fread(buf, size, 1, f2);
                fclose(f2);
                fwrite(&size, 4, 1, f1);         /* the size prefix */
                fwrite(buf, size, 1, f1);        /* the image bytes */
                free(buf);
            }
            fclose(f1);
            remove(NOAH_PATH_C( tmp ));
        }
    }
    /* THE TAIL @0x541d08 */
    QStringList list;
    saveDataList(list);
    saveDataToFile(listFile, list);
    m_bgFlag = 0;
}

void VLECanvasView::openFromFile(const QString& listFile, const char* blobFile)
{
    free_all_data();
    new_all_data();
    dianxian_lian1 = 0;
    dianxian[just_obj_no].w816 = 0;
    auto_make_dotxy();
    m_original.resize(0, 0);
    QStringList list;
    readDataFromFile(listFile, list);
    readDataList(list);
    if (blobFile) {
        FILE* f = fopen(NOAH_PATH_C( blobFile ), "rb");
        int size = 0;
        if (f) {
            for (int k = 0; k < 200; k++) {
                if (pic[k].flag == 0)
                    break;
                pic[k].img = new QImage;
                size = 0;
                fread(&size, 4, 1, f);
                unsigned char* buf = (unsigned char*)malloc(size);
                if (!buf)
                    break;
                fread(buf, size, 1, f);
                pic[k].img->loadFromData(buf, size, "PNG");
                free(buf);
            }
            fclose(f);
        }
    }
    auto_make_dotxy();
    doing();
    m_bgFlag = 0;
    first_do = 1;
    redraw();
}

void VLECanvasView::readDataList(QStringList& list)
{
    int i, maxTrack, cur, n, m, j;
    QString tmp;
    QString head = list[0];
    int len = head.length();
    int pos = head.findRev('V', -1, true);
    float ver = head.right(len - pos - 1).toFloat(0);
    if (ver > 2.1) {
        NK2MessageBox::warning(this, QString(""),
                               tr("\xce\xc4\xbc\xfe\xb0\xe6\xb1\xbe\xb9\xfd\xb8\xdf\xa3\xac\xc7\xeb\xc9\xfd\xbc\xb6\xb3\xcc\xd0\xf2"),
                               QString::null, QString::null, QString::null);
        return;
    }
    tmp = list[2];
    n = tmp.toInt(0, 10);
    cur = 3;
    maxTrack = 0;
    for (i = 0; i < n; i++) {
        tmp = list[cur];
        cur++;
        fact_two_obj[i].name = tmp;
        tmp = list[cur];
        cur++;
        fact_two_obj[i].type = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_two_obj[i].flag = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_two_obj[i].show = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_two_obj[i].w16 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_two_obj[i].x = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_two_obj[i].y = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_two_obj[i].jd[0] = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_two_obj[i].jd[1] = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_two_obj[i].jd[2] = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_two_obj[i].d232 = tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fact_two_obj[i].d240 = tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fact_two_obj[i].d248 = tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fact_two_obj[i].d256 = tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fact_two_obj[i].d264 = tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fact_two_obj[i].d272 = tmp.toDouble(0);
        if (fact_two_obj[i].d272 == 0.0 && fact_two_obj[i].type == 6)
            fact_two_obj[i].d272 = fact_two_obj[i].d232;
        if (ver <= 2.0 && fact_two_obj[i].type == 6) {
            if (fact_two_obj[i].d232 == 8.3)
                fact_two_obj[i].d232 = 8.333333333333334;
            else if (fact_two_obj[i].d232 == 12.7)
                fact_two_obj[i].d232 = 12.666666666666666;
            else if (fact_two_obj[i].d232 == 42.0)
                fact_two_obj[i].d232 = 41.77894736842105;
            else if (fact_two_obj[i].d232 == 806.7)
                fact_two_obj[i].d232 = 806.6666666666666;
            fact_two_obj[i].d272 = fact_two_obj[i].d232;
        }
        tmp = list[cur];
        cur++;
        fact_two_obj[i].d280 = tmp.toDouble(0);
        for (j = 0; j < 8; j++) {
            tmp = list[cur];
            cur++;
            fact_two_obj[i].pt1[j][0]     = tmp.toInt(0, 10);
            tmp = list[cur];
            cur++;
            fact_two_obj[i].pt1[j][1] = tmp.toInt(0, 10);
        }
        for (j = 0; j < 8; j++) {
            tmp = list[cur];
            cur++;
            fact_two_obj[i].pt2[j][0]     = tmp.toInt(0, 10);
            tmp = list[cur];
            cur++;
            fact_two_obj[i].pt2[j][1] = tmp.toInt(0, 10);
        }
        for (j = 0; j < 8; j++) {
            tmp = list[cur];
            cur++;
            fact_two_obj[i].pt3[j][0]     = tmp.toInt(0, 10);
            tmp = list[cur];
            cur++;
            fact_two_obj[i].pt3[j][1] = tmp.toInt(0, 10);
        }
        if (maxTrack < fact_two_obj[i].jd[2])
            maxTrack = fact_two_obj[i].jd[2];
        switch (fact_two_obj[i].type) {
        case 7:
            fact_two_obj[i].pt1[0][0] = -18;
            fact_two_obj[i].pt1[0][1] = 7;
            fact_two_obj[i].pt2[0][0] = 16;
            fact_two_obj[i].pt2[0][1] = 7;
            fact_two_obj[i].pt1[4][0] = -18;
            fact_two_obj[i].pt1[4][1] = 7;
            fact_two_obj[i].pt2[4][0] = 16;
            fact_two_obj[i].pt2[4][1] = 7;
            break;
        case 1: case 8:
            fact_two_obj[i].pt1[0][0] = -15;
            fact_two_obj[i].pt1[0][1] = -1;
            fact_two_obj[i].pt2[0][0] = 14;
            fact_two_obj[i].pt2[0][1] = -1;
            fact_two_obj[i].pt1[4][0] = -15;
            fact_two_obj[i].pt1[4][1] = -1;
            fact_two_obj[i].pt2[4][0] = 14;
            fact_two_obj[i].pt2[4][1] = -1;
            break;
        case 2:
            fact_two_obj[i].pt1[0][0] = -15;
            fact_two_obj[i].pt1[0][1] = -6;
            fact_two_obj[i].pt2[0][0] = 13;
            fact_two_obj[i].pt2[0][1] = -16;
            fact_two_obj[i].pt1[4][0] = -12;
            fact_two_obj[i].pt1[4][1] = -9;
            fact_two_obj[i].pt2[4][0] = 11;
            fact_two_obj[i].pt2[4][1] = -9;
            break;
        case 4: case 5: case 53:
            fact_two_obj[i].pt1[0][0] = -8;
            fact_two_obj[i].pt1[0][1] = 14;
            fact_two_obj[i].pt2[0][0] = 8;
            fact_two_obj[i].pt2[0][1] = 14;
            fact_two_obj[i].pt1[4][0] = -8;
            fact_two_obj[i].pt1[4][1] = 14;
            fact_two_obj[i].pt2[4][0] = 8;
            fact_two_obj[i].pt2[4][1] = 14;
            break;
        case 6:
            fact_two_obj[i].pt1[0][0] = -7;
            fact_two_obj[i].pt1[0][1] = 4;
            fact_two_obj[i].pt2[0][0] = 9;
            fact_two_obj[i].pt2[0][1] = 4;
            fact_two_obj[i].pt1[4][0] = -12;
            fact_two_obj[i].pt1[4][1] = 0;
            fact_two_obj[i].pt2[4][0] = 12;
            fact_two_obj[i].pt2[4][1] = 0;
            break;
        case 13:
            fact_two_obj[i].pt1[0][0] = -14;
            fact_two_obj[i].pt1[0][1] = 0;
            fact_two_obj[i].pt2[0][0] = 14;
            fact_two_obj[i].pt2[0][1] = 0;
            fact_two_obj[i].pt1[4][0] = -14;
            fact_two_obj[i].pt1[4][1] = 0;
            fact_two_obj[i].pt2[4][0] = 14;
            fact_two_obj[i].pt2[4][1] = 0;
            break;
        case 14:
            fact_two_obj[i].pt1[0][0] = -20;
            fact_two_obj[i].pt1[0][1] = -7;
            fact_two_obj[i].pt2[0][0] = -20;
            fact_two_obj[i].pt2[0][1] = 8;
            fact_two_obj[i].pt1[4][0] = -17;
            fact_two_obj[i].pt1[4][1] = -15;
            fact_two_obj[i].pt2[4][0] = -17;
            fact_two_obj[i].pt2[4][1] = 15;
            break;
        case 21:
            fact_two_obj[i].pt1[0][0] = -21;
            fact_two_obj[i].pt1[0][1] = -1;
            fact_two_obj[i].pt2[0][0] = 20;
            fact_two_obj[i].pt2[0][1] = -1;
            fact_two_obj[i].pt1[4][0] = -21;
            fact_two_obj[i].pt1[4][1] = -1;
            fact_two_obj[i].pt2[4][0] = 20;
            fact_two_obj[i].pt2[4][1] = -1;
            break;
        case 22:
            fact_two_obj[i].pt1[0][0] = -16;
            fact_two_obj[i].pt1[0][1] = -17;
            fact_two_obj[i].pt2[0][0] = 12;
            fact_two_obj[i].pt2[0][1] = -15;
            fact_two_obj[i].pt1[4][0] = -16;
            fact_two_obj[i].pt1[4][1] = -17;
            fact_two_obj[i].pt2[4][0] = 12;
            fact_two_obj[i].pt2[4][1] = -15;
            break;
        case 23:
            fact_two_obj[i].pt1[0][0] = -24;
            fact_two_obj[i].pt1[0][1] = 0;
            fact_two_obj[i].pt2[0][0] = 24;
            fact_two_obj[i].pt2[0][1] = 0;
            fact_two_obj[i].pt1[4][0] = -24;
            fact_two_obj[i].pt1[4][1] = 0;
            fact_two_obj[i].pt2[4][0] = 24;
            fact_two_obj[i].pt2[4][1] = 0;
            break;
        case 24:
            fact_two_obj[i].pt1[0][0] = -17;
            fact_two_obj[i].pt1[0][1] = -12;
            fact_two_obj[i].pt2[0][0] = 15;
            fact_two_obj[i].pt2[0][1] = -19;
            fact_two_obj[i].pt1[4][0] = -17;
            fact_two_obj[i].pt1[4][1] = -14;
            fact_two_obj[i].pt2[4][0] = 17;
            fact_two_obj[i].pt2[4][1] = -14;
            if (fact_two_obj[i].d240 / fact_two_obj[i].d256 == 1.5)
                fact_two_obj[i].d240 = fact_two_obj[i].d256 * 2;
            break;
        case 25:
            fact_two_obj[i].pt1[0][0] = -4;
            fact_two_obj[i].pt1[0][1] = -17;
            fact_two_obj[i].pt2[0][0] = 4;
            fact_two_obj[i].pt2[0][1] = -17;
            fact_two_obj[i].pt1[4][0] = -4;
            fact_two_obj[i].pt1[4][1] = -17;
            fact_two_obj[i].pt2[4][0] = 4;
            fact_two_obj[i].pt2[4][1] = -17;
            break;
        case 52:
            fact_two_obj[i].pt1[0][0] = -18;
            fact_two_obj[i].pt1[0][1] = 25;
            fact_two_obj[i].pt2[0][0] = 16;
            fact_two_obj[i].pt2[0][1] = 25;
            fact_two_obj[i].pt1[4][0] = -18;
            fact_two_obj[i].pt1[4][1] = 25;
            fact_two_obj[i].pt2[4][0] = 16;
            fact_two_obj[i].pt2[4][1] = 25;
            break;
        case 61:
            fact_two_obj[i].pt1[0][0] = -20;
            fact_two_obj[i].pt1[0][1] = 0;
            fact_two_obj[i].pt2[0][0] = 20;
            fact_two_obj[i].pt2[0][1] = 0;
            fact_two_obj[i].pt1[4][0] = -20;
            fact_two_obj[i].pt1[4][1] = 0;
            fact_two_obj[i].pt2[4][0] = 20;
            fact_two_obj[i].pt2[4][1] = 0;
            break;
        case 62:
            fact_two_obj[i].pt1[0][0] = -15;
            fact_two_obj[i].pt1[0][1] = -20;
            fact_two_obj[i].pt2[0][0] = 15;
            fact_two_obj[i].pt2[0][1] = -20;
            fact_two_obj[i].pt1[4][0] = -9;
            fact_two_obj[i].pt1[4][1] = -14;
            fact_two_obj[i].pt2[4][0] = 8;
            fact_two_obj[i].pt2[4][1] = -14;
            break;
        case 82:
            fact_two_obj[i].pt1[0][0] = -13;
            fact_two_obj[i].pt1[0][1] = -1;
            fact_two_obj[i].pt2[0][0] = 14;
            fact_two_obj[i].pt2[0][1] = -1;
            fact_two_obj[i].pt1[4][0] = -13;
            fact_two_obj[i].pt1[4][1] = -1;
            fact_two_obj[i].pt2[4][0] = 14;
            fact_two_obj[i].pt2[4][1] = -1;
            break;
        case 92:
            m_ciLiXianNum++;
            break;
        case 93: case 94: case 95:
            m_faDianJiNum++;
            break;
        }
    }
    cur++;
    tmp = list[cur];
    cur++;
    n = tmp.toInt(0, 10);
    for (i = 0; i < n; i++) {
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].name = tmp;
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].w4 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].w8 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].w12 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].w16 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].d24 = tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].d32 = tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].d40 = tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].d48 = tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].d56 = tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].d64 = tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].d72 = tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].w80 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].w84 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].w88 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].w92 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].w96 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].w108 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].w112 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].w124 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].w128 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].w140 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].w144 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_hdbzq[i].w156 = tmp.toInt(0, 10);
        if (maxTrack < fact_hdbzq[i].w92)
            maxTrack = fact_hdbzq[i].w92;
    }
    cur++;
    tmp = list[cur];
    cur++;
    n = tmp.toInt(0, 10);
    for (i = 0; i < n; i++) {
        tmp = list[cur];
        cur++;
        dianxian[i].name = tmp;
        tmp = list[cur];
        cur++;
        dianxian[i].w4 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        dianxian[i].w8 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        dianxian[i].w12 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        dianxian[i].w816 = tmp.toInt(0, 10);
        for (j = 0; j < dianxian[i].w816; j++) {
            tmp = list[cur];
            cur++;
            dianxian[i].pt[j][0] = tmp.toInt(0, 10);
            tmp = list[cur];
            cur++;
            dianxian[i].pt[j][1] = tmp.toInt(0, 10);
        }
        tmp = list[cur];
        cur++;
        dianxian[i].mode = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        dianxian[i].w824 = tmp.toInt(0, 10);
        if (maxTrack < dianxian[i].w824)
            maxTrack = dianxian[i].w824;
    }
    cur++;
    tmp = list[cur];
    cur++;
    n = tmp.toInt(0, 10);
    for (i = 0; i < n; i++) {
        tmp = list[cur];
        cur++;
        fact_3_15vbiao[i].name = tmp;
        tmp = list[cur];
        cur++;
        fact_3_15vbiao[i].w4 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_3_15vbiao[i].w8 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_3_15vbiao[i].d16 = tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fact_3_15vbiao[i].d24 = tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fact_3_15vbiao[i].w32 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_3_15vbiao[i].w36 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_3_15vbiao[i].w40 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_3_15vbiao[i].w52 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_3_15vbiao[i].w64 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_3_15vbiao[i].w76 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_3_15vbiao[i].w120 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_3_15vbiao[i].w124 = tmp.toInt(0, 10);
        initPuTongFuTeBiaoJieXianZhu(i);
        if (maxTrack < fact_3_15vbiao[i].w124)
            maxTrack = fact_3_15vbiao[i].w124;
    }
    cur++;
    tmp = list[cur];
    cur++;
    n = tmp.toInt(0, 10);
    for (i = 0; i < n; i++) {
        tmp = list[cur];
        cur++;
        fact_06_3abiao[i].name = tmp;
        tmp = list[cur];
        cur++;
        fact_06_3abiao[i].w4 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_06_3abiao[i].w8 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_06_3abiao[i].d16 = tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fact_06_3abiao[i].d24 = tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fact_06_3abiao[i].w32 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_06_3abiao[i].w36 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_06_3abiao[i].w40 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_06_3abiao[i].w52 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_06_3abiao[i].w64 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_06_3abiao[i].w76 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_06_3abiao[i].w120 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_06_3abiao[i].w124 = tmp.toInt(0, 10);
        initPuTongAnPeiBiaoJieXianZhu(i);
        if (maxTrack < fact_06_3abiao[i].w124)
            maxTrack = fact_06_3abiao[i].w124;
    }
    cur++;
    tmp = list[cur];
    cur++;
    n = tmp.toInt(0, 10);
    for (i = 0; i < n; i++) {
        tmp = list[cur];
        cur++;
        fact_ddszkg[i].name = tmp;
        tmp = list[cur];
        cur++;
        fact_ddszkg[i].w4 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_ddszkg[i].w8 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_ddszkg[i].w12 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_ddszkg[i].w16 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_ddszkg[i].w20 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_ddszkg[i].w24 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_ddszkg[i].w36 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_ddszkg[i].w52 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_ddszkg[i].w56 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_ddszkg[i].w48 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_ddszkg[i].w68 = tmp.toInt(0, 10);
        if (maxTrack < fact_ddszkg[i].w68)
            maxTrack = fact_ddszkg[i].w68;
    }
    cur++;
    tmp = list[cur];
    cur++;
    n = tmp.toInt(0, 10);
    for (i = 0; i < n; i++) {
        tmp = list[cur];
        cur++;
        fact_dcjdq[i].name = tmp;
        tmp = list[cur];
        cur++;
        fact_dcjdq[i].w4 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_dcjdq[i].w8 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_dcjdq[i].w12 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_dcjdq[i].w16 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_dcjdq[i].w20 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_dcjdq[i].d24 = tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fact_dcjdq[i].d32 = tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fact_dcjdq[i].w40 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_dcjdq[i].w52 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_dcjdq[i].w68 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_dcjdq[i].w80 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_dcjdq[i].w64 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fact_dcjdq[i].w92 = tmp.toInt(0, 10);
        if (maxTrack < fact_dcjdq[i].w92)
            maxTrack = fact_dcjdq[i].w92;
    }
    cur++;
    tmp = list[cur];
    cur++;
    n = tmp.toInt(0, 10);
    for (i = 0; i < n; i++) {
        tmp = list[cur];
        cur++;
        zhu_shi_s[i].flag = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        zhu_shi_s[i].x = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        zhu_shi_s[i].y = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        zhu_shi_s[i].w12 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        zhu_shi_s[i].w16 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        zhu_shi_s[i].s20 = (char)tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        zhu_shi_s[i].w24 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        zhu_shi_s[i].w28 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        zhu_shi_s[i].s32 = tmp;
        tmp = list[cur];
        cur++;
        zhu_shi_s[i].w36 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        zhu_shi_s[i].s40 = tmp;
        tmp = list[cur];
        cur++;
        zhu_shi_s[i].s44 = tmp;
        tmp = list[cur];
        cur++;
        m = tmp.toInt(0, 10);
        for (j = 0; j < m; j++) {
            zhu_shi_s[i].lines += list[cur];
            cur++;
        }
    }
    cur++;
    tmp = list[cur];
    cur++;
    n = tmp.toInt(0, 10);
    for (i = 0; i < n; i++) {
        tmp = list[cur];
        cur++;
        heihezi[i].w0 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        heihezi[i].w4 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        heihezi[i].w8 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        heihezi[i].w12 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        heihezi[i].w16 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        heihezi[i].w20 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        heihezi[i].s24 = tmp;
    }
    cur++;
    tmp = list[cur];
    cur++;
    myallbl.num = tmp.toInt(0, 10);
    for (i = 0; i < myallbl.num; i++) {
        tmp = list[cur];
        cur++;
        myallbl.b[i].i4 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        myallbl.b[i].i8 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        myallbl.b[i].name = tmp;
        tmp = list[cur];
        cur++;
        myallbl.b[i].text = tmp;
        tmp = list[cur];
        cur++;
        myallbl.b[i].value = tmp;
        tmp = list[cur];
        cur++;
        myallbl.b[i].s64 = tmp;
        tmp = list[cur];
        cur++;
        myallbl.b[i].s40 = tmp;
    }
    myallbl.b[0].value = "0";
    cur++;
    tmp = list[cur];
    cur++;
    n = tmp.toInt(0, 10);
    for (i = 0; i < n; i++) {
        fun_graph_map[i] = new QImage;
        tmp = list[cur];
        cur++;
        fun_graph[i].xScale = tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fun_graph[i].yScale = tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fun_graph[i].w16 = (float)tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fun_graph[i].w20 = (float)tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fun_graph[i].originX = (float)tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fun_graph[i].originY = (float)tmp.toDouble(0);
        tmp = list[cur];
        cur++;
        fun_graph[i].bgRgb = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fun_graph[i].lineRgb = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fun_graph[i].w40 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        if (tmp == "true")
            fun_graph[i].b44 = TRUE;
        else
            fun_graph[i].b44 = FALSE;
        tmp = list[cur];
        cur++;
        if (tmp == "true")
            fun_graph[i].b45 = TRUE;
        else
            fun_graph[i].b45 = FALSE;
        tmp = list[cur];
        cur++;
        fun_graph[i].s48 = tmp;
        tmp = list[cur];
        cur++;
        if (tmp == "true")
            fun_graph[i].b52 = TRUE;
        else
            fun_graph[i].b52 = FALSE;
        tmp = list[cur];
        cur++;
        fun_graph[i].s56 = tmp;
        tmp = list[cur];
        cur++;
        if (tmp == "true")
            fun_graph[i].b60 = TRUE;
        else
            fun_graph[i].b60 = FALSE;
        tmp = list[cur];
        cur++;
        fun_graph[i].w64 = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fun_graph[i].inUse = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fun_graph[i].x = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fun_graph[i].y = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fun_graph[i].bgIsNull = tmp.toInt(0, 10);
        tmp = list[cur];
        cur++;
        fun_graph[i].runState = tmp.toInt(0, 10);
        for (j = 0; j < 5; j++) {
            tmp = list[cur];
            cur++;
            fun_graph[i].color[j] = tmp.toInt(0, 10);
            tmp = list[cur];
            cur++;
            fun_graph[i].w108[j] = tmp.toInt(0, 10);
            tmp = list[cur];
            cur++;
            fun_graph[i].xName[j] = tmp;
            tmp = list[cur];
            cur++;
            fun_graph[i].yName[j] = tmp;
            tmp = list[cur];
            cur++;
            fun_graph[i].w168[j] = tmp.toInt(0, 10);
            tmp = list[cur];
            cur++;
            fun_graph[i].prevX[j] = tmp.toDouble(0);
            tmp = list[cur];
            cur++;
            fun_graph[i].curX[j] = tmp.toDouble(0);
            tmp = list[cur];
            cur++;
            fun_graph[i].w272[j] = tmp.toInt(0, 10);
            tmp = list[cur];
            cur++;
            fun_graph[i].prevY[j] = tmp.toDouble(0);
            tmp = list[cur];
            cur++;
            fun_graph[i].curY[j] = tmp.toDouble(0);
        }
        make_fun_graph_bitmap(i);
        prepar_fun_graph(i);
    }

    if (list[cur] == tr("[\xcd\xbc\xc6\xac]")) {
        cur++;
        tmp = list[cur];
        cur++;
        n = tmp.toInt(0, 10);
        for (i = 0; i < n; i++) {
            tmp = list[cur];
            cur++;
            pic[i].x = tmp.toInt(0, 10);
            tmp = list[cur];
            cur++;
            pic[i].y = tmp.toInt(0, 10);
            tmp = list[cur];
            cur++;
            pic[i].flag = tmp.toInt(0, 10);
        }
    }
    if (list[cur] == tr("[\xb3\xcc\xd0\xf2]")) {
        cur++;
        tmp = list[cur];
        cur++;
        myallcx.num = tmp.toInt(0, 10);
        for (i = 0; i < myallcx.num; i++) {
            tmp = list[cur];
            cur++;
            myallcx.c[i].n = tmp.toInt(0, 10);
            tmp = list[cur];
            cur++;
            myallcx.c[i].i4 = tmp.toInt(0, 10);
            tmp = list[cur];
            cur++;
            myallcx.c[i].i8 = tmp.toInt(0, 10);
            tmp = list[cur];
            cur++;
            myallcx.c[i].i12 = tmp.toInt(0, 10);
            for (j = 0; j < myallcx.c[i].n; j++) {
                tmp = list[cur];
                cur++;
                myallcx.c[i].line[j] = tmp;
            }
        }
    }
    if (ver > 1.0)
        m_bgColor = list[cur].toInt(0, 10);
    for (i = 0; i < 200; i++) {
        if (fact_two_obj[i].flag == 0)
            break;
        make_fact_two_obj_pic(i);
    }
    jie_dot_no = maxTrack;
}

void VLECanvasView::saveDataList(QStringList& list)
{
    /* @0x535b4c (48964 B), the largest function in VLE: serialises the
     * whole experiment into list, one string per value. The reader is
     * readDataList. Layout: the version "NOAH VLC V2.1", then each
     * section as [marker] count records...; component counts are the
     * first record whose in-use word is 0 (max 200/50/500/100/10/200).
     * Sections in order: 两端元件 (fact_two_obj), 滑动变阻器 (fact_hdbzq),
     * 电线 (dianxian), 3~15v伏特表, 0.6~3A安培表, 单刀双掷开关, 电磁继电器,
     * 多行注释 (zhu_shi_s), 黑盒子, 变量 (myallbl), 曲线 (fun_graph),
     * 图片 (pic), 程序 (myallcx); then the background colour and "over".
     * Every value goes through one QString s and the out-of-line
     * QValueList<QString>::append, as in the vendor. Doubles use
     * QString::number(double) ('g', 6).
     *
     * This replaces an earlier mirror of the reader that omitted the
     * 多行注释 section and the final "over", so notes were lost on save.
     * Checked against the disassembly only; never run. */
    list.clear();
    QString s;
    int i, j, n;

    QString ver = tr("NOAH VLC V%1").arg(2.1);
    list.append(ver);

    list.append(tr("[\xc1\xbd\xb6\xcb\xd4\xaa\xbc\xfe]"));        /* [两端元件] */
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    n = i;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        s = fact_two_obj[i].name;
        list.append(s);
        s = QString::number(fact_two_obj[i].type);
        list.append(s);
        s = QString::number(fact_two_obj[i].flag);
        list.append(s);
        s = QString::number(fact_two_obj[i].show);
        list.append(s);
        s = QString::number(fact_two_obj[i].w16);
        list.append(s);
        s = QString::number(fact_two_obj[i].x);
        list.append(s);
        s = QString::number(fact_two_obj[i].y);
        list.append(s);
        s = QString::number(fact_two_obj[i].jd[0]);
        list.append(s);
        s = QString::number(fact_two_obj[i].jd[1]);
        list.append(s);
        s = QString::number(fact_two_obj[i].jd[2]);
        list.append(s);
        s = QString::number(fact_two_obj[i].d232);
        list.append(s);
        s = QString::number(fact_two_obj[i].d240);
        list.append(s);
        s = QString::number(fact_two_obj[i].d248);
        list.append(s);
        s = QString::number(fact_two_obj[i].d256);
        list.append(s);
        s = QString::number(fact_two_obj[i].d264);
        list.append(s);
        s = QString::number(fact_two_obj[i].d272);
        list.append(s);
        s = QString::number(fact_two_obj[i].d280);
        list.append(s);
        for (j = 0; j < 8; j++) {
            s = QString::number(fact_two_obj[i].pt1[j][0]);
            list.append(s);
            s = QString::number(fact_two_obj[i].pt1[j][1]);
            list.append(s);
        }
        for (j = 0; j < 8; j++) {
            s = QString::number(fact_two_obj[i].pt2[j][0]);
            list.append(s);
            s = QString::number(fact_two_obj[i].pt2[j][1]);
            list.append(s);
        }
        for (j = 0; j < 8; j++) {
            s = QString::number(fact_two_obj[i].pt3[j][0]);
            list.append(s);
            s = QString::number(fact_two_obj[i].pt3[j][1]);
            list.append(s);
        }
    }

    list.append(tr("[\xbb\xac\xb6\xaf\xb1\xe4\xd7\xe8\xc6\xf7]"));  /* [滑动变阻器] */
    for (i = 0; i < 50; i++)
        if (fact_hdbzq[i].w12 == 0)
            break;
    n = i;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        s = fact_hdbzq[i].name;
        list.append(s);
        s = QString::number(fact_hdbzq[i].w4);
        list.append(s);
        s = QString::number(fact_hdbzq[i].w8);
        list.append(s);
        s = QString::number(fact_hdbzq[i].w12);
        list.append(s);
        s = QString::number(fact_hdbzq[i].w16);
        list.append(s);
        s = QString::number(fact_hdbzq[i].d24);
        list.append(s);
        s = QString::number(fact_hdbzq[i].d32);
        list.append(s);
        s = QString::number(fact_hdbzq[i].d40);
        list.append(s);
        s = QString::number(fact_hdbzq[i].d48);
        list.append(s);
        s = QString::number(fact_hdbzq[i].d56);
        list.append(s);
        s = QString::number(fact_hdbzq[i].d64);
        list.append(s);
        s = QString::number(fact_hdbzq[i].d72);
        list.append(s);
        s = QString::number(fact_hdbzq[i].w80);
        list.append(s);
        s = QString::number(fact_hdbzq[i].w84);
        list.append(s);
        s = QString::number(fact_hdbzq[i].w88);
        list.append(s);
        s = QString::number(fact_hdbzq[i].w92);
        list.append(s);
        s = QString::number(fact_hdbzq[i].w96);
        list.append(s);
        s = QString::number(fact_hdbzq[i].w108);
        list.append(s);
        s = QString::number(fact_hdbzq[i].w112);
        list.append(s);
        s = QString::number(fact_hdbzq[i].w124);
        list.append(s);
        s = QString::number(fact_hdbzq[i].w128);
        list.append(s);
        s = QString::number(fact_hdbzq[i].w140);
        list.append(s);
        s = QString::number(fact_hdbzq[i].w144);
        list.append(s);
        s = QString::number(fact_hdbzq[i].w156);
        list.append(s);
    }

    list.append(tr("[\xb5\xe7\xcf\xdf]"));                        /* [电线] */
    for (i = 0; i < 500; i++)
        if (dianxian[i].mode == 0)
            break;
    n = i;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        s = dianxian[i].name;
        list.append(s);
        s = QString::number(dianxian[i].w4);
        list.append(s);
        s = QString::number(dianxian[i].w8);
        list.append(s);
        s = QString::number(dianxian[i].w12);
        list.append(s);
        s = QString::number(dianxian[i].w816);
        list.append(s);
        for (j = 0; j < dianxian[i].w816; j++) {
            s = QString::number(dianxian[i].pt[j][0]);
            list.append(s);
            s = QString::number(dianxian[i].pt[j][1]);
            list.append(s);
        }
        s = QString::number(dianxian[i].mode);
        list.append(s);
        s = QString::number(dianxian[i].w824);
        list.append(s);
    }

    list.append(tr("[3~15v\xb7\xfc\xcc\xd8\xb1\xed]"));           /* [3~15v伏特表] */
    for (i = 0; i < 200; i++)
        if (fact_3_15vbiao[i].w32 == 0)
            break;
    n = i;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        s = fact_3_15vbiao[i].name;
        list.append(s);
        s = QString::number(fact_3_15vbiao[i].w4);
        list.append(s);
        s = QString::number(fact_3_15vbiao[i].w8);
        list.append(s);
        s = QString::number(fact_3_15vbiao[i].d16);
        list.append(s);
        s = QString::number(fact_3_15vbiao[i].d24);
        list.append(s);
        s = QString::number(fact_3_15vbiao[i].w32);
        list.append(s);
        s = QString::number(fact_3_15vbiao[i].w36);
        list.append(s);
        s = QString::number(fact_3_15vbiao[i].w40);
        list.append(s);
        s = QString::number(fact_3_15vbiao[i].w52);
        list.append(s);
        s = QString::number(fact_3_15vbiao[i].w64);
        list.append(s);
        s = QString::number(fact_3_15vbiao[i].w76);
        list.append(s);
        s = QString::number(fact_3_15vbiao[i].w120);
        list.append(s);
        s = QString::number(fact_3_15vbiao[i].w124);
        list.append(s);
    }

    list.append(tr("[0.6~3A\xb0\xb2\xc5\xe0\xb1\xed]"));          /* [0.6~3A安培表] */
    for (i = 0; i < 200; i++)
        if (fact_06_3abiao[i].w32 == 0)
            break;
    n = i;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        s = fact_06_3abiao[i].name;
        list.append(s);
        s = QString::number(fact_06_3abiao[i].w4);
        list.append(s);
        s = QString::number(fact_06_3abiao[i].w8);
        list.append(s);
        s = QString::number(fact_06_3abiao[i].d16);
        list.append(s);
        s = QString::number(fact_06_3abiao[i].d24);
        list.append(s);
        s = QString::number(fact_06_3abiao[i].w32);
        list.append(s);
        s = QString::number(fact_06_3abiao[i].w36);
        list.append(s);
        s = QString::number(fact_06_3abiao[i].w40);
        list.append(s);
        s = QString::number(fact_06_3abiao[i].w52);
        list.append(s);
        s = QString::number(fact_06_3abiao[i].w64);
        list.append(s);
        s = QString::number(fact_06_3abiao[i].w76);
        list.append(s);
        s = QString::number(fact_06_3abiao[i].w120);
        list.append(s);
        s = QString::number(fact_06_3abiao[i].w124);
        list.append(s);
    }

    list.append(tr("[\xb5\xa5\xb5\xb6\xcb\xab\xd6\xc0\xbf\xaa\xb9\xd8]"));  /* [单刀双掷开关] */
    for (i = 0; i < 50; i++)
        if (fact_ddszkg[i].w12 == 0)
            break;
    n = i;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        s = fact_ddszkg[i].name;
        list.append(s);
        s = QString::number(fact_ddszkg[i].w4);
        list.append(s);
        s = QString::number(fact_ddszkg[i].w8);
        list.append(s);
        s = QString::number(fact_ddszkg[i].w12);
        list.append(s);
        s = QString::number(fact_ddszkg[i].w16);
        list.append(s);
        s = QString::number(fact_ddszkg[i].w20);
        list.append(s);
        s = QString::number(fact_ddszkg[i].w24);
        list.append(s);
        s = QString::number(fact_ddszkg[i].w36);
        list.append(s);
        s = QString::number(fact_ddszkg[i].w52);
        list.append(s);
        s = QString::number(fact_ddszkg[i].w56);
        list.append(s);
        s = QString::number(fact_ddszkg[i].w48);
        list.append(s);
        s = QString::number(fact_ddszkg[i].w68);
        list.append(s);
    }

    list.append(tr("[\xb5\xe7\xb4\xc5\xbc\xcc\xb5\xe7\xc6\xf7]"));  /* [电磁继电器] */
    for (i = 0; i < 50; i++)
        if (fact_dcjdq[i].w12 == 0)
            break;
    n = i;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        s = fact_dcjdq[i].name;
        list.append(s);
        s = QString::number(fact_dcjdq[i].w4);
        list.append(s);
        s = QString::number(fact_dcjdq[i].w8);
        list.append(s);
        s = QString::number(fact_dcjdq[i].w12);
        list.append(s);
        s = QString::number(fact_dcjdq[i].w16);
        list.append(s);
        s = QString::number(fact_dcjdq[i].w20);
        list.append(s);
        s = QString::number(fact_dcjdq[i].d24);
        list.append(s);
        s = QString::number(fact_dcjdq[i].d32);
        list.append(s);
        s = QString::number(fact_dcjdq[i].w40);
        list.append(s);
        s = QString::number(fact_dcjdq[i].w52);
        list.append(s);
        s = QString::number(fact_dcjdq[i].w68);
        list.append(s);
        s = QString::number(fact_dcjdq[i].w80);
        list.append(s);
        s = QString::number(fact_dcjdq[i].w64);
        list.append(s);
        s = QString::number(fact_dcjdq[i].w92);
        list.append(s);
    }

    list.append(tr("[\xb6\xe0\xd0\xd0\xd7\xa2\xca\xcd]"));        /* [多行注释] */
    for (i = 0; i < 100; i++)
        if (zhu_shi_s[i].flag == 0)
            break;
    n = i;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        s = QString::number(zhu_shi_s[i].flag);
        list.append(s);
        s = QString::number(zhu_shi_s[i].x);
        list.append(s);
        s = QString::number(zhu_shi_s[i].y);
        list.append(s);
        s = QString::number(zhu_shi_s[i].w12);
        list.append(s);
        s = QString::number(zhu_shi_s[i].w16);
        list.append(s);
        s = zhu_shi_s[i].s20;
        list.append(s);
        s = QString::number(zhu_shi_s[i].w24);
        list.append(s);
        s = QString::number(zhu_shi_s[i].w28);
        list.append(s);
        s = zhu_shi_s[i].s32;
        list.append(s);
        s = QString::number(zhu_shi_s[i].w36);
        list.append(s);
        s = zhu_shi_s[i].s40;
        list.append(s);
        s = zhu_shi_s[i].s44;
        list.append(s);
        s = QString::number(zhu_shi_s[i].lines.count());
        list.append(s);
        for (j = 0; j < zhu_shi_s[i].lines.count(); j++)
            list.append(zhu_shi_s[i].lines[j]);
    }

    list.append(tr("[\xba\xda\xba\xd0\xd7\xd3]"));                /* [黑盒子] */
    for (i = 0; i < 100; i++)
        if (heihezi[i].w0 == 0)
            break;
    n = i;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        s = QString::number(heihezi[i].w0);
        list.append(s);
        s = QString::number(heihezi[i].w4);
        list.append(s);
        s = QString::number(heihezi[i].w8);
        list.append(s);
        s = QString::number(heihezi[i].w12);
        list.append(s);
        s = QString::number(heihezi[i].w16);
        list.append(s);
        s = QString::number(heihezi[i].w20);
        list.append(s);
        s = heihezi[i].s24;
        list.append(s);
    }

    list.append(tr("[\xb1\xe4\xc1\xbf]"));                        /* [变量] */
    s = QString::number(myallbl.num);
    list.append(s);
    for (i = 0; i < myallbl.num; i++) {
        s = QString::number(myallbl.b[i].i4);
        list.append(s);
        s = QString::number(myallbl.b[i].i8);
        list.append(s);
        s = myallbl.b[i].name;
        list.append(s);
        s = myallbl.b[i].text;
        list.append(s);
        s = myallbl.b[i].value;
        list.append(s);
        s = myallbl.b[i].s64;
        list.append(s);
        s = myallbl.b[i].s40;
        list.append(s);
    }

    list.append(tr("[\xc7\xfa\xcf\xdf]"));                        /* [曲线] */
    for (i = 0; i < 10; i++)
        if (fun_graph[i].inUse == 0)
            break;
    n = i;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        s = QString::number(fun_graph[i].xScale);
        list.append(s);
        s = QString::number(fun_graph[i].yScale);
        list.append(s);
        s = QString::number(fun_graph[i].w16);
        list.append(s);
        s = QString::number(fun_graph[i].w20);
        list.append(s);
        s = QString::number(fun_graph[i].originX);
        list.append(s);
        s = QString::number(fun_graph[i].originY);
        list.append(s);
        s = QString::number(fun_graph[i].bgRgb);
        list.append(s);
        s = QString::number(fun_graph[i].lineRgb);
        list.append(s);
        s = QString::number(fun_graph[i].w40);
        list.append(s);
        if (fun_graph[i].b44)
            list.append("true");
        else
            list.append("false");
        if (fun_graph[i].b45)
            list.append("true");
        else
            list.append("false");
        s = fun_graph[i].s48;
        list.append(s);
        if (fun_graph[i].b52)
            list.append("true");
        else
            list.append("false");
        s = fun_graph[i].s56;
        list.append(s);
        if (fun_graph[i].b60)
            list.append("true");
        else
            list.append("false");
        s = QString::number(fun_graph[i].w64);
        list.append(s);
        s = QString::number(fun_graph[i].inUse);
        list.append(s);
        s = QString::number(fun_graph[i].x);
        list.append(s);
        s = QString::number(fun_graph[i].y);
        list.append(s);
        s = QString::number(fun_graph[i].bgIsNull);
        list.append(s);
        s = QString::number(fun_graph[i].runState);
        list.append(s);
        for (j = 0; j < 5; j++) {
            s = QString::number(fun_graph[i].color[j]);
            list.append(s);
            s = QString::number(fun_graph[i].w108[j]);
            list.append(s);
            s = fun_graph[i].xName[j];
            list.append(s);
            s = fun_graph[i].yName[j];
            list.append(s);
            s = QString::number(fun_graph[i].w168[j]);
            list.append(s);
            s = QString::number(fun_graph[i].prevX[j]);
            list.append(s);
            s = QString::number(fun_graph[i].curX[j]);
            list.append(s);
            s = QString::number(fun_graph[i].w272[j]);
            list.append(s);
            s = QString::number(fun_graph[i].prevY[j]);
            list.append(s);
            s = QString::number(fun_graph[i].curY[j]);
            list.append(s);
        }
    }

    list.append(tr("[\xcd\xbc\xc6\xac]"));                        /* [图片] */
    for (i = 0; i < 200; i++)
        if (pic[i].flag == 0)
            break;
    n = i;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        s = QString::number(pic[i].x);
        list.append(s);
        s = QString::number(pic[i].y);
        list.append(s);
        s = QString::number(pic[i].flag);
        list.append(s);
    }

    list.append(tr("[\xb3\xcc\xd0\xf2]"));                        /* [程序] */
    s = QString::number(myallcx.num);
    list.append(s);
    for (i = 0; i < myallcx.num; i++) {
        s = QString::number(myallcx.c[i].n);
        list.append(s);
        s = QString::number(myallcx.c[i].i4);
        list.append(s);
        s = QString::number(myallcx.c[i].i8);
        list.append(s);
        s = QString::number(myallcx.c[i].i12);
        list.append(s);
        for (j = 0; j < myallcx.c[i].n; j++) {
            s = myallcx.c[i].line[j];
            list.append(s);
        }
    }

    list.append(tr("%1").arg((int)m_bgColor));
    list.append("over");
}

void VLECanvasView::do_found_lian1(int x, int y)
{
    if (dianxian_lian1 == 1) {
        /* The second call — the wire segment */
        m_back = m_screen;
        VLPainter painter((QPaintDevice*)&m_screen);
        QColor color(150, 150, 250);
        painter.setPen(QPen(color, 2, Qt::SolidLine));
        painter.drawLine(dot_x, dot_y,
                         m_x, m_y);
        old_x = m_x;
        old_y = m_y;
        painter.end();
        m_original = m_screen;
    }
    dianxian_lian1 = 1;
    if (!m_original.isNull()) {
        m_screen = m_original;
        m_back = m_screen;
        m_original.resize(0, 0);
        repaint(0, 0, width(), height(), FALSE);
    }
    /* THE STORE @0x526c24 */
    dot_x = x;
    dot_y = y;
    old_x = x;
    old_y = y;
}


#define GBK_QUXIAN_FULL \
    "\xc4\xfa\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xca\xb5" \
    "\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xba\xaf\xca\xfd\xb6\xd4" \
    "\xcf\xf3\xa1\xa3" /* 您已经用完了实验室中的函数对象。 @0x5D11BC */

int VLECanvasView::createQuXian()
{
    int i;
    for (i = 0; i < 10; i++)
        if (fun_graph[i].inUse == 0)
            break;
    if (i >= 8) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_QUXIAN_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fun_graph[i].inUse = 1;                     /* +68 the in-use flag */
    fun_graph[i].x = m_x;       /* +72 */
    fun_graph[i].y = m_y;       /* +76 */
    fun_graph[i].originX = -60.0f;       /* +24 x min */
    fun_graph[i].originY = 60.0f;        /* +28 x max */
    fun_graph_map[i] = new QImage;
    just_obj_no = i;
    make_fun_graph_bitmap(i);
    creat_key = 0;
    return 1;
}

#define GBK_YINCHUXIAN \
    "\xd2\xfd\xb3\xf6\xcf\xdf" /* 引出线 @0x5D123C */

int VLECanvasView::createDaoXian()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_ERJI_GUAN_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 83;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 21;
    fact_two_obj[i].pt3[0][1] = 3;
    fact_two_obj[i].pt3[1][0] = 21;
    fact_two_obj[i].pt3[1][1] = 3;
    fact_two_obj[i].pt3[2][0] = 3;
    fact_two_obj[i].pt3[2][1] = 21;
    fact_two_obj[i].pt3[3][0] = 3;
    fact_two_obj[i].pt3[3][1] = 21;
    fact_two_obj[i].pt3[4][0] = 21;
    fact_two_obj[i].pt3[4][1] = 3;
    fact_two_obj[i].pt3[5][0] = 21;
    fact_two_obj[i].pt3[5][1] = 21;
    fact_two_obj[i].pt3[6][0] = 3;
    fact_two_obj[i].pt3[6][1] = 21;
    fact_two_obj[i].pt3[7][0] = 3;
    fact_two_obj[i].pt3[7][1] = 21;
    fact_two_obj[i].pt1[0][0] = -18;
    fact_two_obj[i].pt1[0][1] = 0;
    fact_two_obj[i].pt2[0][0] = 18;
    fact_two_obj[i].pt2[0][1] = 0;
    fact_two_obj[i].pt1[1][0] = -18;
    fact_two_obj[i].pt1[1][1] = 0;
    fact_two_obj[i].pt2[1][0] = 18;
    fact_two_obj[i].pt2[1][1] = 0;
    fact_two_obj[i].name = tr(GBK_YINCHUXIAN);
    int jd = jie_dot_no;
    fact_two_obj[i].jd[0] = jd + 1;
    fact_two_obj[i].jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    fact_two_obj[i].flag = 1;
    fact_two_obj[i].w16 = 0;
    fact_two_obj[i].jd[2] = jd + 3;
    just_obj_no = i;
    creat_key = 0;
    fact_two_obj[i].d232 = 0.0;
    fact_two_obj[i].d240 = 0.0;
    QImage* img = new QImage;
    bmp_fact_two_obj[i] = img;
    *img = bmp_yinchuxian.copy();
    return 1;
}

int VLECanvasView::createErJiGuan()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_ERJI_GUAN_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 82;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 16;
    fact_two_obj[i].pt3[0][1] = 4;
    fact_two_obj[i].pt3[1][0] = 16;
    fact_two_obj[i].pt3[1][1] = 4;
    fact_two_obj[i].pt3[2][0] = 4;
    fact_two_obj[i].pt3[2][1] = 17;
    fact_two_obj[i].pt3[3][0] = 4;
    fact_two_obj[i].pt3[3][1] = 17;
    fact_two_obj[i].pt3[4][0] = 16;
    fact_two_obj[i].pt3[4][1] = 4;
    fact_two_obj[i].pt3[5][0] = 16;
    fact_two_obj[i].pt3[5][1] = 17;
    fact_two_obj[i].pt3[6][0] = 4;
    fact_two_obj[i].pt3[6][1] = 17;
    fact_two_obj[i].pt3[7][0] = 4;
    fact_two_obj[i].pt3[7][1] = 17;
    fact_two_obj[i].pt1[0][0] = -13;
    fact_two_obj[i].pt1[0][1] = 0;
    fact_two_obj[i].pt2[0][0] = 14;
    fact_two_obj[i].pt2[0][1] = 0;
    fact_two_obj[i].pt1[1][0] = -13;
    fact_two_obj[i].pt1[1][1] = 0;
    fact_two_obj[i].pt2[1][0] = 14;
    fact_two_obj[i].pt2[1][1] = 0;
    fact_two_obj[i].name = tr(GBK_ERJI_GUAN);
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].flag = 1;
    fact_two_obj[i].w16 = 0;
    fact_two_obj[i].d232 = 0.0;
    just_obj_no = i;
    creat_key = 0;
    make_fact_two_obj_pic(i);
    return 1;
}

int VLECanvasView::createJiuLiuFaDianJi()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_DEVICE_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 93;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 41;
    fact_two_obj[i].pt3[0][1] = 28;
    fact_two_obj[i].pt3[1][0] = 41;
    fact_two_obj[i].pt3[1][1] = 28;
    fact_two_obj[i].pt3[2][0] = 41;
    fact_two_obj[i].pt3[2][1] = 28;
    fact_two_obj[i].pt3[3][0] = 41;
    fact_two_obj[i].pt3[3][1] = 28;
    fact_two_obj[i].pt3[4][0] = 41;
    fact_two_obj[i].pt3[4][1] = 28;
    fact_two_obj[i].pt3[5][0] = 41;
    fact_two_obj[i].pt1[0][0] = 3;
    fact_two_obj[i].pt3[5][1] = 28;
    fact_two_obj[i].pt3[6][0] = 41;
    fact_two_obj[i].pt3[6][1] = 28;
    fact_two_obj[i].pt1[0][1] = 33;
    fact_two_obj[i].pt3[7][0] = 41;
    fact_two_obj[i].pt3[7][1] = 28;
    fact_two_obj[i].pt1[1][0] = 3;
    fact_two_obj[i].pt2[0][0] = -6;
    fact_two_obj[i].pt2[0][1] = 47;
    fact_two_obj[i].pt1[1][1] = 33;
    fact_two_obj[i].pt2[1][0] = -6;
    fact_two_obj[i].pt2[1][1] = 47;
    fact_two_obj[i].name = tr(GBK_JIULIUFADIANJI);
    fact_two_obj[i].w16 = 0;
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].d240 = 0.0;
    fact_two_obj[i].d256 = 0.0;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].d264 = 5.0;
    fact_two_obj[i].flag = 1;
    fact_two_obj[i].d232 = 1.0;
    fact_two_obj[i].d272 = 5.0;
    just_obj_no = i;
    creat_key = 0;
    QImage* img = new QImage;
    m_faDianJiNum++;
    bmp_fact_two_obj[i] = img;
    return 1;
}

#define GBK_CHILIXIAN \
    "\xbd\xf0\xca\xf4\xb8\xcb\xc7\xd0\xb8\xee\xb4\xc5\xc1\xa6\xcf\xdf" /* 金属杆切割磁力线 @0x5D12B8 */

int VLECanvasView::createChiLiXian()
{
    int i;
    for (i = 0; i < 200; i++)
        if (fact_two_obj[i].flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), tr(GBK_DEVICE_FULL),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    fact_two_obj[i].type = 92;
    fact_two_obj[i].x = m_x;
    fact_two_obj[i].y = m_y;
    fact_two_obj[i].pt3[0][0] = 68;
    fact_two_obj[i].pt3[0][1] = 22;
    fact_two_obj[i].pt3[1][0] = 68;
    fact_two_obj[i].pt3[1][1] = 22;
    fact_two_obj[i].pt3[2][0] = 22;
    fact_two_obj[i].pt3[2][1] = 68;
    fact_two_obj[i].pt3[3][0] = 22;
    fact_two_obj[i].pt3[3][1] = 68;
    fact_two_obj[i].pt3[4][0] = 68;
    fact_two_obj[i].pt3[4][1] = 22;
    fact_two_obj[i].pt3[5][0] = 68;
    fact_two_obj[i].pt3[5][1] = 22;
    fact_two_obj[i].pt3[6][0] = 22;
    fact_two_obj[i].pt3[6][1] = 68;
    fact_two_obj[i].pt3[7][0] = 22;
    fact_two_obj[i].pt3[7][1] = 68;
    fact_two_obj[i].pt1[0][0] = 63;
    fact_two_obj[i].pt1[0][1] = -19;
    fact_two_obj[i].pt2[0][0] = 63;
    fact_two_obj[i].pt2[0][1] = 20;
    fact_two_obj[i].pt1[1][0] = 63;
    fact_two_obj[i].pt1[1][1] = -19;
    fact_two_obj[i].pt2[1][0] = 63;
    fact_two_obj[i].pt2[1][1] = 20;
    fact_two_obj[i].name = tr(GBK_CHILIXIAN);
    fact_two_obj[i].jd[0] = ++jie_dot_no;
    fact_two_obj[i].jd[1] = ++jie_dot_no;
    fact_two_obj[i].jd[2] = ++jie_dot_no;
    fact_two_obj[i].w16 = 0;
    fact_two_obj[i].d232 = 0.1;
    fact_two_obj[i].d240 = 0.0;
    fact_two_obj[i].flag = 1;
    fact_two_obj[i].d256 = 68.0;
    just_obj_no = i;
    creat_key = 0;
    fact_two_obj[i].d272 = 0.0;
    fact_two_obj[i].d264 = 0.1;
    fact_two_obj[i].d280 = 0.5;
    QImage* img = new QImage;
    m_ciLiXianNum++;
    bmp_fact_two_obj[i] = img;
    return 1;
}


