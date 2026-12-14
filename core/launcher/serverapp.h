/**********************************************************************
** Copyright (C) 2000-2003 Trolltech AS.  All rights reserved.
**
** This file is part of the Qtopia Environment.
**
** This file may be distributed and/or modified under the terms of the
** GNU General Public License version 2 as published by the Free Software
** Foundation and appearing in the file LICENSE.GPL included in the
** packaging of this file.
**
** This file is provided AS IS with NO WARRANTY OF ANY KIND, INCLUDING THE
** WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
**
** See http://www.trolltech.com/gpl/ for GPL licensing information.
**
** Contact info@trolltech.com if any conditions of this licensing are
** not clear to you.
**
**********************************************************************/

#ifndef SERVERAPP_H
#define SERVERAPP_H

#include <opie2/oapplication.h>

#include <qwidget.h>
#ifdef QWS
#include <qwindowsystem_qws.h>
#endif

#include "shutdownimpl.h"

class PowerStatus;
class DesktopPowerAlerter;
// np1000 vendor (np1501 RE, 06-opie round 27z-add50/51): the vendor
// ServerApplication holds TWO dialog pointers before kf: @0x64 = an
// Opie::Ui::NMQUSBMsgBox (usbChange dialog #1 — qpe-side, reconstructed as
// nmqusbmsgbox.h) and @0x68 = a libnm NMMessageDialog (usbChange dialog #2
// — created NMMessageDialog(activeWindow, 1, "", 0x1003) + setIcon(1) +
// exec). Both are nulled in the ctor; the powerChange/apmTimeout gates skip
// the power flow while either has widget_state bit 2. NMMessageDialog's
// full declaration lives in nm/nmmessagedialog.h (serverapp.cpp includes
// it; a forward declaration suffices here for the pointer member).
class NMMessageDialog;
namespace Opie { namespace Ui { class NMQUSBMsgBox; } }

class OpieScreenSaver;
namespace Opie {
namespace Core {
    class ODeviceButton;
}
}

struct QCopKeyRegister {
    QCopKeyRegister();
    QCopKeyRegister( int k, const QCString&, const QCString& );
    int keyCode()const;
    QCString channel()const;
    QCString message()const;
    inline bool send();

private:
    int m_keyCode;
    QCString m_channel, m_message;
};

typedef QMap<int, QCopKeyRegister> KeyRegisterList;

class KeyFilter : public QObject {
    Q_OBJECT
public:
    KeyFilter(QObject* parent);
    void registerKey( const QCopKeyRegister& );
    void unregisterKey( const QCopKeyRegister& );
    bool checkButtonAction( bool, int, int, int );



protected:
    void timerEvent(QTimerEvent*);

signals:
    void launch();
    void power();
    void backlight();
    void symbol();
    void numLockStateToggle();
    void capsLockStateToggle();
    void activate(const Opie::Core::ODeviceButton*,bool);


private:
    bool keyRegistered( int key );
    int held_tid;
    const Opie::Core::ODeviceButton* heldButton,*firedHeldButton;
    KeyRegisterList m_keys;
};

class ServerApplication : public Opie::Core::OApplication
{
    Q_OBJECT
    // np1000 vendor (add67 RE): Server::desktopMessage reads m_usbMsgBox/
    // m_usbDlg1 directly (the deviceButton(int,int,int) visibility gates —
    // the vendor's server.o inlines the member loads at qApp+0x68/+0x64),
    // so the members must be accessible from Server. public-vs-friend is
    // indistinguishable from the binary (access specifiers do not affect
    // codegen); friend keeps the class API surface unchanged.
    friend class Server;
public:
    ServerApplication( int& argc, char **argv, Type t );
    ~ServerApplication();

    static bool doRestart;
    static bool allowRestart;
    static bool screenLocked();
    static void login(bool at_poweron);
    // np1000 vendor (add45c): isStarting() removed (no vendor symbol; the
    // ms_is_starting static stays — exec() sets it).

    static void switchLCD ( bool on ); // only for togglePower in Desktop
    static void soundAlarm(); // only because QCop soundAlarm() is defined in QPE/TaskBar

    void restart();
    int exec();

signals:
    void menu();
    void home();
    void launch();
    void power();
    void backlight();
    void symbol();
    void numLockStateToggle();
    void capsLockStateToggle();
    void prepareForRestart();
    void activate(const Opie::Core::ODeviceButton*,bool);

public slots:
    virtual void systemMessage( const QCString& msg, const QByteArray& );
    virtual void launcherMessage( const QCString& msg, const QByteArray& );
    void rereadVolumes();

protected:
    bool eventFilter( QObject*,  QEvent* );
#ifdef Q_WS_QWS
    bool qwsEventFilter( QWSEvent * );
#endif
    void shutdown();
    // np1000 vendor (add45c): checkMemory()/recoverMemory() removed (no
    // vendor symbols — the QPE_HAVE_MEMALERTER memory-alert machinery).
    void keyClick(int keycode, bool press, bool repeat);
    void screenClick(bool press);

protected slots:
    // np1000 vendor (add82 RE): the vendor's ServerApplication meta-object
    // carries THIRTEEN slots (staticMetaObject 0x73c vs the tree's 0x78c):
    // systemMessage/launcherMessage/rereadVolumes (PUBLIC — unchanged) +
    // TEN protected in THIS order (moc emits in declaration order):
    // setListenModel, shutdown(ShutdownImpl::Type), apmTimeout, showSafeMode,
    // clearSafeMode, togglePower, toggleLight, usbChange, powerChange,
    // np1100_Shutdown. Decoded @0x483ef0: new_metadata(13)/
    // new_metaaccess(13), access 2,2,2,1×10; slot names .rodata 0x48DF08/
    // 0x48E2E0/0x48E314/0x48DE74/0x48E33C..0x48E3C4; class "Server-
    // Application" (0x48E24C), super "Opie::Core::OApplication" (0x48E3D8);
    // 10 signals menu/home/launch/power/... (unchanged — the tree's order
    // matches). The tree's reloadNp1000_light() was a SLOT — the vendor's
    // is a plain METHOD (demoted below; the vendor has it @0x467d20
    // 0x8c0 = the tree's, EXACT). The tree's order differed (shutdown
    // first, np1100_Shutdown 3rd) — reordered to the vendor's.
    void setListenModel(bool);
    void shutdown(ShutdownImpl::Type);
    void apmTimeout();
    void showSafeMode();
    void clearSafeMode();
    void togglePower();
    void toggleLight();
    // np1000 vendor (np1501 RE, 06-opie round 27z-add53): the USB
    // cable/mode handler — vendor T @0x46a494 (CABLE-ADD/REMOVE +
    // POWER-ADD/REMOVE; called from systemMessage). powerChange (@0x469270)
    // follows in a later increment.
    void usbChange( const QString &msg );
    // np1000 vendor (add54): the power handler — vendor T @0x469270
    // ("poweroff"/"suspend"/"resume"; the suspend flow is the np1000
    // suspend/resume orchestrator with the blackwidget + rtc + ChargeWidget
    // exec loop).
    void powerChange( const QString &msg );
    void np1100_Shutdown();

private:
    static ServerApplication *me ();
    void reloadPowerWarnSettings();
    // np1000 vendor (add82 RE): NOT a slot in the vendor (the 13-slot
    // meta-object lacks it) — a plain private method.
    void reloadNp1000_light();
    // np1000 vendor layout (np1501 RE, 06-opie round 27z-add50): the vendor
    // ServerApplication member map is: 0x64/0x68 = the two NMQUSBMsgBox
    // dialogs (ctor nulls BOTH — raw-disasm verified; usbChange creates/
    // deletes them), 0x6c = the usbChange flag (RE-FINE add53: NOT dead —
    // a BYTE member, sb/lbu accesses: 1 = the NMMessageDialog exec()==0
    // (U-disk-mode confirmed) path, 0 = the exec()!=0 path or after the
    // CABLE-REMOVE close; the CABLE-REMOVE umount/rmmod scripts run only
    // while it is 0 — the vendor ctor does NOT initialize it), then
    // kf@0x70, m_ps@0x74, m_ps_last@0x78, m_screensaver@0x7c, m_apm_timer@
    // 0x80, m_suspendTime@0x84 (QDateTime = 12B: QDate vptr+jd + QTime),
    // m_powerVeryLow@0x90, m_powerCritical@0x94, m_currentPowerLevel@0x98,
    // the bitfield int@0x9c (bits 0-2 = the tree's three sound flags + the
    // vendor's bit 3, set in the ctor and in powerChange). The tree's
    // `pa` (DesktopPowerAlerter*) member is REMOVED — the vendor has no pa
    // between kf and m_ps and never constructs the alerter (the class stays
    // compiled for the moc symbols; DesktopPowerAlerter is dead code).
    Opie::Ui::NMQUSBMsgBox *m_usbDlg1;   // @0x64 — usbChange dialog #1 (NMQUSBMsgBox)
    NMMessageDialog *m_usbMsgBox;        // @0x68 — usbChange dialog #2 (libnm NMMessageDialog)
    char m_np1000Slot6c;                 // @0x6c — usbChange flag (BYTE: sb/lbu;
                                         //         1 = U-disk mode confirmed — see above)
    KeyFilter *kf;


private:
    PowerStatus *m_ps,  *m_ps_last;
    OpieScreenSaver *m_screensaver;
    QTimer *m_apm_timer;
    QDateTime m_suspendTime;
    int m_powerVeryLow;
    int m_powerCritical;
    int m_currentPowerLevel;

    bool m_keyclick_sound  : 1;
    bool m_screentap_sound : 1;
    bool m_alarm_sound     : 1;
    // np1000 vendor (add50): bit 3 — set in the ctor (0x9c |= 8) and in
    // powerChange; powerChange's resume flow execs NMTurnonDisplay::
    // instance(FALSE) while it is set. (Name unknown — the vendor is
    // stripped; bit 3 of the bitfield int is what matters.)
    bool m_np1000Flag3     : 1;
    static bool ms_is_starting;


    friend class KeyFilter;
    // np1000 vendor (add58): OpieScreenSaver::save()'s usb-dialog gates
    // read m_usbMsgBox/m_usbDlg1 through qApp (this==qApp) — the vendor's
    // screensaver TU had this access (its codegen reads the members raw).
    friend class OpieScreenSaver;
};


#endif // SERVERAPP_H

