// nmlistbox.cpp: list box with numbers, icon view entry
#include "nmlistbox.h"

NMIconViewItem::NMIconViewItem( QIconView *parent )
    : QIconViewItem( parent )
{
}

NMIconViewItem::NMIconViewItem( QIconView *parent, QIconViewItem *after )
    : QIconViewItem( parent, after )
{
}

NMIconViewItem::NMIconViewItem( QIconView *parent, const QString &text )
    : QIconViewItem( parent, text )
{
}

NMIconViewItem::NMIconViewItem( QIconView *parent, QIconViewItem *after, const QString &text )
    : QIconViewItem( parent, after, text )
{
}

NMIconViewItem::NMIconViewItem( QIconView *parent, const QString &text, const QPixmap &icon )
    : QIconViewItem( parent, text, icon )
{
}

NMIconViewItem::NMIconViewItem( QIconView *parent, QIconViewItem *after, const QString &text, const QPixmap &icon )
    : QIconViewItem( parent, after, text, icon )
{
}

NMIconViewItem::~NMIconViewItem()
{
}

void NMIconViewItem::paintItem( QPainter *p, const QColorGroup &cg )
{
    QIconView *view = iconView();
    QBrush brush = view->itemTextBackground();
    QColorGroup g( cg );
    if ( this == view->currentItem() ) {
        view->setItemTextBackground( cg.brush( QColorGroup::Highlight ) );
        g.setColor( QColorGroup::Text, cg.color( QColorGroup::HighlightedText ) );
    }
    QIconViewItem::paintItem( p, g );
    if ( this == view->currentItem() )
        view->setItemTextBackground( brush );
}

NMListBox::NMListBox( QWidget *parent, const char *name, WFlags f )
    : QListBox( parent, name, f )
{
    m_ids = new QMap<QListBoxItem *, int>;
}

NMListBox::~NMListBox()
{
    if ( m_ids )
        delete m_ids;
}

QListBoxItem *NMListBox::GetSelectedItem()
{
    for ( uint i = 0; i < count(); i++ )
        if ( isSelected( i ) )
            return item( i );
    return 0;
}

void NMListBox::insertItem( int id, const QString &text, int index )
{
    QListBox::insertItem( text, index );
    QListBoxItem *it;
    if ( index == -1 )
        it = item( count() - 1 );
    else
        it = item( index );
    if ( !it )
        return;
    m_ids->insert( it, id );
}

int NMListBox::ID( const QListBoxItem *item )
{
    // RE: no test for an unknown entry: the end's data is returned then
    return m_ids->find( (QListBoxItem *)item ).data();
}

QListBoxItem *NMListBox::GetItemFromID( int id )
{
    QMap<QListBoxItem *, int>::Iterator it;
    for ( it = m_ids->begin(); it != m_ids->end(); ++it )
        if ( it.data() == id )
            return it.key();
    return 0;
}

void NMListBox::clear()
{
    QListBox::clear();
    m_ids->clear();
}

// RE: vendor bug: always FALSE, also for an event QListBox has used
bool NMListBox::event( QEvent *e )
{
    if ( e->type() == QEvent::KeyPress ) {
        QKeyEvent *k = (QKeyEvent *)e;
        if ( currentItem() == 0 && k->key() == Key_Up ) {
            emit releasedKeyUpAtTopItem( item( 0 ) );
            return FALSE;
        }
        if ( currentItem() == (int)count() - 1 && k->key() == Key_Down ) {
            emit releasedKeyDownAtBottomItem( item( count() - 1 ) );
            return FALSE;
        }
        if ( k->key() == Key_Enter ) {
            emit releasedKeyEnter( item( currentItem() ) );
            return FALSE;
        }
    }
    QListBox::event( e );
    return FALSE;
}
