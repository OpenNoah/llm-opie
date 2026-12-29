/*
 * libtouch-symbol.so (NP1501): symbInputImpl (symbinputimpl.h). Reconstructed
 * from the vendor binary; the definitions follow the vendor's .text order.
 */
#include "symbinputimpl.h"
#include "symbinput.h"
// Not used here: the include only gives this file the vendor's declaration
// count (gcc 4.1's choices in queryInterface depend on it).
#include <qcopchannel_qws.h>

symbInputImpl::symbInputImpl()
    : input( 0 ), icn( 0 ), ref( 0 )
{
}

void symbInputImpl::onKeyPress( QObject *, const char * )
{
}

QPixmap *symbInputImpl::icon()
{
    return icn;
}

unsigned short symbInputImpl::id()
{
    return 4;
}

QString symbInputImpl::caption()
{
    return QString( "specific" );
}

QString symbInputImpl::name()
{
    return QString( "Symbol" );
}

void symbInputImpl::resetState()
{
    if ( input )
        input->resetState();
}

QWidget *symbInputImpl::inputMethod( QWidget *parent, Qt::WFlags f )
{
    if ( !input )
        input = new symbInput( parent, "ASCII InputMethod", f );
    return input;
}

symbInputImpl::~symbInputImpl()
{
    delete input;
    delete icn;
    input = 0;
    icn = 0;
    ref = 0;
}

#ifndef QT_NO_COMPONENT
QRESULT symbInputImpl::queryInterface( const QUuid &uuid, QUnknownInterface **iface )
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
    Q_CREATE_INSTANCE( symbInputImpl )
}
#endif
