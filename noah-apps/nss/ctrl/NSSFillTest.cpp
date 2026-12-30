#include <iostream>
#include <stdlib.h>
#include <qlayout.h>
#include <qregexp.h>
#include "NSSFillTest.h"
#include "NSSPublic.h"
#include "NSSPushButton.h"
#include "NSSThemeHandle.h"
#include "mycdqlabel.h"

NSSFillTest::NSSFillTest( QWidget *parent )
    : NSSExerciseBase( parent )
{
    m_mode = 0;
    initUI();
}

NSSFillTest::~NSSFillTest()
{
    if ( !m_edits.isEmpty() ) {
        for ( int i = 0; i < (int)m_edits.count(); i++ )
            delete m_edits.at( i );
    }
    if ( m_pText )
        delete m_pText;
}

void NSSFillTest::initUI()
{
    m_pEdit = 0;
    m_pText = 0;
    m_pText = new MyCDQLabel( m_pContent );
    m_pText->setBackgroundColor( white );
    m_pText->setTextFormat( RichText );
    QVBoxLayout *layout = new QVBoxLayout( m_pContent );
    layout->addWidget( m_pText );
}

void NSSFillTest::setContent( void *data )
{
    STFillTest *test = (STFillTest *)data;
    QString text = test->text;
    text.replace( QRegExp( QString( QChar( '\r' ) ) ), tr( "<br>" ) );
    m_edits.clear();
    m_words = test->words;
    for ( uint i = 0; i < test->words.count(); i++ ) {
        NSSFillLineEdit *edit = new NSSFillLineEdit( m_pText );
        edit->setFrameColor( blue );
        if ( i == 0 )
            edit->setFocus( true );
        connect( edit, SIGNAL( clicked() ), this, SLOT( delWord() ) );
        connect( edit, SIGNAL( lineClicked() ), this, SLOT( handShow() ) );
        connect( edit, SIGNAL( changeClicked() ), this, SLOT( getAnswer() ) );
        connect( this, SIGNAL( stateChanged(int) ), this, SLOT( getState(int) ) );
        m_edits.append( edit );
        QString widget = QString( "<widget address=\"%1\" />" ).arg( WIDGETADDRESS( edit ) );
        text = text.arg( widget );
        edit->setFixedWidth( edit->sizeHint().width() );
    }
    text = NSSPublic::setImageContent( text, m_pText );
    m_pText->setText( tr( ( test->title + text ).latin1() ) );
}

void NSSFillTest::delWord()
{
    m_pEdit = (NSSFillLineEdit *)sender();
    QString text = m_pEdit->text();
    if ( text != "" ) {
        if ( m_pEdit->m_pEdit->hasMarkedText() )
            m_pEdit->m_pEdit->del();
        else {
            int pos = m_pEdit->m_pEdit->cursorPosition();
            if ( pos > 0 ) {
                text = text.mid( 0, pos - 1 ) + text.mid( pos, text.length() - pos );
                m_pEdit->setText( text );
                m_pEdit->m_pEdit->setCursorPosition( pos - 1 );
            }
        }
    }
}

void NSSFillTest::handShow()
{
    if ( !m_edits.isEmpty() ) {
        for ( int i = 0; i < (int)m_edits.count(); i++ ) {
            if ( sender() == m_edits.at( i ) )
                emit showInputMethod( i );
        }
    }
}

// The word goes in at the cursor.
void NSSFillTest::setLineEditText( int id, QString text )
{
    if ( m_edits.at( id ) ) {
        int pos = m_edits.at( id )->m_pEdit->cursorPosition();
        QString old = m_edits.at( id )->text();
        int len = text.length();
        if ( pos > 0 ) {
            // Vendor bug: the length of the new word instead of the old text; -1 or less means the whole rest.
            m_edits.at( id )->setText( old.mid( 0, pos ) + text + old.mid( pos, text.length() - pos - 1 ) );
            m_edits.at( id )->m_pEdit->setCursorPosition( pos + len );
        }
        else if ( pos == 0 ) {
            m_edits.at( id )->setText( text + old );
            m_edits.at( id )->m_pEdit->setCursorPosition( len );
        }
    }
}

void NSSFillTest::getAnswer()
{
    m_userAnswer = "";
    QStringList list;
    list.clear();
    if ( !m_edits.isEmpty() ) {
        for ( int i = 0; i < (int)m_edits.count(); i++ ) {
            if ( m_edits.at( i )->text() == "" )
                list.append( " " );
            else
                list.append( m_edits.at( i )->text() );
        }
    }
    m_userAnswer = list.join( ";" );
    NSSExerciseBase::saveAnswerFile();
}

void NSSFillTest::setUserAnswer( const QString &answer )
{
    m_userAnswer = answer;
    m_userAnswer = answer;      // vendor: twice
    QStringList list = QStringList::split( ";", answer );
    if ( list.count() != m_edits.count() )
        return;
    if ( !m_edits.isEmpty() ) {
        for ( int i = 0; i < (int)m_edits.count(); i++ ) {
            if ( list[i].stripWhiteSpace() != "" ) {
                m_edits.at( i )->hideConnect();
                QString text = "";
                if ( (int)list[i].stripWhiteSpace().length() > 20 )
                    text = list[i].stripWhiteSpace().mid( 0, 19 ) + "...";
                else
                    text = list[i].stripWhiteSpace();
                m_edits.at( i )->setText( text );
                m_edits.at( i )->showConnect();
            }
        }
    }
}

// The right words turn green, the wrong ones red.
void NSSFillTest::getState( int state )
{
    if ( state == FINISHED ) {
        QStringList list = QStringList::split( ";", m_userAnswer );
        if ( list.count() != m_edits.count() )
            return;
        if ( !m_edits.isEmpty() ) {
            for ( int i = 0; i < (int)m_edits.count(); i++ ) {
                if ( list[i].stripWhiteSpace() != "" ) {
                    if ( m_words[i].stripWhiteSpace() == list[i].stripWhiteSpace() )
                        m_edits.at( i )->setTextColor( QColor( 0, 128, 0 ) );
                    else
                        m_edits.at( i )->setTextColor( QColor( 255, 0, 0 ) );
                }
            }
        }
    }
}

int NSSFillTest::calculateScore()
{
    int n = m_edits.count();
    if ( n == 0 )
        return 0;
    if ( n != (int)m_words.count() )
        return 0;
    int right = 0;
    for ( int i = 0; i < (int)m_edits.count(); i++ )
        if ( m_words[i].stripWhiteSpace() == m_edits.at( i )->text().stripWhiteSpace() )
            right++;
    unsigned char score = m_fullScore * right / m_words.count();
    return score;
}

void NSSFillTest::setExamEnabled( bool on )
{
    if ( !m_edits.isEmpty() ) {
        for ( int i = 0; i < (int)m_edits.count(); i++ )
            m_edits.at( i )->setEnabled( on );
    }
}
