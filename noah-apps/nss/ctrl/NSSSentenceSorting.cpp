#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <qlayout.h>
#include "NSSDelLineEdit.h"
#include "NSSPublic.h"
#include "NSSSentenceParts.h"
#include "NSSSentenceSorting.h"
#include "NSSThemeHandle.h"
#include "mycdqlabel.h"

NSSSentenceSorting::NSSSentenceSorting( QWidget *parent )
    : NSSExerciseBase( parent )
{
    m_parts.setAutoDelete( true );
    m_pEdit = 0;
    m_mode = 0;
    initUI();
}

NSSSentenceSorting::~NSSSentenceSorting()
{
}

void NSSSentenceSorting::initUI()
{
    QWidget *parent = m_pContent;
    m_pTitle = new MyCDQLabel( parent );
    m_pTitle->setTextFormat( RichText );
    m_pTitle->setBackgroundColor( white );
    m_pEdit = new NSSDelLineEdit( m_pTitle );
    connect( m_pEdit, SIGNAL( clicked() ), this, SLOT( delSentence() ) );
    QPalette pal = m_pEdit->palette();
    pal.setColor( QColorGroup::Dark, blue );
    pal.setColor( QColorGroup::Light, blue );
    pal.setColor( QColorGroup::Text, blue );
    pal.setColor( QColorGroup::Background, white );
    m_pEdit->setPalette( pal );
    m_pLayout = new QVBoxLayout( parent );
    m_pLayout->setSpacing( 6 );
    m_pLayout->addWidget( m_pTitle );
}

void NSSSentenceSorting::setContent( void *data )
{
    STWordSorting *test = (STWordSorting *)data;
    m_words = test->words;
    m_order.clear();
    m_parts.clear();
    m_pEdit->setText( "" );
    QStringList words = m_words;
    srand( time( 0 ) );
    NSSSentenceParts::static_index = 0;
    while ( words.count() ) {
        uint i = rand() % words.count();
        NSSSentenceParts *part = new NSSSentenceParts( m_pContent );
        int id = m_words.findIndex( words[i] );
        part->setContent( id, tr( words[i].latin1() ) );
        connect( part, SIGNAL( clicked(int) ), this, SLOT( clickedSentence(int) ) );
        m_parts.append( part );
        m_pLayout->addWidget( part );
        words.remove( words[i] );
    }
    m_parseAnswer = "";
    for ( uint i = 0; i < m_words.count(); i++ ) {
        if ( i )
            m_parseAnswer += ',';
        int index = getIndexByID( i );
        m_parseAnswer += QString::number( index + 1 );
    }
    QFontMetrics fm( m_pEdit->font() );
    m_pEdit->setFixedWidth( fm.width( tr( m_parseAnswer.latin1() ) ) + 3 );
    QString text = ( test->title + "把下列句子组成语意连贯的一段文字,最恰当的答案是:<widget address=\"%1\" />" ).arg( WIDGETADDRESS( m_pEdit ) );
    m_pTitle->setText( tr( text.latin1() ) );
    m_pLayout->addStretch( 2 );
}

int NSSSentenceSorting::getIndexByID( int id )
{
    for ( uint i = 0; i < m_parts.count(); i++ )
        if ( m_parts.at( i )->id() == id )
            return i;
    return -1;
}

void NSSSentenceSorting::clickedSentence( int index )
{
    printf( "---------- clickedSentence :%d ------------\n", index );
    m_order.append( index );
    m_pEdit->setText( getText() );
    if ( index >= 0 && (uint)index < m_parts.count() )
        m_parts.at( index )->setActive( false );
    createUseranswer();
}

// Vendor bug: remove() still reads the number it has deleted.
void NSSSentenceSorting::delSentence()
{
    if ( m_order.count() == 0 )
        return;
    m_parts.at( m_order.last() )->setActive( true );
#ifdef __mips__
    m_order.remove( m_order.last() );
#else
    int last = m_order.last();
    m_order.remove( last );
#endif
    m_pEdit->setText( getText() );
    createUseranswer();
}

QString NSSSentenceSorting::getText()
{
    QString text;
    for ( uint i = 0; i < m_order.count(); i++ ) {
        if ( i )
            text += ",";
        text += QString::number( m_order[i] + 1 );
    }
    return text;
}

void NSSSentenceSorting::createUseranswer()
{
    m_userAnswer = "";
    for ( uint i = 0; i < m_order.count() && i < m_parts.count(); i++ ) {
        if ( i )
            m_userAnswer += ";";
        m_userAnswer += QString::number( m_parts.at( m_order[i] )->id() );
    }
    emit needSaveAnswer();
    printf( "---------m_UserAnswer:%s------------\n", m_userAnswer.latin1() );
}

void NSSSentenceSorting::setUserAnswer( const QString &answer )
{
    printf( "------------ NSSSentenceSorting::setUserAnswer :%s----------\n", answer.latin1() );
    m_userAnswer = answer;
    m_order.clear();
    QStringList list = QStringList::split( ";", answer );
    for ( uint i = 0; i < list.count(); i++ ) {
        int index = getIndexByID( list[i].toInt() );
        m_order.append( index );
        m_parts.at( index )->setActive( false );
    }
    m_pEdit->setText( getText() );
}

int NSSSentenceSorting::calculateScore()
{
    if ( m_order.count() != m_parts.count() )
        return 0;
    for ( uint i = 0; i < m_order.count(); i++ )
        if ( m_parts.at( m_order[i] )->id() != i )
            return 0;
    return m_fullScore;
}

void NSSSentenceSorting::setExamEnabled( bool on )
{
    for ( uint i = 0; i < m_parts.count(); i++ )
        m_parts.at( i )->setEnabled( on );
    m_pEdit->setEnabled( on );
}
