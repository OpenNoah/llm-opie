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

#include <string.h>   /* strcmp */
#include <stdlib.h>   /* getenv */

/* ------------------------------------------------------------------ */
/* the vendor's static-init layer (NOT wired — see nk2dialog.h): two
 * global QStrings + the (cmd, 0xffff-magic) helper @0x43b358, called
 * from the NK2 dispatcher family via thunks 0x43b6c0 (cmd 0 = release)
 * / 0x43b6e0 (cmd 1 = build). */
/* ------------------------------------------------------------------ */
static QString s_nk2pub;   /* vendor 0x647a30 */
static QString s_nk2sep;   /* vendor 0x647a34 */

static void nk2DialogStaticPaths(int cmd, int magic)
{
    if (cmd == 1) {
        if (magic != (int)0xffff)
            return;
        s_nk2pub = QString(getenv("OPIEDIR"));
        s_nk2pub += QString::fromLatin1("/pics/np1000/nk2pub/", -1);
        s_nk2sep = QString("  ");
    } else if (cmd == 0 && magic == (int)0xffff) {
        /* vendor: releases both globals' QStringData (ref--/deleteSelf)
         * WITHOUT nulling the pointers — approximated by null assignment. */
        s_nk2pub = QString::null;
        s_nk2sep = QString::null;
    }
}
static void *nk2DialogStaticPathsKeep = (void *)nk2DialogStaticPaths;

/* ------------------------------------------------------------------ */
/* construction / destruction */
/* ------------------------------------------------------------------ */

NK2Dialog::NK2Dialog(QWidget *parent, const char *name,
                     uint flags, bool modal, uint f)
    /* vendor @0x43b1ec: NMQDialog(parent, name, modal, f, !(flags & 1)) —
     * the ctor's uint param bit0 inverts into the interface's hasTaskBar. */
    : NMQDialog(parent, name, modal, f, !(flags & 1))
{
    m_flags = flags;             /* +212 */
    m_centralLayout = 0;         /* +224 */
    /* m_caption (+232): the vendor copies the lazily shared-null QString
     * (makeSharedNull global @slot 0x6467d4, ref++) — QString's default
     * ctor yields the same shared-null state. */
    m_state &= ~2;               /* +228: vendor clears bit1 of the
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
        clearWFlags(WType_TopLevel | WStyle_Minimize);   /* &= ~513 */
    if (m_flags & WType_Desktop)                  /* bit 3 */
        setWFlags(WStyle_ContextHelp);            /* 16384 */
    else
        clearWFlags(WType_TopLevel | WStyle_ContextHelp); /* &= ~16385 */

    /* qApp — the vendor's imported-data slot [0x645710] = &qApp (the
     * libqte global, qapplication.h:57; the "147 readers" global): */
    connect(qApp, SIGNAL(aboutToQuit()), this, SLOT(close()));

    m_btnBase = 0;                                /* +216 */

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
     * with "..." until it fits. Budget = width() + 1 - 22*customButtons
     * - 44 (the 22 = 44/2 constant-folded from the *16-*4<<1 sequence). */
    QFont f = font();
    f.setPointSize(16);
    QFontMetrics fm(f);
    QString s = m_caption;
    int budget = width() + 1 - 22 * GetCustomButtons() - 44;
    int len = s.length();                 /* vendor: QStringData::len @+12 */
    while (budget < fm.width(s, -1) && len > 0) {
        len--;
        s = m_caption.left(len) + QString::fromLatin1("...", -1);
    }
    /* vendor: tail-call via zero data slot [0x64509c](this, s) — the
     * base QWidget::setCaption (a NK2Dialog::setCaption call would
     * recurse). Documented approximation: */
    QWidget::setCaption(s);
}

void NK2Dialog::repaintTitleBar()
{
    /* vendor @0x43a610 (360 B): SetCustomButtons(buttonChildNum()); then
     * hand-builds a QPaintEvent (type Paint, rect fields {-24, width, -1}
     * + QRegion(QRect(0,-24,width,-1), RegionType 0)) and postEvents it to
     * [topData()+40] — topData() is private and the QTLWExtra member is
     * unmapped. Documented approximation: post the titlebar-strip paint
     * event to this. */
    SetCustomButtons(m_customBar->buttonChildNum());
    QPaintEvent *ev = new QPaintEvent(QRect(0, -24, width(), -1));
    QApplication::postEvent(this, ev);
}

/* ------------------------------------------------------------------ */
/* titlebar child tracking (connect targets — vendor moc slots) */
/* ------------------------------------------------------------------ */

void NK2Dialog::titleBarChildInserted(QWidget *w)
{
    /* vendor @0x43bdbc (268 B) */
    if (!w)
        return;
    if (strcmp(w->className(), "NK2SkinButton") == 0) {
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
    if (strcmp(w->className(), "NK2SkinButton") == 0)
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
    if ((unsigned)(b - 4) < 16) {
        if (b - 4 < m_btnBase)
            return m_btnBase - (b - 4) - 1;
        return m_btnBase + GetCustomButtons() - (b - 4) - 1;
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
    if ((unsigned)(b - 4) < 16) {
        NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
        QImage img;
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
    return NMTitleButtonsInterface::GetButtonImage(b, state);
}

void NK2Dialog::ButtonClicked(WindowDecorationInterface::Button b)
{
    /* vendor @0x43a888 (196 B): in-range buttons synthesise a click on
     * the skin button — unless it is disabled (widget_state bit1). */
    if ((unsigned)(b - 4) < 16) {
        NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
        if (btn && !btn->testWState(WState_Disabled))
            btn->click(QPoint(0, -1));
    } else {
        NMTitleButtonsInterface::ButtonClicked(b);
    }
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
    if ((unsigned)(b - 4) < 16) {
        NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
        if (btn)
            return btn->text();
        return QString::null;
    }
    return NMTitleButtonsInterface::GetButtonTip(b);
}

/* ------------------------------------------------------------------ */
/* events */
/* ------------------------------------------------------------------ */

/* The vendor's tail chain: QDialog::keyPressEvent via the [0x6469ec]
 * slot — the symbol is absent from EVERY dynsym (the vendor's custom
 * resolver reaches full symtabs), and a qualified C++ base call would
 * re-dispatch virtually into NK2Dialog::keyPressEvent (recursion).
 * Round 5d technique: the exported _ZTV7QDialog vtable — slot 67 =
 * QDialog::keyPressEvent (libqte reloc table; the QWidget subobject
 * sits at +0 so `this` passes through). */
extern const void* nk2_qdVtable[] __asm__("_ZTV7QDialog");
typedef void (*Nk2QdkpFn)(QDialog*, QKeyEvent*);

void NK2Dialog::keyPressBase(QKeyEvent *e)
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
    ((Nk2QdkpFn)nk2_qdVtable[2 + 67])(this, e);
}

void NK2Dialog::keyPressEvent(QKeyEvent *e)
{
    keyPressBase(e);
}

void NK2Dialog::resizeEvent(QResizeEvent *e)
{
    /* vendor @0x43bc70 (84 B): resetCaption(); then tail via zero slot
     * [0x645e50](this, e) — base chain (documented approximation). */
    resetCaption();
    NMQDialog::resizeEvent(e);
}

void NK2Dialog::closeEvent(QCloseEvent *e)
{
    /* vendor @0x439f8c (112 B): mirror of initUI's connect, then tail via
     * zero slot [0x647794](this, e) — base chain (documented
     * approximation). */
    disconnect(qApp, SIGNAL(aboutToQuit()), this, SLOT(close()));
    NMQDialog::closeEvent(e);
}

void NK2Dialog::hide()
{
    /* vendor @0x43a578 (124 B): QDialog::hide(this) via [0x646e10]; then
     * if (m_state(+228) & 1) { m_state &= ~2; qApp->exit_loop() } (the
     * [gp-22448] tail-call, a0 = [[0x645710]] = qApp).
     * AUDIT 2026-12-18: [0x646e10] is a loader-bound global .got entry →
     * QDialog::hide() (not an "unresolvable zero slot"), and the second
     * call is QApplication::exit_loop() on qApp — it was missing here.
     * NMQDialog does not override hide(), so NMQDialog::hide() binds to
     * QDialog::hide() exactly like the vendor. */
    NMQDialog::hide();
    if (m_state & 1) {
        m_state &= ~2;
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
    if (b) {
        setResult(0);              /* vendor +156 = QDialog::rescode (inline setResult) */
        showMaximized();           /* vtable slot 44 (vptr+176) = QWidget::showMaximized; was misread as sysShow (fixed 2026-12-18) */
    } else {
        show();                    /* vtable slot 39 (QDialog::show) */
    }
    if ((getWFlags() & WType_Modal) && !(m_state & 1)) {
        m_state |= 1;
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
    return !(m_flags & 1);
}

MyToolBar *NK2Dialog::customBar() const
{
    /* vendor @0x439e88 (12 B, const — return type unencoded in the
     * mangled name; the member holds the MyToolBar created in initUI) */
    return m_customBar;
}

#include "nk2dialog.moc"