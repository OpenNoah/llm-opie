/*
 * libtouch-russia.so (NP1501): russInputImpl (russinputimpl.h). Reconstructed
 * from the vendor binary; the definitions follow the vendor's .text order.
 */
#include "russinputimpl.h"
#include "russinput.h"
// Not used here: the include only gives this file the vendor's declaration
// count (gcc 4.1's choices in queryInterface depend on it).
#include <qcopchannel_qws.h>

russInputImpl::russInputImpl()
    : input( 0 ), icn( 0 ), ref( 0 )
{
}

void russInputImpl::onKeyPress( QObject *, const char * )
{
}

QPixmap *russInputImpl::icon()
{
    return icn;
}

unsigned short russInputImpl::id()
{
    return 0x80;
}

QString russInputImpl::caption()
{
    return QString( "Russia" );
}

QString russInputImpl::name()
{
    return QString( "Russia" );
}

void russInputImpl::resetState()
{
    if ( input )
        input->resetState();
}

QWidget *russInputImpl::inputMethod( QWidget *parent, Qt::WFlags f )
{
    if ( !input )
        input = new russInput( parent, "rusia InputMethod", f );
    return input;
}

russInputImpl::~russInputImpl()
{
    delete input;
    delete icn;
    input = 0;
    icn = 0;
    ref = 0;
}

#ifndef QT_NO_COMPONENT
QRESULT russInputImpl::queryInterface( const QUuid &uuid, QUnknownInterface **iface )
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
    Q_CREATE_INSTANCE( russInputImpl )
}
#endif
