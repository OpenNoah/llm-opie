/*
 * libengnum.so (NP1501): engInputImpl (enginputimpl.h). Reconstructed
 * from the vendor binary; the definitions follow the vendor's .text order.
 */
#include "enginputimpl.h"
#include "enginput.h"
// Not used here: the include only gives this file the vendor's declaration
// count (gcc 4.1's choices in queryInterface depend on it).
#include <qcopchannel_qws.h>

engInputImpl::engInputImpl()
    : input( 0 ), icn( 0 ), ref( 0 )
{
}

QPixmap *engInputImpl::icon()
{
    return icn;
}

unsigned short engInputImpl::id()
{
    return 1;
}

QString engInputImpl::caption()
{
    return QString( "English" );
}

QString engInputImpl::name()
{
    return QString( "English" );
}

void engInputImpl::resetState()
{
    if ( input )
        input->resetState();
}

// Vendor quirk kept: the slot name is ignored, and the signal is never emitted.
void engInputImpl::onKeyPress( QObject *receiver, const char * )
{
    if ( input )
        QObject::connect( input, SIGNAL( chooseNextIM() ), receiver, SLOT( chooseNextIM() ) );
}

QWidget *engInputImpl::inputMethod( QWidget *parent, Qt::WFlags f )
{
    if ( !input )
        input = new engInput( parent, "ASCII InputMethod", f );
    return input;
}

engInputImpl::~engInputImpl()
{
    delete input;
    delete icn;
    input = 0;
    icn = 0;
    ref = 0;
}

#ifndef QT_NO_COMPONENT
QRESULT engInputImpl::queryInterface( const QUuid &uuid, QUnknownInterface **iface )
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
    Q_CREATE_INSTANCE( engInputImpl )
}
#endif
