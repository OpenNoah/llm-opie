/**********************************************************************
** np1000 vendor reconstruction (np1501 RE, 06-opie round 27z-add52):
**
** The vendor's ChargeWidget — the np1000 charging/dock status widget
** (the "charge%1.png" battery-icon overlay + the 3-day reboot watchdog).
** Referenced from ServerApplication::usbChange/powerChange (their
** vtable[102]/vtable[101] calls = QDialog::reject()/accept()) and from
** the (dormant) Launcher — on np1500 those paths never run.
**
** Reconstructed from the vendor decompilation (instance @ 0x46e9e0,
** ctor @ 0x46e90c [+ identical C2 copy @ 0x46ea74], dtors @ 0x46e73c
** (D0) / 0x46e7e4 (D1) [+ a third copy @ 0x46e878], updateStatus @
** 0x46e4c8, resetQpeLaunchTime @ 0x46e450, paintEvent @ 0x46eb48,
** showBattery @ 0x46ed5c, event @ 0x46ef70):
**   - operator_new(0xd0) = 208 bytes: QDialog(168) + an int @0xa8
**     (written only by the dead setter @0x46f08c) + int m_state@0xac +
**     QTimer* m_timer@0xb0 + int m_udc@0xb4 (VENDOR LEAVES IT
**     UNINITIALIZED — reproduced) + QDateTime@0xb8 + QDateTime@0xc4.
**   - ctor: QDialog(parent, name, TRUE, flags|0x00801011) — 0x00801011
**     = WType_TopLevel|WStyle_Customize|WStyle_StaysOnTop|WRepaintNoErase
**     (corrected 2026-12-18; was misread as a 0x80000000 bit) — then setFixedSize(320,240),
**     setBackgroundColor(Qt::black), resetQpeLaunchTime().
**   - instance(): lazy singleton (vendor self @ BSS 0x4d3950).
**   - updateStatus(): throttled UDC probe (every 11th tick: fscanf
**     /proc/jz/udc "%s" + strstr "INSERT" -> m_udc) + the battery
**     state machine + the np1000 3-day reboot watchdog (docked &&
**     bs==0x40 && launched >= 3 days && idle >= 897s ->
**     puts(GBK 即将重启...) + system("reboot")).
**   - showBattery(): QCopEnvelope("QPE/System",
**     "setScreenSaverInterval(int)") << -1, updateStatus(), lazy 500ms
**     QTimer — the vendor's connect strings are literally
**     "2timeout()"/"1showBattery()" (reproduced verbatim) — the start
**     guard tests the raw timer id (see the .cpp), repaint.
**   - event(): WindowActivate -> stamp m_activateTime + showBattery();
**     WindowDeactivate -> stop the timer; ESC (KeyPress/KeyRelease) is
**     SWALLOWED (return FALSE without calling the base — verified in
**     the raw disasm: v0=zero then jr ra); else QWidget::event().
**   - paintEvent(): Resource::loadPixmap("np1000/charge/charge%1.png"
**     .arg(m_state,0,10)) centered via QPainter (drawPixmap x,y +
**     defaults 0,0,-1,-1).
**   - dtor: m_timer->stop() + delete m_timer (the vendor calls the
**     virtual D0 via vptr[1] — `delete` reproduces that).
**
** NOTE: the vendor binary's ChargeWidget cluster is DEAD CODE on np1500
** (the Launcher is never constructed; usbChange/powerChange are never
** dispatched) — and its link is partly BROKEN there: the ctor's
** setBackgroundColor/Qt::black GOT slots are zero in the shipped binary
** and the dtor's tail slot points at AppLauncher::metaObject. We
** reconstruct the natural source; our link resolves everything.
**********************************************************************/

#ifndef CHANGEWIDGET_H
#define CHANGEWIDGET_H

#include <qdialog.h>
#include <qdatetime.h>   // by-value members (vendor layout: 12 bytes each)

class QTimer;

class ChargeWidget : public QDialog
{
    Q_OBJECT
public:
    ChargeWidget( QWidget *parent = 0, const char *name = 0, uint flags = 0 );
    virtual ~ChargeWidget();

    // lazy singleton — vendor instance() @0x46e9e0 (self @BSS 0x4d3950)
    static ChargeWidget *instance();

    void resetQpeLaunchTime();
    // np1000 vendor @0x46f08c: dead setter (name lost), see the .cpp.
    void setChargeState( int state );

    // np1000 vendor (add80 RE): the vendor's moc meta-object carries TWO
    // SLOTS — staticMetaObject 0x17c vs the tree's 0xb0 for zero entries:
    // showBattery() + updateStatus() — BOTH Private access (the vendor's
    // new_metaaccess(2) writes 0/0; QMetaData::Access {Private=0}), 0
    // signals. Decoded from the vendor's lazy-init @0x4858e4: the slot
    // names "showBattery()"/"updateStatus()" (.rodata 0x48E420/0x48E430),
    // class "ChargeWidget" (0x48E410), super "QDialog" (0x48ABF4). moc
    // emits entries in DECLARATION order → showBattery() BEFORE
    // updateStatus() (the tree's public section had them reversed).
    // Access public→private is safe: every caller is internal (showBattery
    // calls updateStatus; the ctor's string-based connect "1showBattery()"
    // routes through the moc metacall regardless of access). The tree's
    // moc + gcc reproduce the vendor's moc codegen exactly (add79).
private slots:
    void showBattery();
    void updateStatus();

protected:
    virtual void paintEvent( QPaintEvent * );
    virtual bool event( QEvent * );

private:
    static ChargeWidget *self;    // vendor B @0x4d3950

    // np1000 vendor (add53): ServerApplication::usbChange/powerChange call
    // QDialog::reject() (PROTECTED) on the instance via the vtable
    // (vtable[102]) — friendship grants the access without adding any
    // symbol (the vendor's source had equivalent access; the codegen is
    // the plain virtual call either way).
    friend class ServerApplication;

    // vendor layout (sizeof == 0xd0 == 208, verified via operator_new):
    int         m_np1000Reserved; // @0xa8 — written only by the dead setChargeState()
    int         m_state;          // @0xac — charge state 0-4 (icon selector;
                                  //         ctor sets 1; cycles 0-4 while docked)
    QTimer     *m_timer;          // @0xb0 — 500ms refresh timer (lazy in showBattery)
    int         m_udc;            // @0xb4 — UDC "INSERT" flag; VENDOR NEVER
                                  //         INITIALIZES IT (reproduced!)
    QDateTime   m_launchTime;     // @0xb8 — launch/boot stamp (3-day watchdog)
    QDateTime   m_activateTime;   // @0xc4 — last WindowActivate (idle watchdog)
};

#endif // CHANGEWIDGET_H
