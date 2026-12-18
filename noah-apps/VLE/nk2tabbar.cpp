/* NK2TabBar / NK2TabItem — round 8aj: the small-method cluster + the
 * NK2TabItem core. The vendor map (every function address, the field
 * offsets, the probe results) is in the header. The PENDING pieces:
 * the C1/initUI build, reNew, the dtors, NK2TabButton. */

#include "nk2tabbar.h"
#include "nk2tabbar.moc"
#include <qevent.h>
#include <qpainter.h>   /* QPainter — NK2TabButton::drawButton (round 8al) */
#include <qfont.h>      /* QFont — NK2TabItem::paintEvent (round 8eR) */

extern QPixmap nk2LoadPixmap(const QString&);
    /* nk2messagebox.cpp @0x5222f0-family — PICS_PATH + name + ".png"
     * (the png→bmp chain, 8r note) */

/* ------------------------------------------------------------------ */
/* NK2TabItem                                                          */

NK2TabItem::NK2TabItem(const QString& text, int id, const QString& base,
                       const QString& clickedName, QWidget* parent,
                       const char* name, unsigned flags)
    : QWidget(parent, name, flags)
{
    /* vendor @0x45e64c (296 B): the QWidget base via the
     * _ZN7QWidgetC2EPS_PKcj stub (parent = the +32 priv field's source,
     * name/flags pass through); init_param @0x45e6c4; setPixmap
     * @0x45e6e0; setFixedWidth(63) @0x45e6f8; setFixedHeight(25)
     * @0x45e710. The vendor's second vtable store at +36 (the MI
     * quirk) is not reproduced. */
    init_param(text, id, parent);
    setPixmap(base, clickedName);
    setFixedWidth(63);
    setFixedHeight(25);
}

NK2TabItem::~NK2TabItem()
{
    /* vendor D1 @0x45e8e4 (376 B) — round 8ao DECODED: the vtable
     * reset; if (priv) (@0x45e920 — the priv==0 guard = the
     * delete-null no-op): the QString text release (priv+40
     * @0x45e928-0x45e964), the QPixmap D1 ×2 (priv+0 @0x45e974,
     * priv+16 @0x45e98c), operator delete(priv) @0x45e9a4; QWidget
     * D2 @0x45e9bc. The priv holds every member — one delete. */
    delete m_priv;
}

void NK2TabItem::init_param(const QString& text, int id, QWidget* parent)
{
    /* vendor @0x45e2cc (400 B): the new(48) @0x45e2fc; the two
     * QPixmap default ctors @0x45e320/+16-stride @0x45e338; parent
     * @+32 (0x45e374); active/pressed = 0 @+36/+37 (0x45e384/
     * 0x45e388); text @+40 — the shared_null init (0x45e350-0x45e380,
     * the lazy makeSharedNull @0x45e3c8) then the operator= (0x45e390);
     * id @+44 (0x45e3a0); the store at this+156 (0x45e37c). */
    m_priv = new NK2TabItemPriv;
    m_priv->parent = parent;
    m_priv->active = false;
    m_priv->pressed = false;
    m_priv->text = text;
    m_priv->id = id;
}

void NK2TabItem::setPixmap(const QString& base, const QString& clickedName)
{
    /* vendor @0x45e100 (460 B): pxNormal(+16) = nk2LoadPixmap(base)
     * (0x45e128-0x45e158 — the temp @sp+40, the operator=, the D1);
     * pxClicked(+0) = nk2LoadPixmap(clickedName) (0x45e174-0x45e1a0);
     * update() @0x45e1c8. */
    m_priv->pxNormal = nk2LoadPixmap(base);
    m_priv->pxClicked = nk2LoadPixmap(clickedName);
    update();
}

void NK2TabItem::setPixmapData(const QPixmap& p1, const QPixmap& p2)
{
    /* vendor @0x45dff4 (112 B): pxClicked(+0) = p2 (0x45e014-0x45e028
     * — the FIRST operator= takes the SECOND arg); pxNormal(+16) = p1
     * (0x45e030-0x45e040); update() @0x45e04c. */
    m_priv->pxClicked = p2;
    m_priv->pxNormal = p1;
    update();
}

void NK2TabItem::setActive(bool b)
{
    /* vendor @0x45dfd4 (32 B): priv->active(+36) = b; tail
     * QWidget::update() (the [gp-30864] slot). */
    m_priv->active = b;
    update();
}

void NK2TabItem::mousePressEvent(QMouseEvent* e)
{
    /* vendor @0x45dfb0: priv->pressed(+37) = 1 (0x45dfd0 — the li
     * v1,1 @0x45dfc0); tail QWidget::mousePressEvent via [0x647574]
     * (runtime-probed: the base). */
    m_priv->pressed = true;
    QWidget::mousePressEvent(e);
}

void NK2TabItem::mouseReleaseEvent(QMouseEvent* e)
{
    /* vendor @0x45df40: if priv->pressed → clicked(priv->id)
     * (0x45df78 — THE id consumer) + pressed = false (0x45df8c);
     * then the base tail via [0x646514]. ARTIFACT: the runtime slot
     * resolves to QWidget::setFocusProxy (probe 0x2ba5be84 = libqte
     * 0x2e9e84) — a broken tail call (setFocusProxy(this, event));
     * the intent = QWidget::mouseReleaseEvent — documented deviation
     * (the same loader-artifact family as rightbtnClicked→setOpen). */
    if (m_priv->pressed) {
        clicked(m_priv->id);
        m_priv->pressed = false;
    }
    QWidget::mouseReleaseEvent(e);
}

void NK2TabItem::paintEvent(QPaintEvent*)
{
    /* vendor @0x45ea5c (708 B) — round 8eR (§38eb) IMPLEMENTED. The
     * full decode: QPainter p(sp+56) @0x45ea84 → p.begin((QPaintDevice-
     * *)(this+36)) @0x45eaa0-0x45eac (the implicit conversion — the QPD
     * secondary vptr ✓) → the pixmap: the guard lbu[priv+36] @0x45eab8
     * = **active** (NOT pressed — pressed is @+37!) → drawPixmap(0, 0,
     * pm, 0, 0, -1, -1) @0x45ead8-0x45eae8 — the active path a3 = priv+0
     * (pxClicked), the guard==0 path @0x45ec54: a3 += 16 (pxNormal) — and
     * the `li v0,-1` @0x45eac4 RIDES THE beqz's DELAY SLOT → BOTH paths
     * get the full-size stack args (the drawPixmap defaults 0,0,-1,-1 —
     * qpainter.h:200-201 ✓) → the font: QString("noah") @0x45eaf4-0x45eb04
     * (the family = "noah" @0x5cd080 — the VLE's custom font — the
     * copyright line's "NOAH") + QFont(family, 12, 50, italic=FALSE via
     * the [sp+16]=0 STACK arg — the 5th value) @0x45eb18-0x45eb28 +
     * setFont @0x45eb3c → the text: drawText(0, 0, x2-x1+1, y2-y1+1,
     * 36 = **AlignCenter** (qnamespace.h:95-102), *(QString*)(priv+40),
     * -1, 0, 0) @0x45ebf0-0x45ec00 (qpainter.h:231-233 — the defaults
     * -1,0,0 materialized ✓; the crect corner reads @0x45eba4-0x45ebec
     * ≡ geometry().width()/height() EXACT) → end() @0x45ec0c + ~QPainter
     * @0x45ec24. The inlined QString dtor of the "noah" temporary
     * (@0x45eb5c-0x45ec6c — refcount-- → deleteSelf) reads a ZERO slot
     * for the shared-null check (the vendor-linker artifact — the §9c
     * family, the same shape as initUI's @0x4c91d0) — our C++ handles
     * it (the temporary's destruction order vs setFont: behaviourally
     * identical — the QFont holds its own family copy). */
    QPainter p;
    p.begin(this);
    p.drawPixmap(0, 0, m_priv->active ? m_priv->pxClicked : m_priv->pxNormal);
    QFont fnt(QString("noah"), 12, 50);
    p.setFont(fnt);
    const QRect& r = geometry();
    p.drawText(0, 0, r.width(), r.height(), Qt::AlignCenter, m_priv->text,
               -1, 0, 0);
    p.end();
}

/* ------------------------------------------------------------------ */
/* NK2TabBar                                                           */

NK2TabBar::NK2TabBar(bool b1, bool b2, QWidget* parent, const char* name)
    : QWidget(parent, name, WResizeNoErase)
{
    /* vendor @0x459020 (2384 B) — round 8ak. The QWidget base with
     * the flags 0x100000 = WResizeNoErase (qnamespace.h:172 — the
     * lui a3,0x10 @0x459070). The field inits @0x459124-0x45918c
     * (the vendor's sb/sw chain); the +172 QString = the null init
     * (the shared_null ref++ @0x459110-0x459174). The map init
     * (new(12) {ref=1, 0, header-node} + new(24) node + the inline
     * tree-clear @0x459198-0x4593a4) = the QMap member's default
     * construction (behaviourally; the inline clear is a no-op on
     * the empty map). The ref!=1 twin @0x459570 (a second inline
     * clear + the setFixedWidth/Height on +204) is UNREACHABLE — a
     * freshly-created map is always ref 1. */
    m_b160 = true;              /* +160 */
    m_b161 = true;              /* +161 */
    m_b162 = b1;                /* +162 — C1 arg 2 */
    m_b163 = b2;                /* +163 — C1 arg 3 */
    m_x164 = 1;                 /* +164 */
    m_gate168 = 4;              /* +168 */
    m_x176 = 0;                 /* +176 */
    m_x180 = 0;                 /* +180 */
    m_btnW184 = 63;             /* +184 */
    m_btnH188 = 25;             /* +188 */
    m_edge192 = 0;              /* +192 */
    m_count208 = 0;             /* +208 */
    m_x212 = 0;                 /* +212 */
    m_pt232 = QPoint(0, 0);     /* +232/+236 zeroed */
    m_cur240 = 0;               /* +240 */

    initUI();                   /* 0x4593a8 */

    /* the +224 point = ([176]+30) + [164] + [180] = (31, 0)
     * @0x4593b8-0x4593e0; the +216 = (-1, 0) @0x4593d0/0x4593e8
     * (the vendor writes [216] = -1 AFTER the earlier 0-init — the
     * final value wins; [220] = 0). The left-button reparent is
     * guarded by arg-2 @0x4593e4. */
    m_pt224 = QPoint(m_x176 + 30 + m_x164 + m_x180, 0);
    m_pt216 = QPoint(-1, 0);
    if (m_b162)
        m_left200->reparent(this, 0, m_pt216, TRUE);
                                 /* 0x4593ec-0x459408 — vslot 57 =
                                  * QWidget::reparent (probe) */

    m_scroll204 = new QScrollView(this, "scroll", 2064);
                                 /* 0x459418-0x459448 — the flags
                                  * 2064 = WStyle_Tool|WStyle_Customize;
                                  * the new(192) + the sret */
    m_scroll204->setVScrollBarMode(QScrollView::AlwaysOff);
                                 /* 0x459454 — vslot 113 (probe) */
    m_scroll204->setHScrollBarMode(QScrollView::AlwaysOff);
                                 /* 0x459474 — vslot 114 (probe) */
    m_scroll204->setResizePolicy(QScrollView::Manual);
                                 /* 0x459494 — vslot 110 (probe) */
    if (m_b163) {
        m_pt232 = QPoint((m_btnW184 + 1 + m_x164) * m_gate168
                         + m_pt224.x(), 0);
                                 /* 0x4594a4-0x4594dc = (291, 0) with
                                  * the init values; [236] = 0
                                  * unconditional (0x4594cc) */
        m_scroll204->setFixedWidth((m_x164 + m_btnW184) * m_gate168
                                   + m_x164 + 2);
                                 /* 0x4594e0-0x4594f8 = 259 (the delay
                                  * slot a1 = 256+3) */
        m_scroll204->setFixedHeight(m_btnH188 + 4);
                                 /* 0x459504-0x459514 = 29 (the delay
                                  * slot a1 = 25+4) */
    } else {
        m_scroll204->setFixedWidth((m_x164 + m_btnW184) * m_gate168
                                   + m_x164 + 2);
                                 /* 0x459760-0x459778 = 259 */
        m_scroll204->setFixedHeight(m_btnW184 + 2);
                                 /* 0x459784-0x459794 = 65 (the delay
                                  * slot a1 = 63+2 — the +2 lands in
                                  * the callee) */
    }
    m_scroll204->reparent(this, 0, m_pt224, TRUE);
                                 /* 0x459518-0x459534 — the merge */
}

void NK2TabBar::initUI()
{
    /* vendor @0x458a34 (1516 B) — round 8ak: the two arrow buttons
     * (NK2TabButton, the vendor new(188)) + the connects. The
     * '2clicked()' = SIGNAL(clicked()) — QButton's signal; the
     * '1left/rightbtnClicked()' = the SLOTs (SLOT="1", SIGNAL="2" —
     * qobjectdefs.h:102-104 — the summary's earlier note had them
     * swapped). The three names per button @0x5ccfb4-0x5cd010. */
    m_left200 = new NK2TabButton(QString("nk2tableft"),
                                 QString("nk2tableft_clk"),
                                 QString("nk2tableft_gry"), this, 0);
                                 /* 0x458ac0-0x458b08 ([this+200]) */
    connect(m_left200, SIGNAL(clicked()), this, SLOT(leftbtnClicked()));
                                 /* 0x458be0-0x458bf0 */
    m_right196 = new NK2TabButton(QString("nk2tabright"),
                                  QString("nk2tabright_clk"),
                                  QString("nk2tabright_gry"), this, 0);
                                 /* 0x458c54-0x458c9c ([this+196]) */
    connect(m_right196, SIGNAL(clicked()), this, SLOT(rightbtnClicked()));
                                 /* 0x458d70-0x458d84 */
}

NK2TabButton::NK2TabButton(const QString& normal, const QString& clickedName,
                           const QString& gray, QWidget* parent,
                           const char* name)
    : QButton(parent, name, 0)
{
    /* vendor @0x45d27c (1116 B) — round 8al. The QButton base
     * (parent, name, 0 — the flags a3 = 0 @0x45d2d0). The vptr + the
     * second vtable at +36 = _ZTV12NK2TabButton+464 @0x45d2e4-0x45d2f8
     * (the MI quirk — not reproduced). The three QImage default ctors
     * @0x45d2e8-0x45d330 (+172/+176/+180 — QImage = the 4-B pointer
     * in Qt2). The +184 QString null init (the shared_null ref++
     * @0x45d33c-0x45d360, the lazy makeSharedNull @0x45d578).
     * setFocusPolicy(NoFocus=0) via the [0x64735c] slot @0x45d364
     * (probe: QWidget::setFocusPolicy — a direct PLT call — the tab
     * buttons are not focusable). setBackgroundOrigin(1 = ParentOrigin)
     * @0x45d380. Then the per-name loads — the null tests are the
     * operator==(QString, QString::null) (the [0x6451bc] slot — the
     * isNull semantics: a GENUINE null skips the load; the literal
     * names from initUI are never null):
     *   clickedName != null → m_imgClicked = nk2LoadPixmap(clickedName)
     *     (0x45d4e0)
     *   normal != null → m_imgNormal = nk2LoadPixmap(normal)
     *     (0x45d52c)
     *   gray ALWAYS → m_imgGray = nk2LoadPixmap(gray) (0x45d464 — the
     *     QImage::operator=(QPixmap const&) @0x45d484, qimage.h:90).
     * The vendor's null-branch empty-temp assignments (0x45d3b0-
     * 0x45d3f8) = the already-default images (no-ops). The exception
     * path 0x45d594+ (the QImage D1 ×3 + QButton D2 + rethrow) — the
     * landing pads, not reproduced. */
    setFocusPolicy(NoFocus);
    setBackgroundOrigin(ParentOrigin);
    if (clickedName != QString::null)
        m_imgClicked = nk2LoadPixmap(clickedName);
    if (normal != QString::null)
        m_imgNormal = nk2LoadPixmap(normal);
    m_imgGray = nk2LoadPixmap(gray);
}

NK2TabButton::~NK2TabButton()
{
    /* vendor D1 @0x45dbfc (408 B) — round 8ao DECODED: the vtable
     * reset; the QString@184 release (the refcount chain
     * @0x45dc1c-0x45dc54); the QImage D1 ×3 @0x45dc78-0x45dcb0;
     * QButton D2 @0x45dcc0; operator delete @0x45dcd8. ALL
     * automatic in C++ (the members + the base) — the empty body
     * stands. */
}

void NK2TabButton::drawButton(QPainter* p)
{
    /* x = 0, y = 2 (a1 = 0, a2 = 2 at each drawImage; ours had x/y
     * swapped, 2026-12-18) */
    /* vendor @0x45d180 (252 B) — round 8al. The field decodes:
     * [+56]&2 = widget_state & WState_Disabled (qnamespace.h:119 —
     * +56 = widget_state: the QWidget layout winid@52, widget_state@56,
     * widget_flags@60, bitfields@64, fpos@68 — the geometry-round
     * anchor) = **!isEnabled()** (the inline testWState — qwidget.h:673
     * — the exact local bit test); [+164]&4 = the QButton bitfield
     * word (btext@156, bpixmap@160, bitfields@164, d@168 — the
     * toggleTyp:2/buttonDown:1 layout) = **isDown()** (qbutton.h:183 —
     * `return buttonDown`); [img.data+32] = QImageData::bits
     * (qimage.h:200-208: QShared ref@0, w@4, h@8, d@12, ncols@16,
     * nbytes@20, bitordr@24, ctbl@28, **bits@32**) = **!isNull()**
     * (qimage.h:99 — `data->bits == 0` — the exact check). The three
     * drawImage calls: (2, 0, img, 0, 0, -1, -1) — the dx=2 set
     * pre-branch @0x45d1ac, the dy=0 + the x1/y1/w/h stack args
     * @0x45d1ec-0x45d1fc/0x45d24c-0x45d258. The GRAY path is
     * UNCONDITIONAL (no bits check, no base fallback — 0x45d24c →
     * the epilogue); the clicked/normal paths fall back to the TAIL
     * QButton::drawButton on the null image (0x45d240). */
    if (!isEnabled())
        p->drawImage(0, 2, m_imgGray, 0, 0, -1, -1);
    else if (isDown()) {
        if (!m_imgClicked.isNull())
            p->drawImage(0, 2, m_imgClicked, 0, 0, -1, -1);
        else
            QButton::drawButton(p);
    } else {
        if (!m_imgNormal.isNull())
            p->drawImage(0, 2, m_imgNormal, 0, 0, -1, -1);
        else
            QButton::drawButton(p);
    }
}

NK2TabBar::~NK2TabBar()
{
    /* vendor D1 @0x45a2c0 (1460 B) / D0 @0x45a874 (1436 B) — round
     * 8ao DECODED: the vtable reset; the QString@172 release
     * (deleteSelf @0x45a350); the QMap teardown (the ref-- guard
     * @0x45a36c-0x45a380, the QMapPrivate::clear recursive node
     * free @0x45a438-0x45a594, the priv free); QWidget D2
     * @0x45a5a4 — which destroys the CHILDREN (the two NK2TabButton
     * arrows + the QScrollView; the items live under the scrollview
     * viewport via addChild — the whole widget tree goes with it);
     * operator delete @0x45a5bc. ALL automatic in C++ (the members +
     * the QObject children) — the empty body stands. */
}

int NK2TabBar::count()
{
    return m_count208;   /* vendor @0x4588b8: `lw v0,208(a0)` — NON-const
                            (the 8eR fix: the 8k `const` mangled ours
                            `_ZNK...` — a mismatch vs the vendor's
                            `_ZN9NK2TabBar5countEv`) */
}

void NK2TabBar::insertItem(NK2TabItem* item)
{
    /* vendor @0x4589dc (88 B): v1 = [this+208]; [this+208] = v1+1
     * (0x4589f8-0x458a08); map[v1] = item (0x4589fc-0x458a20 — the
     * operator[] + the sw s0,0(v0)). */
    long key = m_count208;
    m_count208 = key + 1;
    m_map[key] = item;
}

void NK2TabBar::setCurrentItem(int item)
{
    /* vendor @0x4588fc (196 B): the old cur ([this+240]) is the first
     * operator[] key (the delay-slot store @0x458940); map[old]
     * → setActive(FALSE) (0x458948-0x458958 — the [v0] deref loads
     * the item from the map value slot); map[item] → setActive(TRUE)
     * (0x458960-0x458988 — a missing key creates a NULL entry → the
     * vendor null-derefs — quirk, same shape here); cur = item
     * (0x458998); then the TAIL selected(item) via [0x645e20]
     * (0x45899c-0x4589a0 — NK2TabBar::selected @0x5b2774). */
    m_map[m_cur240]->setActive(false);
    m_map[item]->setActive(true);
    m_cur240 = item;
    selected(item);
}

void NK2TabBar::appendItem(QString& text)
{
    /* vendor @0x45c1b0 (672 B): the count() call FIRST (0x45c1e0 —
     * the result DROPPED by the vendor binary); the two class-name
     * QStrings 'nk2tabitem' @0x5cd064 / 'nk2tabitem_clk' @0x5cd070;
     * the new(160) @0x45c234; the C1 with (text, s2, &str44, &str40,
     * 0, 0, 0) — s2 = the v0 leftover of the QString C1. ARTIFACT:
     * the vendor libqte's sret QString ctors return the new
     * QStringData* in v0 (NOT the dest — verified at libqte 0x13e934's
     * epilogue), so the vendor's int arg = the QStringData* of
     * 'nk2tabitem' — a heap pointer as the id; the source intent was
     * plainly count() (the call exists precisely for it). The id's
     * only consumer = the clicked(int) emit (0x45df78) — the wiring
     * pending the initUI round. We pass count() (documented
     * deviation — the vendor value is an unpredictable heap pointer).
     * Then insertItem (0x45c30c) + reNew (0x45c324). */
    NK2TabItem* item = new NK2TabItem(text, count(),
                                      QString("nk2tabitem"),
                                      QString("nk2tabitem_clk"),
                                      0, 0, 0);
    insertItem(item);
    reNew();
}

void NK2TabBar::reNew()
{
    /* vendor @0x45b3ac (2656 B) — FULL DECODE round 8an,
     * CALL-FLOW-LEVEL. The structure (the inlined QMap detach/copy
     * churn @0x45b450-0x45b94c = the compiler's copy-on-write guards
     * — invisible at ref 1, skipped; the three tree walks share the
     * successor code tracts):
     *
     *  1. The edge buttons (vtable slot 15 = **QWidget::setEnabled**
     *     — runtime-probed): cur == 0 → left DISABLED else enabled
     *     (0x45b3e4-0x45b410/0x45bd48); cur >= count-1 (the signed
     *     slt @0x45be98-style) → right DISABLED else enabled
     *     (0x45b414-0x45b448/0x45bd1c).
     *  2. PHASE 1 (the L2 loop, 0x45b5b0-0x45b7ec): s4 = the
     *     MINIMUM (header->left — the Qt2 QMap sentinel: header->parent
     *     = root, header->left = minimum, header->right = maximum —
     *     qmap.h:340); per node: m_x212 = item; disconnect(item,
     *     SIGNAL(clicked(int)), this, SLOT(selectionChanged(int)))
     *     (Block A @0x45b72c-0x45b74c — the [0x6470ec] stub =
     *     QObject::disconnect, the '2clicked(int)'/'1selectionChanged
     *     (int)' strings @0x5cd03c/4c); then the plain in-order
     *     successor (right→minimum, else up-walk); s4 == header →
     *     Phase 3. EVERY node's clicked connection is dropped.
     *  3. PHASE 3 (the L1 walk, 0x45b950-0x45b9a4): edge192 <= 0 →
     *     the window starts AT the minimum (the blez @0x45b960 —
     *     NOTE: it SKIPS the s7=0 at 0x45b964 — the vendor binary
     *     runs Block B on the CALLER's s7 register there; the source
     *     intent is plainly x = 0 — documented deviation: we init
     *     x = 0); else s4 = succ^edge192(minimum) (the a2/a3 counter
     *     loop), s7 = 0.
     *  4. PHASE 4 (the L3 loop, 0x45b9a8-0x45bbf8): per node from
     *     the window start: connect(item, SIGNAL(clicked(int)), this,
     *     SLOT(selectionChanged(int))) (Block B @0x45bb0c-0x45bb2c —
     *     the [0x64706c] stub = QObject::connect); m_x212 = item
     *     (0x45bb30); **m_scroll204->addChild(item, s7 *
     *     (m_btnW184 + m_x164) = s7*64, 0)** (0x45bb34-0x45bb5c —
     *     vtable slot 111 = QScrollView::addChild — probe; the
     *     horizontal 64-px strip); s7++ (0x45bb90/0x45bc00); the
     *     successor walk; s4 == header (0x45bb08) → the tail. Only
     *     the WINDOW items keep their clicked connections — the
     *     scrolled-off-left ones stay disconnected (vendor quirk,
     *     literal).
     *  5. THE TAIL (0x45bc80-0x45bcd8): **m_right196->reparent(this,
     *     0, m_pt232, TRUE)** (vslot 57 = reparent — probe; the
     *     carousel layout: left@(-1,0) from C1, scroll@(31,0),
     *     right@m_pt232 = (291,0) compact) + TAIL update().
     *
     * The traversal: the keys are the DENSE insertion counters
     * (insertItem: map[count++] — no removals anywhere), so the
     * in-order walk = the key order 0..count-1; Qt 2.3.10's
     * QMapIterator has NO toFront/isNull and no QMap ctor (qmap.h:102-
     * 104 — the vendor source reached the tree internals), so the
     * rebuild walks the dense keys — identical order, identical
     * per-node effects. The vendor's per-iteration detach checks
     * (the ref<2 gates) = the map-share guard — skipped at ref 1,
     * content-identical at ref>=2 — not reproduced. The vendor's
     * edge192-walk past the end wraps the tree (no header check in
     * L1); ours clamps (defensive, documented). */
    if (m_cur240 == 0)
        m_left200->setEnabled(false);
    else
        m_left200->setEnabled(true);
    if (m_cur240 >= m_count208 - 1)
        m_right196->setEnabled(false);
    else
        m_right196->setEnabled(true);

    for (int k = 0; k < m_count208; k++) {   /* Phase 1 */
        NK2TabItem* item = m_map[(long)k];
        m_x212 = item;               /* 0x45b73c */
        disconnect(item, SIGNAL(clicked(int)),
                   this, SLOT(selectionChanged(int)));
                                         /* 0x45b748 */
    }

    int start = m_edge192 > 0 ? m_edge192 : 0;
                                         /* Phase 3 — the vendor's
                                          * blez skip vs the walk */
    int x = 0;                          /* s7 — the vendor's register
                                         * garbage on the blez path
                                         * documented above */
    for (int k = start; k < m_count208; k++) {  /* Phase 4 */
        NK2TabItem* item = m_map[(long)k];
        connect(item, SIGNAL(clicked(int)),
                this, SLOT(selectionChanged(int)));
                                         /* 0x45bb2c */
        m_x212 = item;                  /* 0x45bb30 */
        m_scroll204->addChild(item, x, 0);
                                         /* 0x45bb58 — s7*64 */
        x += m_btnW184 + m_x164;        /* 0x45bb44 — the *64 */
    }

    m_right196->reparent(this, 0, m_pt232, TRUE);
                                         /* 0x45bc80-0x45bca0 */
    update();                           /* 0x45bcac — the tail */
}

void NK2TabBar::leftbtnClicked()
{
    /* vendor @0x45c194 (28 B): the tail leftKeyPress via [0x644f04]
     * (the direct internal value). */
    leftKeyPress();
}

void NK2TabBar::rightbtnClicked()
{
    /* vendor @0x45c004 (28 B): the tail via [0x645b2c] — ARTIFACT:
     * the load-resolved slot = QListViewItem::setOpen (probe
     * 0x2babfec4 = libqte 0x34dec4) — a broken tail call (setOpen
     * reinterpreted onto the NK2TabBar — it would rewrite bit 15 of
     * [this+16]); the intent = rightKeyPress (the leftbtn symmetry —
     * the same loader-artifact family as mouseRelease→setFocusProxy).
     * Documented deviation. */
    rightKeyPress();
}

void NK2TabBar::selectionChanged(int item)
{
    /* vendor @0x4589c0 (28 B): the tail setCurrentItem via
     * [gp-28416]. */
    setCurrentItem(item);
}

void NK2TabBar::leftKeyPress()
{
    /* vendor @0x45c020 (372 B): cur = [this+240]; cur == 0 → RETURN
     * (0x45c050 — no wrap at 0). The cur == [this+192] check (0x45c058
     * /0x45c068) picks the two paths — both: map[cur] → setActive
     * (FALSE); cur--; map[cur] → setActive (TRUE); the edge path ALSO
     * [this+192]-- (0x45c180-0x45c190 — before the merge). Merge
     * (0x45c0dc): selected(cur); cur = [this+240]; reNew(). */
    int cur = m_cur240;
    if (cur == 0)
        return;
    bool atEdge = (cur == m_edge192);
    m_map[cur]->setActive(false);
    cur--;
    m_map[cur]->setActive(true);
    if (atEdge)
        m_edge192--;
    selected(cur);
    m_cur240 = cur;
    reNew();
}

void NK2TabBar::rightKeyPress()
{
    /* vendor @0x45be68 (412 B): v1 = [this+208] (count); a2 =
     * [this+240] (cur); if (cur >= count-1 — the signed slt
     * 0x45be98-0x45bea0) → RETURN (no wrap at the last). The gate:
     * a3 = [this+168] (0x45bea8); special = (a3 < count — the slt
     * 0x45beb4) && (a3 < count - [this+192] — 0x45bec8-0x45bed8);
     * the special path (0x45bf90) additionally [this+192]++ (0x45bff0
     * -0x45c000 — before the merge). Both: map[cur] → setActive
     * (FALSE); cur++; map[cur] → setActive (TRUE); merge (0x45bf48):
     * selected(cur); cur = [this+240]; reNew(). The +168/+192
     * semantics pending the reNew/C1 round. */
    int count = m_count208;
    int cur = m_cur240;
    if (cur >= count - 1)
        return;
    bool special = (m_gate168 < count) &&
                   (m_gate168 < count - m_edge192);
    m_map[cur]->setActive(false);
    cur++;
    m_map[cur]->setActive(true);
    if (special)
        m_edge192++;
    selected(cur);
    m_cur240 = cur;
    reNew();
}

void NK2TabBar::keyPressEvent(QKeyEvent* e)
{
    /* vendor @0x4588c4 (28 B): the PURE tail QWidget::keyPressEvent
     * via [0x646fc0] (runtime-probed: 0x2ba5ea1c = libqte 0x2eca1c =
     * QWidget::keyPressEvent+0) — a placeholder override. */
    QWidget::keyPressEvent(e);
}

void NK2TabBar::focusInEvent(QFocusEvent* e)
{
    /* vendor @0x4588e0 (28 B): the PURE tail QWidget::focusInEvent
     * via [0x646c3c] (runtime-probed: 0x2ba5b32c = libqte 0x2e932c =
     * QWidget::focusInEvent+0). */
    QWidget::focusInEvent(e);
}