#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <qlayout.h>
#include "NSSDelLineEdit.h"
#include "NSSThemeHandle.h"
#include "NSSWordLabel.h"
#include "NSSWordSorting.h"
#include "mycdqlabel.h"

NSSWordSorting::NSSWordSorting( QWidget *parent )
    : NSSExerciseBase( parent ), m_pGrid( 0 )
{
    m_labels.setAutoDelete( true );
    m_mode = 0;
    initUI();
}

NSSWordSorting::~NSSWordSorting()
{
}

void NSSWordSorting::initUI()
{
    QWidget *parent = m_pContent;
    m_pTitle = new MyCDQLabel( parent );
    m_pTitle->setTextFormat( RichText );
    m_pTitle->setMinimumHeight( 26 );
    m_pTitle->setBackgroundColor( white );
    m_pTitle->setBackgroundColor( white );
    m_pEdit = new NSSDelLineEdit( parent );
    m_pEdit->setText( "|" );
    m_pEdit->setMinimumHeight( 30 );
    connect( m_pEdit, SIGNAL( clicked() ), this, SLOT( delLastOption() ) );
    m_pEdit->setBackgroundColor( white );
    QPalette pal = m_pEdit->palette();
    pal.setColor( QColorGroup::Dark, blue );
    pal.setColor( QColorGroup::Light, blue );
    pal.setColor( QColorGroup::Text, blue );
    pal.setColor( QColorGroup::Background, white );
    m_pEdit->setPalette( pal );
    m_pLayout = new QVBoxLayout( parent );
    m_pLayout->addWidget( m_pTitle );
    m_pLayout->addWidget( m_pEdit );
    m_pLayout->addSpacing( 10 );
}

void NSSWordSorting::setContent( void *data )
{
    STWordSorting *test = (STWordSorting *)data;
    m_labels.clear();
    delete m_pGrid;
    uint count = test->words.count();
    m_pTitle->setText( tr( ( test->title + "请将下列单词排序,连成句子" ).latin1() ) );
    m_pGrid = new QGridLayout( m_pLayout, ( count + 1 ) / 2, 2, 10 );
    m_words = test->words;
    QStringList words = test->words;
    srand( time( 0 ) );
    int n = 0;
    while ( true ) {
        int i = rand() % words.count();
        int id = m_words.findIndex( words[i] );
        NSSWordLabel *label = new NSSWordLabel( id, tr( words[i].latin1() ), m_pContent );
        m_pGrid->addWidget( label, n / 2, n % 2 );
        connect( label, SIGNAL( clicked(int,bool) ), this, SLOT( clickedWord(int,bool) ) );
        m_labels.append( label );
        words.remove( words[i] );
        if ( words.count() == 0 )
            break;
        n++;
    }
}

void NSSWordSorting::clickedWord( int id, bool on )
{
    if ( id < 0 || id >= m_words.count() )
        return;
    if ( !on )
        m_order.remove( id );
    else
        m_order.append( id );
    setWordText();
    needSaveAnswer();
}

void NSSWordSorting::setWordText()
{
    m_userAnswer = "";
    QString text;
    for ( uint i = 0; i < m_order.count(); i++ ) {
        text += m_words[m_order[i]] + " ";
        m_userAnswer += QString::number( m_order[i] );
        m_userAnswer += ";";
    }
    text += "|";
    m_pEdit->setText( text );
    printf( "-----------m_UserAnswer=%s ----------\n", m_userAnswer.latin1() );
}

void NSSWordSorting::delLastOption()
{
    if ( m_order.count() == 0 )
        return;
    for ( uint i = 0; i < m_labels.count(); i++ ) {
        if ( m_order[m_order.count() - 1] == m_labels.at( i )->id() ) {
            m_labels.at( i )->setClicked( false );
            break;
        }
    }
    clickedWord( m_order[m_order.count() - 1], false );
}

void NSSWordSorting::setUserAnswer( const QString &answer )
{
    m_order.clear();
    m_userAnswer = answer;
    QStringList list = QStringList::split( ";", answer );
    for ( uint i = 0; i < list.count(); i++ )
        m_order.append( list[i].toInt() );
    printf( "----NSSWordSorting::setUserAnswer --  %d   %d -------------\n", m_order.count(), m_labels.count() );
    for ( uint i = 0; i < m_order.count(); i++ ) {
        for ( uint j = 0; j < m_labels.count(); j++ ) {
            if ( m_order[i] == m_labels.at( j )->id() ) {
                m_labels.at( j )->setClicked( true );
                break;
            }
        }
    }
    setWordText();
}

int NSSWordSorting::calculateScore()
{
    if ( m_words.count() != m_order.count() )
        return 0;
    for ( uint i = 0; i < m_order.count(); i++ )
        if ( m_order[i] != i )
            return 0;
    return m_fullScore;
}

void NSSWordSorting::setExamEnabled( bool on )
{
    for ( uint i = 0; i < m_labels.count(); i++ )
        m_labels.at( i )->setEnabled( on );
    m_pEdit->setEnabled( on );
}
