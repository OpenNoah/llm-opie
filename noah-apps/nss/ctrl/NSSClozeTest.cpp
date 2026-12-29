#include <qlabel.h>
#include <qlayout.h>
#include <qregexp.h>
#include "NSSClozeTest.h"
#include "NSSPublic.h"
#include "NSSThemeHandle.h"
#include "mycdqlabel.h"

NSSClozeTest::NSSClozeTest( QWidget *parent )
    : NSSExerciseBase( parent )
{
    m_boxes.setAutoDelete( true );
    initUI();
}

NSSClozeTest::~NSSClozeTest()
{
}

void NSSClozeTest::initUI()
{
    m_pTitle = new QLabel( tr( "请选择相应选项填入空白处" ), m_pContent );
    m_pTitle->setBackgroundColor( white );
    m_pText = new MyCDQLabel( m_pContent );
    m_pText->setTextFormat( RichText );
    m_pText->setBackgroundColor( white );
    QVBoxLayout *layout = new QVBoxLayout( m_pContent );
    layout->addWidget( m_pTitle );
    layout->addWidget( m_pText );
    m_pText->show();
}

void NSSClozeTest::setContent( void *data )
{
    STClozeTest *test = (STClozeTest *)data;
    QString text = test->text;
    m_pTitle->setText( tr( ( test->title + " " + "请选择相应选项填入空白处" ).latin1() ) );
    m_boxes.clear();
    for ( uint i = 0; i < test->options.count(); i++ ) {
        NSSComboBox *box = new NSSComboBox( i, m_pText );
        QPalette pal = box->palette();
        pal.setColor( QColorGroup::Shadow, blue );
        pal.setColor( QColorGroup::Text, blue );
        pal.setColor( QColorGroup::Background, white );
        box->setPalette( pal );
        connect( box, SIGNAL( clicked(int,int) ), this, SLOT( selectAnswer(int,int) ) );
        m_boxes.append( box );
        QString widget = QString( "<widget address=\"%1\" />" ).arg( WIDGETADDRESS( box ) );
        text = text.arg( widget );
        box->insertItem( "?" );
        box->insertStringList( test->options[i] );
        box->setFixedWidth( box->sizeHint().width() );
        box->setCurrentItem( 0 );
        box->show();
    }
    m_userAnswer.fill( '?', test->options.count() );
    m_pText->setText( tr( text.latin1() ) );
}

void NSSClozeTest::selectAnswer( int id, int index )
{
    if ( id != -1 ) {
        if ( index == 0 )
            m_userAnswer.replace( id, 1, QChar( '?' ) );
        else
            m_userAnswer.replace( id, 1, QChar( index + 'A' - 1 ) );
        emit needSaveAnswer();
    }
}

void NSSClozeTest::setAnwserstring( const QString &answer )
{
    m_answer = answer;
    m_answer = m_answer.replace( QRegExp( QString( QChar( '\r' ) ) ), QString::null );
    m_answer = m_answer.replace( QRegExp( QString( QChar( '\t' ) ) ), QString::null );
}

void NSSClozeTest::setUserAnswer( const QString &answer )
{
    if ( answer.length() != m_userAnswer.length() )
        return;
    m_userAnswer = answer;
    for ( uint i = 0; i < m_userAnswer.length(); i++ ) {
        int index = m_userAnswer.latin1()[i] - 'A';
        if ( index < m_boxes.at( i )->count() - 1 && index >= 0 )
            m_boxes.at( i )->setCurrentItem( index + 1 );
        else
            m_boxes.at( i )->setCurrentItem( 0 );
    }
}

int NSSClozeTest::calculateScore()
{
    int right = 0;
    for ( uint i = 0; i < m_answer.length(); i++ )
        if ( m_answer.at( i ) == m_userAnswer.at( i ) )
            right++;
    unsigned char score = m_fullScore * right / m_answer.length();
    return score;
}

void NSSClozeTest::setExamEnabled( bool on )
{
    for ( NSSComboBox *box = m_boxes.first(); box; box = m_boxes.next() )
        box->setEnabled( on );
}
