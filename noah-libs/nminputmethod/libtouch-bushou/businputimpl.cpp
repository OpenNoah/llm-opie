/*
 * libtouch-bushou.so (NP1501): busInputImpl (businputimpl.h). Reconstructed
 * from the vendor binary; the definitions follow the vendor's .text order.
 */
#include "businputimpl.h"
#include "businput.h"
// Not used here: the include only gives this file the vendor's declaration
// count (gcc 4.1's choices in queryInterface depend on it).
#include <qcopchannel_qws.h>

busInputImpl::busInputImpl()
    : input( 0 ), icn( 0 ), ref( 0 )
{
}

void busInputImpl::onKeyPress( QObject *, const char * )
{
}

QPixmap *busInputImpl::icon()
{
    return icn;
}

unsigned short busInputImpl::id()
{
    return 0x2000;
}

busInputImpl::~busInputImpl()
{
    delete input;
    delete icn;
    input = 0;
    icn = 0;
    ref = 0;
}

#ifndef QT_NO_COMPONENT
QWidget *busInputImpl::inputMethod( QWidget *parent, Qt::WFlags f )
{
    if ( !input )
        input = new busInput( parent, "ASCII InputMethod", f );
    return input;
}

void busInputImpl::resetState()
{
    if ( input )
        input->resetState();
}

QString busInputImpl::name()
{
    return QString( "BuShou" );
}

QString busInputImpl::caption()
{
    return QString( "BuShou" );
}

QRESULT busInputImpl::queryInterface( const QUuid &uuid, QUnknownInterface **iface )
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
    Q_CREATE_INSTANCE( busInputImpl )
}
#endif
