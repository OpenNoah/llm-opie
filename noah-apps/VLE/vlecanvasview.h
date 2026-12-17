#ifndef VLECANVASVIEW_H
#define VLECANVASVIEW_H

#include <qwidget.h>
#include <qstring.h>
#include <qcolor.h>
#include <qpixmap.h>
#include "nk2mp3.h"
#include "vledraw.h"

class QTimer;
class QPaintEvent;
class QMouseEvent;

/* VLECanvasView — the vendor's electrical-lab CANVAS (the circuit drawing
 * surface — 320×214 px per initUI's setFixedSize; the largest VLE class:
 * 96 vendor-only symbols, ~150 KB of code).
 *
 * ROUND 8fB (§38el, 2026-12-17) — SKELETON + the first EIGHT methods
 * RECONSTRUCTED (C1 @0x559678 508 B, D1 @0x525890 608 B, D0 @0x? 632 B,
 * stop @0x525590 32 B, run @0x5255b0 32 B, paintEvent @0x525d50 196 B,
 * setBackgroundColor @0x526a64 56 B, stepRepaint @0x5c2b6c 32 B,
 * adjustObject @0x5c2b48 36 B); initGlobalVar + the 8 slots + the 3 mouse
 * virtuals + initUI STUBBED + blueprinted (the createX/find/move/save/load
 * family = the following rounds).
 *
 * BASE: VLECanvasView : QWidget — and QWidget : QObject, QPaintDevice in
 * this tree (qwidget.h:61) → the MI: the QObject vptr @+0, the QPaintDevice
 * vptr @+36 (= _ZTV13VLECanvasView+416 — the secondary vtable {offset-to-top
 * -36, typeinfo NULL (no RTTI), D1/D0 thunks only — QPaintDevice's virtual
 * surface = the destructor alone}). The +36 secondary = the SAME pattern as
 * NK2Dialog's "+36 (QPD)" thunks (8eY) — automatic via the QWidget base.
 * sizeof(VLECanvasView) = **616** (the VLEMainWindow::initUI caller
 * @0x51d8b4: new(616) → C1(obj, parent, 0, 0) → [mainWindow+288]).
 *
 * THE LAYOUT (the offsets proven by C1/D1/setKey/setBackgroundColor/run/
 * stop/paintEvent):
 *   +0..+35   the QObject subobject (QObject : Qt — sizeof(QObject) = 36 in
 *             this toolchain — 8fB §38el: proven by the VLECanvasView C1
 *             member placement + the QWidget MI)
 *   +36       QPaintDevice vptr (the secondary — automatic; its subobject
 *             +36..+155 region + the QWidget members — the vendor's
 *             QWidget = 156 B total, EXACT like ours)
 *   +156      QPixmap m_screen — the SCREEN image (paintEvent bitBlts it)
 *   +172      QPixmap m_back — the PENDING back buffer (paintEvent adopts
 *             it when !isNull() then resize(0,0) — the double-buffer)
 *   +188      QPixmap m_original — the original image (setKey's resize
 *             target; loadOriginalImage's product — TBD)
 *   +204      void* — a heap object (D1 deletes via vtable D0 — the type
 *             TBD: initUI allocates; NOT initialized by C1 — literal)
 *   +208      void* — a heap object (D1 deletes via vtable D0 — TBD; C1
 *             zeroes it @0x55971c)
 *   +212      int m_bgFlag — setBackgroundColor sets 1 (@0x526a90); C1
 *             zeroes (@0x559720)
 *   +216      VLEDraw m_draw — 304 B (QObject 36 + the 268-B placeholder
 *             reserve — vledraw.h LOCKS the size; +216..+519)
 *   +520      QTimer* m_timer — run(): start(50, FALSE); stop(): stop()
 *   +524      NK2Mp3 m_mp3 — 52 B (the 8eZ class — C1 @0x4bccc8 here)
 *   +576..+607 32 B reserved (undecoded — initUI/update family may use)
 *   +608      QRgb m_bgColor — setBackgroundColor stores ([c+4] = rgbVal |
 *             0xff000000) & 0x00FFFFFF (@0x526a98)
 *   +612..+615 4 B reserved
 *
 * C1 (508 B — DECODED): QWidget(parent, name, wflags) → the vptr pair →
 * QPixmap×3 (default ctors @+156/+172/+188) → +208/+212 = 0 → VLEDraw ctor
 * @+216 → NK2Mp3 ctor @+524 → initUI() (@0x559208 1136 B — STUBBED: the
 * partial decode = setFixedSize(320, 214) + QString building (fromLatin1 +
 * operator+=) + a 12-pt QFont + setFont + several widget creations + the
 * anchor+6928 string — the full map = the initUI round). NOTE: the skeleton
 * C1 ALSO zeroes +204/+520 (the vendor leaves them for initUI — the stub
 * initUI never sets them → the zero-init prevents a D1 crash; documented
 * deviation).
 *
 * D1 (608 B — DECODED): vptr re-store → stop() → delete [+520] (the timer
 * via vtable D0... actually QTimer::stop... no — D1 deletes the three heap
 * pointers via vtable slot 1 = D0: [+520], [+204], [+208]) →
 * free_all_data() (@0x58d420 284 B — the free-function round; an empty
 * stub here) → ~NK2Mp3(+524) → ~VLEDraw(+216) → ~QPixmap(+188/+172/+156)
 * → ~QWidget. The skeleton SKIPS the [+204]/[+208] deletes (the types TBD
 * — deleting void* wrongly would crash; documented deviation; the timer
 * delete is kept).
 *
 * run (32 B — EXACT): m_timer->start(50, FALSE) — the 50-ms canvas tick
 * (the SAME pattern as NK2WaitDialog 8eU).
 * stop (32 B — EXACT): m_timer->stop() (tail).
 *
 * paintEvent (196 B — DECODED): bitBlt(this, 0, 0, &m_screen, 0, 0, -1, -1,
 * Qt::CopyROP, FALSE) — the a0 = this+36 = the QPaintDevice upcast (the MI!);
 * then if (!m_back.isNull()) m_screen = m_back — the machine check
 * ([pixmap+12] = data; [data+4] = w — EXACTLY the patched isNull()
 * (qpixmap.h:234: !data || data->w == 0)); then m_back.resize(0, 0) (tail —
 * the pending buffer cleared after the blit).
 *
 * setBackgroundColor (56 B — DECODED): m_bgFlag = 1; m_bgColor = (c.rgb() |
 * 0xff000000) & 0x00FFFFFF — the machine reads [c+4] = QColor::rgbVal
 * (qcolor.h private: {uint pix@0; QRgb rgbVal@4}) and the OR/AND pair
 * cancels (= rgbVal & 0xFFFFFF — literal kept); then the TAIL call
 * redraw() (@0x525e14).
 *
 * stepRepaint (32 B) / adjustObject (36 B) — SIGNALS (the moc-generated
 * Qt2 activate bodies): emit "stepRepaint()" / "adjustObject(int)" — the
 * activate_signal calls carry the name strings @0x5D3F5C/0x5D3F48 (the moc
 * block @0x5D3F38 "VLECanvasView": adjustObject(int), stepRepaint() = the
 * signals; newProject(), procLongPress(), procObjectAttribute(), redraw(),
 * doing(), setKey(E_CREATE_KEY), loadOriginalImage(), toCreateObject() =
 * the slots).
 *
 * initGlobalVar (128 B — DECODED, STUBBED): four memsets zeroing the
 * canvas data model .bss globals — memset(0x9E95A0, 0, 4008);
 * memset(0x9E8DC8, 0, 2004); memset(0x9E7E20, 0, 4008 — the §38eg HLS FP
 * global!); memset(0x7FDA58, 0, 0x1EA3C8 = 2000008). The globals belong to
 * the canvas data model / HLS rounds (the skeleton binary's .bss differs —
 * the stub + blueprint; the addresses/sizes recorded here).
 *
 * setKey (252 B — PARTIAL): qDebug("...ick: %d" @0x5D0FE8 — the mid-string
 * pointer into "cAick: %d" @0x5D0FE6 — vendor oddity); the key global
 * @0x7656E8 (.bss); if (key == current) return; the current == -1 path =
 * a global stride computation (0x526b1c+: sll/subu/addu — the canvas data
 * model arrays); the resize setup (pixmap188, 0, 0) is a DEAD LOAD on the
 * main path (t9/a0-a2 set, never called — vendor codegen artifact). The
 * E_CREATE_KEY values = the create-family rounds.
 *
 * redraw (208 B — PARTIAL): local 0x5255d0 call + QPixmap::fill(color) +
 * local 0x588fe8 call + QWidget::repaint(0, 0, ...) — the initUI/update
 * rounds.
 *
 * The remaining family (the following rounds): the 30+ create* methods
 * (createDianZhu/createDianYuan/createDianChi9V/createXuDianChi/
 * createGanDianChi/createWeiAnBiao/createWenDuJi/createShuiWeiJi/
 * createDianLiuJi/createDengPao/createXinHaoDeng/createDianLing/
 * createBianZhuQi/createBianZhuXiang/createBaoXianShi/createErJiGuan/
 * createJiDianQi/createWanYongBiao/createHeiHeZi/createTuPian/
 * createZhuShi/createQuXian/createDaoXian/createChiLiXian/
 * createDanDanKaiGuan/createDanShuangKaiGuan/createShuZiFuTeBiao/
 * createShuZiOuMuBiao/createPuTongFuTeBiao/createShuZiAnPeiBiao/
 * createPuTongAnPeiBiao/createXianQuanChiTie/createZhiLiuFaDianJi/
 * createZhiLiuDianDongJi/createGanDianChiZhu/createXuDianChiZhu...),
 * find/move (find_dianxian_xy 3216, find_obj_to_move 3836,
 * do_found_lian1/2, findObject 1944, findHeiHeZi 156, moveCiTie/moveOther/
 * moveHuaPian/moveWenDuJiYeMian/moveShuiWeiJiYeMian — the §38eg HLS
 * callers), deleteObject 9264, repairObject, turnObject, newProject 436,
 * createObject 1108, do_creat_dianxian 5936, the save/load monsters
 * (saveDataList 48964, readDataList 19644, saveToFile 1668, openFromFile
 * 1572, loadOriginalImage 15512), run-family (doing 932, procTiming 3008,
 * procLongPress 884, procObjectAttribute, update_t 508, update_v 12604,
 * haveAdjustedObject 908, changePictureOrSymbol), toCreateObject/toCreate
 * HeiHeZi, initPopupMenu 2824, openHeiHeZi 304, the mouse×3 virtuals
 * (624/696/1764), free_all_data (284).
 */
class VLECanvasView : public QWidget
{
    Q_OBJECT
public:
    enum E_CREATE_KEY {
        E_CREATE_KEY_INVALID = -1   /* the placeholder — the values land with
                                       the create-family rounds (setKey's
                                       machine: current == -1 → the special
                                       path @0x526af8) */
    };

    VLECanvasView(QWidget* parent = 0, const char* name = 0, uint wflags = 0);
    ~VLECanvasView();

    void run();               /* @0x5255b0 (32 B) — m_timer->start(50, FALSE) */
    void stop();              /* @0x525590 (32 B) — m_timer->stop() */
    void setBackgroundColor(const QColor&);  /* @0x526a64 (56 B) — the virtual override */

    void mousePressEvent(QMouseEvent*);    /* @0x525? (624 B) — STUB */
    void mouseReleaseEvent(QMouseEvent*);  /* (696 B) — STUB */
    void mouseMoveEvent(QMouseEvent*);     /* (1764 B) — STUB */

signals:
    void adjustObject(int);   /* @0x5c2b48 (36 B) — the moc activate body */
    void stepRepaint();       /* @0x5c2b6c (32 B) — the moc activate body */

public slots:
    void initGlobalVar();     /* @0x525510 (128 B) — STUB (the 4 memsets — blueprint above) */
    void initUI();            /* @0x559208 (1136 B) — STUB (the partial decode above) */
    void newProject();        /* @0x5268b0 (436 B) — STUB */
    void procLongPress();     /* @0x547680 (884 B) — STUB */
    void procObjectAttribute();/* — STUB */
    void redraw();            /* @0x525e14 (208 B) — STUB (the partial decode above) */
    void doing();             /* @0x526038? (932 B) — STUB (§38eg HLS caller) */
    void setKey(E_CREATE_KEY);/* @0x526a9c (252 B) — STUB (the partial decode above) */
    void loadOriginalImage(); /* @0x5549b0 (15512 B) — STUB */
    void toCreateObject();    /* @0x554380 (264 B) — STUB */

protected:
    void paintEvent(QPaintEvent*);   /* @0x525d50 (196 B) — DECODED (above) */

private:
    QPixmap m_screen;      /* +156 */
    QPixmap m_back;        /* +172 */
    QPixmap m_original;    /* +188 */
    void*   m_ptr204;      /* +204 — the D1 delete target (type TBD — initUI) */
    void*   m_ptr208;      /* +208 — the D1 delete target (type TBD — initUI) */
    int     m_bgFlag;      /* +212 */
    VLEDraw m_draw;        /* +216 — 304 B (QObject 36 + 268 reserve — the placeholder locks it) */
    QTimer* m_timer;       /* +520 */
    NK2Mp3  m_mp3;         /* +524 — 52 B */
    QRgb    m_reserved576[8];  /* +576..+607 — reserved (undecoded) */
    QRgb    m_bgColor;     /* +608 */
    QRgb    m_reserved612; /* +612..+615 — reserved */
};

#endif /* VLECANVASVIEW_H */
