/*
 * libtouch-bihua.so (NP1501): bihInputImpl (bihinputimpl.h). Reconstructed
 * from the vendor binary; the definitions follow the vendor's .text order.
 */
#include "bihinputimpl.h"
#include "bihinput.h"
// Not used here: the include only gives this file the vendor's declaration
// count (gcc 4.1's choices in queryInterface depend on it).
#include <qcopchannel_qws.h>

bihInputImpl::bihInputImpl()
    : input( 0 ), icn( 0 ), ref( 0 )
{
}

void bihInputImpl::onKeyPress( QObject *, const char * )
{
}

QPixmap *bihInputImpl::icon()
{
    return icn;
}

unsigned short bihInputImpl::id()
{
    return 0x1000;
}

bihInputImpl::~bihInputImpl()
{
    delete input;
    delete icn;
    input = 0;
    icn = 0;
    ref = 0;
}

#ifndef QT_NO_COMPONENT
QWidget *bihInputImpl::inputMethod( QWidget *parent, Qt::WFlags f )
{
    if ( !input )
        input = new bihInput( parent, "ASCII InputMethod", f );
    return input;
}

void bihInputImpl::resetState()
{
    if ( input )
        input->resetState();
}

QString bihInputImpl::name()
{
    return QString( "BiHua" );
}

QString bihInputImpl::caption()
{
    return QString( "BiHua" );
}

QRESULT bihInputImpl::queryInterface( const QUuid &uuid, QUnknownInterface **iface )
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
    Q_CREATE_INSTANCE( bihInputImpl )
}
#endif
