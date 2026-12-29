#include <iostream>
#include <stdlib.h>
#include <qlayout.h>
#include <qpainter.h>
#include <qwidgetstack.h>
#include "NSSDateTabWidget.h"
#include "NSSPublic.h"

NSSDateButton::NSSDateButton( QWidget *parent, const char *name )
    : QLabel( parent, name )
{
    setLineWidth( 0 );
    setMidLineWidth( 0 );
    setIndent( 0 );
    setMargin( 0 );
    setFrameShape( Panel );
    setFrameShadow( Sunken );
    setAlignment( AlignLeft | AlignBottom );
    setFont( QFont( "noah", 12, 75 ) );
    m_bSelected = false;
    setSelected( true );
    m_text = "";
    m_normal = QPixmap( NSS_PIC( "date_tab.png" ) );
    m_selected = QPixmap( NSS_PIC( "date_tab_hit.png" ) );
}

NSSDateButton::~NSSDateButton()
{
}

void NSSDateButton::setText( QString text )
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

// A '*' stands behind the number of today, the text behind it is red.
void NSSDateButton::drawContents( QPainter *p )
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
        p->drawPixmap( 0, 8, m_normal );
    if ( "" != m_text ) {
        int w = s.width();
        int h = s.height();
        p->setFont( QFont( "Noah", 24, 50 ) );
        if ( m_text.find( "*" ) != -1 ) {
            QString day = m_text.left( m_text.find( "*" ) );
            QString week = m_text.right( m_text.length() - m_text.find( "*" ) - 1 );
            if ( m_bSelected )
                p->setPen( QPen( black, 1 ) );
            else
                p->setPen( QPen( white, 1 ) );
            p->drawText( 10, 7, w, h, AlignLeft, day );
            p->setPen( QPen( red, 1 ) );
            p->drawText( day.length() * 8 + 10, 7, w, h, AlignLeft, week );
        }
        else {
            if ( m_bSelected )
                p->setPen( QPen( black, 1 ) );
            else
                p->setPen( QPen( white, 1 ) );
            p->drawText( 10, 7, w, h, AlignTop, m_text );
        }
        if ( m_type == 0 )
            p->drawPixmap( 35, 47, QPixmap( NSS_PIC( "date_ok.png" ) ) );
        else if ( m_type == 1 )
            p->drawPixmap( 35, 47, QPixmap( NSS_PIC( "exam.png" ) ) );
        else if ( m_type == 2 )
            p->drawPixmap( 35, 45, QPixmap( NSS_PIC( "date_today.png" ) ) );
    }
}

void NSSDateButton::setSelected( bool on )
{
    if ( m_bSelected != on ) {
        m_bSelected = on;
        update();
    }
    if ( !on )
        return;
    QList<NSSDateButton> list = ( (NSSDateTabBar *)parent() )->buttons();
    for ( int i = 0; i < (int)list.count(); i++ ) {
        NSSDateButton *button = list.at( i );
        if ( this != button && button->m_bSelected )
            button->setSelected( false );
    }
}

void NSSDateButton::mousePressEvent( QMouseEvent * )
{
    if ( m_bSelected )
        return;
    QList<NSSDateButton> list = ( (NSSDateTabBar *)parent() )->buttons();
    for ( int i = 0; i < (int)list.count(); i++ ) {
        NSSDateButton *button = list.at( i );
        if ( button->m_bSelected )
            button->setSelected( false );
    }
    m_bSelected = true;
    update();
    emit clicked();
}

NSSDateTabBar::NSSDateTabBar( QWidget *parent, const char *name )
    : QFrame( parent, name )
{
    setLineWidth( 0 );
    setMidLineWidth( 0 );
    setMargin( 0 );
    setFrameShape( Panel );
    setFrameShadow( Sunken );
    m_pLayout = new QHBoxLayout( this );
}

NSSDateTabBar::~NSSDateTabBar()
{
}

NSSDateButton *NSSDateTabBar::insertTab( const QString &text, int index, int type )
{
    NSSDateButton *button = new NSSDateButton( this );
    button->setText( text );
    button->setType( type );
    button->show();
    m_buttons.insert( index, button );
    return button;
}

NSSDateButton *NSSDateTabBar::addTab( const QString &text, int type )
{
    NSSDateButton *button = new NSSDateButton( this );
    button->setText( text );
    button->setType( type );
    button->show();
    m_buttons.append( button );
    return button;
}

void NSSDateTabBar::removeTab( NSSDateButton *button )
{
    m_buttons.remove( button );
    if ( button )
        delete button;
}

void NSSDateTabBar::updateLayout()
{
    if ( m_pLayout )
        delete m_pLayout;
    m_pLayout = new QHBoxLayout( this );
    m_pLayout->addSpacing( 15 );
    for ( uint i = 0; i < m_buttons.count(); i++ ) {
        m_pLayout->addWidget( m_buttons.at( i ) );
        m_pLayout->addSpacing( 0 );
    }
    m_pLayout->addStretch();
    update();
}

NSSDateTabWidget::NSSDateTabWidget( QWidget *parent, const char *name )
    : QFrame( parent, name )
{
    setLineWidth( 0 );
    setMidLineWidth( 0 );
    setMargin( 0 );
    setFrameStyle( 0 );
    QWidget *top = new QWidget( this );
    QPixmap back( NSS_PIC( "date_tab_back.png" ) );
    top->setBackgroundPixmap( back );
    top->setFixedSize( back.size() );
    m_pTabBar = new NSSDateTabBar( top );
    m_pTabBar->setBackgroundColor( white );
    m_pTabBar->setBackgroundPixmap( back );
    m_pTabBar->setFixedSize( back.width(), back.height() - 5 );
    QVBoxLayout *topLayout = new QVBoxLayout( top );
    topLayout->addSpacing( 5 );
    topLayout->addWidget( m_pTabBar );
    QWidget *bottom = new QWidget( this );
    QPixmap scrollBack( NSS_PIC( "date_scroll_back.png" ) );
    bottom->setBackgroundPixmap( scrollBack );
    bottom->setFixedSize( scrollBack.size() );
    m_pStack = new QWidgetStack( bottom, "tab pages" );
    m_pStack->setBackgroundColor( white );
    m_pStack->setFixedSize( NSSPublic::getDesktopSize().width() - 60, NSSPublic::getDesktopSize().height() - back.height() - 70 );
    m_pStack->setFrameShape( NoFrame );
    m_pStack->setLineWidth( 0 );
    m_pStack->setMargin( 0 );
    m_pStack->setMidLineWidth( 0 );
    QVBoxLayout *bottomLayout = new QVBoxLayout( bottom );
    bottomLayout->addSpacing( 11 );
    bottomLayout->addWidget( m_pStack );
    bottomLayout->addSpacing( 51 );
    setSizePolicy( QSizePolicy( QSizePolicy::Expanding, QSizePolicy::Expanding ) );
    QVBoxLayout *layout = new QVBoxLayout( this );
    layout->addWidget( top );
    layout->addWidget( bottom );
}

NSSDateTabWidget::~NSSDateTabWidget()
{
}

void NSSDateTabWidget::setTabWidgetWidth( int w, int h )
{
    m_pTabBar->setFixedSize( NSSPublic::getDesktopSize().width() - w, h );
    m_pStack->setFixedSize( NSSPublic::getDesktopSize().width() - w, NSSPublic::getDesktopSize().height() - h - 30 );
}

void NSSDateTabWidget::updateLayout()
{
    m_pTabBar->updateLayout();
}

// RE: not called.
QWidget *NSSDateTabWidget::currentPage()
{
    return m_pStack->visibleWidget();
}

// RE: not called.
int NSSDateTabWidget::currentPageIndex()
{
    for ( uint i = 0; i < m_buttons.count(); i++ ) {
        if ( m_buttons.at( i )->isSelected() )
            return i;
    }
    return -1;
}

void NSSDateTabWidget::showTab()
{
    NSSDateButton *button = (NSSDateButton *)sender();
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

void NSSDateTabWidget::changeTab( QWidget *page, const QString &text, int type )
{
    int index = m_pages.find( page );
    if ( index >= 0 && index < (int)m_buttons.count() ) {
        NSSDateButton *button = m_buttons.at( index );
        button->setText( text );
        button->setType( type );
        button->show();
    }
    page->show();
    showPage( page );
    updateLayout();
}

// RE: not called.
void NSSDateTabWidget::setCurrentPage( int index )
{
    QWidget *page = m_pages.at( index );
    m_pStack->raiseWidget( page );
    m_buttons.at( index )->setSelected( true );
}

void NSSDateTabWidget::removePage( QWidget *page )
{
    int index = m_pages.find( page );
    if ( index < 0 )
        return;
    m_pStack->removeWidget( page );
    NSSDateButton *button = m_buttons.at( index );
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

void NSSDateTabWidget::showPage( QWidget *page )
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
void NSSDateTabWidget::insertTab( QWidget *page, const QString &text, int index, int type )
{
    m_pStack->addWidget( page, m_buttons.count() );
    NSSDateButton *button = m_pTabBar->insertTab( text, index, type );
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

void NSSDateTabWidget::addTab( QWidget *page, const QString &text, int type )
{
    m_pStack->addWidget( page, m_buttons.count() );
    NSSDateButton *button = m_pTabBar->addTab( text, type );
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
