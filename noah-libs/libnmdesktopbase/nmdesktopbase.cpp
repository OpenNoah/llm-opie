/*
 * NMDesktopBase -- see nmdesktopbase.h. The virtual surface does nothing in the vendor
 * build (each body is a bare return); the plugin overrides them.
 */
#include "nmdesktopbase.h"

NMDesktopBase::NMDesktopBase( QWidget *parent, const char *name, uint flags )
    : QWidget( parent, name, flags )
{
}

NMDesktopBase::~NMDesktopBase()
{
}

void NMDesktopBase::newView( const QString &, const QPixmap &, const QString & )
{
}

void NMDesktopBase::applicationAdded( const QString &, const AppLnk & )
{
}

void NMDesktopBase::setStatusIcon( int, int )
{
}

void NMDesktopBase::setTask( const AppLnk &, int )
{
}

void NMDesktopBase::setAllTask( int )
{
}

void NMDesktopBase::resetDesktopBg()
{
}

#include "nmdesktopbase.moc"
