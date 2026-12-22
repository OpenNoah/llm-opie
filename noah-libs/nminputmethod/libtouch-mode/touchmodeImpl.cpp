/*
 * libtouch-mode.so (NP1501): touchModeImpl (touchmodeImpl.h). Reconstructed from the
 * vendor binary.
 */
#include "touchmodeImpl.h"
#include "touchmode.h"

#include <qpe/qpeapplication.h>

#include <stdio.h>

touchModeImpl::touchModeImpl()
    : QObject( 0, 0 ), frame( 0 ), icn( 0 )
{
}

touchModeImpl::~touchModeImpl()
{
    delete frame;
    delete icn;
}

QWidget *touchModeImpl::inputMethod( QWidget *parent, Qt::WFlags f )
{
    printf( "++++++++ show touch-mode widget\n " );
    if ( !frame )
        frame = new touchModeFrame( parent, "touchModeframe", f );
    return frame;
}

void touchModeImpl::resetState()
{
}

QPixmap *touchModeImpl::icon()
{
    return icn;
}

QString touchModeImpl::name()
{
    return QString( "touchMode" );
}

QString touchModeImpl::caption()
{
    return qApp->translate( tr( "InputMethods" ).latin1(), tr( "touchMode" ).latin1() );
}

unsigned short touchModeImpl::id()
{
    return 1;
}

void touchModeImpl::onKeyPress( QObject *, const char * )
{
}

#ifndef QT_NO_COMPONENT
QRESULT touchModeImpl::queryInterface( const QUuid &uuid, QUnknownInterface **iface )
{
    *iface = 0;
    if ( uuid == IID_QUnknown )
        *iface = (InputMethodInterface *)this;
    else if ( uuid == IID_InputMethod )
        *iface = (InputMethodInterface *)this;
    else
        return QS_FALSE;
    if ( *iface )
        (*iface)->addRef();
    return QS_OK;
}

Q_EXPORT_INTERFACE()
{
    Q_CREATE_INSTANCE( touchModeImpl )
}
#endif
