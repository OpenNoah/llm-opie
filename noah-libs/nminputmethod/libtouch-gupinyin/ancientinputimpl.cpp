/*
 * libtouch-gupinyin.so (NP1501): ancientInputImpl (ancientinputimpl.h). Reconstructed
 * from the vendor binary; the definitions follow the vendor's .text order.
 */
#include "ancientinputimpl.h"
#include "ancientinput.h"
// Not used here: the include only gives this file the vendor's declaration
// count (gcc 4.1's choices in queryInterface depend on it).
#include <qcopchannel_qws.h>
#include <stdio.h>

ancientInputImpl::ancientInputImpl()
    : input( 0 ), icn( 0 ), ref( 0 )
{
}

void ancientInputImpl::onKeyPress( QObject *, const char * )
{
}

QPixmap *ancientInputImpl::icon()
{
    return icn;
}

unsigned short ancientInputImpl::id()
{
    return 0x100;
}

ancientInputImpl::~ancientInputImpl()
{
    printf( "-----%s() \n", __FUNCTION__ );
    delete input;
    delete icn;
    input = 0;
    icn = 0;
    ref = 0;
}

#ifndef QT_NO_COMPONENT
QWidget *ancientInputImpl::inputMethod( QWidget *parent, Qt::WFlags f )
{
    if ( !input )
        input = new ancientInput( parent, "ASCII InputMethod", f );
    return input;
}

void ancientInputImpl::resetState()
{
    if ( input )
        input->resetState();
}

QString ancientInputImpl::name()
{
    return QString( "GuHanYu" );
}

QString ancientInputImpl::caption()
{
    return QString( "GuHanYu" );
}

QRESULT ancientInputImpl::queryInterface( const QUuid &uuid, QUnknownInterface **iface )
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
    Q_CREATE_INSTANCE( ancientInputImpl )
}
#endif
