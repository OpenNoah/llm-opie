#include <stdlib.h>
#include <qlayout.h>
#include <qpixmap.h>
#include "NSSEXOutline.h"
#include "NSSPublic.h"
#include "NSSZhihongCtrl.h"
#include "NSSZhihongItem.h"

NSSZhihongItem::NSSZhihongItem( QWidget *parent, const char *name, WFlags )
    : QWidget( parent, name )  // vendor: without the flags
{
    initUI();
}

NSSZhihongItem::~NSSZhihongItem()
{
}

void NSSZhihongItem::initUI()
{
    m_pOutline = new NSSEXOutline( QPixmap( NSS_PIC( "zhihongtitlebarback.png" ) ), QPixmap( NSS_PIC( "front_icon.png" ) ),
                                   QPixmap( NSS_PIC( "outline_open.png" ) ), QPixmap( NSS_PIC( "outline_close.png" ) ), this );
    m_pCtrl = new NSSZhihongCtrl( this );
    m_pCtrl->setTextFormat( RichText );
    connect( m_pCtrl, SIGNAL( textSelected(const QString&, const QRect&, const QPoint&, MyNMQTextView::TextSelectionMethod) ),
             this, SLOT( DowithSelected( const QString& , const QRect&, const QPoint& ) ) );
    QVBoxLayout *layout = new QVBoxLayout( this );
    layout->addWidget( m_pOutline, 0, AlignTop );
    layout->addWidget( m_pCtrl, 0, AlignTop );
    m_pOutline->addChildWidget( m_pCtrl );
}

void NSSZhihongItem::resizeEvent( QResizeEvent *e )
{
    QWidget::resizeEvent( e );
    m_pOutline->setFixedWidth( width() );
    m_pCtrl->setFixedWidth( width() );
}

void NSSZhihongItem::DowithSelected( const QString &text, const QRect &rect, const QPoint &pos )
{
    QPoint point = pos;
    QPoint topLeft = rect.topLeft();
    if ( topLevelWidget() ) {
        point = m_pCtrl->mapTo( topLevelWidget(), point );
        topLeft = m_pCtrl->mapTo( topLevelWidget(), topLeft );
    }
    emit textSelected( text, QRect( topLeft.x(), topLeft.y(), rect.width(), rect.height() ), point );
}

// RE: not called.
void NSSZhihongItem::setTitle( const QString &title )
{
    m_pOutline->setTitle( title );
}

void NSSZhihongItem::setText( const QString &text )
{
    m_pCtrl->setText( text );
}

// RE: not called.
void NSSZhihongItem::setOpen( bool on )
{
    m_pOutline->setOpen( on );
}

// RE: not called.
void NSSZhihongItem::setStates( int states )
{
    m_pCtrl->setStates( states );
}
