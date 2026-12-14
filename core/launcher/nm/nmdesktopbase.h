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
 **       setTask(103), setAllTask(104), resetDesktopBg(105), clickStatusIcon(118)
 **   qpe calls setStatusIcon (vtable[0x198] = idx 102; procBatteryValue →
 **   type 7 battery, resetWifiStatus → type 6 wifi) + applicationAdded
 **   (idx 101, the applicationAdded forward). A QWidget-only declaration
 **   reproduces the PRIMARY vtable (setStatusIcon lands at 102), so qpe's
 **   primary-vtable calls are correct.
 ** - MI (RE-FINE): the vendor ctor stores a SECONDARY vptr at this[36] (a
 **   2nd base subobject @36; the secondary vtable holds QPaintDevice-ish
 **   virtuals — cmd/fontMet/fontInf + scanLine/bytesPerLine/graphicsContext/
 **   metric thunks — + NMDesktopBase dtor thunks). The 2nd base's identity is
 **   UNRESOLVED (only QWidget's ctor is imported → it has an inline/empty
 **   ctor). This header declares NMDesktopBase : QWidget only. That shifts
 **   clickStatusIcon (106 here vs 118 vendor) but NOT setStatusIcon/
 **   applicationAdded (both < the MI thunks). Byte-exact MI needs the 2nd base.
 ** - clickStatusIcon sits at vendor idx 118 (AFTER the MI thunks 108-116);
 **   with QWidget-only it lands at 106. RE-FINE with the MI.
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
    virtual void clickStatusIcon( int type, int value ); // vendor vtable idx 118
};

// Desktop-plugin entry point (dlsym'd by Launcher::newDesktop from the
// dlopen'd libnmdesktopbase; constructs + returns the desktop object).
NMDesktopBase *createNMDesktop( QWidget *parent = 0 );

#endif // NM_DESKTOPBASE_H
