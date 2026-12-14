/**********************************************************************
 ** NMQPowerOff — np1000 full-screen "powering off" dialog.
 ** RECONSTRUCTED from the vendor qpe binary (stripped; np1501 RE,
 ** 06-opie.md round 27y). The vendor source does not exist in-tree;
 ** this is rebuilt from the disassembly.
 **
 ** Vendor method set (dynsym): ctor / ~dtor x2 / hide / eventFilter /
 ** timeout (private slot) / metaObject / className / initMetaObject /
 ** staticMetaObject  →  a Q_OBJECT class.
 **
 ** Behaviour: shown full-screen with pics/np1000/systemsettings/
 ** poweroff.png; a 3000 ms QTimer then fires timeout(), which stops the
 ** timer and runs the np1000 power-off sequence (suspend net power mgmt,
 ** clear the RTC wake, opiealarm, sync, echo 1 > /proc/sys/pm/poweroff).
 **********************************************************************/
#ifndef NMQ_POWEROFF_H
#define NMQ_POWEROFF_H

#include <qdialog.h>
#include <qpixmap.h>

class QTimer;

class NMQPowerOff : public QDialog
{
    Q_OBJECT
public:
    // vendor mangled: _ZN11NMQPowerOffC1EP7QWidgetPKcbj
    NMQPowerOff( QWidget *parent = 0, const char *name = 0,
                 bool modal = FALSE, uint flags = 0 );
    virtual ~NMQPowerOff();

    // vendor override (vtable slot 42, @0x462a54): a PURE tail-call via GOT
    //   slot 0x4d2c44, whose file value is 0 with no JUMP_SLOT reloc — an
    //   unresolved vendor stub. RE-FINE: confirm the real target (most
    //   likely QWidget::hide()).
    void hide();

protected:
    // vendor @0x462a70: `jr ra; move v0,zero` — i.e. `return FALSE`
    //   (does NOT eat any event; unlike NMQShutDown::eventFilter).
    virtual bool eventFilter( QObject *o, QEvent *e );

private slots:
    void timeout();

private:
    QTimer *m_timer;    // vendor member @ offset 168; new QTimer(this),
                        //   start(3000, FALSE) in the ctor.

    // ----------------------------------------------------------------
    // RE-FINE (np1501 06-opie round 27y) — vendor object layout mystery:
    //   The vendor NMQPowerOff carries a SECOND vptr at offset 36 (ctor
    //   0x466cd0: `sw v1,36(s1)`, v1 = _ZTV11NMQPowerOff+432). The
    //   secondary vtable (@vtable+424, offset-to-top = -36) has 12 fn
    //   slots: { ~dtor-thunk, ~dtor-thunk, 8 nulls, timeout, null }.
    //   offset-to-top -36 == sizeof(QObject), i.e. the secondary base sits
    //   at the QObject boundary — which is IMPOSSIBLE for a QDialog
    //   primary base (sizeof(QDialog) > 36). The SAME pattern appears in
    //   NMQShutDown / ChargeWidget / BatteryStatus / NMQUSBMsgBox, but
    //   with DIFFERENT secondary-vtable sizes (10/12/14 fns), so they are
    //   NOT one shared base and NOT QWSScreenSaver (4 virtuals; only used
    //   as secondary by QObject-primary classes such as OpieScreenSaver
    //   : QObject, QWSScreenSaver — confirmed screensaver.h + vendor
    //   ctor storing the QWSScreenSaver vptr at offset 36).
    //   => a vendor-internal secondary base per widget class, unresolved.
    //   Declared here as plain `: QDialog`; the secondary vptr/layout is
    //   not reproduced (byte-exactness RE-FINE).
    // ----------------------------------------------------------------
};

#endif // NMQ_POWEROFF_H
