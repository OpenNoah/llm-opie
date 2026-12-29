#include <stdlib.h>
#include <qlabel.h>
#include <qlayout.h>
#include "NSSDelLineEdit.h"
#include "NSSPublic.h"
#include "NSSPushButton.h"

NSSDelLineEdit::NSSDelLineEdit( QWidget *parent )
    : QFrame( parent )
{
    initUI();
}

NSSDelLineEdit::~NSSDelLineEdit()
{
}

void NSSDelLineEdit::initUI()
{
    setBackgroundColor( white );
    setFrameShape( Panel );
    setFrameShadow( Raised );
    setMargin( 3 );
    m_pDelete = new NSSPushButton( QPixmap( NSS_PIC( "leftdel.png" ) ), QPixmap( NSS_PIC( "leftdel_hit.png" ) ), this );
    m_pDelete->setGrayPixmap( QPixmap( NSS_PIC( "leftdel_gry.png" ) ) );
    connect( m_pDelete, SIGNAL( clicked() ), this, SIGNAL( clicked() ) );
    m_pDelete->setBackgroundColor( white );
    m_pLabel = new QLabel( this );
    m_pLabel->setBackgroundColor( white );
    QPalette pal = m_pLabel->palette();
    pal.setColor( QColorGroup::Foreground, blue );
    m_pLabel->setPalette( pal );
    m_pLabel->setFrameStyle( NoFrame );
    QHBoxLayout *layout = new QHBoxLayout( this, 3 );
    layout->addWidget( m_pLabel, 0, AlignLeft );
    layout->addWidget( m_pDelete, 0, AlignRight | AlignVCenter );
    layout->addSpacing( 3 );
    setMinimumHeight( 30 );
}

void NSSDelLineEdit::setText( const QString &text )
{
    m_pLabel->setText( text );
}

void NSSDelLineEdit::setEnabled( bool on )
{
    QWidget::setEnabled( on );
    m_pLabel->setEnabled( on );
    m_pDelete->setEnabled( on );
}

void NSSDelLineEdit::setFixedWidth( int width )
{
    m_pLabel->setFixedWidth( width );
    QWidget::setFixedWidth( width + m_pDelete->width() + layout()->margin() * 2 + layout()->spacing() * 3 );
}
