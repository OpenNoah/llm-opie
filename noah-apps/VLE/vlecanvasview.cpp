/* vlecanvasview.cpp — VLECanvasView (the electrical-lab canvas) — round
 * 8fB (§38el, 2026-12-17). See vlecanvasview.h for the class map, the
 * layout, the decoded methods and the stub blueprints. The eight decoded
 * methods: C1, D1, run, stop, paintEvent, setBackgroundColor, stepRepaint,
 * adjustObject (+ the moc surface). initGlobalVar/initUI/redraw/setKey/
 * doing/newProject/procLongPress/procObjectAttribute/loadOriginalImage/
 * toCreateObject/mouse×3 = stubs (the following rounds). */

#include "vlecanvasview.h"
#include "vledraw.h"
#include <qpixmap.h>
#include <qtimer.h>
#include <qpaintdevice.h>   /* bitBlt */
#include <qpaintevent.h>
#include <qmouseevent.h>
#include <string.h>   /* memset (initGlobalVar) */

/* free_all_data — @0x58d420 (284 B) — the vendor's free function (the
 * canvas data model cleanup — D1 calls it). The free-functions round (of
 * the 243) will fill it; the empty stub here name-matches for the D1 link
 * (mangled _Z13free_all_datav — the same). */
void free_all_data()
{
    /* STUB — @0x58d420 (284 B): the data-model global cleanup — the
     * blueprint: the §38eg HLS territory (the 0x7FDA58.. region arrays). */
}

/* new_all_data — @0x5912d4 (2976 B) — the vendor's free function (the
 * canvas data model ALLOCATOR/initializer — newProject calls it after
 * free_all_data). The free-functions round will fill it; the empty stub
 * name-matches for the newProject link (_Z13new_all_datav — the same). */
void new_all_data()
{
    /* STUB — @0x5912d4 (2976 B): the model allocator — the round will
     * fill (the heihezi/dianxian/fact_* arrays' setup). */
}

/* ================= THE DATA-MODEL GLOBALS (8fC §38em) ================
 * The vendor's named .bss globals (GLOBAL OBJECTs in the symtab — the
 * declarations below name-match them). The control block @0x7656E0..: */
int now_file;        /* @0x7656E0 (4 B) */
int show_sign;       /* @0x7656E4 (4 B) */
int creat_key;       /* @0x7656E8 (4 B) — the createObject/setKey key (the
                        vendor's typo "creat" — KEPT (the symbol name)) */
int adjust_key;      /* @0x7656EC (4 B) */
int jie_dot_no;      /* @0x7656F0 (4 B) — do_found_lian2's counter */
int just_obj_no;     /* @0x7656F4 (4 B) — the dianxian[] index */
int heihezi[700];    /* @0x7656F8 (2800 B = 100 × 28) — the black-box object
                        array: {flag@0, x@4, y@8, w@12, h@16, ?@20..27} per
                        object (findHeiHeZi's hit test) */

/* The initGlobalVar memset targets (the §38el blueprint — now NAMED): */
int answer[1002];    /* @0x9E95A0 (4008 B) */
int over[501];       /* @0x9E8DC8 (2004 B) */
int b[1002];         /* @0x9E7E20 (4008 B) — the §38eg NK2_HLS_fun "FP global" */
int a[500002];       /* @0x7FDA58 (2000008 B) — the big model array (the
                        §38eg I/J @0x7FDA50/54 sit just before it) */
/* The element types are GUESSES (int — the sizes are 4-divisible; the
 * memset doesn't care; the HLS/wire rounds will retype as needed). */

VLECanvasView::VLECanvasView(QWidget* parent, const char* name, uint wflags)
    : QWidget(parent, name, wflags)   /* @0x5596ac — the 3-param QWidget ctor */
{
    /* The member ctors run in declaration order (QPixmap×3 @+156/+172/+188
     * — the vendor's QPixmap() calls @0x5596c8-0x559710; VLEDraw @+216 —
     * the vendor's VLEDraw::C1 @0x55972c→0x567d9c; NK2Mp3 @+524 — the
     * vendor's NK2Mp3::C1 @0x559744→0x4bccc8 — all automatic here). The
     * vptr pair (@+0 = vtable+8, @+36 = vtable+416 — the QPaintDevice
     * secondary) is compiler-automatic. */
    m_ptr208 = 0;      /* @0x55971c — sw zero,208(s0) — EXACT */
    m_bgFlag = 0;      /* @0x559720 — sw zero,212(s0) — EXACT */
    /* THE DEVIATION (documented): the skeleton ALSO zeroes m_ptr204 (+204)
     * and m_timer (+520) — the vendor leaves them for initUI (which the
     * skeleton stubs); without the zero-init a constructed skeleton object
     * would crash in D1 (delete garbage / stop() on garbage). */
    m_ptr204 = 0;
    m_timer = 0;
    initUI();          /* @0x55975c→0x559208 (1136 B) — STUB (the partial
                          decode: setFixedSize(320, 214) + the QString
                          building + the 12-pt font + setFont + the widget
                          creations + the anchor+6928 string — the initUI
                          round) */
}

VLECanvasView::~VLECanvasView()
{
    /* @0x525890 (608 B — DECODED): vptr re-store (automatic) → stop()
     * (@0x5258cc→0x525590) → delete the three heap pointers via vtable
     * slot 1 (D0): [+520] (@0x5258d4-4900 — the timer), [+204]
     * (@0x525904-4930), [+208] (@0x525934-4960) → free_all_data()
     * (@0x525964→0x58d420) → ~NK2Mp3(+524) (@0x52597c→0x4bd448) →
     * ~VLEDraw(+216) (@0x525994→0x567ecc) → ~QPixmap(+188/+172/+156) →
     * ~QWidget. The skeleton KEEPS the timer delete; it SKIPS the
     * [+204]/[+208] deletes (the types TBD — initUI allocates them; the
     * documented deviation — the member dtors (m_mp3, m_draw, the QPixmaps)
     * run automatically in the reverse declaration order — matching. */
    stop();
    if (m_timer)
        delete m_timer;   /* @0x5258d4-4900 — the null check + the vtable D0 */
    free_all_data();      /* @0x525964 — the STUB above */
}

void VLECanvasView::run()
{
    /* @0x5255b0 (32 B — EXACT): m_timer->start(50, FALSE) — the 50-ms
     * canvas tick (a1 = 50 @0x5255c4, a2 = 0 via the delay slot @0x5255cc
     * — QTimer::start(int msec, bool sshot = FALSE) — qtimer.h:55 — the
     * SAME pattern as NK2WaitDialog (8eU)). */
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
    /* @0x525d50 (196 B — DECODED): bitBlt(this, 0, 0, &m_screen, 0, 0, -1,
     * -1, Qt::CopyROP, FALSE) — the a0 = this+36 = the QPaintDevice
     * upcast (the MI — automatic); the stack args: sx = 0, sy = 0, sw = -1,
     * sh = -1 (@0x559... the [sp+16..36] stores @0x525d88-0x525d90), rop =
     * CopyROP (0), ignoreMask = FALSE (0). Then the back-buffer adoption:
     * if (!m_back.isNull()) m_screen = m_back — the machine check
     * ([pixmap+12] = data; [data+4] = w @0x525dac-0x525dcc) == the patched
     * isNull() (qpixmap.h:234: !data || data->w == 0) EXACTLY. Then
     * m_back.resize(0, 0) (the tail @0x525df4-0x525e0c — a0 = &m_back
     * @0x525df0) — the pending buffer cleared after the blit (the
     * double-buffer: m_screen = the screen image, m_back = pending). */
    bitBlt(this, 0, 0, &m_screen, 0, 0, -1, -1, Qt::CopyROP, FALSE);
    if (!m_back.isNull())
        m_screen = m_back;
    m_back.resize(0, 0);
}

void VLECanvasView::setBackgroundColor(const QColor& c)
{
    /* @0x526a64 (56 B — DECODED): m_bgFlag = 1 (@0x526a90); m_bgColor =
     * (c.rgb() | 0xff000000) & 0x00FFFFFF — the machine reads [c+4] =
     * QColor::rgbVal (qcolor.h private {uint pix@0; QRgb rgbVal@4}) and
     * applies the OR/AND pair that cancels (= rgbVal & 0xFFFFFF — the
     * literal kept); then the TAIL call redraw() (@0x526a88→0x525e14). */
    m_bgFlag = 1;
    m_bgColor = (c.rgb() | 0xff000000) & 0x00FFFFFF;
    redraw();
}

QColor VLECanvasView::backgroundColor() const
{
    /* @0x5255d0 (72 B — DECODED, 8fC REAL): the BY-VALUE hider of
     * QWidget's const QColor& backgroundColor() const (qwidget.h:224 —
     * non-virtual — the Q_PROPERTY READ pair, qwidget.h:92). The sret
     * convention proves the by-value return: a0 = &ret (the caller's
     * slot), a1 = this → [this+608] = m_bgColor → the QColor(QRgb, uint)
     * ctor (qcolor.h:84 — pixel defaults 0xffffffff) called with
     * (m_bgColor, (uint)-1) — the default passed EXPLICITLY (@0x5255fc
     * li a2,-1) — literal kept; v0 = &ret (the sret epilogue). */
    return QColor(m_bgColor, (uint)-1);
}

/* stepRepaint (@0x5c2b6c 32 B) / adjustObject (@0x5c2b48 36 B) — the
 * SIGNALS THEMSELVES: the vendor's bodies ARE the moc-generated Qt2
 * activate calls (QObject::activate_signal(this, "stepRepaint()"
 * @0x5D3F5C / "adjustObject(int)" @0x5D3F48 — the a1 = the anchor 0x5D0000
 * + 16220/16200 via the delay slots). The skeleton's .moc include
 * generates the identical activate bodies from the signals: declarations —
 * NO cpp definitions here (they would collide with the moc-generated ones). */

/* ============================ THE STUBS ============================ */

void VLECanvasView::initGlobalVar()
{
    /* @0x525510 (128 B — DECODED, 8fC REAL): the four memsets zeroing the
     * canvas data model .bss globals (the §38el addresses — now NAMED):
     *   memset(answer, 0, 4008);   @0x9E95A0
     *   memset(over, 0, 2004);     @0x9E8DC8
     *   memset(b, 0, 4008);        @0x9E7E20 — the §38eg HLS FP global
     *   memset(a, 0, 2000008);     @0x7FDA58 — the big model array */
    memset(answer, 0, sizeof(answer));   /* 4008 */
    memset(over, 0, sizeof(over));       /* 2004 */
    memset(b, 0, sizeof(b));             /* 4008 */
    memset(a, 0, sizeof(a));             /* 2000008 */
}

void VLECanvasView::initUI()
{
    /* @0x559208 (1136 B — STUB + PARTIAL DECODE): setFixedSize(320, 214)
     * (@0x559230-3c) → a local call (@0x559254) → QString building
     * (copy-ctor + fromLatin1(str, -1) + operator+= @0x559264-4a0 + the
     * deleteSelf cleanup paths) → QString::operator= (@0x5592f4) → the
     * 12-pt QFont (copy-ctor + setPointSize(12) @0x559354-380) + setFont
     * (@0x559388-394) → the widget creations (li a0,44 @0x5593b0/0x559410
     * ×2 + the anchor+6928 string @0x559464-47c + the further calls
     * @0x559488-0x559664 — the map = the initUI round). The m_timer (+520)
     * / m_ptr204 (+204) / m_ptr208 (+208) allocations live here (the D1
     * delete targets — the types TBD). */
}

void VLECanvasView::newProject()
{
    /* @0x5268b0 (436 B — DECODED, 8fC REAL up to new_all_data): stop() →
     * m_screen.resize(rect) — the rect = the +76..+88 fields {left@76,
     * top@80, right@84, bottom@88} (w = right-left+1, h = bottom-top+1 —
     * the offset cast: +76 is inside the QWidget base region — the member
     * is unnamed in the vendor); m_bgColor = 0xff7d7d7d (the light-gray
     * default @0x526924); m_back.resize(0,0); m_original.resize(0,0);
     * the +576/+580 words + the +612 word = 0; free_all_data() →
     * m_reserved576[25] = 0 (the +601 BYTE @0x526970) → new_all_data()
     * (@0x5912d4 — the stub). THE TAIL (documented skip — the model round):
     * just_obj_no's stride-848 dianxian[] cleanup (dianxian[jon*848+816]
     * = 0 @0x5269d8; [[0x648378]] = 0 @0x5269d0; the call @0x5C5998
     * @0x5269d4; the QPixmap::resize tail @0x5269e4+). */
    stop();
    {
        int* r = (int*)((char*)this + 76);   /* the rect {left, top, right, bottom} */
        m_screen.resize(r[2] - r[0] + 1, r[3] - r[1] + 1);
    }
    m_bgColor = 0xff7d7d7d;
    m_back.resize(0, 0);
    m_original.resize(0, 0);
    *(int*)(void*)&m_reserved576[0] = 0;   /* +576 */
    *(int*)(void*)&m_reserved576[4] = 0;   /* +580 */
    free_all_data();
    m_reserved576[25] = 0;                 /* +601 — the byte store */
    new_all_data();
    /* THE TAIL — the documented skip above (the dianxian/just_obj_no
     * cleanup + the 0x5C5998 call + the resize tail — the model round). */
}

void VLECanvasView::procLongPress()
{
    /* @0x547680 (884 B) — STUB (the slot — the moc "procLongPress()"). */
}

void VLECanvasView::procObjectAttribute()
{
    /* — STUB (the slot — the moc "procObjectAttribute()"). */
}

void VLECanvasView::redraw()
{
    /* @0x525e14 (208 B — PARTIAL DECODE, STUB): the local call @0x5255d0
     * (a0 = s1, a1 = s0 @0x525e3c-4c) → QPixmap::fill(QColor const&)
     * (@0x525e5c — the a1 = s1 color) → the local call @0x588fe8
     * (@0x525e74-7c) → QWidget::repaint(int,int,int,int,bool)
     * (@0x525ea8 — a0 = s0, a1 = 0, a2 = 0, ...) — the register mapping
     * (s0/s1/s2) + the 0x5255d0/0x588fe8 identities = the initUI/update
     * rounds. The setBackgroundColor tail-calls here. */
}

void VLECanvasView::doing()
{
    /* @0x526038? (932 B) — STUB (the slot — the moc "doing()"; the §38eg
     * HLS caller — the moveCiTie/moveWenDuJiYeMian/moveShuiWeiJiYeMian/
     * moveHuaPian/doing cluster @0x526038-0x527e58). */
}

void VLECanvasView::setKey(E_CREATE_KEY key)
{
    /* @0x526a9c (252 B — PARTIAL DECODE, STUB): qDebug("...ick: %d"
     * @0x5D0FE8 — the mid-string pointer into "cAick: %d" @0x5D0FE6 — the
     * vendor oddity); the key global @0x7656E8 (.bss — s0 @0x526ac8);
     * if (key == current) return (@0x526ae4); the current == -1 path
     * (@0x526af8→0x526b1c) = the global stride computation (sll 3/sll 7/
     * subu/addu/sll 3 @0x526b2c-3c — the canvas data model arrays — the
     * map = the data model rounds); the main path stores the key
     * (@0x526b00) — and the QPixmap::resize(pixmap188, 0, 0) setup
     * (@0x526aec-afc) is a DEAD LOAD (t9/a0-a2 set, never called — the
     * vendor codegen artifact). The E_CREATE_KEY values = the create-
     * family rounds. */
    (void)key;
}

void VLECanvasView::loadOriginalImage()
{
    /* @0x5549b0 (15512 B) — STUB (the slot — the moc
     * "loadOriginalImage()"; the m_original (+188) loader — the save/load
     * rounds). */
}

void VLECanvasView::toCreateObject()
{
    /* @0x554380 (264 B) — STUB (the slot — the moc "toCreateObject()"). */
}

void VLECanvasView::mousePressEvent(QMouseEvent*)
{
    /* (624 B) — STUB (the virtual override — the mouse rounds). */
}

void VLECanvasView::mouseReleaseEvent(QMouseEvent*)
{
    /* (696 B) — STUB (the virtual override — the mouse rounds). */
}

void VLECanvasView::mouseMoveEvent(QMouseEvent*)
{
    /* (1764 B) — STUB (the virtual override — the mouse rounds). */
}

int VLECanvasView::findHeiHeZi(int x, int y)
{
    /* @0x52373c (156 B — DECODED, 8fC REAL): the hit test over heihezi[]
     * — 100 objects × 28 B {flag@0, x@4, y@8, w@12, h@16, ?@20..27}:
     * for each slot with flag != 0: if (obj.x < x < obj.x+obj.w && obj.y
     * < y < obj.y+obj.h) → return the index; after 100 → return -1. The
     * machine: the array ADDRESS via the GOT slot (the vendor's file-static
     * convention — our global decl matches), the stride 28 = 7 ints, the
     * count 100 (li t0,100 @0x523754), the slti chain = the four-sided
     * point-in-rect. */
    int* objs = heihezi;
    for (int i = 0; i < 100; i++, objs += 7) {
        if (objs[0] != 0) {
            if (objs[1] < x && x < objs[1] + objs[3] &&
                objs[2] < y && y < objs[2] + objs[4])
                return i;
        }
    }
    return -1;
}

void VLECanvasView::createObject()
{
    /* @0x553f2c (1108 B — DECODED via the 8fC mini-emulator trace): the
     * creat_key dispatcher — the vendor's binary-search switch over the
     * key global (creat_key @0x7656E8) with the 26 machine-verified cases
     * (the enum E_CREATE_KEY) → the create* tail calls (jr t9). The
     * default: return (the epilogue move v0,zero @0x5540ec — the void
     * return with the zeroed v0 artifact). The vendor's tree also carries
     * the DEAD li artifacts (2,3,5,13,21,22,51,82,83,86,96,2001,3000 —
     * they trace to the default — not cases). */
    switch (creat_key) {
    case E_KEY_1:    createDianZhuShi();      break;
    case E_KEY_4:    createShuZiFuTeBiao();   break;
    case E_KEY_6:    createDengPao();         break;
    case E_KEY_7:    createDanDanKaiGuan();   break;
    case E_KEY_8:    createBaoXianShi();      break;
    case E_KEY_12:   createBianZhuQi();       break;
    case E_KEY_14:   createBianZhuXiang();    break;
    case E_KEY_23:   createGanDianChiZhu();   break;
    case E_KEY_24:   createXuDianChiZhu();    break;
    case E_KEY_25:   createDianChi9V();       break;
    case E_KEY_41:   createPuTongFuTeBiao();  break;
    case E_KEY_52:   createDianLiuJi();       break;
    case E_KEY_53:   createShuZiOuMuBiao();   break;
    case E_KEY_54:   createWanYongBiao();     break;
    case E_KEY_55:   createWeiAnBiao();       break;
    case E_KEY_61:   createXinHaoDeng();      break;
    case E_KEY_62:   createDianLing();        break;
    case E_KEY_81:   createJiDianQi();        break;
    case E_KEY_84:   createShuiWeiJi();       break;
    case E_KEY_85:   createWenDuJi();         break;
    case E_KEY_91:   createXianQuanChiTie();  break;
    case E_KEY_94:   createZhiLiuDianDongJi();break;
    case E_KEY_95:   createZhiLiuFaDianJi();  break;
    case E_KEY_1000: createZhuShi();          break;
    case E_KEY_2000: createHeiHeZi();         break;
    case E_KEY_4000: createTuPian();          break;
    default: break;   /* @0x5540e8 — return (v0 = 0) */
    }
}

/* The 26 create* stubs — the createObject dispatch targets (the bodies
 * land in the create-family rounds; the names/addresses per the header). */
void VLECanvasView::createDianZhuShi()     { /* @0x5479f4 (2164 B) — STUB */ }
void VLECanvasView::createShuZiFuTeBiao()  { /* @0x54cecc — STUB */ }
void VLECanvasView::createDengPao()        { /* @0x5534e4 (2632 B) — STUB */ }
void VLECanvasView::createDanDanKaiGuan()  { /* @0x52eaa4 — STUB */ }
void VLECanvasView::createBaoXianShi()     { /* @0x533770 (1216 B) — STUB */ }
void VLECanvasView::createBianZhuQi()      { /* @0x548268 (2300 B) — STUB */ }
void VLECanvasView::createBianZhuXiang()   { /* @0x55097c (2140 B) — STUB */ }
void VLECanvasView::createGanDianChiZhu()  { /* @0x54b52c (2160 B) — STUB */ }
void VLECanvasView::createXuDianChiZhu()   { /* @0x54a474 (2172 B) — STUB */ }
void VLECanvasView::createDianChi9V()      { /* @0x549c20 (2132 B) — STUB */ }
void VLECanvasView::createPuTongFuTeBiao() { /* @0x54f740 — STUB */ }
void VLECanvasView::createDianLiuJi()      { /* @0x54ed84 (2492 B) — STUB */ }
void VLECanvasView::createShuZiOuMuBiao()  { /* @0x54c5ec (2272 B) — STUB */ }
void VLECanvasView::createWanYongBiao()    { /* @0x52ef50 (1300 B) — STUB */ }
void VLECanvasView::createWeiAnBiao()      { /* @0x54e36c (2584 B) — STUB */ }
void VLECanvasView::createXinHaoDeng()     { /* @0x552c74 (2160 B) — STUB */ }
void VLECanvasView::createDianLing()       { /* @0x552404 (2160 B) — STUB */ }
void VLECanvasView::createJiDianQi()       { /* @0x532f44 (996 B) — STUB */ }
void VLECanvasView::createShuiWeiJi()      { /* @0x551aec (2328 B) — STUB */ }
void VLECanvasView::createWenDuJi()        { /* @0x5511d8 (2324 B) — STUB */ }
void VLECanvasView::createXianQuanChiTie() { /* @0x534ff0 (1336 B) — STUB */ }
void VLECanvasView::createZhiLiuDianDongJi() { /* @0x534608 (1260 B) — STUB */ }
void VLECanvasView::createZhiLiuFaDianJi() { /* @0x53411c (1260 B) — STUB */ }
void VLECanvasView::createZhuShi()         { /* @0x53259c (1196 B) — STUB */ }
void VLECanvasView::createHeiHeZi()        { /* @0x532328 (628 B) — STUB */ }
void VLECanvasView::createTuPian()         { /* @0x5319e0 (1572 B) — STUB */ }

/* round 8fB — the .moc include (MOCGROUPS): Q_OBJECT; the 2 signals
 * (adjustObject(int)/stepRepaint() — the moc-generated Qt2 activate bodies)
 * + the 10 slots (initGlobalVar/initUI/newProject/procLongPress/
 * procObjectAttribute/redraw/doing/setKey(E_CREATE_KEY)/loadOriginalImage/
 * toCreateObject) → className @0x?, staticMetaObject (the vendor 1036 B —
 * the big signal/slot table), initMetaObject (176 B), metaObject (28 B),
 * tr (92 B), metaObjE (4 B) — the surface matches; the moc DATA (the
 * string table @0x5D3F38 "VLECanvasView" + the names) matches via the
 * declarations. NO Q_ENUMS (the vendor's moc block carries no enum strings
 * — consistent). */
#include "vlecanvasview.moc"
