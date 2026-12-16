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

int NK2MessageBox::s_iCloseTime = 0;   /* vendor .data 0x6442c0 */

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
    m_textWidget = 0;          /* vendor +168 — set by init (pending) */
    m_buttons    = 0;          /* vendor +172 — set by init (pending) */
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

/* C2 @0x442000 (448 B) — (QWidget*, char const*). PENDING: the vendor
 * body is a full second construction path (likely the layout builder's
 * other entry); 448 B suggests it inlines init-equivalent work.
 * APPROXIMATE: base-only until the init round. */
NK2MessageBox::NK2MessageBox(QWidget* parent, const char* name)
    : QDialog(parent, name)
{
    m_textWidget = 0;
    m_buttons    = 0;
    m_clickedWidget = 0;
}

/* D0 @0x43f140 (208 B) / D1 @0x43f210 (188 B) — PENDING: the vendor
 * destructors carry member cleanup (container deletion etc.). With
 * init a skeleton, m_buttons is always 0 → nothing to leak; the
 * conforming default destructor is behaviourally identical today. */
NK2MessageBox::~NK2MessageBox()
{
}

/* ------------------------------------------------------------------ */
/* setText @0x43e2f4 (32 B) — INSTRUCTION-LEVEL:
 *     a0 = [this+168]; tail [[a0]]->vtable[113](text)
 * i.e. m_textWidget->vtable[113](text) — slot 113 of the text-widget
 * CLASS (unknown until init). QWidget has no such virtual → guarded
 * no-op (APPROXIMATE); wired in the init round. */
void NK2MessageBox::setText(const QString&)
{
    if (m_textWidget) {
        /* vendor: m_textWidget->vtable[113](text) */
    }
}

/* setIconPixmap @0x43e624 (80 B) — PENDING [skeleton]. */
void NK2MessageBox::setIconPixmap(const QPixmap&)
{
}

/* setIcon(Icon) @0x43f8f8 (212 B) — PENDING [skeleton]: maps the Icon
 * to a pixmap (standardIcon machinery) and shows it. */
void NK2MessageBox::setIcon(Icon)
{
}

/* standardIcon @0x43f308 (1520 B) — PENDING [skeleton]. */
QPixmap NK2MessageBox::standardIcon(Icon, Qt::GUIStyle)
{
    return QPixmap();
}

/* ------------------------------------------------------------------ */
/* init(int, int, int) @0x43fd50 (3556 B) — PENDING [skeleton]: the
 * layout builder. It consumes the three flags (button-presence codes
 * from the common impl: flags[0] = button?1|256:0, flags[1] =
 * detail1-presence {0,1,2}, flags[2] = 0), creates the +168 text
 * widget and the +172 button container (Nk2BtnCont: count@0,
 * ids@236, widgets@264), and wires buttonClicked(). */
void NK2MessageBox::init(int, int, int)
{
}

/* resizeButtons @0x43e674 (324 B) — PENDING [skeleton]. */
void NK2MessageBox::resizeButtons()
{
}

/* adjustSize @0x43e7b8 (1084 B) — PENDING [skeleton, virtual
 * override]. The vendor body sizes the box from its content; C1 pins
 * the result with setFixedSize(205, 79) right after, so the skeleton
 * is behaviourally absorbed there. */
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
    if (c->ids[0] == n)
        return 0;
    for (int i = 1; i < c->count; i++)
        if (c->ids[i] == n)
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
                id = m_buttons->ids[i];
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
 * @0x43e4d8 (120 B) — PATTERN decoded, bodies PENDING.
 * Vendor (both): f(this, value) via the imported base setter
 * ([0x647730] = QWidget::setBackgroundPixmap for the pixmap one;
 * [0x645594] for the colour one), then m_textWidget->vtable[20/21]
 * (value), then f(m_buttons, value) — the container is passed to the
 * SAME base setter, so the container is QWidget-derived (real type
 * via init). The qualified base calls would re-enter our own
 * overrides (virtual dispatch), so the skeleton bodies are no-ops —
 * APPROXIMATE, wired in the init round. */
void NK2MessageBox::setBackgroundColor(const QColor&)
{
}

void NK2MessageBox::setBackgroundPixmap(const QPixmap&)
{
}

/* ------------------------------------------------------------------ */
/* Event handlers — PENDING [skeletons]:
 *   keyPressEvent   @0x43f078 (200 B)
 *   mousePressEvent @0x43f2cc ( 60 B)
 *   resizeEvent     @0x43ed54 (804 B)
 * The empty bodies do NOT chain to the base (a qualified call would
 * re-enter via virtual dispatch); the base behaviour is restored when
 * the events round decodes them. */
void NK2MessageBox::keyPressEvent(QKeyEvent*)
{
}

void NK2MessageBox::mousePressEvent(QMouseEvent*)
{
}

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
void NK2MessageBox::information(QWidget* parent, const QString& caption,
                                const QString& text, const QString& button,
                                const QString& detail1,
                                const QString* detail2,
                                int sel1, int sel2)
{
    showBox(parent, 1, caption, text, button, detail1, detail2, sel1, sel2);
}

void NK2MessageBox::warning(QWidget* parent, const QString& caption,
                            const QString& text, const QString& button,
                            const QString& detail1,
                            const QString* detail2,
                            int sel1, int sel2)
{
    showBox(parent, 2, caption, text, button, detail1, detail2, sel1, sel2);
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
                QString::null, &QString::null, 0, -1);
}

/* query @0x4412dc (388 B): the detail-string variant of message —
 * mangled (QString, QString, QString, QString, QWidget*, char const*)
 * (6 params): btn fallback as in message; the 4th QString (detail)
 * goes to information's detail1 slot:
 * information(parent, caption, text, btn, detail, &QString::null,
 *             0, -1). Name discarded. */
void NK2MessageBox::query(const QString& caption, const QString& text,
                          const QString& button, const QString& detail,
                          QWidget* parent, const char* /*name*/)
{
    QString btn = button.isEmpty() ? tr("OK") : button;
    information(parent, caption, text, btn, detail,
                &QString::null, 0, -1);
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
void NK2MessageBox::showBox(QWidget* parent, int type,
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

    box->exec();                     /* QDialog::exec — MODAL; the
                                        result is DISCARDED (void API,
                                        s0 epilogue restore @0x44108c) */

    delete box;                      /* vendor: vtable[1] = D0 */
}

#include "nk2messagebox.moc"