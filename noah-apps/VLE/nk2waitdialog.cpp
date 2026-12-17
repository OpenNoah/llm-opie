/* nk2waitdialog.cpp — NK2WaitDialog (the wait dialog: "Waiting please"
 * + the "..." accumulation + the 3-minute timeout) — round 8eU (§38ee,
 * 2026-12-17). See nk2waitdialog.h for the class map. THE §9c RESOLUTIONS
 * (the §38dz GOT→dynsym mapping, sym = got_idx − 88): the ctor's
 * setPalette (slot 0x647930 → dynsym[3128] = QWidget::setPalette — the
 * earlier "VLEBaseAttr::VLEBaseAttr" reading was MY hex-conversion
 * error — the mapping is sound), the setColor arg (0x644f10 →
 * dynsym[432] = Qt::white — the reference storage, the double-deref),
 * setText (0x645600 → QLabel::setText), setAlignment(36) (0x64631c →
 * QLabel::setAlignment — the NK2SkinLabel slot), setBackgroundMode(2)
 * (0x647190 → QWidget::setBackgroundMode — NoBackground), paintEvent's
 * tail (0x6448a4 → QFrame::paintEvent), and the qApp double-derefs
 * (0x645710 → qApp — installEventFilter/removeEventFilter/processEvents).
 * The DEAD local fn @0x452fb8 (getenv("OPIEDIR") + the geometry-global
 * writes 64/134) — unreferenced (no symbol, no slot, no branch) —
 * documented, NOT reconstructed → the globals stay zero → the ctor's
 * setGeometry(0,0,1,1). */

#include "nk2waitdialog.h"
#include <qpalette.h>
#include <qapplication.h>
#include <qpixmap.h>

extern QPixmap nk2LoadPixmap(const QString&);
    /* nk2messagebox.cpp @0x5222f0-family — PICS_PATH + name + ".png" —
     * the start()'s "bg_popup_small" loader (the vendor's local
     * @0x4545a4, 2012 B) */

/* the vendor's UNNAMED .bss globals @0x647A94-0x647AA0 — the ctor's
 * setGeometry reads them (x = G0, y = G4, w = G3-G1+1, h = G2-G0+1 —
 * the vtable[49] setGeometry(int,int,int,int) call @0x453d98). All
 * zero at run time: the only writer = the DEAD local fn @0x452fb8
 * (unreferenced — documented above) → the vendor's ctor effectively
 * does setGeometry(0,0,1,1) — reproduced literally. */
int nk2WaitGeom[4];

NK2WaitDialog::NK2WaitDialog(const QString& text, QWidget* parent,
                             const char* name)
    : QLabel(parent, name, 0x80002013),
      /* @0x453c24-0x453c3c — the WFlags literal = WStyle_Dialog
       (0x2000) | WStyle_Customize (0x10) | the type bits 0x3 |
       0x80000000 */
      m_text(text),          /* @0x453c64 — the in-place copy-ctor */
      m_step232(0),          /* @0x453c7c */
      m_timer50(0),          /* @0x453c80 */
      m_timer180s(0)         /* @0x453c84 */
{
    QPalette pal = palette();                    /* @0x453c88 — the pal@100 copy */
    pal.setColor(QColorGroup::Foreground, Qt::white);
    /* @0x453ca4 — role 0 = Foreground (qpalette.h:70) + Qt::white —
     * the §9c-resolved colour (slot 0x644f10 → dynsym[432] — the
     * reference storage, the double-deref ≡ qApp) */
    setPalette(pal);                             /* @0x453cc4 — the §9c-resolved
                                                    slot 0x647930 → dynsym[3128] =
                                                    QWidget::setPalette */
    if (m_text.isEmpty())
        m_text = tr("Waiting please");
    /* @0x453ccc-0x453d14 — the len@+12 check (isEmpty EXACT —
     * qstring.h:337-354) → the tr("Waiting please") @0x5ccf7c default
     * (the per-class moc tr @0x5b0f84 — qApp->translate) */
    setText(m_text);                             /* @0x453d34 — the §9c-resolved
                                                    slot 0x645600 → QLabel::setText */
    setAlignment(Qt::AlignCenter);               /* @0x453d48 — 36 = AlignCenter —
                                                    the §9c-resolved slot 0x64631c
                                                    → QLabel::setAlignment (the
                                                    NK2SkinLabel slot) */
    setGeometry(nk2WaitGeom[0], nk2WaitGeom[1],
                nk2WaitGeom[3] - nk2WaitGeom[1] + 1,
                nk2WaitGeom[2] - nk2WaitGeom[0] + 1);
    /* @0x453d60-0x453d98 — vtable[49] = QWidget::setGeometry(int,int,
     * int,int) — the .bss globals (all zero → (0,0,1,1) — documented) */
    setBackgroundMode(QWidget::NoBackground);
    /* @0x453da8 — the §9c-resolved slot 0x647190 → dynsym[2640] =
     * QWidget::setBackgroundMode — 2 = NoBackground (the NK2SkinLabel
     * pattern) */
}

void NK2WaitDialog::start()
{
    /* @0x45345c (768 B): the creation paths (the new(44) QTimer(this, 0)
     * + the stores @0x453684 ([236]) / @0x453618 ([240]) + the string
     * connects "2timeout()" @0x5ccf48 → "1procOneStep()" @0x5ccf54 /
     * "1stop()" @0x5ccf64) → the tail: nk2LoadPixmap("bg_popup_small"
     * @0x5ccf6c) → setBackgroundPixmap (vtable[23] — QWidget's virtual)
     * → show (vtable[41]) → qApp->installEventFilter(this) (the §9c-
     * resolved qApp slot — the filter is NEVER consumed — no eventFilter
     * override in the vendor — the literal no-op install) →
     * m_timer50->start(50, TRUE) + m_timer180s->start(180000, TRUE)
     * (QTimer::start(int msec, bool sshot) — qtimer.h:55 — both ONE-
     * SHOT; 180000 ms = 0x2BF20 = the 3-minute timeout → stop()). */
    if (!m_timer50) {
        m_timer50 = new QTimer(this, 0);
        connect(m_timer50, SIGNAL(timeout()), this, SLOT(procOneStep()));
    }
    if (!m_timer180s) {
        m_timer180s = new QTimer(this, 0);
        connect(m_timer180s, SIGNAL(timeout()), this, SLOT(stop()));
    }
    QPixmap pm = nk2LoadPixmap(QString("bg_popup_small"));
    setBackgroundPixmap(pm);
    show();
    qApp->installEventFilter(this);
    m_timer50->start(50, TRUE);
    m_timer180s->start(180000, TRUE);
}

void NK2WaitDialog::procOneStep()
{
    /* @0x453308 (340 B): m_step232 = 3 @0x45333c → m_text +=
     * QString("..." @0x5ce8f4) @0x453328-0x453360 (the animation-dot
     * accumulation) → update() @0x4533b0 → qApp->processEvents()
     * @0x4533d4 (the repaint flush — the §9c-resolved qApp slot — the
     * vlColorLabel mouseRelease pattern). The inlined QString dtor's
     * shared-null check reads a ZERO slot (the vendor-linker artifact —
     * the §9c family) — our C++ handles it. */
    m_step232 = 3;
    m_text += QString("...");
    update();
    qApp->processEvents();
}

void NK2WaitDialog::stop()
{
    /* @0x452f28 (144 B): the guarded stops (the lw [236]/[240] + the
     * beqz guards @0x452f44-0x452f74) → qApp->removeEventFilter(this)
     * @0x452f88-0x452f94 (the §9c-resolved qApp slot — the inverse of
     * start's install) → hide() via vtable[42] (QWidget::hide — the
     * virtual @0x452fa0). */
    if (m_timer50)
        m_timer50->stop();
    if (m_timer180s)
        m_timer180s->stop();
    qApp->removeEventFilter(this);
    hide();
}

void NK2WaitDialog::paintEvent(QPaintEvent* e)
{
    /* @0x452f00 (40 B): the null-guarded TAIL (jr) to QFrame::
     * paintEvent — the §9c-resolved slot 0x6448a4 → dynsym[21] =
     * QFrame::paintEvent (the colour family's slot — 8eQ). QLabel
     * declares no paintEvent override — QFrame's is the base (the
     * NK2SkinLabel vtable [75] = QFrame::paintEvent ✓). The qualified
     * protected call compiles (the derived-class access). */
    if (e)
        QFrame::paintEvent(e);
}

NK2WaitDialog::~NK2WaitDialog()
{
    /* The vendor: D1 @0x4538f4 (388 B) + D0 @0x45375c (408 B) + the
     * QPD thunks — the standard set (the timers are QObject children —
     * ~QObject deletes them). */
}

/* round 8eU — the .moc include (MOCGROUPS): tr @0x5b0f84 (92 B),
 * staticMetaObject @0x5b0da4 (388 B), initMetaObject @0x5b0fe0 (176 B),
 * className @0x5b0d00 (24 B), metaObject @0x5b1090 (28 B), metaObjE —
 * the 2 slots (procOneStep/stop) + no signals → the identical surface. */
#include "nk2waitdialog.moc"