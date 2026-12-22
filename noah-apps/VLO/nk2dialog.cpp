/* NK2Dialog — round 3a reconstruction. Decoded from the vendor bin/VLE
 * (addresses below are vendor .text VAs; gp = 0x64c6e0; the vendor's
 * imported calls go through the indexed-stub resolver — see notes §11).
 *
 * Member offsets observed in the vendor object: +156 exec-result (base
 * region, unmapped), +212 flags, +216 btnBase, +220 customBar, +224
 * central layout, +228 state, +232 caption.
 *
 * The vendor's keyPressEvent checks e->key() against 4096/4100 — key
 * codes outside the standard Qt Key_ range (NP1000/QWS hardware-key
 * mapping; close-dialog semantics). Reproduced numerically. */

#include "nk2dialog.h"
#include "nk2skinbutton.h"
#include "mytoolbar.h"

#include <qapplication.h>
#include <qlayout.h>
#include <qfontmetrics.h>
#include <qevent.h>
#include <qtimer.h>
#include <qwsmanager_qws.h>   /* QTLWExtra::qwsManager */

#include <string.h>   /* strcmp */
#include <stdlib.h>   /* getenv */

/* The unit's file-scope statics (2026-12-18), built by its .ctors
 * initialiser 0x43b358 (thunks 0x43b6e0 construct / 0x43b6c0 destroy, both
 * listed in .ctors/.dtors — not dead): the nk2public picture directory and a
 * two-space string. Neither is read by this unit's functions. */
static QString s_nk2pub = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/"; /* 0x647a30 */
static QString s_nk2sep = "  ";                                                /* 0x647a34 */

/* ------------------------------------------------------------------ */
/* construction / destruction */
/* ------------------------------------------------------------------ */

NK2Dialog::NK2Dialog(QWidget *parent, const char *name,
                     uint flags, bool modal, uint f)
    /* vendor @0x43b1ec: NMQDialog(parent, name, modal, f, !(flags & 1)) —
     * the ctor's uint param bit0 inverts into the interface's hasTaskBar. */
    : NMQDialog(parent, name, modal, f, (flags ^ 1) & 1),
      m_flags(flags),            /* +212 */
      m_centralLayout(0)         /* +224 */
{
    /* m_caption (+232): the vendor copies the lazily shared-null QString
     * (makeSharedNull global @slot 0x6467d4, ref++) — QString's default
     * ctor yields the same shared-null state. */
    m_inLoop = 0;                /* +228: vendor clears bit0 (li -2 = ~1; was misread as ~2, 2026-12-18) of the
                                    (uninitialised) member — kept verbatim */
    initUI();                    /* vendor @0x43a94c via GOT slot 0x646630 */
}

NK2Dialog::~NK2Dialog()
{
    /* vendor D0/D1/D2 @0x43abc8/0x43ad68/0x43aef4 (identical bodies):
     * virtual-delete the toolbar + layout (vtable slot 1 = deleting dtor),
     * release m_caption (inlined Qt2 shared-null release), then the
     * NMQDialog base dtor. */
    if (m_customBar) {
        delete m_customBar;
        m_customBar = 0;
    }
    if (m_centralLayout) {
        delete m_centralLayout;
        m_centralLayout = 0;
    }
}

/* ------------------------------------------------------------------ */
/* initUI @0x43a94c (636 B) */
/* ------------------------------------------------------------------ */

void NK2Dialog::initUI()
{
    /* wFlags shaping (vendor manipulates widget_flags@+60 raw; setWFlags
     * is |= and clearWFlags &= ~ in this Qt — exact equivalents): */
    if (m_flags & WType_Popup)                    /* bit 2 */
        setWFlags(WStyle_Minimize);               /* 512, via vtable slot 94 */
    else
        clearWFlags(WStyle_Minimize);                    /* &= ~512 (li -513) */
    if (m_flags & WType_Desktop)                  /* bit 3 */
        setWFlags(WStyle_ContextHelp);            /* 16384 */
    else
        clearWFlags(WStyle_ContextHelp);                  /* &= ~16384 (li -16385) */

    /* qApp — the vendor's imported-data slot [0x645710] = &qApp (the
     * libqte global, qapplication.h:57; the "147 readers" global): */
    m_btnBase = 0;                                /* +216 — stored in the
                                                     connect's delay slot */

    connect(qApp, SIGNAL(aboutToQuit()), this, SLOT(close()));

    QFont f = font();                             /* vendor: raw +104 copy */
    f.setPointSize(12);
    setFont(f);                                   /* vtable slot 23 */

    m_customBar = new MyToolBar(0, 0);            /* +220; vendor new(164) */
    m_customBar->hide();                          /* vendor: MyToolBar vtable
                                                     slot 40 (= hide) */
    connect(m_customBar, SIGNAL(widgetChildInserted(QWidget *)),
            this, SLOT(titleBarChildInserted(QWidget *)));
    connect(m_customBar, SIGNAL(widgetChildRemoved(QWidget *)),
            this, SLOT(titleBarChildRemoved(QWidget *)));
    m_customBar->setCanAddCustom(0);
    QTimer::singleShot(50, this, SLOT(repaintTitleBar()));
}

/* ------------------------------------------------------------------ */
/* caption machinery */
/* ------------------------------------------------------------------ */

void NK2Dialog::setCaption(const QString &c)
{
    /* vendor @0x43bec8 (72 B): m_caption = c; tail resetCaption().
     * NOTE: no base-call — QWidget::setCaption is NOT invoked here. */
    m_caption = c;
    resetCaption();
}

void NK2Dialog::resetCaption()
{
    /* vendor @0x43b700 (1392 B): elide the caption to the width budget
     * with "..." until it fits. Budget = width() - 22*customButtons
     * - 44 (the 22 = 44/2 constant-folded from the *16-*4<<1 sequence). */
    QFont f = font();
    f.setPointSize(16);
    QFontMetrics fm(f);
    QString s = m_caption;
    int budget = width() - (GetCustomButtons() + 2) * 22;   /* 22 px per title button */
    int len = s.length();                 /* vendor: QStringData::len @+12 */
    while (budget < fm.width(s, -1) && len > 0) {
        len--;
        s = m_caption.left(len) + "...";
    }
    /* vendor: tail call through .got [0x64509c], the loader-bound entry
     * for QWidget::setCaption (exact; 2026-12-19). */
    QWidget::setCaption(s);
}

void NK2Dialog::repaintTitleBar()
{
    /* vendor @0x43a610 (360 B): posts a paint event for the 24-px strip
     * above the client area, (0,-24)..(width-1,-1), not erased, to the
     * window's QWS decoration manager (QTLWExtra::qwsManager, topData()
     * +40). Ours posted an empty rect (bottom -26), erased, to this
     * (2026-12-19). */
    SetCustomButtons(m_customBar->buttonChildNum());
    QWSManager* mgr = topData()->qwsManager;
    QPaintEvent* ev = new QPaintEvent(QRect(0, -24, width(), 24), FALSE);
    QApplication::postEvent(mgr, ev);
}

/* ------------------------------------------------------------------ */
/* titlebar child tracking (connect targets — vendor moc slots) */
/* ------------------------------------------------------------------ */

void NK2Dialog::titleBarChildInserted(QWidget *w)
{
    /* vendor @0x43bdbc (268 B) */
    if (!w)
        return;
    if (strcmp("NK2SkinButton", w->className()) == 0) {
        ((NK2SkinButton *)w)->setCaptionButton(true);
        connect(w, SIGNAL(repaintTitleBar()), this, SLOT(repaintTitleBar()));
    }
    SetCustomButtons(m_customBar->buttonChildNum());
    resetCaption();
}

void NK2Dialog::titleBarChildRemoved(QWidget *w)
{
    /* vendor @0x43bcc4 (248 B) */
    if (!w)
        return;
    if (strcmp("NK2SkinButton", w->className()) == 0)
        disconnect(w, SIGNAL(repaintTitleBar()), this, SLOT(repaintTitleBar()));
    SetCustomButtons(m_customBar->buttonChildNum());
    resetCaption();
}

/* ------------------------------------------------------------------ */
/* WindowDecorationInterface button plumbing */
/* ------------------------------------------------------------------ */

int NK2Dialog::buttonNo(WindowDecorationInterface::Button b) const
{
    /* vendor @0x43a11c (152 B, const): maps the Button enum to a child
     * index; out-of-range → 0. */
    int n = b - 4;          /* kept in a register (vendor s1) */
    if ((unsigned)n < 16) {
        if (n < m_btnBase)
            return m_btnBase - n - 1;
        return m_btnBase + GetCustomButtons() - n - 1;
    }
    return 0;
}

QImage NK2Dialog::GetButtonImage(WindowDecorationInterface::Button b,
                                 int state) const
{
    /* vendor @0x43a3c4 (436 B, const, sret QImage → this arrives in a1;
     * the Thn168 thunk adjusts a1). Disabled buttons (widget_state bit1 =
     * WState_Disabled @+56) use pixmap(2); otherwise the decoration state
     * maps 3→pixmap(1), else pixmap(0). */
    if ((unsigned)(b - 4) >= 16)    /* the base call first (layout) */
        return NMTitleButtonsInterface::GetButtonImage(b, state);
    QImage img;          /* constructed before the lookup (objdump) */
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn) {
        NK2SkinButton::E_STATE which =
            btn->testWState(WState_Disabled)
                ? NK2SkinButton::ES_State2
                : ((state ^ 3) == 0 ? NK2SkinButton::ES_State1
                                    : NK2SkinButton::ES_State0);
        img = *btn->pixmap(which);
    }
    img.setAlphaBuffer(true);
    return img;
}

void NK2Dialog::ButtonClicked(WindowDecorationInterface::Button b)
{
    /* vendor @0x43a888 (196 B): in-range buttons synthesise a click on
     * the skin button — unless it is disabled (widget_state bit1). */
    if ((unsigned)(b - 4) >= 16) {
        NMTitleButtonsInterface::ButtonClicked(b);   /* tail call laid out first */
        return;
    }
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn && !btn->testWState(WState_Disabled))
        btn->click(QPoint(0, -1));
}

int NK2Dialog::GetButtonWidth(WindowDecorationInterface::Button b)
{
    /* vendor @0x43a2a4 (288 B): custom path only when customButtons > 0
     * and the button is in range and the skin button + its normal pixmap
     * exist; the returned width is the pixmap's ([[pm+12]+4] = data->w =
     * QPixmap::width(); 2026-12-18). Otherwise delegate. The vendor has two
     * delegate tail calls (codegen). */
    if (GetCustomButtons() > 0 && (unsigned)(b - 4) < 16) {
        NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
        if (btn) {
            QPixmap* pm = btn->pixmap(NK2SkinButton::ES_State0);
            if (pm)
                return pm->width();   /* no isNull() test: a null pixmap gives 0 */
        }
    }
    return NMTitleButtonsInterface::GetButtonWidth(b);
}

int NK2Dialog::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    /* vendor @0x43a100 (28 B): pure delegation (tail-call this+168). */
    return NMTitleButtonsInterface::GetButtonIntervalWidth(b);
}

QString NK2Dialog::GetButtonTip(WindowDecorationInterface::Button b)
{
    /* vendor @0x43a1b4 (240 B, sret QString; declared const there — see
     * header note). In-range: the skin button's text; null skin button →
     * QString::null (vendor copies the shared-null global @slot 0x6451bc). */
    if ((unsigned)(b - 4) >= 16)
        return NMTitleButtonsInterface::GetButtonTip(b);   /* base call laid out first */
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn)
        return btn->text();
    return QString::null;
}

/* ------------------------------------------------------------------ */
/* events */
/* ------------------------------------------------------------------ */

/* The vendor's tail chain is a direct call to QDialog::keyPressEvent
 * (a .got import; libqte exports it). Until 2026-12-19 this was read
 * through the _ZTV7QDialog vtable on the mistaken belief that the
 * symbol was not exported; same target, so no behaviour change. */

void NK2Dialog::keyPressEvent(QKeyEvent *e)
{
    /* vendor @0x439ffc (228 B) */
    if (!e)
        return;
    if (e->key() == 4096 || e->key() == 4100) {
        /* vendor: vtable slot 51 = QWidget::close(bool) with false */
        close(false);
        if (m_flags & 0x40)
            qApp->quit();   /* vendor: a0 = qApp via slot [0x645710] */
    }
    QDialog::keyPressEvent(e);
}

void NK2Dialog::resizeEvent(QResizeEvent *e)
{
    /* vendor @0x43bc70 (84 B): resetCaption(); then a tail call through
     * .got [0x645e50] = QDialog::resizeEvent (exact; 2026-12-19). */
    resetCaption();
    NMQDialog::resizeEvent(e);
}

void NK2Dialog::closeEvent(QCloseEvent *e)
{
    /* vendor @0x439f8c (112 B): mirror of initUI's connect, then a tail
     * call through .got [0x647794] = QDialog::closeEvent (exact;
     * 2026-12-19). */
    disconnect(qApp, SIGNAL(aboutToQuit()), this, SLOT(close()));
    NMQDialog::closeEvent(e);
}

void NK2Dialog::hide()
{
    /* vendor @0x43a578 (124 B): QDialog::hide(this) via [0x646e10]; then
     * if (m_state(+228) & 1) { m_state &= ~1; qApp->exit_loop() } (the
     * [gp-22448] tail-call, a0 = [[0x645710]] = qApp).
     * AUDIT 2026-12-18: [0x646e10] is a loader-bound global .got entry →
     * QDialog::hide() (not an "unresolvable zero slot"), and the second
     * call is QApplication::exit_loop() on qApp — it was missing here.
     * NMQDialog does not override hide(), so NMQDialog::hide() binds to
     * QDialog::hide() exactly like the vendor. */
    NMQDialog::hide();
    if (m_inLoop) {
        m_inLoop = 0;
        qApp->exit_loop();
    }
}

/* ------------------------------------------------------------------ */
/* exec */
/* ------------------------------------------------------------------ */

int NK2Dialog::exec()
{
    /* vendor @0x43a5f4 (28 B): tail-calls the BASE NMQDialog::exec(false)
     * — not this class's exec(bool). Reproduced verbatim. */
    return NMQDialog::exec(false);
}

int NK2Dialog::exec(bool b)
{
    /* vendor @0x43a778 (272 B) */
    if (!(getWFlags() & WType_Modal))
        qWarning("NK2Dialog::exec: Calling this function for a modeless "
                 "dialog makes no sense");
    /* vendor +156 = QDialog::rescode (inline setResult). The store sits in
     * the delay slot of the non-likely `beqz` on b (@0x43a7c0), so it runs
     * on BOTH paths (fixed 2026-12-19; was inside the if (b) branch). */
    setResult(0);
    if (b)
        showMaximized();           /* vtable slot 44 (vptr+176) = QWidget::showMaximized; was misread as sysShow (fixed 2026-12-18) */
    else
        show();                    /* vtable slot 39 (QDialog::show) */
    if ((getWFlags() & WType_Modal) && !m_inLoop) {
        m_inLoop = 1;
        qApp->enter_loop();   /* vendor: a0 = qApp via slot [0x645710] */
    }
    return result();               /* QDialog::rescode */
}

/* ------------------------------------------------------------------ */
/* misc */
/* ------------------------------------------------------------------ */

void NK2Dialog::setCentralWidget(QWidget *w)
{
    /* vendor @0x439e94 (248 B): lazy QHBoxLayout(this, 0, -1, 0) into
     * +224, then addWidget(w, 0, 0). */
    if (!w)
        return;
    if (!m_centralLayout)
        m_centralLayout = new QHBoxLayout(this, 0, -1, 0);
    m_centralLayout->addWidget(w, 0, 0);
}

bool NK2Dialog::taskbarIsVisible()
{
    /* vendor @0x439e50 (20 B) */
    return (m_flags & 1) == 0;
}

MyToolBar *NK2Dialog::customBar() const
{
    /* vendor @0x439e88 (12 B, const — return type unencoded in the
     * mangled name; the member holds the MyToolBar created in initUI) */
    return m_customBar;
}

/* Uncalled in VLO (no caller, so no dynamic symbol; the names are ours).
 * np1380 framework revision: VLE's copy has no exec loop, and VLE skipped
 * the other two as dead.
 * The quit-on-Esc flag keyPressEvent checks: */
void NK2Dialog::setQuitOnEsc()
{
    if (!(m_flags & 0x40))
        m_flags |= 0x40;
}

/* Forwards to the title bar's MyToolBar. */
void NK2Dialog::setChildNo(QObject* o, int no)
{
    m_customBar->setChildNo(o, no);
}

#include "nk2dialog.moc"