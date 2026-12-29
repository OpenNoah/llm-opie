#include <iostream>
#include <stdlib.h>
#include <qlayout.h>
#include <qpainter.h>
#include <qwidgetstack.h>
#include "NSSMyTabWidget.h"
#include "NSSPublic.h"

NSSMyButton::NSSMyButton( QWidget *parent, const char *name )
    : QLabel( parent, name )
{
    setLineWidth( 0 );
    setMidLineWidth( 0 );
    setIndent( 0 );
    setMargin( 0 );
    setFrameStyle( 0 );
    setAlignment( AlignLeft | AlignBottom );
    if ( parent )
        setFont( parent->font() );
    m_bSelected = false;
    setSelected( true );
    m_text = "";
    m_normal = QPixmap( NSS_PIC( "list_tag_btn.png" ) );
    m_selected = QPixmap( NSS_PIC( "list_tag_btn_clk.png" ) );
}

NSSMyButton::~NSSMyButton()
{
}

void NSSMyButton::setText( QString text )
{
    m_text = text;
    int length = 0;
    for ( int i = 0; i < (int)text.length(); i++ ) {
        uint c = text[i].unicode();
        if ( c == 0 )
            break;
        if ( c < 0x80 )
            length++;
        else
            length += 2;
    }
    m_length = length;
    int w = length * 8 + 8;
    if ( w < m_selected.width() )
        w = m_selected.width();
    setFixedSize( w, m_selected.height() );
}

void NSSMyButton::drawContents( QPainter *p )
{
    if ( !p )
        return;
    QSize s = size();
    if ( parentWidget() ) {
        QPixmap back( s );
        back.fill( parentWidget(), x(), y() );
        p->drawPixmap( QPoint( 0, 0 ), back );
    }
    p->setRasterOp( OrROP );
    if ( m_bSelected )
        p->drawPixmap( 0, 0, m_selected );
    else
        p->drawPixmap( 0, 0, m_normal );
    if ( "" != m_text ) {
        int w = s.width() - 6;
        int h = s.height() - 4;
        int x = ( w - m_length * 7 ) / 2;
        if ( m_bSelected )
            p->setPen( QPen( QColor( 254, 34, 154 ), 4 ) );
        else
            p->setPen( QPen( white, 4 ) );
        p->drawText( x, 2, w, h, AlignVCenter, m_text );
    }
}

void NSSMyButton::setSelected( bool on )
{
    if ( m_bSelected != on ) {
        m_bSelected = on;
        update();
    }
    if ( !on )
        return;
    QList<NSSMyButton> list = ( (NSSMyTabBar *)parent() )->buttons();
    for ( int i = 0; i < (int)list.count(); i++ ) {
        NSSMyButton *button = list.at( i );
        if ( this != button && button->m_bSelected )
            button->setSelected( false );
    }
}

void NSSMyButton::mousePressEvent( QMouseEvent * )
{
    if ( m_bSelected )
        return;
    QList<NSSMyButton> list = ( (NSSMyTabBar *)parent() )->buttons();
    for ( int i = 0; i < (int)list.count(); i++ ) {
        NSSMyButton *button = list.at( i );
        if ( button->m_bSelected )
            button->setSelected( false );
    }
    m_bSelected = true;
    update();
    emit clicked();
}

NSSMyTabBar::NSSMyTabBar( QWidget *parent, const char *name )
    : QFrame( parent, name )
{
    setLineWidth( 0 );
    setMidLineWidth( 0 );
    setMargin( 0 );
    setFrameShape( Panel );
    setFrameShadow( Sunken );
    m_pLayout = new QHBoxLayout( this );
}

NSSMyTabBar::~NSSMyTabBar()
{
}

NSSMyButton *NSSMyTabBar::insertTab( const QString &text, int index )
{
    NSSMyButton *button = new NSSMyButton( this );
    button->setText( text );
    button->show();
    m_buttons.insert( index, button );
    return button;
}

NSSMyButton *NSSMyTabBar::addTab( const QString &text )
{
    NSSMyButton *button = new NSSMyButton( this );
    button->setText( text );
    button->show();
    m_buttons.append( button );
    return button;
}

void NSSMyTabBar::removeTab( NSSMyButton *button )
{
    m_buttons.remove( button );
    if ( button )
        delete button;
}

void NSSMyTabBar::updateLayout()
{
    if ( m_pLayout )
        delete m_pLayout;
    m_pLayout = new QHBoxLayout( this );
    m_pLayout->addSpacing( 5 );
    for ( uint i = 0; i < m_buttons.count(); i++ ) {
        m_pLayout->addWidget( m_buttons.at( i ) );
        m_pLayout->addSpacing( 2 );
    }
    m_pLayout->addStretch();
    update();
}

NSSMyTabWidget::NSSMyTabWidget( QWidget *parent, const char *name )
    : QFrame( parent, name )
{
    setLineWidth( 0 );
    setMidLineWidth( 0 );
    setMargin( 0 );
    setFrameStyle( 0 );
    QWidget *top = new QWidget( this );
    QPixmap back( NSS_PIC( "list_tag_back.png" ) );
    top->setBackgroundPixmap( back );
    top->setFixedSize( back.size() );
    m_pTabBar = new NSSMyTabBar( top );
    m_pTabBar->setBackgroundColor( white );
    m_pTabBar->setBackgroundPixmap( back );
    m_pTabBar->setFixedSize( back.width(), back.height() );
    QVBoxLayout *topLayout = new QVBoxLayout( top );
    topLayout->addSpacing( 2 );
    topLayout->addWidget( m_pTabBar );
    m_pStack = new QWidgetStack( this, "tab pages" );
    back = QPixmap( NSS_PIC( "list_basic_back.png" ) );
    m_pStack->setBackgroundPixmap( back );
    m_pStack->setFixedSize( back.size() );
    m_pStack->setFrameShape( NoFrame );
    m_pStack->setLineWidth( 0 );
    m_pStack->setMargin( 0 );
    m_pStack->setMidLineWidth( 0 );
    setSizePolicy( QSizePolicy( QSizePolicy::Expanding, QSizePolicy::Expanding ) );
    QVBoxLayout *layout = new QVBoxLayout( this );
    layout->addWidget( top );
    layout->addWidget( m_pStack );
}

NSSMyTabWidget::~NSSMyTabWidget()
{
}

// vendor: empty
void NSSMyTabWidget::setTabWidgetWidth( int, int )
{
}

void NSSMyTabWidget::updateLayout()
{
    m_pTabBar->updateLayout();
}

// RE: not called.
QWidget *NSSMyTabWidget::currentPage()
{
    return m_pStack->visibleWidget();
}

// RE: not called.
int NSSMyTabWidget::currentPageIndex()
{
    for ( uint i = 0; i < m_buttons.count(); i++ ) {
        if ( m_buttons.at( i )->isSelected() )
            return i;
    }
    return -1;
}

void NSSMyTabWidget::showTab()
{
    NSSMyButton *button = (NSSMyButton *)sender();
    int index = m_buttons.find( button );
    if ( index >= 0 ) {
        QWidget *page = m_pages.at( index );
        if ( page ) {
            m_pStack->raiseWidget( page );
            emit selected( button->tabText() );
            emit currentChanged( page );
        }
    }
}

// RE: not called.
void NSSMyTabWidget::setTabLabel( QWidget *page, const QString &text )
{
    int index = m_pages.find( page );
    if ( index >= 0 && index < (int)m_buttons.count() )
        m_buttons.at( index )->setText( text );
}

void NSSMyTabWidget::setCurrentPage( int index )
{
    QWidget *page = m_pages.at( index );
    m_pStack->raiseWidget( page );
    m_buttons.at( index )->setSelected( true );
}

void NSSMyTabWidget::removePage( QWidget *page )
{
    int index = m_pages.find( page );
    if ( index < 0 )
        return;
    m_pStack->removeWidget( page );
    NSSMyButton *button = m_buttons.at( index );
    m_buttons.remove( index );
    m_pages.remove( index );
    m_pTabBar->removeTab( button );
    updateLayout();
    if ( m_buttons.count() == 0 ) {
        m_pStack->setFrameStyle( 0 );
        return;
    }
    QWidget *first = m_pages.at( 0 );
    m_buttons.at( 0 )->setSelected( true );
    m_pStack->raiseWidget( first );
}

void NSSMyTabWidget::showPage( QWidget *page )
{
    int index = m_pages.find( page );
    if ( index >= 0 ) {
        m_pStack->raiseWidget( page );
        m_buttons.at( index )->setSelected( true );
        if ( m_pStack->frameStyle() != ( StyledPanel | Raised ) )
            m_pStack->setFrameStyle( StyledPanel | Raised );
    }
}

// RE: not called.
void NSSMyTabWidget::insertTab( QWidget *page, const QString &text, int index )
{
    m_pStack->addWidget( page, m_buttons.count() );
    NSSMyButton *button = m_pTabBar->insertTab( text, index );
    button->show();
    connect( button, SIGNAL( clicked() ), this, SLOT( showTab() ) );
    m_buttons.insert( index, button );
    m_pages.insert( index, page );
    if ( m_pStack->frameStyle() != ( StyledPanel | Raised ) )
        m_pStack->setFrameStyle( StyledPanel | Raised );
    page->show();
    showPage( page );
    updateLayout();
}

void NSSMyTabWidget::addTab( QWidget *page, const QString &text )
{
    m_pStack->addWidget( page, m_buttons.count() );
    NSSMyButton *button = m_pTabBar->addTab( text );
    button->show();
    connect( button, SIGNAL( clicked() ), this, SLOT( showTab() ) );
    m_buttons.append( button );
    m_pages.append( page );
    if ( m_pStack->frameStyle() != ( StyledPanel | Raised ) )
        m_pStack->setFrameStyle( StyledPanel | Raised );
    page->show();
    showPage( page );
    updateLayout();
}
