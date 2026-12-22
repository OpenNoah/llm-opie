/*
 * libnmdesktop -- NSDTabViewItem, see nsdtabviewitem.h. Reconstructed from the vendor
 * plugin (notes 42).
 */
#include "nsdtabviewitem.h"

NSDTabViewItem::NSDTabViewItem( const QString &name, const QPixmap &pix, const QString &text )
    : name( name ), text( text ), pix( pix )
{
}

NSDTabViewItem::~NSDTabViewItem()
{
}
