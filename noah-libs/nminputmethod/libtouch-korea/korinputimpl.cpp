/*
 * libtouch-korea.so (NP1501): korInputImpl (korinputimpl.h). Reconstructed
 * from the vendor binary; the definitions follow the vendor's .text order.
 */
#include "korinputimpl.h"
#include "korinput.h"
// Not used here: the include only gives this file the vendor's declaration
// count (gcc 4.1's choices in queryInterface depend on it).
#include <qcopchannel_qws.h>

korInputImpl::korInputImpl()
    : input( 0 ), icn( 0 ), ref( 0 )
{
}

void korInputImpl::onKeyPress( QObject *, const char * )
{
}

QPixmap *korInputImpl::icon()
{
    return icn;
}

unsigned short korInputImpl::id()
{
    return 0x40;
}

korInputImpl::~korInputImpl()
{
    delete input;
    delete icn;
    input = 0;
    icn = 0;
    ref = 0;
}

#ifndef QT_NO_COMPONENT
QWidget *korInputImpl::inputMethod( QWidget *parent, Qt::WFlags f )
{
    if ( !input )
        input = new korInput( parent, "ASCII InputMethod", f );
    return input;
}

void korInputImpl::resetState()
{
    if ( input )
        input->resetState();
}

QString korInputImpl::name()
{
    return QString( "Korean" );
}

QString korInputImpl::caption()
{
    return QString( "Korean" );
}

QRESULT korInputImpl::queryInterface( const QUuid &uuid, QUnknownInterface **iface )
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
    Q_CREATE_INSTANCE( korInputImpl )
}
#endif
