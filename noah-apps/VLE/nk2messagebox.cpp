/* NK2MessageBox — reconstruction (round 5a, 2026-12-16).
 *
 * See nk2messagebox.h for the full decode documentation (vendor export
 * map, vtable layout, the PLT/resolver scheme, the +16 stack-arg
 * convention, the static family, the common impl, C1).
 *
 * Fidelity levels per method are marked inline. The init/standardIcon/
 * adjustSize/resizeButtons/events/C2/D0/D1 bodies are PENDING — their
 * vendor addresses/sizes are in the header; they light up in the
 * init round (which also reveals the +168 text-widget class and the
 * +172 container's real type).
 */

#include "nk2messagebox.h"

#include <qapplication.h>
#include <qcursor.h>
#include <qevent.h>
#include <qlabel.h>
#include <qtimer.h>
#include <qstyle.h>
#include <qpalette.h>
#include <new>              /* placement new for the embedded QLabel */
#include "nmpushbutton.h"   /* noah-libs/libnm — libnm's NMPushButton  */
#include "resource.h"       /* opie-vendor/library — Resource::loadPixmap */

int NK2MessageBox::s_iCloseTime = 2000; /* vendor .data 0x6442c0 = 0x7d0
                                           (ms) — the auto-close default */

/* nk2public shared pixmap loader @0x4545a4 (2012 B) — forward decl
 * (skeleton body below; init consumes it for "bg_popup_large"). */
QPixmap nk2LoadPixmap(const QString&);
QString* NK2MessageBox::s_pAboutQt = 0; /* vendor .bss 0x647a98 */

/* Button label table — vendor .data.rel.ro 0x63c320 (8 entries,
 * indexed by the low 3 bits of a button spec; entry 0 = NULL).
 * Entries 9+ of the vendor table are 32x32 XPM bitmaps (icon art),
 * not labels. */
static const char* const kNk2BtnLabels[8] = {
    0, "OK", "Cancel", "Yes", "No", "Abort", "Retry", "Ignore"
};

/* The about-Qt HTML — vendor .rodata 0x5cb4b0 (the standard Qt about
 * text; %1 ← "2.3.10" @0x5cb5e8 via QString::arg). */
static const char kAboutQtHtml[] =
    "<h3>About Qt</h3><p>This program uses Qt version %1, a "
    "multiplatform C++ GUI toolkit from Trolltech. Qt provides "
    "single-source portability across Windows 95/98/NT4/Me/2000, "
    "Linux, Solaris, HP-UX and many other versions of Unix with "
    "X11.</p><p>See <tt>http://www.trolltech.com/qt/</tt> for more "
    "information.</p>";

/* ------------------------------------------------------------------ */
/* C1 @0x440b34 (704 B) — INSTRUCTION-LEVEL except the init/adjustSize/
 * setIcon(Icon) calls (skeletons). Vendor sequence:
 *   QDialog(parent, name, modal, wflags')  where
 *     wflags' = caption.isEmpty() ? (w & ~0x41) | 0x190 : w | 0x190
 *   (the caption-empty path clears bits 0+6 — vendor window-flag
 *    quirk, reproduced verbatim; @0x440b80 bnez → 0x440d6c/0x440b88)
 *   icon inheritance chain (parent, then QApplication::main_widget):
 *     the vendor validity check [[icon+12]+4] == the patched
 *     QPixmap::isNull() ("!data || data->w == 0", np1501 tree) →
 *     reproduced via isNull(). The vendor calls libqte
 *     QWidget::setIcon directly (devirtualized, [0x646844]); our
 *     class declares NO setIcon(QPixmap) override, so the base
 *     virtual serves vtable slot 31 with identical behaviour.
 *   init(f0, f1, f2);  setCaption(caption);  setText(text);
 *   setIcon((Icon)type);
 *   qApp->processEvents();          [vendor: [0x645710] = &qApp]
 *   adjustSize();
 *   setFixedSize(205, 79);          [@0x440d24 li a1,205 li a2,79]
 *   qApp->processEvents();
 */
NK2MessageBox::NK2MessageBox(const QString& caption, const QString& text,
                             Icon icon, int f0, int f1, int f2,
                             QWidget* parent, const char* name,
                             bool modal, uint wflags)
    : QDialog(parent, name, modal,
              caption.isEmpty() ? ((wflags & ~0x41u) | 0x190u)
                                : (wflags | 0x190u))
{
    m_textWidget = 0;          /* vendor +168 — set by init */
    m_buttons    = 0;          /* vendor +172 — set by init */
    m_w176 = 0;                /* vendor +176 */
    m_w180 = 0;                /* vendor +180 */
    m_b184 = 0;                /* vendor +184 */
    m_clickedWidget = 0;       /* vendor +32 — set by the events round */

    const QPixmap* ic = parent ? parent->icon() : 0;
    if (ic && !ic->isNull()) {
        setIcon(*ic);          /* base virtual — vendor: devirtualized
                                  direct call to QWidget::setIcon */
    } else if (qApp && qApp->mainWidget() &&
               (ic = qApp->mainWidget()->icon()) && !ic->isNull()) {
        /* vendor reads the QApplication::main_widget global directly
         * ([0x645f60] = &main_widget, libqte .bss 0x543f84); the
         * accessor returns the same global. */
        setIcon(*ic);
    }

    init(f0, f1, f2);          /* [skeleton — @0x43fd50, 3556 B] */

    setCaption(caption);       /* virtual slot 30 — no NK2MessageBox
                                  override in the vendor either */
    setText(text);             /* direct call (non-virtual) */
    setIcon(icon);             /* [skeleton — @0x43f8f8, 212 B] */

    qApp->processEvents();
    adjustSize();              /* [skeleton — @0x43e7b8, 1084 B] */
    setFixedSize(205, 79);
    qApp->processEvents();
}

/* C2 @0x442000 (448 B) — (QWidget*, char const*). ROUND 8af FINDING:
 * the ctor's ONLY caller = the unnamed factory @0x4421c0 (the
 * new(188) + C1 + about-Qt-global setText path @0x442244/0x4422f4 —
 * the "about box" builder) — and THAT factory has NO caller in the
 * binary (no direct call, no GOT slot, no data reference beyond the
 * .eh_frame FDE entries @0x5d9250/0x609a20; not in dynsym) → the
 * about-box feature is DEAD CODE in the shipped binary. The ctor
 * stays (the symtab exports it; the reconstruction keeps the
 * approximate base-only + setText form — harmless, mirrors a dead
 * path). The queue item closes as dead. */
NK2MessageBox::NK2MessageBox(QWidget* parent, const char* name)
    : QDialog(parent, name)
{
    m_textWidget = 0;
    m_buttons    = 0;
    m_w176 = 0;
    m_w180 = 0;
    m_b184 = 0;
    m_clickedWidget = 0;
    if (s_pAboutQt)
        setText(*s_pAboutQt);   /* vendor @0x4422f4 */
}

/* D1 @0x43f210 (188 B) — INSTRUCTION-LEVEL (round 5d). Vendor:
 *   vtable reset ([this] = _ZTV+8, [this+36] = _ZTV+432
 *   @0x43f230-0x43f24c — compiler-generated);
 *   if ([this+172]) { QLabel::~QLabel(container+8) — the delay-slot
 *     addiu a0,s0,8 @0x43f25c verified; operator delete(container)
 *     @0x43f268-274); }
 *   tail QDialog::~QDialog (@0x43f280 — compiler-generated).
 * D0 @0x43f140 (208 B) = D1 + operator delete(this) — the compiler's
 * deleting dtor. m_buttons is a raw pointer → no automatic member
 * destruction; the explicit ~QLabel + delete below is the whole
 * vendor body. */
NK2MessageBox::~NK2MessageBox()
{
    if (m_buttons) {
        m_buttons->iconLabel.~QLabel();
        operator delete(m_buttons);
        m_buttons = 0;
    }
}

/* ------------------------------------------------------------------ */
/* setText @0x43e2f4 (32 B) — INSTRUCTION-LEVEL:
 *     a0 = [this+168]; tail [[a0]]->vtable[113](text)
 * i.e. m_textWidget->vtable[113](text). Slot 113 of the QLabel vtable
 * = QLabel::setText(QString const&) (verified vs libqte _ZTV6QLabel
 * relocs @0x52be0c) — QLabel::setText IS virtual in this build, so
 * the tail == a plain virtual call. */
void NK2MessageBox::setText(const QString& text)
{
    if (m_textWidget)
        m_textWidget->setText(text);
}

/* setIconPixmap @0x43e624 (80 B) — INSTRUCTION-LEVEL:
 *   QLabel::setPixmap([this+172]+8, pm)  — the vendor's direct call
 *     into libqte's QLabel::setPixmap (@0x43e644 lw a0,172(a0) +
 *     the delay-slot addiu a0,a0,8 @0x43e654 — the EMBEDDED icon
 *     label at container+8; resolved via the [0x646100] slot probe:
 *     libqte 0x323998 = QLabel::setPixmap);
 *   [container+4] = 0  (@0x43e660 — the flag4 field).
 * DEVIATION: the vendor has no null guard; ours returns early when
 * init hasn't run (defensive). */
void NK2MessageBox::setIconPixmap(const QPixmap& pm)
{
    if (!m_buttons)
        return;
    m_buttons->iconLabel.setPixmap(pm);
    m_buttons->flag4 = 0;
}

/* setIcon(Icon) @0x43f8f8 (212 B) — INSTRUCTION-LEVEL:
 *   QStyle* st = style();                       (@0x43f91c)
 *   setIconPixmap(standardIcon(icon, [st+36]))  (@0x43f934-0x43f958 —
 *     [st+36] = QStyle's gs field (qstyle.h:61, the GUIStyle the
 *     conversion operator yields); QPixmap dtor after) */
void NK2MessageBox::setIcon(const QPixmap& pm)
{
    /* @0x43e608 (28 B): the pure tail (jr — the vendor: gp setup +
     * lw t9,[0x646844] + jr t9) to QWidget::setIcon(QPixmap const&) —
     * the §9c-resolved import (round 8eS — §38dz mapping). The virtual
     * override reproduces the vendor's vtable-slot-31 surface; the
     * behaviour is the base's (identical). */
    QWidget::setIcon(pm);
}

void NK2MessageBox::setIcon(Icon icon)
{
    QStyle& st = style();          /* QWidget::style() returns QStyle& */
    setIconPixmap(standardIcon(icon, (Qt::GUIStyle)st));
}

/* ------------------------------------------------------------------ */
/* standardIcon(Icon, Qt::GUIStyle) @0x43f308 (1520 B) —
 * CALL-FLOW-LEVEL (round 5c). Vendor structure:
 *
 *   Icon dispatch (@0x43f340-0x43f354): 2 → XPM array @0x63C3DC
 *   (32x32, None/yellow #ffff00/black #999999/gray — the warning
 *   badge), 3 → @0x63C470 (32x32, None/gray/red #ff0000/white — the
 *   red error disc), 1 → @0x63C33C, else → QPixmap() empty.
 *
 *   VENDOR DATA BUG (documented, reproduced): the Icon-1 base
 *   @0x63C33C points at the LABEL TABLE's last entry — the array
 *   there is {"Ignore", NULL}, one line of nothing. The real
 *   5-colour 32x32 XPM (black/gray/white/blue — the information
 *   art) starts 8 bytes later @0x63C344. QImage's XPM parser fails
 *   on the "Ignore" header → standardIcon(Icon 1) returns an EMPTY
 *   pixmap in the vendor binary. The reconstruction reproduces the
 *   vendor's base (kNk2Icon1Xpm = {"Ignore"}) so the behaviour —
 *   information boxes without icons — matches.
 *
 *   The XPM arrays in the vendor are contiguous runs in
 *   .data.rel.ro (the parser consumes header + colour lines +
 *   width*height rows and ignores the trailing strings — the runs
 *   continue into the app's toolbar names: xianquan0/1, citie0/1,
 *   add/edit/delete, 添加/编辑/删除/变量编辑器/... GBK labels).
 *
 *   Style dispatch (@0x43f3d4): style == 4 → the PALETTE path
 *   (@0x43f4c4: QApplication::palette(0) → QColorGroup copy from
 *   the palette's +28 group → per-icon recolour with EIGHT
 *   QImage::warningIndexRange("setColor", i) guards (@0x43f668-
 *   0x43f814) mapping the XPM colour indices onto the app palette —
 *   the per-index colour selection is PENDING (documented).
 *   Any other style → the SCALE path (@0x43f3dc):
 *     avail = qt_maxWindowRect.w - qt_maxWindowRect.x + 1
 *             (the vendor reads [obj+0] = x and [obj+8] = w of the
 *             libqte global QRect qt_maxWindowRect @0x5435d0 —
 *             [0x647610] = &qt_maxWindowRect, resolver-filled;
 *             runtime probe at main: QRect(0,0,-1,-1) pre-screen)
 *     if (avail < image.width * 8)          (@0x43f3fc slt)
 *         image = image.smoothScale(avail >> 3, avail >> 3);
 *                                             (@0x43f408-0x43f41c —
 *                                              square, 1/8 of avail)
 *   then QPixmap::convertFromImage(image, AutoColor = 0)
 *   (@0x43f458-0x43f468).
 */
extern QRect qt_maxWindowRect;   /* libqte global (QRect @0x5435d0) */

static const char* kNk2Icon2Xpm[] = {
    "32 32 4 1",
    ". c None",
    "a c #ffff00",
    "* c #000000",
    "b c #999999",
    ".............***................",
    "............*aaa*...............",
    "...........*aaaaa*b.............",
    "...........*aaaaa*bb............",
    "..........*aaaaaaa*bb...........",
    "..........*aaaaaaa*bb...........",
    ".........*aaaaaaaaa*bb..........",
    ".........*aaaaaaaaa*bb..........",
    "........*aaaaaaaaaaa*bb.........",
    "........*aaaa***aaaa*bb.........",
    ".......*aaaa*****aaaa*bb........",
    ".......*aaaa*****aaaa*bb........",
    "......*aaaaa*****aaaaa*bb.......",
    "......*aaaaa*****aaaaa*bb.......",
    ".....*aaaaaa*****aaaaaa*bb......",
    ".....*aaaaaa*****aaaaaa*bb......",
    "....*aaaaaaaa***aaaaaaaa*bb.....",
    "....*aaaaaaaa***aaaaaaaa*bb.....",
    "...*aaaaaaaaa***aaaaaaaaa*bb....",
    "...*aaaaaaaaaa*aaaaaaaaaa*bb....",
    "..*aaaaaaaaaaa*aaaaaaaaaaa*bb...",
    "..*aaaaaaaaaaaaaaaaaaaaaaa*bb...",
    ".*aaaaaaaaaaaa**aaaaaaaaaaa*bb..",
    ".*aaaaaaaaaaa****aaaaaaaaaa*bb..",
    "*aaaaaaaaaaaa****aaaaaaaaaaa*bb.",
    "*aaaaaaaaaaaaa**aaaaaaaaaaaa*bb.",
    "*aaaaaaaaaaaaaaaaaaaaaaaaaaa*bbb",
    "*aaaaaaaaaaaaaaaaaaaaaaaaaaa*bbb",
    ".*aaaaaaaaaaaaaaaaaaaaaaaaa*bbbb",
    "..*************************bbbbb",
    "....bbbbbbbbbbbbbbbbbbbbbbbbbbb.",
    ".....bbbbbbbbbbbbbbbbbbbbbbbbb..",
};

static const char* kNk2Icon3Xpm[] = {
    "32 32 4 1",
    ". c None",
    "a c #999999",
    "* c #ff0000",
    "b c #ffffff",
    "...........********.............",
    ".........************...........",
    ".......****************.........",
    "......******************........",
    ".....********************a......",
    "....**********************a.....",
    "...************************a....",
    "..*******b**********b*******a...",
    "..******bbb********bbb******a...",
    ".******bbbbb******bbbbb******a..",
    ".*******bbbbb****bbbbb*******a..",
    "*********bbbbb**bbbbb*********a.",
    "**********bbbbbbbbbb**********a.",
    "***********bbbbbbbb***********aa",
    "************bbbbbb************aa",
    "************bbbbbb************aa",
    "***********bbbbbbbb***********aa",
    "**********bbbbbbbbbb**********aa",
    "*********bbbbb**bbbbb*********aa",
    ".*******bbbbb****bbbbb*******aa.",
    ".******bbbbb******bbbbb******aa.",
    "..******bbb********bbb******aaa.",
    "..*******b**********b*******aa..",
    "...************************aaa..",
    "....**********************aaa...",
    "....a********************aaa....",
    ".....a******************aaa.....",
    "......a****************aaa......",
    ".......aa************aaaa.......",
    ".........aa********aaaaa........",
    "...........aaaaaaaaaaa..........",
    ".............aaaaaaa............",
};


/* vendor @0x63C33C — the off-by-8 base (see above): {"Ignore"} */
static const char* kNk2Icon1Xpm[] = {
    "Ignore",
    0
};

QPixmap NK2MessageBox::standardIcon(Icon icon, Qt::GUIStyle style)
{
    const char** xpm;
    switch (icon) {
    case 1: xpm = kNk2Icon1Xpm; break;   /* @0x43f4b8 → 0x63C33C */
    case 2: xpm = kNk2Icon2Xpm; break;   /* @0x43f394 → 0x63C3DC */
    case 3: xpm = kNk2Icon3Xpm; break;   /* @0x43f4ac → 0x63C470 */
    default:
        return QPixmap();                /* @0x43f35c */
    }

    QImage image(xpm);                   /* @0x43f3bc QImage(char**) */

    if (style == 4) {
        /* vendor @0x43f4c4-0x43f830 — FULLY DECODED (round 8be):
         * QPalette pal = QApplication::palette(0);   (the static —
         *                                            qapplication.h:107;
         *                                            sret @sp+28)
         * QColorGroup g = pal.normal();              (the copy ctor
         *                                            @0x43f4e4 from
         *                                            [pal.data+4] =
         *                                            QPalData::normal —
         *                                            DEEP copy (new
         *                                            QBrush[14],
         *                                            qpalette.cpp:180-
         *                                            186) — the vendor
         *                                            destroys pal early
         *                                            @0x43f4fc, safe)
         * Per-icon recolour — setColor(i, brush(role).color().rgb() |
         * 0xff000000):
         *   icon 1: (2, Dark) (3, Base) (4, Text)
         *   icon 2: (1, Base) (2, Text) (3, Dark)
         *   icon 3: (1, Dark) (2, Text) (3, Base)
         * roles: br[4]=Dark, br[6]=Text, br[9]=Base (the ColorRole
         * enum qpalette.h:70-73 — Base=9 ✓ the setPaper round); the
         * color source = [QBrushData+12] = color.rgbVal (QBrush::
         * color() = data->color, qbrush.h:61 — QBrush is the pointer
         * wrapper: [g.br+4*role] = br[role].data; brush(r) = br[r],
         * qpalette.cpp:288-291).
         * setColor = the INLINE (qimage.h:357-364): if (i >=
         * data->ncols) warningIndexRange("setColor", i); if (data->
         * ctbl) data->ctbl[i] = c — CHECK_RANGE defined (qglobal.h:
         * 535) → the warning qWarning ("QImage::setColor: Index %d
         * out of range", qimage.cpp:726-734); the vendor's guard
         * calls (@0x43f668-0x43f820 — eight of them, 'setColor'
         * @0x5cb4a4) REJOIN the write (@0x43f830 b 0x43f568) = exactly
         * that inline (ncols = [image.data+16], ctbl = [image.data+
         * 28] — the QImageData struct, src/kernel/qimage.h:200-222).
         * The "other icon" dispatch (@0x43f52c: ~QColorGroup → the
         * scale path @0x43f3dc) = dead (the entry switch already
         * returned for icons ≠ 1/2/3). */
        QPalette pal = QApplication::palette(0);
        QColorGroup g(pal.normal());
        if (icon == 1) {
            image.setColor(2, g.brush(QColorGroup::Dark).color().rgb() | 0xff000000);
            image.setColor(3, g.brush(QColorGroup::Base).color().rgb() | 0xff000000);
            image.setColor(4, g.brush(QColorGroup::Text).color().rgb() | 0xff000000);
        } else if (icon == 2) {
            image.setColor(1, g.brush(QColorGroup::Base).color().rgb() | 0xff000000);
            image.setColor(2, g.brush(QColorGroup::Text).color().rgb() | 0xff000000);
            image.setColor(3, g.brush(QColorGroup::Dark).color().rgb() | 0xff000000);
        } else {   /* icon == 3 */
            image.setColor(1, g.brush(QColorGroup::Dark).color().rgb() | 0xff000000);
            image.setColor(2, g.brush(QColorGroup::Text).color().rgb() | 0xff000000);
            image.setColor(3, g.brush(QColorGroup::Base).color().rgb() | 0xff000000);
        }
    } else {
        /* the vendor reads [obj+8] with a 32-bit lw — the PACKED w|h
         * word of the QRect (both fields are 16-bit) — arithmetic
         * that only makes sense for degenerate rects; with any
         * realistic screen rect the packed value is ≥ 65536 > 32*8
         * so the scale never fires. Reproduced with width() (the
         * sensible reading — documented deviation, same effective
         * behaviour). */
        int avail = qt_maxWindowRect.width() - qt_maxWindowRect.x() + 1;
        if (avail < image.width() * 8)
            image = image.smoothScale(avail >> 3, avail >> 3);
    }

    QPixmap pm;
    pm.convertFromImage(image, QPixmap::Auto);
    return pm;
}

/* ------------------------------------------------------------------ */
/* init(int, int, int) @0x43fd50 (3556 B) — CALL-FLOW-LEVEL (round 5b).
 * The layout builder. Decoded structure (addresses in-line):
 *
 *  1. about-Qt string global: gate = [0x647a98] == 0 (@0x43fd94);
 *     build path @0x440674: new(4) QString ← shared_null, then
 *     NK2MessageBox::tr("<h3>About Qt</h3>...") (@0x5cb4b0) +
 *     .arg("2.3.10" @0x5cb5e8). C2 @0x4422f4 reads the global for its
 *     setText.
 *  2. text label: new(228) QLabel(this, "text", 0) → [this+168]
 *     (@0x43fda8; qt_check_pointer line 729 @0x43fdf0), then
 *     vtable[110] = QLabel::setAlignment(1057) (@0x43fe0c/0x440018).
 *  3. spec gate (@0x43fe20 → 0x4404e0/0x4404e8): the trio is valid
 *     iff f0 != 0 OR (f1 == 0 && f2 == 0); else
 *     qWarning("NK2MessageBox: Inconsistent button parameters") +
 *     f0 = f1 = f2 = 0 (@0x43fe30-0x43fe50).
 *  4. container: new(276) (@0x43fe54) → [this+172]; the icon QLabel
 *     is PLACEMENT-constructed at container+8 (QLabel(this, "icon", 0)
 *     @0x43fe78; qt_check_pointer line 747 @0x43fac); fields:
 *     specs = {f0, f1, f2} (@0x43febc-c4), defIndex = escIndex = -1
 *     (@0x43fea0-a4 for +256/+260 and +260/+248), count = 0
 *     (@0x43fecc), widgets[0..2] = 0 (@0x43ff90-c4 loop).
 *  5. validation loop (@0x43fed4, tails @0x440518-0x44058c): per spec:
 *     - 0x100 (default) bit: defIndex < 0 → defIndex = i (@0x440564)
 *       else qWarning("...at most one default button") (@0x43ff10);
 *     - 0x200 (escape): escIndex likewise (@0x44056c;
 *       "...at most one escape button" @0x43ff4c);
 *     - type = spec & 7: 0 → specs[i] cleared (@0x43ff70);
 *       valid → specs[i] = type (NORMALISED — the bits are stripped,
 *       @0x440554) + count++ (@0x44055c);
 *       the vendor also reads [container+232+4i] (@0x44053c — the
 *       embedded QLabel's last field for i=0!) → qWarning
 *       ("...Inconsistent button parameters; button %d def..."
 *       @0x440630) when zero — exact trigger UNRESOLVED (skipped);
 *       "Invalid button specifier" (@0x4405a0) + spec := 1 path
 *       (@0x440590) — exact trigger UNRESOLVED.
 *  6. button creation (count != 0 → @0x43ffc8; per slot i):
 *     text = tr(kNk2BtnLabels[specs[i]]) — the label table
 *     @0x63c320 = {NULL, OK, Cancel, Yes, No, Abort, Retry, Ignore}
 *     (@0x440014-0x440038); name = QCString::sprintf("button%d", i+1)
 *     (@0x43fff0); NMPushButton(text, this, name, 0) via new(184)
 *     (@0x440048-0x44006c); widgets[i] = btn (@0x440090);
 *     Resource::loadPixmap("np1000/system/calibrate") (@0x4400d4/
 *     0x4400f4) → pixmap onto the button (vtable[114]/[34] calls
 *     @0x4405cc/0x440608 — exact roles PENDING);
 *     connect(btn, "2clicked()", this, "1buttonClicked()")
 *     (@0x44020c-0x440214 — SIGNAL/SLOT moc codes).
 *     The vendor iterates the count; specs normalise in place and
 *     gaps only occur at the tail (the gate guarantees specs[0] != 0
 *     whenever any button exists), so a sparse 0..2 scan is
 *     behaviourally identical.
 *  7. post-creation (@0x44026c): resizeButtons();
 *     setFontPropagation(SameFont) + setPalettePropagation(SameFont)
 *     (vtable[24]/[25](2) @0x440284/0x4402a0); m_w180 = m_w176 = 0
 *     (@0x44028c/0x440294); setBackgroundOrigin(ParentOrigin=1) on
 *     the text label (@0x4402b8/0x4402c4) and the container
 *     (@0x4402cc...).
 *  8. palette + background (@0x4402e8-0x44044c): QPalette copy-ctor
 *     from [0x644f10] + setColor(...) — sources PENDING;
 *     QString("bg_popup_large" @0x5cb784) → Resource::loadPixmap
 *     (@0x4403a8) → box background — exact setter PENDING;
 *     qApp->processEvents() ×3 (@0x440350/0x440384/0x44044c).
 *  9. auto-close (@0x44064c): [box+184] = v0 (sb @0x440650 — source
 *     PENDING) + QTimer::singleShot(msec, this, "1close()")
 *     (@0x440658/0x440664 — the msec source is set before @0x44064c,
 *     PENDING; s_iCloseTime is the plausible owner).
 */
void NK2MessageBox::init(int f0, int f1, int f2)
{
    /* 1. the about-Qt string global */
    if (!s_pAboutQt) {
        s_pAboutQt = new QString(QString::null);
        *s_pAboutQt = tr(kAboutQtHtml).arg(QString("2.3.10"));
    }

    /* 2. the text label */
    m_textWidget = new QLabel(this, "text", 0);
    m_textWidget->setAlignment(1057);

    /* 3. the spec gate */
    if (f0 == 0 && (f1 != 0 || f2 != 0)) {
        qWarning("NK2MessageBox: Inconsistent button parameters");
        f0 = f1 = f2 = 0;
    }

    /* 4. the container */
    m_buttons = (Nk2BtnCont*)operator new(sizeof(Nk2BtnCont));
    new (&m_buttons->iconLabel) QLabel(this, "icon", 0);
    m_buttons->count      = 0;
    m_buttons->specs[0]   = f0;
    m_buttons->specs[1]   = f1;
    m_buttons->specs[2]   = f2;
    m_buttons->defIndex   = -1;
    m_buttons->escIndex   = -1;
    m_buttons->btnWidth     = -1;
    m_buttons->btnHeight  = -1;
    m_buttons->widgets[0] = 0;
    m_buttons->widgets[1] = 0;
    m_buttons->widgets[2] = 0;

    /* 5. validation + normalisation */
    for (int i = 0; i < 3; i++) {
        int spec = m_buttons->specs[i];
        if (spec & 0x100) {
            if (m_buttons->defIndex < 0)
                m_buttons->defIndex = i;
            else
                qWarning("NK2MessageBox: There can be at most one"
                         " default button");
        }
        if (spec & 0x200) {
            if (m_buttons->escIndex < 0)
                m_buttons->escIndex = i;
            else
                qWarning("NK2MessageBox: There can be at most one"
                         " escape button");
        }
        int type = spec & 7;
        if (type == 0) {
            m_buttons->specs[i] = 0;
        } else {
            /* the vendor's [container+232+4i] zero-check →
             * "Inconsistent ...; button %d" warning and the
             * "Invalid button specifier" → spec := 1 path have
             * UNRESOLVED exact triggers (header §5) — the common
             * normalisation (strip the bits, keep the type) is
             * what the creation path consumes. */
            m_buttons->specs[i] = type;
            m_buttons->count++;
        }
    }

    /* 6. button creation */
    for (int i = 0; i < 3; i++) {
        if (m_buttons->specs[i] == 0)
            continue;
        const char* lbl = kNk2BtnLabels[m_buttons->specs[i]];
        NMPushButton* btn = new NMPushButton(
            lbl ? tr(lbl) : QString::null, this,
            QCString().sprintf("button%d", i + 1), 0);
        m_buttons->widgets[i] = btn;
        connect(btn, SIGNAL(clicked()), this, SLOT(buttonClicked()));
        /* Resource::loadPixmap("np1000/system/calibrate") + the
         * vtable[114]/[34] pixmap/default-marking calls: PENDING
         * exact roles (header §6). */
    }

    /* 7. post-creation (@0x44026c) */
    resizeButtons();
    setFontPropagation(QWidget::SameFont);
    m_w180 = 0;
    m_w176 = 0;
    setPalettePropagation(QWidget::SameFont);
    if (m_textWidget)
        m_textWidget->setBackgroundOrigin(QWidget::ParentOrigin);
    if (m_buttons)
        m_buttons->iconLabel.setBackgroundOrigin(QWidget::ParentOrigin);

    /* 8. palette (@0x4402e8-0x440314): copy the box's palette,
     *    setColor(Foreground, Qt::white) — the [0x644f10] probe =
     *    &Qt::white (libqte .data 0x5262e8); role 0 = Foreground
     *    (white text on the dark popup bg); box->setPalette(copy)
     *    (vtable[22]). The vtable[50] call @0x440324 PENDING. */
    {
        QPalette pal = palette();
        pal.setColor(QColorGroup::Foreground, Qt::white);
        setPalette(pal);
    }

    /* 9. background (@0x440350-0x44044c): processEvents #1;
     *    setBackgroundMode((BackgroundMode)2) (vtable[19]);
     *    processEvents #2; setBackgroundPixmap(nk2LoadPixmap
     *    ("bg_popup_large" @0x5cb784)) — the vendor calls vtable[21]
     *    = its own override; ours routes through the (incomplete)
     *    override — documented deviation; processEvents #3. */
    qApp->processEvents();
    setBackgroundMode((QWidget::BackgroundMode)2);
    qApp->processEvents();
    setBackgroundPixmap(nk2LoadPixmap(QString("bg_popup_large")));
    qApp->processEvents();

    /* 10. auto-close (@0x440464-0x440664): if the button count != 0:
     *     m_b184 = (unsigned char)count   (sb v0,184 — v0 = count;
     *     the click/any-key-to-close flag) + QTimer::singleShot
     *     (s_iCloseTime, this, SLOT(close())) — "1close()" @0x5cb368;
     *     s_iCloseTime initial = 2000 ms (.data 0x6442c0 = 0x7d0;
     *     setCloseTime overrides; the app sets it at 0x44fd18/
     *     0x450324). Else m_b184 = 0 (@0x440498). */
    if (m_buttons && m_buttons->count != 0) {
        m_b184 = (unsigned char)m_buttons->count;
        QTimer::singleShot(s_iCloseTime, this, SLOT(close()));
    } else {
        m_b184 = 0;
    }
}

/* resizeButtons @0x43e674 (324 B) — INSTRUCTION-LEVEL (round 5e):
 *   count = [container+0]; maxW = 0
 *   for i in 0..count-1:
 *       sz = widgets[i]->sizeHint()      (vtable[52] = QWidget::
 *                                         sizeHint — QDialog::sizeHint
 *                                         for the box itself, the
 *                                         button class's for NMPushButton;
 *                                         QSize sret @sp+32)
 *       maxW = max(maxW, sz.width())     (@0x43e6ec-0x43e720 — the
 *                                         exact comparison registers
 *                                         are fuzzy; max-width is the
 *                                         semantics — APPROXIMATE)
 *   if (maxW == 0) maxW = 45             (@0x43e73c li a2,45)
 *   [container+256] = maxW               (btnWidth)
 *   [container+260] = 22                 (btnHeight — FIXED 22, s1 @0x43e6c0)
 *   for i in 0..count-1:
 *       QPushButton::resize(widgets[i], QSize(maxW, 22))
 *                                         (@0x43e770 — the vendor's
 *                                          imported mangled symbol
 *                                          _ZN11QPushButton6resizeERK5QSize;
 *                                          ours dispatches virtually)
 */
void NK2MessageBox::resizeButtons()
{
    if (!m_buttons)
        return;               /* vendor: no guard (init runs first) */
    Nk2BtnCont* c = m_buttons;
    int maxW = 0;
    for (int i = 0; i < c->count; i++) {
        QSize sz = c->widgets[i]->sizeHint();
        if (sz.width() > maxW)
            maxW = sz.width();
    }
    if (maxW == 0)
        maxW = 45;
    c->btnWidth  = maxW;
    c->btnHeight = 22;
    for (int i = 0; i < c->count; i++)
        c->widgets[i]->resize(QSize(maxW, 22));
}

/* nk2public shared pixmap loader @0x4545a4 (2012 B) —
 * CALL-FLOW-LEVEL (round 5f). Structure decoded:
 *   pm = QPixmap(name)                       (@0x4545f4, format 0,
 *                                             ColorMode Auto — the
 *                                             sret IS the return
 *                                             buffer)
 *   if (pm has data && data->w) return pm    (@0x454604-0x45461c:
 *                                             [pm+12] = data, [data+4]
 *                                             = w — the isNull pair;
 *                                             valid → 0x4547c0 → 0x454968
 *                                             return)
 *   s = PREFIX + name; s += ".png"           (@0x454624-0x45469c —
 *                                             fromLatin1(".png")
 *                                             @0x5cf500)
 *   pm.load(s) → valid → return              (@0x45479c)
 *   s = PREFIX + name; s += ".bmp"           (@0x4547d8-0x454850 —
 *                                             fromLatin1(".bmp")
 *                                             @0x5d1928)
 *   pm.load(s); return pm                    (@0x454950)
 * PREFIX = the QString global at vendor .bss 0x647a70 (ctor-
 * initialized; runtime probe: UCS-2 "/pics/np1000/nk2pub/", len 20 —
 * the nk2public pixmap directory). */
static const char kNk2PicPrefix[] = "/pics/np1000/nk2pub/";

QPixmap nk2LoadPixmap(const QString& name)
{
    QPixmap pm(name);
    if (!pm.isNull())
        return pm;
    QString s = QString(kNk2PicPrefix) + name;
    s += QString::fromLatin1(".png");   /* vendor: fromLatin1 @0x454680 */
    /* round 8s: the vendor ignores the load() retval — the png-leg
     * gate is the [pm+12]/[data+4] isNull pair alone @0x4547b8-0x4547d0
     * (verified); the load()&& was a round-5f approximation. The
     * vendor's prefix global = 0x647AB0 ([0x6446FC]+31408, runtime-
     * probed) — a THIRD copy of "/pics/np1000/nk2pub/" (0x647a70/
     * 0x647a90/0x647ab0 all hold it — the vendor static-init made
     * several copies; same value). */
    pm.load(s, 0, QPixmap::Auto);
    if (!pm.isNull())
        return pm;
    s = QString(kNk2PicPrefix) + name;
    s += QString::fromLatin1(".bmp");   /* vendor: fromLatin1 @0x454834 */
    pm.load(s, 0, QPixmap::Auto);
    return pm;
}

/* adjustSize @0x43e7b8 (1084 B) — PENDING [skeleton, virtual
 * override]. Structure decoded (round 5f): a text-metric + style-
 * metric size calculator — the text label's measurement
 * (@0x43e818-0x43e850: [box+168] + its +76/+8/+4 size fields),
 * QStyle::buttonDefaultIndicatorWidth() (@0x43e888), a style-number
 * check (v1 == 4 → s5 = 7, @0x43e8d8-0x43e8e4), the container's
 * contribution (@0x43e8ec), width arithmetic s3 = s0*3 + s3 + s2
 * (@0x43e8fc-0x43e908), then TWO QDialog::resize(QSize) calls
 * (@0x43e9e0/0x43ea94) and QApplication::sendPostedEvents(0, ...)
 * (@0x43eaac — flush). BEHAVIOURALLY ABSORBED: C1 pins the result
 * with setFixedSize(205, 79) immediately after adjustSize() — the
 * box is always fixed-size, so the skeleton cannot change any
 * observable outcome. resizeEvent @0x43ed54 (804 B) is the same
 * machinery for live resizes — likewise pending (the box never
 * resizes: setFixedSize). */
void NK2MessageBox::adjustSize()
{
}

/* ------------------------------------------------------------------ */
/* indexOf(int) const @0x43e290 (100 B) — INSTRUCTION-LEVEL.
 * Vendor: scan ids[] for the slot whose value == the argument; the
 * first slot is checked before the loop (a0 starts at 1 after the
 * delay-slot increment — the scan covers 0..count-1 exactly once);
 * not-found → -1. The container may be 0 (init skeleton) → guard. */
int NK2MessageBox::indexOf(int n) const
{
    if (!m_buttons)
        return -1;
    const Nk2BtnCont* c = m_buttons;
    if (c->specs[0] == n)
        return 0;
    for (int i = 1; i < c->count; i++)
        if (c->specs[i] == n)
            return i;
    return -1;
}

/* setButtonText(int, QString const&) @0x43ebf4 (164 B) —
 * INSTRUCTION-LEVEL except the widget-class call.
 * Vendor: i = indexOf(n); if (i < 0) return;
 *         w = [container + 264 + 4*i]  (widgets[i]);
 *         if (w) w->vtable[100](text);   [slot 100 of the BUTTON
 *                                            widget class — setText on
 *                                            that class, unknown until
 *                                            init]
 *         tail resizeButtons();
 * APPROXIMATE on the vtable[100] call only. */
void NK2MessageBox::setButtonText(int n, const QString& text)
{
    int i = indexOf(n);
    if (i < 0)
        return;
    if (m_buttons && m_buttons->widgets[i]) {
        /* vendor: widgets[i]->vtable[100](text) — wired in the init
         * round when the button widget class is known. The text is
         * part of the reconstruction contract; silence -w for now. */
        (void)text;
    }
    resizeButtons();
}

/* ------------------------------------------------------------------ */
/* buttonClicked() @0x43e33c (120 B) — INSTRUCTION-LEVEL (slot).
 * Vendor: clicked = [this+32] (the base-region field holding the
 * clicked widget — set by the events round); scan widgets[i] for
 * clicked; id = ids[i] of the match (0 when none); tail
 * this->vtable[100](id) = QDialog::done(id) → ends the modal exec()
 * with the button's id as result. The vendor's loop double-increments
 * its counter in a delay slot (vestigial); semantics pinned as
 * "last matching id, else 0". */
void NK2MessageBox::buttonClicked()
{
    int id = 0;
    if (m_buttons) {
        for (int i = 0; i < m_buttons->count; i++)
            if (m_buttons->widgets[i] == m_clickedWidget)
                id = m_buttons->specs[i];
    }
    done(id);
}

/* setCloseTime(int) @0x43e3bc (24 B) — INSTRUCTION-LEVEL: the static
 * store, nothing else. */
void NK2MessageBox::setCloseTime(int t)
{
    s_iCloseTime = t;
}

/* ------------------------------------------------------------------ */
/* setBackgroundColor @0x43e550 (120 B) / setBackgroundPixmap
 * @0x43e4d8 (120 B) — CALL-FLOW-LEVEL (round 5b).
 * Vendor (both): f(this, value) via the imported base setter
 * ([0x647730] = QWidget::setBackgroundPixmap for the pixmap one;
 * [0x645594] for the colour one — a devirtualized direct call), then
 * [[this+168]]->vtable[20]/[21] (value) = the QLabel's
 * QWidget::setBackgroundColor/setBackgroundPixmap (same slots —
 * QLabel adds its virtuals only from ~106 up), then f(container,
 * value) — the container passed to the SAME QWidget setter (its
 * QWidget-ness unresolved).
 * DEVIATION: the qualified base call on `this` would re-enter our own
 * override (virtual dispatch) — the reconstruction calls the label
 * only; the base-on-box and container calls are documented-pending. */
void NK2MessageBox::setBackgroundColor(const QColor& c)
{
    if (m_textWidget)
        m_textWidget->setBackgroundColor(c);
}

void NK2MessageBox::setBackgroundPixmap(const QPixmap& pm)
{
    if (m_textWidget)
        m_textWidget->setBackgroundPixmap(pm);
}

/* ------------------------------------------------------------------ */
/* ------------------------------------------------------------------ */
/* Event handlers.
 *
 * The vendor tails keyPress/mousePress into libqte's
 * QWidget::mousePressEvent / QDialog::keyPressEvent — symbols that
 * are NOT in any library's dynsym (the vendor's custom resolver
 * reaches the full symtab; the reconstruction cannot import them).
 * Solution (round 5d): read the function pointers from the EXPORTED
 * base vtables — _ZTV7QWidget / _ZTV7QDialog are WEAK OBJECTs in
 * libqte's dynsym, slot-filled by REL32 relocs at load. Slot indices
 * from libqte's relocation table: mousePressEvent = slot 62 of
 * _ZTV7QWidget, keyPressEvent = slot 67 of _ZTV7QDialog. Layout-
 * compatible: the QWidget subobject sits at +0 of every descendant,
 * so `this` passes through unchanged. This executes the EXACT vendor
 * library code (no source re-implementation drift).
 */
extern const void* nk2_qwVtable[] __asm__("_ZTV7QWidget");
extern const void* nk2_qdVtable[] __asm__("_ZTV7QDialog");
typedef void (*Nk2WmpFn)(QWidget*, QMouseEvent*);
typedef void (*Nk2QdkpFn)(QDialog*, QKeyEvent*);
#define NK2_QW_SLOTPRESS   62   /* QWidget::mousePressEvent   */
#define NK2_QD_KEYPRESS    67   /* QDialog::keyPressEvent     */

/* keyPressEvent @0x43f078 (200 B) — INSTRUCTION-LEVEL:
 *   key = e->key()            (the vendor reads the ushort k field
 *                              at QEvent... QKeyEvent+16 with lhu —
 *                              key() returns it; @0x43f0a4)
 *   if (m_b184 && key != 0xffff)      (@0x43f09c/0x43f0ac)
 *       QWidget::close(0);            (vtable[51](this, 0) — the
 *                                      click/any-key-to-close flag)
 *       return;
 *   if (key == 0x1000)                (Key_Escape @0x43f0d0)
 *       if (escIndex >= 0) {
 *           widgets[escIndex]->animateClick();   (QButton::animateClick
 *                                                 via the [0x645318]
 *                                                 stub → dynsym idx;
 *                                                 @0x43f118)
 *           [event+20] |= 0x100;      (@0x43f120-0x43f12c — the
 *                                      accpt byte of QKeyEvent = e->accept())
 *           return;
 *       }
 *   QDialog::keyPressEvent(e);        (tail @0x43f0dc — via the
 *                                      exported vtable slot 67)
 * 0xffff = (ushort)-1: the synthetic key value the vendor exempts
 * from close-on-key. */
void NK2MessageBox::keyPressEvent(QKeyEvent* e)
{
    if (m_b184 && e->key() != 0xffff) {
        close(false);
        return;
    }
    if (e->key() == 0x1000 && m_buttons && m_buttons->escIndex >= 0) {
        NMPushButton* esc = (NMPushButton*)m_buttons->widgets[m_buttons->escIndex];
        if (esc)
            esc->animateClick();
        e->accept();               /* vendor: [event+20] |= 0x100 */
        return;
    }
    ((Nk2QdkpFn)nk2_qdVtable[2 + NK2_QD_KEYPRESS])(this, e);
}

/* mousePressEvent @0x43f2cc (60 B) — INSTRUCTION-LEVEL:
 *   if (m_b184)  QWidget::close(0);   (vtable[51](this, 0) @0x43f2e8)
 *   else         QWidget::mousePressEvent(e);  (tail via the
 *                [0x647574] slot = libqte 0x2ec8a0 — the probe;
 *                reconstruction: exported vtable slot 62) */
void NK2MessageBox::mousePressEvent(QMouseEvent* e)
{
    if (m_b184) {
        close(false);
    } else {
        ((Nk2WmpFn)nk2_qwVtable[2 + NK2_QW_SLOTPRESS])(this, e);
    }
}

/* resizeEvent @0x43ed54 (804 B) — PENDING [skeleton]: the vendor body
 * re-lays-out the label/buttons on resize (decode next round). */
void NK2MessageBox::resizeEvent(QResizeEvent*)
{
}

/* ------------------------------------------------------------------ */
/* The static family — all INSTRUCTION-LEVEL (round 4g/5a decodings).
 */

/* information @0x441270 / warning @0x441204 (108 B twins): tail into
 * the common impl with the type code (1/2). The vendor's parameter
 * parking (a2 = caption, a3 = text, stack re-park) is an artifact of
 * the common impl's register assignment; the reconstruction passes
 * named parameters. The mangled vendor prototypes declare 7 params
 * but every call site + the common impl use 8 stack-visible words —
 * the reconstruction uses honest prototypes (header). */
/* round 8aa: the RETURN convention — the vendor's common impl
 * @0x440DF4 ends: exec() → s0 = result (@0x441044) → delete the
 * dialog (@0x441058) → **return s0 - 1** (@0x441060 addiu v0,s0,-1)
 * → the jr ra @0x441090; the information/warning thunks (108 B
 * twins, type 1/2 via the li a1 + the [0x644704]+3572 = 0x440DF4
 * common-impl call) pass v0 through (the epilogue @0x44125c-0x441268
 * never touches it). So information/warning return **exec_result - 1**
 * (0 = the dialog was ACCEPTED). procEnterLab's beqz-s0 corner
 * (round 8n) branches on it — resolved there. */
int NK2MessageBox::information(QWidget* parent, const QString& caption,
                               const QString& text, const QString& button,
                               const QString& detail1,
                               const QString& detail2,
                               int sel1, int sel2)
{
    return showBox(parent, 1, caption, text, button, detail1, &detail2,
                   sel1, sel2) - 1;
}

int NK2MessageBox::warning(QWidget* parent, const QString& caption,
                           const QString& text, const QString& button,
                           const QString& detail1,
                           const QString& detail2,
                           int sel1, int sel2)
{
    return showBox(parent, 2, caption, text, button, detail1, &detail2,
                   sel1, sel2) - 1;
}

/* message @0x441460 (388 B): btn = button.isEmpty() ? tr("OK") :
 * button ("OK" @0x5cb7a0; the isEmpty check = QStringData len@+12
 * @0x441490; tr = the per-class moc tr — vendor sret-a0 pattern);
 * then information(parent, caption, text, btn, &QString::null,
 * &QString::null, 0, -1). The name param (@0x5cb7a0's neighbour —
 * the vendor's 5th arg) is DISCARDED. */
void NK2MessageBox::message(const QString& caption, const QString& text,
                            const QString& button, QWidget* parent,
                            const char* /*name*/)
{
    QString btn = button.isEmpty() ? tr("OK") : button;
    information(parent, caption, text, btn,
                QString::null, QString::null, 0, -1);
}

/* query @0x4412dc (388 B): the detail-string variant of message —
 * mangled (QString, QString, QString, QString, QWidget*, char const*)
 * (6 params): btn fallback as in message; the 4th QString (detail)
 * goes to information's detail1 slot:
 * information(parent, caption, text, btn, detail, &QString::null,
 *             0, -1). Name discarded. */
int NK2MessageBox::query(const QString& caption, const QString& text,
                         const QString& button, const QString& detail,
                         QWidget* parent, const char* /*name*/)
{
    QString btn = button.isEmpty() ? tr("OK") : button;
    /* the 8gL CORRECTION: the vendor's tail (@0x4413B8 sltiu v0,s0,1)
     * returns **information(...) == 0** — the boolean "confirmed?" (the
     * 8gE-era void reading was from a call site that ignored it;
     * deleteObject @0x545390 uses it: 0 → CANCEL). */
    return information(parent, caption, text, btn, detail,
                       QString::null, 0, -1) == 0;
}

/* ------------------------------------------------------------------ */
/* The common impl @0x440df4 (1040 B) — CALL-FLOW-LEVEL. Full decode
 * in the header. Deviations (all documented there):
 *  - the in-place tr("OK") write into the caller's QString (the vendor
 *    writes even through &QString::null — a latent corruption of
 *    libqte's global null on direct information/warning calls with an
 *    empty button) → local copy here;
 *  - the dead += 512 / a1-walk stores in the selection loop → only
 *    the effective |= 256 reproduced;
 *  - the QStringData refcount cleanup block (@0x440fa0-0x440fe4,
 *    compiler-generated for the in-place assignment) → subsumed;
 *  - qt_check_pointer(box, "nk2messagebox.cpp", 1472) → new aborts on
 *    OOM anyway; not reproduced.
 */
int NK2MessageBox::showBox(QWidget* parent, int type,
                            const QString& caption, const QString& text,
                            const QString& button, const QString& detail1,
                            const QString* detail2, int sel1, int sel2)
{
    int flags[3];
    flags[0] = button.isEmpty() ? 0 : 1;
    flags[1] = detail1.isEmpty() ? 0
              : ((detail2 && !detail2->isEmpty()) ? 1 : 2);
    flags[2] = 0;                    /* unconditionally 0 @0x440e84 */

    for (int i = 0; i < 3; i++)
        if (flags[i] && i == sel1)
            flags[i] |= 256;         /* vendor @0x4410c4/0x4410cc */

    NK2MessageBox* box =
        new NK2MessageBox(caption, text, (Icon)type,
                          flags[0], flags[1], flags[2],
                          parent, "information", true, 64);
        /* objectName ALWAYS "information" (@0x5cb794) — even for
         * warning (type 2). Vendor quirk, reproduced. */

    QString btn = button;
    if (btn.isEmpty())
        btn = tr("OK");              /* local-copy deviation (header) */

    box->setButtonText(1, btn);

    if (flags[1])
        box->setButtonText(2, detail1);

    if (flags[2])                    /* DEAD — flags[2] is always 0;
                                        reproduced for fidelity */
        box->setButtonText(3, *detail2);

    box->setCursor(Qt::arrowCursor); /* vtable[26] via [0x644d30] */

    int result = box->exec();        /* QDialog::exec — MODAL; the
                                        result = the vendor's s0
                                        (@0x441044) — round 8aa */

    delete box;                      /* vendor: vtable[1] = D0 */
    return result;                   /* the common impl returns
                                        result - 1 (@0x441060) — the
                                        -1 lands in the information/
                                        warning wrappers */
}

#include "nk2messagebox.moc"