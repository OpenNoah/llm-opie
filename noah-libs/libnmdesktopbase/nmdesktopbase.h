/*
 * libnmdesktopbase.so.1 -- NMDesktopBase, the base class of the NoMobile desktop.
 *
 * Reconstructed from the vendor binary (np1501 lib/libnmdesktopbase.so.1, 26 functions).
 * The virtual surface is empty in the vendor build: the desktop plugin (libnmdesktop.so)
 * overrides these. clickStatusIcon is the one signal (moc meta-object, one signal, no
 * slots). The vendor's primary vtable has 110 entries (secondary QPaintDevice vptr at +440),
 * which is what a non-virtual signal gives.
 */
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

    virtual void newView( const QString &, const QPixmap &, const QString & );
    virtual void applicationAdded( const QString &, const AppLnk & );
    virtual void setStatusIcon( int type, int value );
    virtual void setTask( const AppLnk &, int );
    virtual void setAllTask( int );
    virtual void resetDesktopBg();

signals:
    void clickStatusIcon( int, int );
};

#endif // NM_DESKTOPBASE_H
