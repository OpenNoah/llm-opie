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
 **   0xb0 bool m_docTabEnabled          0xb4 QGDict m_taskDict
 **   0xc4 int m_wifiFlag                0xd0 QTimer* m_wifiTimer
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

// np1000 task dictionary. QGDict's ctor/clear()/remove_string()/dtor are
// PROTECTED (qgdict.h); the vendor Launcher calls them directly (its Qt headers
// exposed them). A thin public subclass gives the reconstructed Launcher access
// without modifying the Qt headers. Layout == QGDict (no added members).
class LauncherTaskDict : public QGDict
{
public:
    LauncherTaskDict() : QGDict( 17, QGDict::StringKey, false, true ) {}
    void  reset()                  { clear(); }
    bool  untrack( const QString &key ) { return remove_string( key, 0 ); }
};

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
    void aboutToAddBegin() {}
    void aboutToAddEnd() {}
    void allDocumentsRemoved();
    void documentChanged( const DocLnk& oldDoc, const DocLnk& newDoc );
    void storageChanged( const QList<FileSystem> & );
    void applicationScanningProgress( int percent );
    void documentScanningProgress( int percent );
    bool requiresApplications() const { return TRUE; }
    bool requiresDocuments() const;

public slots:
    // vestigial tab-UI slots (present in the vendor but UNWIRED — the tab UI
    // is gone; kept for vtable/method-set fidelity):
    void viewSelected(const QString&);
    void showTab(const QString&);
    void select( const AppLnk * );
    void properties( AppLnk * );
    void makeVisible();

    // np1000 status / power / task handlers (connected in createGUI):
    void procBatteryValue( int );                 // BatteryMeter::setBatteryIcon
    void procStatusIconClicked( int, int );       // NMDesktopBase::clickStatusIcon
    void procTaskChanged( const AppLnk&, int );   // RunningAppBar::taskChanged
    void procWifiTimeout();
    void procFirstStartUsb();
    void resetWifiStatus();
    void clockMessage( const QCString&, const QByteArray& );       // QPE/UpdateClock
    void alarmClockMessage( const QCString&, const QByteArray& );  // QPE/AlarmClockApplet
    void cardMessage( const QCString&, const QByteArray& );        // QPE/Card

signals:
    void executing( const AppLnk * );

private slots:
    void systemMessage( const QCString &, const QByteArray &);     // QPE/System

protected:
    bool eventFilter( QObject *o, QEvent *ev );

private:
    NMDesktopBase *newDesktop( QWidget *parent );
    void initStatusIcon();
    void checkSdStatus( int );
    void checkAlarmClock();
    void wifiWillStop();
    QString desktopLibFile();
    QString imeLibFile();
    void flashCurrentIcon();

    NMDesktopBase   *m_desktop;        // vendor @0xa4 — dlopen'd desktop plugin
    BatteryMeter    *m_batteryMeter;   // @0xa8
    RunningAppBar   *m_runningAppBar;  // @0xac
    bool             m_docTabEnabled;  // @0xb0 (Config DocTab/Enable)
    LauncherTaskDict m_taskDict;       // @0xb4 — running wifi-task registry
    int              m_wifiFlag;       // @0xc4
    QTimer          *m_wifiTimer;      // @0xd0 — 180 s wifi-stop timer
};

#endif // LAUNCHER_H