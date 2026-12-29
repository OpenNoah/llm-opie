#include <iostream>
#include <stdlib.h>
#include <qlayout.h>
#include "NSSMyTabWidget.h"
#include "NSSPublic.h"
#include "NSSTagsWidget.h"

NSSTagsWidget::NSSTagsWidget( QWidget *parent )
    : QWidget( parent )
{
    initUI();
}

NSSTagsWidget::~NSSTagsWidget()
{
}

QList<QScrollView> NSSTagsWidget::getScrollViewList()
{
    return m_views;
}

// RE: not called.
void NSSTagsWidget::setTabWidgetWidth( int w, int h )
{
    m_pTabs->setTabWidgetWidth( w, h );
}

void NSSTagsWidget::initUI()
{
    m_pTabs = new NSSMyTabWidget( this );
    connect( m_pTabs, SIGNAL( currentChanged(QWidget *) ), this, SLOT( loadCurrItem(QWidget *) ) );
    QVBoxLayout *layout = new QVBoxLayout( this );
    layout->addWidget( m_pTabs );
}

// RE: not called.
void NSSTagsWidget::removeAllPages()
{
    if ( m_views.count() ) {
        for ( int i = 0; i < (int)m_views.count(); i++ ) {
            if ( m_views.at( i ) )
                m_pTabs->removePage( m_views.at( i ) );
        }
    }
}

void NSSTagsWidget::loadCurrItem( QWidget *page )
{
    for ( int i = 0; i < (int)m_pages.count(); i++ ) {
        if ( page == m_pages.at( i ) )
            emit showView( i );
    }
}

void NSSTagsWidget::addScrollViewList( QString name )
{
    QWidget *page = new QWidget( this );
    QPixmap back( NSS_PIC( "list_basic_back.png" ) );
    page->setBackgroundPixmap( back );
    page->setFixedSize( back.size() );
    m_pages.append( page );
    QGridLayout *grid = new QGridLayout( page, 1, 1, 10, 0 );
    QScrollView *view = new QScrollView( page );
    view->setBackgroundColor( white );
    view->setLineWidth( 0 );
    view->setMargin( 0 );
    view->setHScrollBarMode( QScrollView::AlwaysOff );
    view->viewport()->setBackgroundColor( white );
    m_views.append( view );
    m_pTabs->addTab( page, tr( name.latin1() ) );
    m_pTabs->setCurrentPage( 0 );
    grid->addWidget( view, 0, 0 );
}
