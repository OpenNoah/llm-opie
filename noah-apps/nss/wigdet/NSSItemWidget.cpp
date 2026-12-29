#include <iostream>
#include <stdlib.h>
#include <qbitmap.h>
#include <qimage.h>
#include <qlabel.h>
#include <qlayout.h>
#include "NSSItemWidget.h"
#include "NSSPublic.h"

NSSItemWidget::NSSItemWidget( NSSDriver *driver, int titled, QWidget *parent )
    : MyCDQLabel( parent )
{
    m_pDriver = driver;
    m_titled = titled;
    m_lineColor = QColor( 220, 220, 220 );
    initUI();
}

NSSItemWidget::~NSSItemWidget()
{
}

void NSSItemWidget::setDescriptionText( QString text )
{
    if ( m_titled == 1 )
        m_pDescription->setText( tr( ( "&nbsp;&nbsp;" + text ).latin1() ) );
}

void NSSItemWidget::setTitleText( QString text )
{
    if ( m_titled == 1 )
        m_pTitle->setText( tr( ( "&nbsp;&nbsp;" + text ).latin1() ) );
}

void NSSItemWidget::initUI()
{
    setFixedWidth( NSSPublic::getDesktopSize().width() - 30 );
    m_count = 0;
    m_row = 0;
    m_column = 0;
    m_pBack = new QWidget( this );
    m_pItems = new QWidget( m_pBack );
    m_pItems->setBackgroundColor( white );
    if ( m_titled ) {
        QPixmap back( NSS_PIC( "list_obj_back.png" ) );
        m_pTitle = new MyCDQLabel( m_pBack );
        m_pTitle->setAlignment( AlignVCenter );
        m_pTitle->setTextFormat( RichText );
        m_pTitle->setFrameShape( NoFrame );
        m_pTitle->setBackgroundPixmap( back );
        m_pTitle->setFixedSize( back.width(), back.height() );
        m_pBack->setFixedWidth( back.width() - 10 );
        m_pBack->setBackgroundColor( m_lineColor );
        m_pItems->setFixedWidth( back.width() - 12 );
        m_pDescription = new MyCDQLabel( m_pBack );
        m_pDescription->setAlignment( AlignCenter );
        m_pDescription->setTextFormat( RichText );
        m_pDescription->setFrameShape( NoFrame );
        m_pDescription->setFixedWidth( back.width() - 12 );
        m_pDescription->setMinimumHeight( back.height() );
    }
    QPalette pal( palette() );
    pal.setColor( QColorGroup::Background, white );
    setPalette( pal );
    m_pGrid = new QGridLayout( m_pItems, 1, 1, 2, 1 );
    QVBoxLayout *layout = new QVBoxLayout( this );
    layout->addWidget( m_pBack );
    m_pLayout = new QVBoxLayout( m_pBack );
    if ( m_titled ) {
        m_pLayout->addWidget( m_pTitle );
        m_pLayout->addSpacing( 10 );
        m_pLayout->addWidget( m_pDescription );
        m_pLayout->addSpacing( 1 );
    }
    m_pLayout->addWidget( m_pItems );
    m_pLayout->addSpacing( 1 );
}

// Puts a picture with its transparent parts cut out over the item.
#define ADDMARK( name, x, y )                                                   \
    {                                                                           \
        QPixmap pm( NSS_PIC( name ) );                                          \
        QLabel *label = new QLabel( this );                                     \
        label->setPixmap( pm );                                                 \
        label->setFixedSize( pm.size() );                                       \
        label->move( x, y );                                                    \
        QBitmap mask;                                                           \
        mask.convertFromImage( pm.convertToImage().createAlphaMask() );         \
        label->setMask( QBitmap( mask ) );                                      \
    }

// mark: 1 what was learned last is marked
void NSSItemWidget::addLearningList( void *data, int mark, int big )
{
    MLLearningContent *item = (MLLearningContent *)data;
    m_count++;
    m_rows = 0;
    if ( m_count >= 0 ) {
        m_rows = m_count / 2;
        if ( m_count % 2 )
            m_rows++;
    }
    NSSLearningWidget *widget;
    if ( m_titled == 0 ) {
        if ( m_rows != 1 || m_count != 1 )
            m_pGrid->expand( m_rows, 2 );
        widget = new NSSLearningWidget( m_pDriver, item->type, big, m_pItems );
        widget->setContent( item );
        m_list.append( widget );
        m_pGrid->addWidget( widget, m_row, m_column );
    }
    else {
        if ( m_rows == 1 && m_count == 1 ) {
            widget = new NSSLearningWidget( m_pDriver, item->type, big, m_pItems );
            widget->setContent( item );
            if ( mark == 1 ) {
                if ( item->type == NSSLearningWidget::GUIDE )
                    ADDMARK( "rightcon_one.png", 10, 68 )
                else
                    ADDMARK( "rightcon_two.png", 380, 68 )
            }
        }
        else {
            m_pGrid->expand( m_rows + 1, 2 );
            if ( m_count == 2 )
                m_pGrid->addWidget( m_list.at( 0 ), m_row, m_column - 1 );
            widget = new NSSLearningWidget( m_pDriver, item->type, big, m_pItems );
            widget->setContent( item );
            if ( mark == 1 ) {
                if ( item->type == NSSLearningWidget::GUIDE )
                    ADDMARK( "rightcon_one.png", 10, 68 )
                else
                    ADDMARK( "rightcon_two.png", 380, 68 )
            }
        }
        m_list.append( widget );
        m_pGrid->addWidget( widget, m_row, m_column );
        if ( mark == 1 )
            ADDMARK( "rightcon.png", 330, 130 )
    }
    if ( m_column == 1 ) {
        m_column = 0;
        m_row++;
    }
    else
        m_column = 1;
}
