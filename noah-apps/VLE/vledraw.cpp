/* vledraw.cpp — VLEDraw (round 8fB §38el; the class STRUCTURE landed 8gBH
 * §38lf — the VLPainter member @+40 + the sizeof-304 lock; C1/D1 are now
 * COMPLETE). The drawing family (redraw() + the 53 Draw_* members, ~150KB)
 * is the next multi-round arc.
 *
 * THE VLEDraw DEPENDENCY ANALYSIS (8gBI — the recon of the smallest
 * members shows the class is DEEPLY INTERCONNECTED — NOT leaf-by-leaf):
 *  - Draw_zhu_shi_s (@0x56eabc, 260 B): iterates note_array (100×56
 *    @0x7661E8 — the flag = [rec+0], bound 100); for each live note it
 *    calls **drawZhuShi(ZHU_SHI_S&, bool, int, int) (@0x56d85c — 4704 B!)**
 *    — the [gp−26372] slot. Its bool = (adjust_key == 1000) ?
 *    ((i ^ just_obj_no) < 1) : 0 — [gp−29680]=adjust_key (0x7656EC),
 *    [gp−26912]=just_obj_no (0x7656F4), [gp−32236]=note_array. So the
 *    SMALLEST Draw_* member depends on a 4704 B helper.
 *  - Draw_heihezi (@0x55f638, 364 B): 8 jalr's — NOT a leaf (calls
 *    helpers + the painter).
 *  - Draw_pic (@0x55d7d8, 416 B): 8 distinct GOT slots — NOT a leaf.
 * THE CONSEQUENCE: the ~150KB drawing family is a dependency GRAPH (the
 * Draw_* members call the drawZhuShi/drawDianXian/Draw_* helpers, which
 * call the painter + the fact arrays). The reconstruction is BOTTOM-UP:
 * (1) map the dependency graph (resolve every member's call targets);
 * (2) the leaf helpers first (drawZhuShi, drawDianXian, ...); (3) the
 * Draw_* members; (4) redraw() + redrawFunGraph() (the hub — 8fu DECODED).
 * It is a LONG multi-round effort — each round a few functions. */

#include "vledraw.h"
#include <qcolor.h>          /* 8gBK — Draw_heihezi's QColor (the QRgb brush) */
#include <qbrush.h>          /* 8gBK — Draw_heihezi's QBrush (the solid fill) */

extern int fact_two_obj[];   /* @0x7677C8 — the 200×312 two_obj fact array
                              * (the definition is in vlecanvasview.cpp —
                              * redraw()'s two flag-walkers read it; 8gBJ).
                              * The stride = 78 ints (312 B); the walker
                              * reads e[1] (+4 — the type) + e[2] (+8 — the
                              * flag; flag == 0 breaks). */

extern int heihezi[];        /* 8gBK — @0x7656F8 (the 100×28 B black-box array;
                              * the definition is in vlecanvasview.cpp —
                              * `int heihezi[700];`. Draw_heihezi's walker:
                              * the 28-B (7-int) stride, the layout
                              * {flag@0, x@4, y@8, w@12, h@16, color@20,
                              * name@24} — §38em/§38fH). */
extern QColor* g_color_ptr;  /* 8gBK — the 0x646F10 slot equivalent (§38gq's
                              * DEAD NULL color slot — 0 in the vendor file,
                              * "34 refs, ALL loads, NO writer"; every deref
                              * faults). The definition is in vlecanvasview.cpp
                              * (`QColor* g_color_ptr = 0;`). */

VLEDraw::VLEDraw()
{
    /* @0x567d9c (152 B — DECODED 8gBG). THE MACHINE:
     * 1. QObject::QObject(this, 0, 0) — [gp−24272] = QObject::QObject
     *    (QObject*, char const*) (the base — automatic here).
     * 2. VLPainter::VLPainter(this+40) — [gp−21664] = 0x463424 =
     *    _ZN9VLPainterC1Ev. THE +40 MEMBER IS A VLPainter (the thin
     *    QPainter subclass — no vtable, no own members — 8eE).
     * 3. [this] = _ZTV7VLEDraw + 8 — [gp−27656] = 0x644240 = the vtable;
     *    +8 = the Itanium address point (past offset-to-top + typeinfo).
     * THE +36..+39 GAP: the painter lands @+40 (NOT +36) — QPainter's
     * 8-byte alignment forces the +36..+39 pad.
     * **DONE (8gBH)**: the C++ class now carries `char m_pad36[4];
     * VLPainter m_painter; char m_reserved[264 - (int)sizeof(VLPainter)];`
     * → the painter lands @+40 + sizeof(VLEDraw) HELD AT 304 (VERIFIED by
     * the negative-array typedef `vle_draw_sizeof_lock` — the build gate
     * confirms it). This empty body does all three automatically: the
     * QObject base (default = (0,0)), the m_painter member construction,
     * and the vtable store — matching the vendor's C1. */
}

VLEDraw::~VLEDraw()
{
    /* @0x567ecc (144 B — DECODED 8gBG). THE MACHINE:
     * 1. [this] = _ZTV7VLEDraw + 8 — the vtable RESET (the base's vptr
     *    during destruction — [gp−27656]+8).
     * 2. QPainter::~QPainter(this+40) — [gp−21152] = QPainter::~QPainter()
     *    (the +40 VLPainter member's destruction — VLPainter adds nothing,
     *    so ~VLPainter IS ~QPainter).
     * 3. TAIL QObject::~QObject(this) — [gp−21808] = QObject::~QObject()
     *    (the `jr t9` tail — the base destruction).
     * **DONE (8gBH)**: this empty body does all three automatically — the
     * m_painter member destruction (~VLPainter == ~QPainter), the QObject
     * base destruction, the vtable — matching the vendor's D1. */
}

void VLEDraw::redraw(QPixmap& pm)
{
    /* @0x588FE8 (688 B — DECODED 8fu, COMMENT-ONLY: the DRAWING-FAMILY
     * HUB — it calls THIRTEEN Draw_* members + the painter at this+40,
     * all VLEDraw-round territory (the placeholder class has no members
     * yet; the +40 VLPainter is C1's construction target @0x567dd4).
     * THE FULL MACHINE (documented so the VLEDraw round is a pure
     * transcription):
     * 1. THE GUARD: X = [pm+12] (the QPixmapData* — the data member at
     *    pixmap+12, the QPaintDevice base being 12 B); if (!X) return;
     *    if (X[4] == 0) return — X[4] = data->w (QPixmapData :
     *    QShared { ref@0, w@4, h@8 } — qpixmap.h:184-213) — the
     *    isNull() guard (qpixmap.h:234: !data || data->w == 0 — the
     *    paintEvent's check pattern, §38em).
     * 2. painter (this+40 — the VLPainter member): painter.begin(&pm)
     *    (QPainter::begin(QPaintDevice const*)); painter.setFontSize(12);
     *    painter.setPenWidth(1) (the VLPainter methods — 8eE REAL).
     * 3. Draw_pic()
     * 4. LOOP 1 (fact_two_obj — the flag@+8 walker from entry 0, i <
     *    200, flag == 0 breaks): type = flag[-1] (+4); type == 91 →
     *    Draw_xianquan_and_citie(i); type == 92 →
     *    Draw_qiege_and_jinshugan(i); else skip.
     * 5. Draw_two_obj()
     * 6. Draw_ddszkg(); Draw_dcjdq(); Draw_hdbzq(); Draw_3_15vbiao();
     *    Draw_06_3abiao() (five, in this order).
     * 7. LOOP 2 (fact_two_obj AGAIN — s3 reused as the 200 limit):
     *    type == 93 → Draw_JLFDJ(i); type == 94 → Draw_ZLDDJ(i);
     *    type == 95 → Draw_ZLFDJ(i); else skip. (The t9-SHARING trick:
     *    the type-93 fallthrough reaches the shared jalr with t9 =
     *    Draw_JLFDJ still loaded; the 94/95 branches reload t9.)
     * 8. Draw_zhu_shi_s(); drawDianXian(); Draw_heihezi()
     * 9. painter.end() (QPainter::end on this+40).
     * The THIRTEEN Draw_* members + the +40 VLPainter: the VLEDraw
     * round (53 symbols — Draw_baoxiansi et al.) reconstructs the class;
     * redraw lands with it.
     *
     * **IMPLEMENTED (8gBJ)** — the 15 Draw_* members are declared + STUBBED
     * (the bottom-up reconstruction fills them). THE GUARD: pm.isNull()
     * (== the vendor's [pm+12]/[X+4] — !data || data->w == 0 — qpixmap.h:
     * 234). THE fact_two_obj WALKERS: e[2] (+8 — the flag; == 0 breaks),
     * e[1] (+4 — the type); loop 1 = types 91/92, loop 2 = types 93/94/95.
     */
    if (pm.isNull())
        return;
    m_painter.begin(&pm);
    m_painter.setFontSize(12);
    m_painter.setPenWidth(1);
    Draw_pic();
    for (int i = 0; i < 200; i++) {           /* LOOP 1 */
        int* e = fact_two_obj + i * 78;       /* the 312-B stride = 78 ints */
        if (e[2] == 0)
            break;                            /* the flag@+8 */
        int type = e[1];                      /* the type@+4 */
        if (type == 91)
            Draw_xianquan_and_citie(i);
        else if (type == 92)
            Draw_qiege_and_jinshugan(i);
    }
    Draw_two_obj();
    Draw_ddszkg();
    Draw_dcjdq();
    Draw_hdbzq();
    Draw_3_15vbiao();
    Draw_06_3abiao();
    for (int i = 0; i < 200; i++) {           /* LOOP 2 */
        int* e = fact_two_obj + i * 78;
        if (e[2] == 0)
            break;
        int type = e[1];
        if (type == 93)
            Draw_JLFDJ(i);
        else if (type == 94)
            Draw_ZLDDJ(i);
        else if (type == 95)
            Draw_ZLFDJ(i);
    }
    Draw_zhu_shi_s();
    drawDianXian();
    Draw_heihezi();
    m_painter.end();
}

void VLEDraw::redrawFunGraph(QPixmap& pm)
{
    /* @0x56EBC0 (200 B — DECODED + IMPLEMENTED, round 8gBL). The fun_graph
     * (函数图象 — function-graph) canvas redraw — the SECOND public entry
     * (VLECanvasView calls it beside redraw(); the mouseMove fun_graph-drag
     * target, 8gC). A SMALL MIRROR of redraw(): the same guard + the same
     * painter setup — but the ONLY Draw_* member it calls is Draw_zhu_shi_s
     * (the annotation walk — no meters, no objects). THE MACHINE:
     *   1. THE GUARD: X = [pm+12] (the QPixmapData* — data @+12, the
     *      QPaintDevice base being 12 B); if (!X) return; w = [X+4]
     *      (data->w — QPixmapData : QShared {ref@0, w@4, h@8}); if (w == 0)
     *      return — == pm.isNull() (qpixmap.h:234: !data || data->w == 0)
     *      — THE SAME guard as redraw() (8gBJ).
     *   2. s1 = this; s0 = this+40 (the m_painter member).
     *   3. painter.begin(pm) — [gp−25288] = QPainter::begin(QPaintDevice
     *      const*); a1 = pm UNCHANGED from the arg register (the vendor
     *      passes the pixmap itself — the same call shape as redraw()'s
     *      m_painter.begin(&pm)).
     *   4. painter.setFontSize(12) — [gp−31640] = 0x463650 = VLPainter::
     *      setFontSize (8eE REAL); a1 = 12 set in the jalr's delay slot.
     *   5. painter.setPenWidth(1) — [gp−28248] = 0x463124 = VLPainter::
     *      setPenWidth (8eE REAL); a1 = 1 ditto.
     *   6. Draw_zhu_shi_s() — [gp−28312] = 0x56EABC (260 B — the 8gBJ STUB
     *      for now; the note-array walker + drawZhuShi land in a later
     *      round); a0 = this (s1) set in the delay slot.
     *   7. THE TAIL painter.end() — [gp−32136] = QPainter::end(); the
     *      vendor makes it a TRUE tail call (the epilogue — ra/s1/s0 — runs
     *      BEFORE `jr t9`; sp restores in the delay slot); here simply the
     *      final statement. */
    if (pm.isNull())
        return;
    m_painter.begin(&pm);
    m_painter.setFontSize(12);
    m_painter.setPenWidth(1);
    Draw_zhu_shi_s();
    m_painter.end();
}

/* THE 15 Draw_* MEMBERS redraw() calls (8gBJ — STUBBED; the bottom-up
 * reconstruction fills them — the leaf helpers + the members' bodies land
 * in the VLEDraw rounds). The addresses + sizes: the vledraw.h
 * declarations. */
void VLEDraw::Draw_pic()
{
    /* STUB — @0x55d7d8 (416 B). */
}
void VLEDraw::Draw_xianquan_and_citie(int)
{
    /* STUB — @0x55d510 (712 B) — the type-91. */
}
void VLEDraw::Draw_qiege_and_jinshugan(int)
{
    /* STUB — @0x5756c8 (20380 B!) — the type-92. */
}
void VLEDraw::Draw_two_obj()
{
    /* STUB — @0x588a64 (1412 B). */
}
void VLEDraw::Draw_ddszkg()
{
    /* STUB — @0x5626b0 (1924 B). */
}
void VLEDraw::Draw_dcjdq()
{
    /* STUB — @0x573f48 (6016 B). */
}
void VLEDraw::Draw_hdbzq()
{
    /* STUB — @0x572978 (5584 B). */
}
void VLEDraw::Draw_3_15vbiao()
{
    /* STUB — @0x56f5e0 (2404 B). */
}
void VLEDraw::Draw_06_3abiao()
{
    /* STUB — @0x56ec88 (2392 B). */
}
void VLEDraw::Draw_JLFDJ(int)
{
    /* STUB — @0x55f7a4 (12044 B) — the type-93. */
}
void VLEDraw::Draw_ZLDDJ(int)
{
    /* STUB — @0x565dbc (7992 B) — the type-94. */
}
void VLEDraw::Draw_ZLFDJ(int)
{
    /* STUB — @0x562e34 (12168 B) — the type-95. */
}
void VLEDraw::Draw_zhu_shi_s()
{
    /* STUB — @0x56eabc (260 B). */
}
void VLEDraw::drawDianXian()
{
    /* STUB — @0x56848c (7548 B). */
}
void VLEDraw::Draw_heihezi()
{
    /* @0x55f638 (364 B) — DECODED + IMPLEMENTED (round 8gBK). The black-box
     * (heihezi, 黑盒子) drawer — the flag-walker over the 100×28 B heihezi
     * array (@0x7656F8; the layout {flag@0, x@4, y@8, w@12, h@16, color@20,
     * name@24} — §38em/§38fH). THE MACHINE:
     *   s1 = heihezi; s5 = s1 (the bound base); s6 = this (a0); s3 = this+40
     *   (the m_painter member — set in the CHECK's bnez delay slot); and
     *   s4 = *[gp-22480] (the pen colour — DEAD, see below).
     *   LOOP (the note_array / Draw_zhu_shi_s flag-walker pattern):
     *     CHECK @0x55f73c: flag = rec[0]; bnez flag -> BODY, else done.
     *     BODY  @0x55f684: setPen(s4); QColor c(rec[5]) [the QRgb ctor —
     *       qcolor.h:84 `QColor(QRgb, uint pixel=0xffffffff)`; the vendor's
     *       `li a2,-1` IS that default]; QBrush b(c, Qt::SolidPattern=1)
     *       [qbrush.h:53; the vendor's `li a2,1`]; setBrush(b); ~QBrush(b);
     *       Rectangle(rec[1], rec[2], rec[1]+rec[3], rec[2]+rec[4])
     *       (= x, y, x+w, y+h — the TWO CORNERS; VLPainter::Rectangle
     *       normalises them); rec += 7 (the 28-B stride); if (rec == base+100)
     *       done (the `addiu v0,s5,2800` / `beq s1,v0` bound).
     * THE DEAD PEN COLOUR: [gp-22480] = 0x646F10 = g_color_ptr = 0 (§38gq:
     * "0 IN THE FILE — 34 refs, ALL loads, NO writer" — the vendor's link
     * NEVER fills it). The vendor loads s4 = *v0 UNCONDITIONALLY at entry
     * (@0x55f674, BEFORE the loop) — a NULL deref that faults on EVERY call.
     * The path is dead-in-practice: the gate never calls redraw() (the
     * paintEvent path), and a painted canvas carrying a black box is never
     * reached. Mirrored literally (the 8gBT hhz-preview `*g_color_ptr`
     * pattern, vlecanvasview.cpp:3982). [The vendor hoists the load to entry;
     * this dereferences at the setPen site — the fault reproduces on the same
     * dead path either way.] The per-entry colour rec[5] (@+20) is the solid
     * brush fill (0 = black — createHeiHeZi never sets it; the save/load may). */
    int* rec = heihezi;              /* s1 — the 100×28 B array */
    int* const end = heihezi + 700;  /* the +2800 B bound (100 × 7 ints) */

    for (;;) {
        if (rec[0] == 0)             /* CHECK — the flag @+0; break on 0 */
            break;
        m_painter.setPen(*g_color_ptr);   /* the DEAD NULL deref (§38gq) */
        {
            QColor c(rec[5]);             /* the QRgb ctor — rec[+20] */
            QBrush b(c, Qt::SolidPattern);   /* the style = 1 (li a2,1) */
            m_painter.setBrush(b);
        }   /* ~QBrush(b) + ~QColor — the vendor's ~QBrush @0x55f6ec */
        m_painter.Rectangle(rec[1], rec[2], rec[1] + rec[3],
                            rec[2] + rec[4]);   /* x, y, x+w, y+h */
        rec += 7;                     /* the 28-B stride */
        if (rec == end)               /* the +2800 bound */
            break;
    }
}

/* round 8fz — the .moc include (MOCGROUPS): VLEDraw gained Q_OBJECT +
 * the doing() signal (initUI's connect(&m_draw, '2doing()', ...) —
 * the 8fz). */
#include "vledraw.moc"
