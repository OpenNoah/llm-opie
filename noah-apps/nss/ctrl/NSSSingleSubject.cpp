#include <string.h>
#include <qbuttongroup.h>
#include <qlayout.h>
#include <qstringlist.h>
#include "../../noah-libs/libnm/nmradiobutton.h"
#include "NSSLabel.h"
#include "NSSPublic.h"
#include "NSSSingleSubject.h"
#include "NSSThemeHandle.h"
#include "mycdqlabel.h"

void NSSSingleSubject::setContent( void *data )
{
    if ( !data )
        return;
    STChoose *test = (STChoose *)data;
    QString text = test->title;
    int pos = text.find( '\r' );
    while ( pos != -1 ) {
        text.replace( pos, 1, "<br>" );
        pos = text.find( '\r' );
    }
    if ( m_pAnswer ) {
        delete m_pAnswer;
        m_pAnswer = 0;
    }
    m_pAnswer = new NSSAnswerLabel( m_pTitle );
    m_pAnswer->setFixedSize( 80, 30 );
    QString widget = QString( "<widget address=\"%1\" />" ).arg( WIDGETADDRESS( m_pAnswer ) );
    text = text.arg( widget );
    text = NSSPublic::setImageContent( text, m_pTitle );
    m_pTitle->setTextFormat( RichText );
    m_pTitle->setText( tr( text.latin1() ) );
    setRadioBtnText( test->options );
}

// The options are "A.text" or "A、text".
void NSSSingleSubject::setRadioBtnText( const QStringList &list )
{
    QVBoxLayout *layout = new QVBoxLayout( m_pGroup );
    QFontMetrics fm( font() );
    int n = list.count();
    QString text = "";
    int len = 1;
    for ( int i = 0; i < n; i++ ) {
        text = list[i];
        int pos = text.find( '\r' );
        while ( pos != -1 ) {
            text.replace( pos, 1, "<br>" );
            pos = text.find( '\r' );
        }
        int dot = text.find( "." );
        if ( dot == -1 )
            dot = text.find( '\xa3' );
        if ( dot >= 3 )
            dot = 1;
        if ( dot != -1 ) {
            if ( text.at( dot ).unicode() == '.' )
                len = 1;
            else
                len = 2;
        }
        NMRadioButton *button = new NMRadioButton( m_pGroup, 0 );
        button->setBackgroundColor( white );
        button->setFixedWidth( 55 );
        button->show();
        button->setText( tr( ( text.left( dot ) + "." ).latin1() ) );
        QPalette pal = button->palette();
        pal.setColor( QColorGroup::Text, black );
        pal.setColor( QColorGroup::Foreground, black );
        button->setPalette( pal );
        MyCDQLabel *label = new MyCDQLabel( m_pGroup );
        label->setTextFormat( RichText );
        label->show();
        label->setBackgroundColor( white );
        label->setTextFormat( RichText );
        label->setText( tr( text.right( text.length() - dot - len ).latin1() ) );
        QVBoxLayout *column = new QVBoxLayout();
        column->setSpacing( ( fm.height() - button->height() ) / 2 );
        column->addWidget( button );
        column->addStretch();
        QHBoxLayout *row = new QHBoxLayout();
        row->addLayout( column );
        row->addSpacing( 5 );
        row->addWidget( label );
        layout->addLayout( row );
    }
    m_pGroup->setBackgroundColor( white );
}

int NSSSingleSubject::calculateScore()
{
    if ( m_userAnswer.length() != 0 && strcmp( m_userAnswer.latin1(), m_parseAnswer.stripWhiteSpace().latin1() ) == 0 ) {
        m_labelState = RIGHT;
        return m_fullScore;
    }
    m_labelState = WRONG;
    return 0;
}

void NSSSingleSubject::groupClicked( int id )
{
    m_selected = id;
    QString answer = getIntToQString( id + 'A' );
    setAnswerText( answer );
    m_userAnswer = answer;
    NSSExerciseBase::saveAnswerFile();
}

void NSSSingleSubject::setUserAnswer( const QString &answer )
{
    m_userAnswer = answer;
    setSelectedBtn( answer );
    calculateScore();
}

void NSSSingleSubject::setSelectedBtn( QString answer )
{
    QString text = answer.stripWhiteSpace();
    unsigned short c = text.at( 0 ).unicode();
    unsigned int big = c - 'A';
    unsigned int small = c - 'a';
    int index;
    if ( big <= 26 )
        index = big;
    else if ( small <= 26 )
        index = small;
    else
        return;
    if ( index < m_pGroup->count() ) {
        ( (QRadioButton *)m_pGroup->find( index ) )->setChecked( true );
        setAnswerText( answer );
    }
}

// RE: not called.
QString NSSSingleSubject::selected() const
{
    QString text = "";
    switch ( m_selected ) {
    case 0:
        text = "A";
        break;
    case 1:
        text = "B";
        break;
    case 2:
        text = "C";
        break;
    case 3:
        text = "D";
        break;
    case 4:
        text = "E";
        break;
    case 5:
        text = "F";
        break;
    }
    return text;
}

NSSSingleSubject::NSSSingleSubject( QWidget *parent )
    : NSSExerciseBase( parent )
{
    m_selected = -1;
    m_labelState = 3;
    m_mode = 0;
    m_pAnswer = 0;
    connect( this, SIGNAL( stateChanged(int) ), this, SLOT( setLabelState(int) ) );
    initUI();
}

NSSSingleSubject::~NSSSingleSubject()
{
}

void NSSSingleSubject::initUI()
{
    m_pTitle = new MyCDQLabel( m_pContent );
    m_pTitle->setBackgroundColor( white );
    m_pGroup = new QButtonGroup( m_pContent );
    m_pGroup->setFrameStyle( QFrame::NoFrame );
    QVBoxLayout *layout = new QVBoxLayout( m_pContent );
    layout->addWidget( m_pTitle );
    layout->addWidget( m_pGroup );
    connect( m_pGroup, SIGNAL( clicked(int) ), this, SLOT( groupClicked(int) ) );
}

void NSSSingleSubject::setExamEnabled( bool on )
{
    int n = m_pGroup->count();
    for ( int i = 0; i < n; i++ )
        m_pGroup->find( i )->setEnabled( on );
}

void NSSSingleSubject::setLabelState( int state )
{
    if ( state == FINISHED )
        m_pAnswer->setLabelState( m_labelState );
}

void NSSSingleSubject::setAnswerText( QString text )
{
    if ( m_pAnswer )
        m_pAnswer->setText( text );
}
