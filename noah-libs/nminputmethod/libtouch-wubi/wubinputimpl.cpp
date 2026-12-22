/*
 * libtouch-wubi.so (NP1501): wubInputImpl (wubinputimpl.h). Reconstructed
 * from the vendor binary; the definitions follow the vendor's .text order.
 */
#include "wubinputimpl.h"
#include "wubinput.h"
// Not used here: the include only gives this file the vendor's declaration
// count (gcc 4.1's choices in queryInterface depend on it).
#include <qcopchannel_qws.h>

wubInputImpl::wubInputImpl()
    : input( 0 ), icn( 0 ), ref( 0 )
{
}

void wubInputImpl::onKeyPress( QObject *, const char * )
{
}

QPixmap *wubInputImpl::icon()
{
    return icn;
}

unsigned short wubInputImpl::id()
{
    return 0x800;
}

wubInputImpl::~wubInputImpl()
{
    delete input;
    delete icn;
    input = 0;
    icn = 0;
    ref = 0;
}

#ifndef QT_NO_COMPONENT
QWidget *wubInputImpl::inputMethod( QWidget *parent, Qt::WFlags f )
{
    if ( !input )
        input = new wubInput( parent, "wubin", f );
    return input;
}

void wubInputImpl::resetState()
{
    if ( input )
        input->resetState();
}

QString wubInputImpl::name()
{
    return QString( "wubi" );
}

QString wubInputImpl::caption()
{
    return QString( "wubi" );
}

QRESULT wubInputImpl::queryInterface( const QUuid &uuid, QUnknownInterface **iface )
{
    if ( uuid == IID_QUnknown || uuid == IID_InputMethod ) {
        *iface = this;
        (*iface)->addRef();
    } else {
        *iface = 0;
    }
    return *iface ? QS_OK : QS_FALSE;
}

Q_EXPORT_INTERFACE()
{
    Q_CREATE_INSTANCE( wubInputImpl )
}
#endif
