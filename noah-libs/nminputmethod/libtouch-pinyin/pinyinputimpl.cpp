/*
 * libtouch-pinyin.so (NP1501): pinyInputImpl (pinyinputimpl.h). Reconstructed
 * from the vendor binary; the definitions follow the vendor's .text order.
 */
#include "pinyinputimpl.h"
#include "pinyinput.h"
// Not used here: the include only gives this file the vendor's declaration
// count (gcc 4.1's choices in queryInterface depend on it).
#include <qcopchannel_qws.h>

pinyInputImpl::pinyInputImpl()
    : input( 0 ), icn( 0 ), ref( 0 )
{
}

void pinyInputImpl::onKeyPress( QObject *, const char * )
{
}

QPixmap *pinyInputImpl::icon()
{
    return icn;
}

unsigned short pinyInputImpl::id()
{
    return 8;
}

pinyInputImpl::~pinyInputImpl()
{
    delete input;
    delete icn;
    input = 0;
    icn = 0;
    ref = 0;
}

#ifndef QT_NO_COMPONENT
QWidget *pinyInputImpl::inputMethod( QWidget *parent, Qt::WFlags f )
{
    if ( !input )
        input = new pinyInput( parent, "pinyin", f );
    return input;
}

void pinyInputImpl::resetState()
{
    if ( input )
        input->resetState();
}

QString pinyInputImpl::name()
{
    return QString( "Pinyin" );
}

QString pinyInputImpl::caption()
{
    return QString( "Pinyin" );
}

QRESULT pinyInputImpl::queryInterface( const QUuid &uuid, QUnknownInterface **iface )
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
    Q_CREATE_INSTANCE( pinyInputImpl )
}
#endif
