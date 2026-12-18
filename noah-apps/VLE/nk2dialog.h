#ifndef NK2DIALOG_H
#define NK2DIALOG_H

/* NK2Dialog — the NK2 framework's dialog base (suite-wide: statically
 * linked into all four virtuallab binaries VLM/VLC/VLE/VLP + their
 * siblings). Decoded from the vendor bin/VLE in round 3a (2026-12-16);
 * full analysis in np1501/notes/16-vle.md §11.
 *
 * Chain: NK2Dialog : NMQDialog (opie-vendor/library) : QDialog +
 * NMTitleButtonsInterface (secondary base @+168 in this build). The
 * interface virtuals GetButtonImage/ButtonClicked/GetButtonWidth/
 * GetButtonIntervalWidth/GetButtonTip are overridden here; GetButtonImage
 * and GetButtonTip return QImage/QString (non-trivial → hidden-return-
 * pointer ABI: `this` arrives in a1 — that's why the vendor's Thn168
 * thunks for exactly those two adjust a1).
 *
 * Documented deviations from the vendor binary:
 *  - The vendor's _ZTV9NK2Dialog is 528 B: 109 primary slots = NMQDialog's
 *    104 + 5 REdundant primary slots duplicating the five interface
 *    overrides (a build artefact — the app-side header evidently exposed
 *    the interface virtuals differently than libqpe's). A standard
 *    conforming build emits 508 B (overrides live only in the interface's
 *    secondary vtable). Dispatch behaviour is identical; the extra vendor
 *    slots are inert.
 *  - hide()/closeEvent()/resizeEvent()/resetCaption() chain to base
 *    implementations through ZERO DATA SLOTS ([0x646e10]/[0x647794]/
 *    [0x645e50]/[0x64509c] — zero in the file, no relocations, no stores
 *    anywhere: the vendor's loader presumably fills them, or the paths are
 *    dead-broken). All are past the integrity gate (never executed on the
 *    device). We chain to the named bases instead (intent-level fidelity).
 *    [AUDIT 2026-12-18 — SUPERSEDED: these are NOT dead slots. Every .got
 *    entry at index >= DT_MIPS_LOCAL_GOTNO (101) is a GLOBAL entry for
 *    dynsym[13 + idx - 101], bound by ld.so at load time with no
 *    relocation; a 0 file value just means "UND, no lazy stub". Resolved:
 *    [0x646e10]=QDialog::hide, [0x647794]=QDialog::closeEvent,
 *    [0x645e50]=QDialog::resizeEvent, [0x64509c]=QWidget::setCaption —
 *    exactly the bases called here (NMQDialog overrides none of them),
 *    so behaviour matches; hide()'s missing qApp->exit_loop() is fixed.
 *    See np1501/audit/README.md (2026-12-18 VLE audit).]
 *  - Member offsets in the vendor object: +156 exec-result (base-region,
 *    unmapped → m_execResult), +212 flags, +216 btnBase, +220 customBar,
 *    +224 central layout, +228 state, +232 caption. Our layout follows
 *    declaration order (offsets not load-bearing).
 *  - The vendor's static-init layer builds two global QStrings (0x647a30 =
 *    getenv("OPIEDIR")+"/pics/np1000/nk2pub/", 0x647a34 = "  ") via
 *    helper@0x43b358 + thunks@0x43b6c0/0x43b6e0 from the NK2 dispatcher
 *    family. Reproduced in nk2dialog.cpp but NOT wired (NK2 static-init
 *    round pending) — no observable effect (dead gate). */

#include "nmqdialog.h"
#include "mytoolbar.h"

class NK2SkinButton;
class QBoxLayout;

class NK2Dialog : public NMQDialog
{
    Q_OBJECT
public:
    NK2Dialog(QWidget *parent = 0, const char *name = 0,
              uint flags = 0, bool modal = false, uint f = 0);
    ~NK2Dialog();

    /* NMTitleButtonsInterface overrides. (The vendor declared
     * GetButtonTip const — a non-override duplicate; we override the
     * interface's non-const virtual so interface dispatch reaches our
     * implementation, matching vendor behaviour.) */
    virtual QImage  GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void    ButtonClicked(WindowDecorationInterface::Button);
    virtual int     GetButtonWidth(WindowDecorationInterface::Button);
    virtual int     GetButtonIntervalWidth(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);

    virtual void setCaption(const QString &);
    virtual void hide();

    int  exec();              /* vendor: tail-calls NMQDialog::exec(false) */
    int  exec(bool);
    void initUI();
    void resetCaption();
    void setCentralWidget(QWidget *);
    bool taskbarIsVisible();
    MyToolBar *customBar() const;   /* vendor: const, 12 B (return type unencoded) */
    int  buttonNo(WindowDecorationInterface::Button) const;

public slots:                  /* connect/singleShot targets (vendor moc) */
    void repaintTitleBar();
    void titleBarChildInserted(QWidget *);
    void titleBarChildRemoved(QWidget *);

protected:
    virtual void keyPressEvent(QKeyEvent *);
    void keyPressBase(QKeyEvent *);
        /* non-virtual extract of the keyPressEvent body — derived
         * overrides (e.g. VLFileBrowser @0x4db61c) chain through it
         * without the virtual-dispatch recursion a qualified base
         * call would cause */
    virtual void resizeEvent(QResizeEvent *);
    virtual void closeEvent(QCloseEvent *);

    QWidget*    m_titleClicked;   /* vendor +32 — the clicked title-bar
                                     widget field (VLFileBrowser::
                                     procTitleButtonClicked @0x4d996c
                                     compares it against its up button;
                                     VLPkgBrowser @0x4cbad4 vs its 刷新
                                     button). ROUND 8ad FINDING: the
                                     setter DOES NOT EXIST in the
                                     binary — the binary-wide +32
                                     object-store scan (NK2/NK2Window/
                                     NK2Dialog/NK2SkinButton/
                                     NK2MessageBox/NK2InputDialog/
                                     NK2Config ranges) found ONLY stack
                                     spills (the one 0x44250c
                                     sw v0,32(a0) = NK2MessageBox's own
                                     +32 field); NK2Dialog::ButtonClicked
                                     @0x43a888 doesn't write it either.
                                     The field stays 0 → both
                                     procTitleButtonClicked dispatchers
                                     never fire → the title buttons are
                                     VESTIGIAL in the vendor (the up
                                     navigation rides keyPress —
                                     Escape/Return → procUp, round 6d).
                                     The reconstruction keeps the
                                     comparison + the (never-taken)
                                     dispatch — faithful. */

private:
    uint        m_flags;          /* +212: bit0 = !taskbar visible,
                                     bit2 = WType_Popup-ish, bit3 =
                                     WType_Desktop-ish, bit6 = quit-app
                                     on Esc-close */
    int         m_btnBase;        /* +216: 0 in initUI; buttonNo index base */
    MyToolBar  *m_customBar;      /* +220 */
    QBoxLayout *m_centralLayout;  /* +224: lazy QHBoxLayout in setCentralWidget */
    int         m_state;          /* +228: bit0 = inside exec loop */
    QString     m_caption;        /* +232 */
    int         m_execResult;     /* vendor +156 — base-region, unmapped */
};

#endif /* NK2DIALOG_H */