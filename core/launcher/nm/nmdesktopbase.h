/**********************************************************************
 ** NMDesktopBase — np1000 desktop-plugin interface. RECONSTRUCTED from
 ** the vendor libnmdesktopbase.so.1.0.0 export table + vtable relocations
 ** (np1501 bin/qpe RE, 06-opie.md rounds 27z-add39/41). The vendor
 ** libnmdesktopbase.so is a binary-only dependency, dlopen'd by
 ** Launcher::newDesktop via the createNMDesktop entry; this header declares
 ** the surface qpe calls so the reconstructed Launcher sources compile+link.
 **
 ** RECONSTRUCTION NOTES (verify against libnmdesktopbase during the build):
 ** - VTABLE (from .data.rel.ro relocs; primary vptr = NMDesktopBase::D1):
 **   QWidget/QObject virtuals occupy indices 2-99; NMDesktopBase's OWN
 **   virtuals follow in declaration order:
 **       newView(100), applicationAdded(101), setStatusIcon(102),
 **       setTask(103), setAllTask(104), resetDesktopBg(105)
 **   (clickStatusIcon is a moc SIGNAL, not a vtable slot; see the class below)
 **   qpe calls setStatusIcon (vtable[0x198] = idx 102; procBatteryValue →
 **   type 7 battery, resetWifiStatus → type 6 wifi) + applicationAdded
 **   (idx 101, the applicationAdded forward). A QWidget-only declaration
 **   reproduces the PRIMARY vtable (setStatusIcon lands at 102), so qpe's
 **   primary-vtable calls are correct.
 ** - MI @36 RESOLVED: Qt 2.3.10 `class QWidget : public QObject, public
 **   QPaintDevice` (qwidget.h:61) — QWidget is MI, so EVERY QWidget-derived
 **   class has QObject@0 (vptr@0) + QPaintDevice@36 (vptr@36, offset-to-top
 **   -36). The vendor ctor's SECONDARY vptr at this[36] IS QPaintDevice (the
 **   secondary vtable's cmd/fontMet/fontInf/scanLine/bytesPerLine/
 **   graphicsContext/metric thunks are QPaintDevice's virtual set). This header
 **   declares NMDesktopBase : QWidget, which reproduces the QPaintDevice
 **   secondary @36 automatically — the MI is NOT a vendor wall.
 ** - clickStatusIcon: qpe reaches it via a QCop/moc connect (createGUI:
 **   connect(desktop, SIGNAL(clickStatusIcon(int,int)), ...)), NOT a vtable
 **   call — so its vtable index is functionally irrelevant (the connect matches
 **   libnmdesktopbase's runtime meta-object). The first four own-virtuals
 **   (newView/applicationAdded/setStatusIcon/setTask @100-103) are what qpe
 **   calls by vtable offset; those are confirmed correct (setStatusIcon@102).
 ** - AppLnk: libnmdesktopbase mangles it as global `AppLnk` (RK6AppLnk) —
 **   CONFIRMED: the tree's AppLnk is the GLOBAL class in <qtopia/applnk.h>
 **   (not Opie::Core::), so the signatures match directly.
 ** - Members: unknown (the class is opaque to qpe; qpe only calls virtuals).
 **********************************************************************/
#ifndef NM_DESKTOPBASE_H
#define NM_DESKTOPBASE_H

#include <qwidget.h>
#include <qstring.h>
#include <qpixmap.h>
#include <qtopia/applnk.h>

class NMDesktopBase : public QWidget
{
    Q_OBJECT
public:
    NMDesktopBase( QWidget *parent = 0, const char *name = 0, uint flags = 0 );
    virtual ~NMDesktopBase();

    // --- NMDesktopBase virtual surface (vtable order; see notes) ---
    // Desktop view / task / status-icon interface. qpe reaches these via the
    // desktop-plugin object (Launcher this[0xa4]); setStatusIcon/applicationAdded
    // are the ones qpe calls directly.
    virtual void newView( const QString &, const QPixmap &, const QString & );
    virtual void applicationAdded( const QString &, const AppLnk & );
    virtual void setStatusIcon( int type, int value );   // vtable idx 102
    virtual void setTask( const AppLnk &, int );
    virtual void setAllTask( int );
    virtual void resetDesktopBg();

signals:
    // Signal (moc meta-object entry), not a virtual: the launcher connects to
    // SIGNAL(clickStatusIcon(int,int)), which only exists when moc sees it here. The
    // vendor's primary vtable has 110 entries and ends at resetDesktopBg (noah-libs/
    // libnmdesktopbase reproduces its layout), so this does not move any vtable slot.
    void clickStatusIcon( int type, int value );
};

// Desktop-plugin entry point (dlsym'd by Launcher::newDesktop from the
// dlopen'd libnmdesktopbase; constructs + returns the desktop object).
NMDesktopBase *createNMDesktop( QWidget *parent = 0 );

#endif // NM_DESKTOPBASE_H
