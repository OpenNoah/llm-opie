/*
 * NMQIconViewItem -- see nmqiconviewitem.h. Bodies from the vendor disassembly
 * (0x20660..0x20cff).
 */
#include "nmqiconviewitem.h"

NMQIconViewItem::NMQIconViewItem( QIconView * parent )
    : QIconViewItem( parent )
{
}

NMQIconViewItem::NMQIconViewItem( QIconView * parent, QIconViewItem * after )
    : QIconViewItem( parent, after )
{
}

NMQIconViewItem::NMQIconViewItem( QIconView * parent, const QString & text )
    : QIconViewItem( parent, text )
{
}

NMQIconViewItem::NMQIconViewItem( QIconView * parent, QIconViewItem * after, const QString & text )
    : QIconViewItem( parent, after, text )
{
}

NMQIconViewItem::NMQIconViewItem( QIconView * parent, const QString & text, const QPixmap & icon )
    : QIconViewItem( parent, text, icon )
{
}

NMQIconViewItem::NMQIconViewItem( QIconView * parent, QIconViewItem * after, const QString & text,
                                  const QPixmap & icon )
    : QIconViewItem( parent, after, text, icon )
{
}

NMQIconViewItem::~NMQIconViewItem()
{
}

void NMQIconViewItem::setKey( const QString & k )
{
    // Vendor debug output, kept.
    puts( "NM setKey........" );
    QIconViewItem::setKey( k );
}

// The current item is drawn with the colour group's Highlight brush as the text
// background and HighlightedText as the text colour; the view's text background is
// restored afterwards.
void NMQIconViewItem::paintItem( QPainter * p, const QColorGroup & cg )
{
    QIconView * view = iconView();
    QBrush oldBrush = view->itemTextBackground();
    QColorGroup g( cg );
    if ( this == view->currentItem() ) {
        view->setItemTextBackground( cg.brush( QColorGroup::Highlight ) );
        g.setColor( QColorGroup::Text, cg.color( QColorGroup::HighlightedText ) );
    }
    QIconViewItem::paintItem( p, g );
    if ( this == view->currentItem() )
        view->setItemTextBackground( oldBrush );
}
