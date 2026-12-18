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

extern int fact_two_obj[];   /* @0x7677C8 — the 200×312 two_obj fact array
                              * (the definition is in vlecanvasview.cpp —
                              * redraw()'s two flag-walkers read it; 8gBJ).
                              * The stride = 78 ints (312 B); the walker
                              * reads e[1] (+4 — the type) + e[2] (+8 — the
                              * flag; flag == 0 breaks). */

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

void VLEDraw::redrawFunGraph(QPixmap&)
{
    /* @0x56EBC0 (200 B) — STUB (the name-matched stub — the 8gC:
     * mouseMove's fun_graph-drag redraw target; the VLEDraw round
     * will fill). */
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
    /* STUB — @0x55f638 (364 B). */
}

/* round 8fz — the .moc include (MOCGROUPS): VLEDraw gained Q_OBJECT +
 * the doing() signal (initUI's connect(&m_draw, '2doing()', ...) —
 * the 8fz). */
#include "vledraw.moc"
