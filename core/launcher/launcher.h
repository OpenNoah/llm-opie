/**********************************************************************
 ** Launcher — np1000 tab-less core (RECONSTRUCTED from the vendor qpe
 ** binary; np1501 RE, 06-opie.md rounds 27y-27z).
 **
 ** The vendor Launcher is NOT the upstream 1.7 tabbed launcher. It is a
 ** QMainWindow that hosts an EXTERNAL desktop plugin (NMDesktopBase, from the
 ** dlopen'd libnmdesktopbase via createNMDesktop) as its central widget, plus
 ** a BatteryMeter + a RunningAppBar (task tracker) + the np1000 status-icon /
 ** wifi / usb / alarm-card / clock QCop machinery. The LauncherTabWidget /
 ** LauncherView / LauncherTabBar tab UI is GONE (the tree's tab/document
 ** ServerInterface methods collapse to 8-byte stubs; the real work moved into
 ** the desktop plugin + the np1000 handlers).
 **
 ** Object layout (vendor): QMainWindow primary base @0 (its QWidget : QObject,
 ** QPaintDevice MI gives the vptr@36), ServerInterface secondary base @160
 ** (vptr@0xa0), then the Launcher members @0xa4:
 **   0xa4 NMDesktopBase* m_desktop      0xa8 BatteryMeter*    0xac RunningAppBar*
 **   0xb0 bool m_docTabEnabled          0xb4 QDict<QString> m_taskDict (28 B)
 **   0xd0 QTimer* m_wifiTimer
 ** (2026-12-18: there is no m_wifiFlag. The vendor's reads of this+0xc4 are
 ** m_taskDict.count(), the inline QGDict numItems at dict+16.)
 ** (member offsets are the vendor's; the reconstructed members are declared in
 ** this order — exact offsets are a byte-exactness RE-FINE.)
 **
 ** Class hierarchy is UNCHANGED from the tree (QMainWindow + ServerInterface),
 ** so the 3-vptr MI layout (0/36/160) is reproduced automatically (add35).
 **********************************************************************/
#ifndef LAUNCHER_H
#define LAUNCHER_H

#include <qtopia/config.h>
#include <qtopia/storage.h>
#include <qtopia/applnk.h>
#include <qmainwindow.h>
#include <qstringlist.h>
#include <qdict.h>
#include <qgdict.h>
#include "serverinterface.h"
#include "nm/nmdesktopbase.h"

class BatteryMeter;
class RunningAppBar;
class QTimer;

// np1000 task dictionary: the vendor Launcher member @0xb4 is a **QDict<QString>**
// (Qt2 template, qdict.h — derived from QGDict). PROOF (np1501 RE, 06-opie
// round 27z-add45): the vendor Launcher ctor calls the QGDict BASE ctor C2
// (17, StringKey, 1, 0) = QDict(17)->QGDict(17, StringKey, caseSensitive=TRUE,
// copyKeys=FALSE) and then stores the QDict<QString> VTABLE at 0xb4; the
// vendor binary carries the weak QDict<QString>:: inline-method symbols
// (count/clear/~QDict x2/deleteItem) and ONLY C2/D2 QGDict refs (no C1/D1).
// The dict is used through QDict's public API: replace() -> look_string(k,v,2),
// remove() -> QGDict::remove_string(k), clear() -> QGDict::clear().

class Launcher : public QMainWindow, public ServerInterface
{
    Q_OBJECT
public:
    Launcher();
    ~Launcher();

    // --- implementing ServerInterface (vendor vtable order 108-128) ---
    void createGUI();
    void destroyGUI();
    // np1000 vendor additions (vtable 110/111): IME plugin load/unload.
    void createIMEGUI();
    void destroyIMEGUI();
    void typeAdded( const QString& type, const QString& name, const QPixmap& pixmap, const QPixmap& bgPixmap, const QPixmap& icon );
    void typeRemoved( const QString& type );
    void applicationAdded( const QString& type, const AppLnk& doc );
    void applicationRemoved( const QString& type, const AppLnk& doc );
    void allApplicationsRemoved();
    void applicationStateChanged( const QString& name, ApplicationState state );
    void documentAdded( const DocLnk& doc );
    void documentRemoved( const DocLnk& doc );
    void aboutToAddBegin();
    void aboutToAddEnd();
    void allDocumentsRemoved();
    void documentChanged( const DocLnk& oldDoc, const DocLnk& newDoc );
    void storageChanged( const QList<FileSystem> & );
    void applicationScanningProgress( int percent );
    void documentScanningProgress( int percent );
    bool requiresApplications() const { return TRUE; }
    bool requiresDocuments() const;
    void showLoadingDocs();
    void showDocTab();

public slots:
    // vestigial tab-UI slots (present in the vendor but UNWIRED — the tab UI
    // is gone; kept for vtable/method-set fidelity):
    void viewSelected(const QString&);
    void showTab(const QString&);
    void select( const AppLnk * );
    void properties( AppLnk * );
    void makeVisible();

signals:
    void executing( const AppLnk * );

    // np1000 vendor (add82 RE): the vendor's moc meta-object carries SEVENTEEN
    // SLOTS — staticMetaObject 0x608 vs the tree's 0x588: the 5 tab-UI
    // slots (PUBLIC — unchanged) + TWELVE PRIVATE ones in this order
    // (moc emits in declaration order): systemMessage, alarmClockMessage,
    // cardMessage, clockMessage, procBatteryValue, procTaskChanged,
    // flashCurrentIcon, procFirstStartUsb, procStatusIconClicked,
    // procWifiTimeout, resetWifiStatus, wifiWillStop. Decoded from the
    // vendor's lazy-init @0x4816c4: new_metadata(17)/new_metaaccess(17),
    // access = 2,2,2,2,2,0×12 (QMetaData::Access Public/Private); slot
    // names .rodata 0x48DE94..0x48DFD4 + "resetWifiStatus()" 0x48B34C +
    // "wifiWillStop()" 0x48E06C; class "Launcher" (0x48C670), super
    // "QMainWindow" (0x48E098); 1 signal executing(const AppLnk*)
    // (0x48E07C). The tree had 14 of them under PUBLIC slots + systemMessage
    // private + flashCurrentIcon/wifiWillStop as plain private methods —
    // the vendor made them ALL private slots (12) in the order above.
    // Access public→private is safe: every use is a SLOT() string (moc
    // metacall) or an internal call (grepped).
private slots:
    void systemMessage( const QCString &, const QByteArray &);     // QPE/System
    void alarmClockMessage( const QCString&, const QByteArray& );  // QPE/AlarmClockApplet
    void cardMessage( const QCString&, const QByteArray& );        // QPE/Card
    void clockMessage( const QCString&, const QByteArray& );       // QPE/UpdateClock
    void procBatteryValue( int );                 // BatteryMeter::setBatteryIcon
    void procTaskChanged( const AppLnk&, int );   // RunningAppBar::taskChanged
    void flashCurrentIcon();
    void procFirstStartUsb();
    void procStatusIconClicked( int, int );       // NMDesktopBase::clickStatusIcon
    void procWifiTimeout();
    void resetWifiStatus();
    void wifiWillStop();

protected:
    bool eventFilter( QObject *o, QEvent *ev );

private:
    NMDesktopBase *newDesktop( QWidget *parent );
    void initStatusIcon();
    void checkSdStatus( int );
    void checkAlarmClock();
    QString desktopLibFile();
    QString imeLibFile();

    NMDesktopBase   *m_desktop;        // vendor @0xa4 — dlopen'd desktop plugin
    BatteryMeter    *m_batteryMeter;   // @0xa8
    RunningAppBar   *m_runningAppBar;  // @0xac
    bool             m_docTabEnabled;  // @0xb0 (Config DocTab/Enable)
    QDict<QString>   m_taskDict;       // @0xb4 — running wifi-task registry
                                       // (QDict(17) -> QGDict(17, StringKey,
                                       //  TRUE, FALSE); ctor in the init list)
    QTimer          *m_wifiTimer;      // @0xd0 — 180 s wifi-stop timer
};

#endif // LAUNCHER_H
