/*
 * libtouch-specific.so (NP1501): specInputImpl (specinputimpl.h). Reconstructed
 * from the vendor binary; the definitions follow the vendor's .text order.
 */
#include "specinputimpl.h"
#include "specinput.h"
// Not used here: the include only gives this file the vendor's declaration
// count (gcc 4.1's choices in queryInterface depend on it).
#include <qcopchannel_qws.h>

specInputImpl::specInputImpl()
    : input( 0 ), icn( 0 ), ref( 0 )
{
}

void specInputImpl::onKeyPress( QObject *, const char * )
{
}

QPixmap *specInputImpl::icon()
{
    return icn;
}

unsigned short specInputImpl::id()
{
    return 1;
}

QString specInputImpl::caption()
{
    return QString( "specific" );
}

QString specInputImpl::name()
{
    return QString( "specific" );
}

void specInputImpl::resetState()
{
    if ( input )
        input->resetState();
}

QWidget *specInputImpl::inputMethod( QWidget *parent, Qt::WFlags f )
{
    if ( !input )
        input = new specInput( parent, "rusia InputMethod", f );
    return input;
}

specInputImpl::~specInputImpl()
{
    delete input;
    delete icn;
    input = 0;
    icn = 0;
    ref = 0;
}

#ifndef QT_NO_COMPONENT
QRESULT specInputImpl::queryInterface( const QUuid &uuid, QUnknownInterface **iface )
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
    Q_CREATE_INSTANCE( specInputImpl )
}
#endif
