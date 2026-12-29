#include <iostream>
#include <qlayout.h>
#include "NSSDateTabWidget.h"
#include "NSSDateWidget.h"

NSSDateWidget::NSSDateWidget( QWidget *parent )
    : QWidget( parent )
{
    initUI();
}

NSSDateWidget::~NSSDateWidget()
{
    removeLearningList();
}

QList<QScrollView> NSSDateWidget::getScrollViewList()
{
    return m_views;
}

void NSSDateWidget::addScrollViewList( QString name, int type )
{
    QScrollView *view = new QScrollView( this );
    view->setLineWidth( 0 );
    view->setMargin( 0 );
    view->setHScrollBarMode( QScrollView::AlwaysOff );
    view->viewport()->setBackgroundColor( QColor( 255, 255, 255 ) );
    m_views.append( view );
    m_pTabs->addTab( view, tr( name.latin1() ), type );
}

// RE: not called.
void NSSDateWidget::setTabWidgetWidth( int w, int h )
{
    m_pTabs->setTabWidgetWidth( w, h );
}

void NSSDateWidget::initUI()
{
    setBackgroundColor( white );
    m_pTabs = new NSSDateTabWidget( this );
    connect( m_pTabs, SIGNAL( currentChanged(QWidget *) ), this, SLOT( loadCurrItem(QWidget *) ) );
    QVBoxLayout *layout = new QVBoxLayout( this );
    layout->addWidget( m_pTabs );
}

void NSSDateWidget::chageScrollViewList( int index, QString name, int type )
{
    if ( m_views.count() && m_views.at( index ) )
        m_pTabs->changeTab( m_views.at( index ), name, type );
}

void NSSDateWidget::removeLearningList()
{
    if ( m_views.count() ) {
        for ( int i = 0; i < (int)m_views.count(); i++ ) {
            if ( m_views.at( i ) )
                m_pTabs->removePage( m_views.at( i ) );
        }
    }
    m_views.clear();
}

void NSSDateWidget::setshowPage( int index )
{
    if ( m_views.count() && m_views.at( index ) )
        m_pTabs->showPage( m_views.at( index ) );
}

void NSSDateWidget::loadCurrItem( QWidget *page )
{
    for ( int i = 0; i < (int)m_views.count(); i++ ) {
        if ( ( m_pCurrent = m_views.at( i ) ) == page )
            emit showView( i );
    }
}
