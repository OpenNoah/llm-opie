#ifndef NK2MESSAGEBOX_H
#define NK2MESSAGEBOX_H

/* ==================================================================
 * NK2MessageBox — the NK2 message-box dialog (nk2public).
 *
 * Vendor: ../nk2public/src/nk2messagebox.cpp (source path recovered
 * from the qt_check_pointer assert @0x440f48, string @0x5cb5f8; the
 * assert line number 1472 @0x440f50 says the file is ~1.5k lines).
 *
 * ---- Vendor export map (round 5a, 2026-12-16) ----------------------
 *   C1  @0x440b34  704 B  (QString&, QString&, Icon, int, int, int,
 *                           QWidget*, char const*, bool, uint)
 *   C2  @0x442000  448 B  (QWidget*, char const*)      [skeleton]
 *   D0  @0x43f140  208 B / D1 @0x43f210 188 B          [skeletons]
 *   init(int,int,int)      @0x43fd50 3556 B            [skeleton — the
 *                           layout builder; next round]
 *   standardIcon(Icon, Qt::GUIStyle) @0x43f308 1520 B  [skeleton]
 *   setText         @0x43e2f4   32 B  INSTRUCTION-LEVEL (tail)
 *   setIcon(QPixmap)@0x43e608   28 B  = pure tail to QWidget::setIcon
 *                                       → NOT reproduced (base virtual
 *                                       serves vtable slot 31 identically)
 *   setIconPixmap   @0x43e624   80 B  [skeleton]
 *   setIcon(Icon)   @0x43f8f8  212 B  [skeleton]
 *   setButtonText   @0x43ebf4  164 B  INSTRUCTION-LEVEL
 *   indexOf(int)    @0x43e290  100 B  INSTRUCTION-LEVEL
 *   setBackgroundColor    @0x43e550 120 B [pattern decoded]
 *   setBackgroundPixmap   @0x43e4d8 120 B [pattern decoded]
 *   resizeButtons   @0x43e674  324 B  [skeleton]
 *   adjustSize      @0x43e7b8 1084 B  [skeleton — virtual override]
 *   buttonClicked() @0x43e33c  120 B  INSTRUCTION-LEVEL (slot)
 *   setCloseTime    @0x43e3bc   24 B  INSTRUCTION-LEVEL (static)
 *   keyPressEvent   @0x43f078  200 B  [skeleton]
 *   mousePressEvent @0x43f2cc   60 B  [skeleton]
 *   resizeEvent     @0x43ed54  804 B  [skeleton]
 *   message         @0x441460  388 B  INSTRUCTION-LEVEL (static)
 *   query           @0x4412dc  388 B  INSTRUCTION-LEVEL (static)
 *   information     @0x441270  108 B  INSTRUCTION-LEVEL (static twin)
 *   warning         @0x441204  108 B  INSTRUCTION-LEVEL (static twin)
 *   common impl     @0x440df4 1040 B  CALL-FLOW-LEVEL (local, unnamed —
 *                           reached from information/warning via the
 *                           [0x644704]=0x440000 page anchor + 0xDF4)
 *   staticMetaObject @0x5af504 312 B, metaObject @0x5af7b0, className
 *   @0x5af460, initMetaObject @0x5af6f4, tr @0x5af698, metaObj (.bss
 *   0x7653a0), s_iCloseTime (.data 0x6442c0)  — moc territory.
 *   2 non-virtual thunks @0x43dbc/0x43de0 (secondary vtable).
 *
 * ---- vtable (_ZTV13NK2MessageBox @0x63d490, 468 B = 117 slots) ----
 *   Standard Qt 2.3 QWidget/QDialog vtable (verified slot by slot
 *   against libqte REL32 relocs): slot 0/1 = D1/D0, 2 = event,
 *   4/5/9 = metaObject/className/initMetaObject (local thunks),
 *   20 = setBackgroundColor (local), 21 = setBackgroundPixmap (local),
 *   26 = setCursor, 30 = setCaption, 31 = setIcon(QPixmap) (local —
 *   pure tail to base), 39 = QDialog::show, 100 = QDialog::done(int),
 *   101/102/103 = accept/reject/setDefault, ... 106 = destroy.
 *   At _ZTV+432: a SECONDARY vtable (7 slots: _ZThn36_ thunks for
 *   QWidget's QPaintDevice virtuals scanLine/bytesPerLine/
 *   graphicsContext + QPaintDevice::cmd/fontInf) with
 *   offset-to-top = -36; C1 stores it at [this+36]. A QPaintDevice-
 *   derived secondary subobject at +36 inside the QDialog primary —
 *   geometrically impossible for standard MI; left as a vendor oddity
 *   (NOT reproduced — same call as the NK2Dialog redundant-slot
 *   decision: conforming single inheritance, dispatch identical for
 *   every slot anything in the binary actually calls through it).
 *
 * ---- Object layout (188 B total) -----------------------------------
 *   +32   clicked-widget pointer (buttonClicked scans for it; inside
 *         the QWidget/QDialog base region — vendor reuses a base
 *         field; set by the events round, pending)
 *   +168  QLabel*  — the message TEXT widget (init @0x43fda8:
 *          new(228) QLabel(this, "text", 0), then setAlignment(1057)
 *          via vtable[110]; setText = vtable[113] = QLabel::setText
 *          — virtual in this build, verified vs libqte _ZTV6QLabel;
 *          setBackgroundPixmap/Color = vtable[21]/[20])
 *   +172  Nk2BtnCont* — the button container (see below)
 *   +176  int  — zeroed by init (@0x440294)
 *   +180  int  — zeroed by init (@0x44028c)
 *   +184  unsigned char — set near the auto-close singleShot
 *          (@0x440650 sb v0,184); total 188 B (184+4)
 *
 * ---- The button container ([this+172]) — VERIFIED in round 5b
 * ---- against init (@0x43fe54 new(276)) + indexOf/setButtonText/
 * ---- buttonClicked: see the Nk2BtnCont struct below for the
 * ---- field-by-field layout (count@0, embedded QLabel "icon"@8,
 * ---- specs@236 {type&7 | 0x100 default | 0x200 escape},
 * ---- defIndex@248, escIndex@252, widgets@264).
 *   indexOf(spec) = the slot i with specs[i] == spec (linear scan;
 *   vendor checks [base+236] first, then walks +240.. while a0 !=
 *   count — reproduced). setButtonText(n, text): i = indexOf(n);
 *   widgets[i]->vtable[100](text); then resizeButtons(). buttonClicked:
 *   find widgets[i] == [this+32] → QDialog::done(specs[i]) (slot 100 =
 *   done; the vendor's loop double-increments its counter in a delay
 *   slot — semantics pinned as "last matching spec, else 0").
 *   Button labels: the spec's low 3 bits index the vendor table
 *   @0x63c320 = {NULL, OK, Cancel, Yes, No, Abort, Retry, Ignore}
 *   (wrapped in NK2MessageBox::tr at creation, @0x440038).
 *
 * ---- The vendor PLT/resolver scheme (round 5a discovery) ------------
 *   VLE's .got (0x6446f0-0x6479fc, 571 zero slots in the file) has NO
 *   relocations at all — yet every import resolves. Mechanism:
 *   DT_PLTGOT = 0x6446f0; [0x6446f0] = the resolver (filled by ld.so
 *   at load — runtime probe: 0x2b2bba50 inside ld-2.3.6.so). Each
 *   .MIPS.stubs entry = "lw t9,[resolver]; move t7,ra; li t8,SYMID;
 *   jalr resolver" — a unique symbol id in t8. The resolver fills the
 *   GOT EAGERLY at load time (probe at main: every slot already
 *   holds its runtime value). Verified identities (qemu -g + sdbbp at
 *   main + memory reads):
 *     [0x6451bc] = &QString::null        (libqte .bss 0x5432d4)
 *     [0x6467d4] = &QString::shared_null (libqte .bss 0x5432d0)
 *     [0x645710] = &qApp                 (libqte .bss 0x543f60)
 *     [0x645f60] = &QApplication::main_widget (libqte .bss 0x543f84)
 *     [0x644d30] = &Qt::arrowCursor      (libqte .data 0x525600)
 *     [0x64509c] = QWidget::setCaption(QString const&) (libqte 0x1dbc04)
 *     [0x646844] = QWidget::setIcon(QPixmap const&)    (libqte 0x1dcc48)
 *     [0x647730] = QWidget::setBackgroundPixmap(QPixmap const&)
 *   So the "shared-null QString" / "lazy null slot" readings of earlier
 *   rounds are CONFIRMED at the pointer level: the slots hold the
 *   ADDRESSES of libqte's null-string sentinels, and every deref in
 *   the common impl ([[P]+12] = QStringData len) is valid.
 *
 * ---- Stack-argument convention (round 5a discovery) -----------------
 *   This whole toolchain (VLE + vendor libqte/libqpe) shifts stack
 *   arguments by +16: the 5th arg lives at in_sp+16, NOT in_sp+0
 *   (verified: bitBlt caller writes sp+16.. and libqte bitBlt reads
 *   in_sp+16..; NK2MessageBox C1 reads its QWidget* at in_sp+28 per
 *   its 7-stack-arg prototype). The reconstruction toolchain
 *   (mipseltools-gcc412) uses the SAME convention (.frame args=24 for
 *   a 2-stack-arg function = 16 pad + 8) — so reconstructed calls
 *   interoperate with the vendor libraries both ways.
 *
 * ---- Static family (all INSTRUCTION-LEVEL decoded) -------------------
 *   message(caption, text, button, parent, name):
 *     btn = button.isEmpty() (data len@+12) ? NK2MessageBox::tr("OK")
 *         ("OK" @0x5cb7a0; tr = the per-class moc tr, sret-a0 pattern)
 *         : button;
 *     information(parent, caption, text, btn, &QString::null,
 *                 &QString::null, 0, -1);   name DISCARDED.
 *   query(caption, text, button, detail, parent, name):
 *     same but the 4th QString = detail (the "detail1" slot):
 *     information(parent, caption, text, btn, detail,
 *                 &QString::null, 0, -1);   name DISCARDED.
 *   information/warning @0x441270/0x441204 (108 B twins): tail into
 *   the common impl with a1 = TYPE (1/2), a2 = caption, a3 = text and
 *   the stack words re-parked (button, detail1, detail2, sel1, sel2).
 *   NOTE the vendor ODR quirk (CORRECTED round 8eS): the mangled
 *   prototypes declare (QWidget*, Q, Q, Q, Q, Q, int, int) = 8 params
 *   (4 stack words) — consistent with EVERY call site (the earlier
 *   "7 params (3 stack words)" was an S4_ miscount) — but the common
 *   impl reads a 5th stack word (sel2) — the real ODR quirk. The
 *   reconstruction uses the vendor's EXACT prototypes since 8eS
 *   (detail2 = const QString& — the 5a "honest prototype"'s QString*
 *   was a mangling mismatch, ABI identical) with identical runtime
 *   behaviour.
 *
 * ---- The common impl @0x440df4 (CALL-FLOW-LEVEL) ---------------------
 *   flags[3] = { button.len > 0,
 *                detail1.len > 0 ? (detail2.len > 0 ? 1 : 2) : 0,
 *                0 };
 *   for (i = 0; i < 3; i++)
 *       if (flags[i] && i == sel1) flags[i] |= 256;
 *       [the vendor's += 512 branch (i == sel1 == sel2) and the
 *        a1-walk stores are dead computations — vestigial inline of
 *        a richer original; NOT reproduced beyond the |= 256]
 *   box = new NK2MessageBox(caption, text, (Icon)type,
 *                           flags[0], flags[1], flags[2],
 *                           parent, "information", true, 64);
 *       [objectName is ALWAYS "information" (@0x5cb794) — even for
 *        warning (type 2). Vendor quirk, reproduced.]
 *   Q_ASSERT(box);   [qt_check_pointer(box<1, nk2messagebox.cpp, 1472)]
 *   if (button.isEmpty()) *button = tr("OK");   [IN-PLACE write into
 *       the caller's QString — vendor writes even through
 *       &QString::null (corrupting libqte's global null; the message/
 *       query paths pre-fill so it never fires there). DEVIATION: the
 *       reconstruction uses a local copy — see the .cpp.]
 *   box->setButtonText(1, buttonOrOK);
 *   [QStringData refcount cleanup block @0x440fa0-0x440fe4: decrefs
 *    the pre-fallback button data, skipping QString::shared_null
 *    ([0x6467d4]) — compiler-generated cleanup of the in-place
 *    QString assignment; subsumed by the local-copy deviation.]
 *   if (flags[1]) box->setButtonText(2, detail1);
 *   [if (flags[2]) box->setButtonText(3, detail2);  — DEAD: flags[2]
 *    is unconditionally 0 (@0x440e84). Reproduced as dead code.]
 *   box->setCursor(Qt::arrowCursor);   [vtable[26] via [0x644d30]]
 *   result = box->exec();              [QDialog::exec — MODAL]
 *   [result DISCARDED (the s0 epilogue restore overwrites it) —
 *    information/warning are void.]
 *   delete box;                        [via vtable[1] = D0]
 *
 * ---- C1 @0x440b34 (INSTRUCTION-LEVEL) --------------------------------
 *   QDialog(parent, name, modal, wflags):
 *       wflags = caption.isEmpty() ? (w & ~0x41) | 0x190
 *                                   : (w | 0x190);
 *       [the caption-empty path CLEARS bits 0+6 (0x41) — vendor
 *        window-flag quirk, reproduced verbatim; @0x440b80 bnez →
 *        0x440d6c/0x440b88]
 *   then:
 *   if (parent && parent->icon() && !parent->icon()->isNull())
 *       QWidget::setIcon(*parent->icon());     [devirtualized direct
 *          call to libqte QWidget::setIcon via [0x646844]]
 *   else if (QApplication::main_widget &&
 *            main_widget->icon() && !main_widget->icon()->isNull())
 *       QWidget::setIcon(*main_widget->icon());
 *       [the vendor's [[icon+12]+4] validity check == the patched
 *        QPixmap::isNull() (qt-2.3.10 tree: "!data || data->w == 0"
 *        with the np1501 vendor null-data-safe comment) —
 *        reproduced via isNull().]
 *   init(f0, f1, f2);          [the button-layout builder — skeleton]
 *   setCaption(caption);       [QWidget::setCaption (virtual slot 30;
 *                                  vendor devirtualized via [0x64509c])]
 *   setText(text);             [→ m_textWidget->vtable[113] — skeleton]
 *   setIcon((Icon)type);       [skeleton — standardIcon machinery]
 *   qApp->processEvents();     [via [0x645710] = &qApp]
 *   adjustSize();              [skeleton]
 *   setFixedSize(205, 79);     [the box's fixed size — @0x440d24]
 *   qApp->processEvents();
 */

#include <qdialog.h>
#include <qstring.h>
#include <qwidget.h>
#include <qpixmap.h>
#include <qcolor.h>

/* The button container ([this+172]) — vendor: new(276) in init
 * @0x43fe54. Layout VERIFIED field-by-field against init's stores,
 * indexOf (@0x43e290), setButtonText (@0x43ebf4) and buttonClicked
 * (@0x43e33c):
 *   +0    int count        — buttons created so far (init ++'s it)
 *   +8    QLabel icon      — EMBEDDED QLabel (objectName "icon",
 *                            constructed at container+8 @0x43fe78;
 *                            8+228 = 236 → the ids start right after)
 *   +236  int specs[3]     — the f0/f1/f2 button specs: low 3 bits =
 *                            button type (1=OK 2=Cancel 3=Yes 4=No
 *                            5=Abort 6=Retry 7=Ignore — the label
 *                            table @0x63c320), 0x100 = default,
 *                            0x200 = escape
 *   +248  int defIndex     — slot with the default bit (-1 = none)
 *   +252  int escIndex     — slot with the escape bit  (-1 = none)
 *   +256  int (-1)         — pending (init inits to -1)
 *   +260  int (-1)         — pending (init inits to -1)
 *   +264  QWidget* widgets[3] — the NMPushButtons
 *   Total 276 B. The validation loop also reads [container+232+4i]
 *   (the last 4 bytes of the embedded QLabel — semantics pending).
 * Allocated with operator new + placement-new QLabel (vendor pattern). */
#include <qlabel.h>   /* the container EMBEDS a QLabel by value */

class QPushButton;
struct Nk2BtnCont
{
    /* Qt's QMBData(QMessageBox*) : iconLabel(parent, "icon"); its QSize
     * buttonSize default-constructs to (-1, -1) (2026-12-18). */
    Nk2BtnCont( QWidget* parent )
        : iconLabel( parent, "icon" ) {}

    int      count;         /* +0   */
    int      flag4;         /* +4   — zeroed by setIconPixmap @0x43e660 */
    QLabel   iconLabel;     /* +8   embedded, objectName "icon" */
    int      specs[3];      /* +236 */
    int      defIndex;      /* +248 */
    int      escIndex;      /* +252 */
    QSize    buttonSize;    /* +256/+260 — Qt's QSize (-1, -1); resizeButtons
                               writes (max sizeHint width >= 45, 22). A QSize,
                               not two ints: its inline ctor stores through
                               its own `this`, so GCC keeps init's
                               CHECK_PTR(mbd) test as the vendor does
                               (2026-12-18) */
    QPushButton* widgets[3]; /* +264 — Qt's QPushButton *pb[3] (the vendor
                               calls QPushButton::resize(const QSize&)) */
};

class NK2MessageBox : public QDialog
{
    Q_OBJECT
public:
    /* Provisional (round 5a/5c): the type codes seen at the static
     * family are 1 = information, 2 = warning; standardIcon adds
     * 3 = the red error disc (IconError — the vendor's enumerator
     * name is pending the setIcon(Icon)/call-site rounds). Any other
     * value → empty pixmap (@0x43f35c). */
    enum Icon {   /* Qt's QMessageBox::Icon values (NoIcon, Information,
                   * Warning, Critical) */
        NoIcon          = 0,
        IconInformation = 1,
        IconWarning     = 2,
        IconError       = 3
    };

    NK2MessageBox(const QString& caption, const QString& text, Icon icon,
                  int f0, int f1, int f2,
                  QWidget* parent = 0, const char* name = 0,
                  bool modal = true, uint wflags = 64);
    NK2MessageBox(QWidget* parent, const char* name = 0);
                  /* vendor C2 @0x442000 (448 B) — [skeleton] */
    ~NK2MessageBox();
                  /* vendor D0 @0x43f140 (208) / D1 @0x43f210 (188) —
                   * [skeletons; the member cleanup list comes with the
                   * init round] */

    void setText(const QString&);            /* INSTRUCTION-LEVEL tail */
    void setIconPixmap(const QPixmap&);      /* @0x43e624 (80 B) [skel] */
    void setIcon(Icon);                      /* @0x43f8f8 (212 B) [skel] */
    void setIcon(const QPixmap&);
        /* @0x43e608 (28 B) — round 8eS: the PURE TAIL to
         * QWidget::setIcon(QPixmap const&) (the §9c-resolved slot
         * 0x646844 → dynsym[2045] = QWidget::setIcon — UND, the
         * vendor-linker's missing-stub artifact) — the virtual override
         * (vtable slot 31 = this local pure tail, per the vtable notes)
         * — behaviourally identical to the base; reproduced for the
         * vendor's symbol surface */
    using QWidget::setIcon;   /* un-hide the base setIcon(QPixmap const&)
                                 (vendor slot 31 = a pure tail to it, so
                                 the base virtual serves the slot) */
    /* setIcon(QPixmap const&): vendor @0x43e608 = PURE TAIL to
     * QWidget::setIcon → not declared here; the base virtual occupies
     * vtable slot 31 with identical behaviour. */
    void setButtonText(int, const QString&); /* INSTRUCTION-LEVEL */
    int  indexOf(int) const;                 /* INSTRUCTION-LEVEL */
    void setBackgroundColor(const QColor&);  /* @0x43e550 pattern */
    void setBackgroundPixmap(const QPixmap&);/* @0x43e4d8 pattern */
    void resizeButtons();                    /* @0x43e674 (324 B) [skel] */
    void adjustSize();                       /* @0x43e7b8 (1084 B) — Qt QWS body */
    static void setCloseTime(int);           /* INSTRUCTION-LEVEL */
    static int  s_iCloseTime;                /* vendor .data 0x6442c0 */

    /* ---- the static family (INSTRUCTION-LEVEL) ---- */
    static bool message(const QString& caption, const QString& text,
                        const QString& button, QWidget* parent = 0,
                        const char* name = 0);
    static int  query(const QString& caption, const QString& text,
                      const QString& button, const QString& detail,
                      QWidget* parent = 0, const char* name = 0);
        /* the 8gL CORRECTION: the vendor's query @0x4412DC RETURNS int —
         * the 0x4413B8 `sltiu v0,s0,1` tail = **information(...) == 0**
         * (the 8gE-era "void" reading was from a call site that ignored
         * it — deleteObject @0x545390 USES the return: 0 → CANCEL). */
    static int  information(QWidget* parent, const QString& caption,
                            const QString& text, const QString& button = QString::null,
                            const QString& detail1 = QString::null,
                            const QString& detail2 = QString::null,
                            int sel1 = 0, int sel2 = -1);
        /* round 8eS: detail2 = **const QString&** (the vendor's mangled
         * prototype — `...EP7QWidgetRK7QStringS4_S4_S4_S4_ii` = 8 params,
         * FIVE Q-refs — the 5a "honest prototype"'s QString* was a
         * mangling mismatch (ABI identical — both 4-byte words)) */
    static int  warning(QWidget* parent, const QString& caption,
                        const QString& text, const QString& button = QString::null,
                        const QString& detail1 = QString::null,
                        const QString& detail2 = QString::null,
                        int sel1 = 0, int sel2 = -1);

private slots:
    void buttonClicked();    /* INSTRUCTION-LEVEL — done(id) */

protected:
    void keyPressEvent(class QKeyEvent*);     /* [skeleton] */
    void mousePressEvent(class QMouseEvent*); /* [skeleton] */
    void resizeEvent(class QResizeEvent*);    /* @0x43ed54 — Qt QWS body */

private:
    void init(int f0, int f1, int f2);   /* @0x43fd50 (3556 B) [skel] */
    static QPixmap standardIcon(Icon, Qt::GUIStyle);
                     /* @0x43f308 (1520 B) [skel — next round] */
    /* the common impl @0x440df4 is a file-static free function in
     * nk2messagebox.cpp (local symbol; 2026-12-18) */

    QLabel*      m_textWidget;   /* vendor +168 — the text QLabel    */
    Nk2BtnCont*  m_buttons;      /* vendor +172 — the button container */
    int          m_w176;         /* vendor +176 — zeroed by init @0x440294 */
    int          m_w180;         /* vendor +180 — zeroed by init @0x44028c */
    bool m_b184;                 /* vendor +184 — set near the auto-close
                                    singleShot @0x440650 (sb v0,184) */
    /* sizeof 188, the vendor's (new(188) @0x440ecc). The clicked button
     * is not a member: buttonClicked reads [this+32], which is
     * QObject::sigSender, i.e. sender(). */
    /* (the About-Qt string is a file static in nk2messagebox.cpp) */
};

#endif /* NK2MESSAGEBOX_H */