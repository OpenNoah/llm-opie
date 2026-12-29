#include <iostream>
#include <stdlib.h>
#include <qlayout.h>
#include "NSSBaseLineEdit.h"
#include "NSSFillLineEdit.h"
#include "NSSPublic.h"
#include "NSSPushButton.h"

NSSFillLineEdit::NSSFillLineEdit( QWidget *parent )
    : QFrame( parent )
{
    initUI();
}

NSSFillLineEdit::~NSSFillLineEdit()
{
    if ( m_pDelete )
        delete m_pDelete;
    if ( m_pEdit )
        delete m_pEdit;
}

void NSSFillLineEdit::initUI()
{
    setBackgroundColor( white );
    setFrameShape( Panel );
    setFrameShadow( Raised );
    m_pDelete = 0;
    m_pEdit = 0;
    m_pDelete = new NSSPushButton( QPixmap( NSS_PIC( "leftdel.png" ) ), QPixmap( NSS_PIC( "leftdel_hit.png" ) ), this );
    m_pDelete->setGrayPixmap( QPixmap( NSS_PIC( "leftdel_gry.png" ) ) );
    m_pDelete->setBackgroundColor( white );
    m_pDelete->setEnabled( false );
    connect( m_pDelete, SIGNAL( clicked() ), this, SIGNAL( clicked() ) );
    m_pEdit = new NSSBaseLineEdit( this );
    connect( m_pEdit, SIGNAL( clicked() ), this, SIGNAL( lineClicked() ) );
    connect( m_pEdit, SIGNAL( textChanged( const QString & ) ), this, SLOT( keyChanged( const QString & ) ) );
    m_pEdit->setFrame( false );
    setTextColor( QColor( 0, 0, 255 ) );
    QHBoxLayout *layout = new QHBoxLayout( this, 1 );
    layout->addWidget( m_pEdit, 0, AlignLeft );
    layout->addWidget( m_pDelete, 0, AlignRight | AlignVCenter );
    setMinimumHeight( 25 );
}

void NSSFillLineEdit::setFrameColor( const QColor &color )
{
    QPalette pal = palette();
    pal.setColor( QColorGroup::Dark, color );
    pal.setColor( QColorGroup::Light, color );
    setPalette( pal );
}

void NSSFillLineEdit::setTextColor( const QColor &color )
{
    QPalette pal = m_pEdit->palette();
    pal.setColor( QColorGroup::Text, color );
    m_pEdit->setPalette( pal );
}

void NSSFillLineEdit::setText( const QString &text )
{
    m_pEdit->setText( text );
    if ( text == "" )
        m_pDelete->setEnabled( false );
    else
        m_pDelete->setEnabled( true );
}

QString NSSFillLineEdit::text()
{
    return m_pEdit->text();
}

void NSSFillLineEdit::setFocus( bool on )
{
    if ( on )
        m_pEdit->setFocus();
    else
        m_pEdit->setFocusPolicy( NoFocus );
}

void NSSFillLineEdit::setEnabled( bool on )
{
    if ( !on ) {
        QPalette pal = palette();
        pal.setColor( QColorGroup::Dark, QColor( 200, 200, 200 ) );
        pal.setColor( QColorGroup::Light, QColor( 200, 200, 200 ) );
        setPalette( pal );
    }
    QWidget::setEnabled( on );
    m_pDelete->setEnabled( on );
    m_pEdit->setEnabled( on );
}

void NSSFillLineEdit::hideConnect()
{
    disconnect( m_pEdit, 0, 0, 0 );
}

void NSSFillLineEdit::showConnect()
{
    connect( m_pEdit, SIGNAL( clicked() ), this, SIGNAL( lineClicked() ) );
    connect( m_pEdit, SIGNAL( textChanged( const QString & ) ), this, SLOT( keyChanged( const QString & ) ) );
}

void NSSFillLineEdit::keyChanged( const QString &text )
{
    emit changeClicked();
    QString s = text;
    if ( s == "" )
        m_pDelete->setEnabled( false );
    else
        m_pDelete->setEnabled( true );
}
