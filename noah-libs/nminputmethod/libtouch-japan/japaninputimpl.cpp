/*
 * libtouch-japan.so (NP1501): japanInputImpl (japaninputimpl.h). Reconstructed
 * from the vendor binary; the definitions follow the vendor's .text order.
 */
#include "japaninputimpl.h"
#include "japaninput.h"
// Not used here: the include only gives this file the vendor's declaration
// count (gcc 4.1's choices in queryInterface depend on it).
#include <qcopchannel_qws.h>

japanInputImpl::japanInputImpl()
    : input( 0 ), icn( 0 ), ref( 0 )
{
}

void japanInputImpl::onKeyPress( QObject *, const char * )
{
}

QPixmap *japanInputImpl::icon()
{
    return icn;
}

unsigned short japanInputImpl::id()
{
    return 0x20;
}

japanInputImpl::~japanInputImpl()
{
    delete input;
    delete icn;
    input = 0;
    icn = 0;
    ref = 0;
}

#ifndef QT_NO_COMPONENT
QWidget *japanInputImpl::inputMethod( QWidget *parent, Qt::WFlags f )
{
    if ( !input )
        input = new japanInput( parent, "ASCII InputMethod", f );
    return input;
}

void japanInputImpl::resetState()
{
    if ( input )
        input->resetState();
}

QString japanInputImpl::name()
{
    return QString( "Japan" );
}

QString japanInputImpl::caption()
{
    return QString( "Japan" );
}

QRESULT japanInputImpl::queryInterface( const QUuid &uuid, QUnknownInterface **iface )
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
    Q_CREATE_INSTANCE( japanInputImpl )
}
#endif
