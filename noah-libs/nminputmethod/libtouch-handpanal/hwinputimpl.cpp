/*
 * libtouch-handpanal.so (NP1501): hwInputImpl (hwinputimpl.h). Reconstructed
 * from the vendor binary; the definitions follow the vendor's .text order.
 */
#include "hwinputimpl.h"
#include "hwinput.h"
// Not used here: the include only gives this file the vendor's declaration
// count (gcc 4.1's choices in queryInterface depend on it).
#include <qcopchannel_qws.h>

hwInputImpl::hwInputImpl()
    : input( 0 ), icn( 0 ), ref( 0 )
{
}

void hwInputImpl::onKeyPress( QObject *, const char * )
{
}

QPixmap *hwInputImpl::icon()
{
    return icn;
}

unsigned short hwInputImpl::id()
{
    return 0x10;
}

hwInputImpl::~hwInputImpl()
{
    delete input;
    delete icn;
    input = 0;
    icn = 0;
    ref = 0;
}

#ifndef QT_NO_COMPONENT
QWidget *hwInputImpl::inputMethod( QWidget *parent, Qt::WFlags f )
{
    if ( !input )
        input = new HWinput( parent, "HWinput", f );
    return input;
}

void hwInputImpl::resetState()
{
    if ( input )
        input->resetState();
}

QString hwInputImpl::name()
{
    return QString( "Handwrite" );
}

QString hwInputImpl::caption()
{
    return QString( "Handwrite" );
}

QRESULT hwInputImpl::queryInterface( const QUuid &uuid, QUnknownInterface **iface )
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
    Q_CREATE_INSTANCE( hwInputImpl )
}
#endif
