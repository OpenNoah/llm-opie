#include <qbuttongroup.h>
#include <qlayout.h>
#include <qpainter.h>
#include <qsimplerichtext.h>
#include <qstringlist.h>
#include "../../noah-libs/libnm/nmcheckbox.h"
#include "NSSLabel.h"
#include "NSSMutiSubject.h"
#include "NSSPublic.h"
#include "NSSThemeHandle.h"
#include "mycdqlabel.h"

NSSMutiSubject::NSSMutiSubject( QWidget *parent )
    : NSSExerciseBase( parent )
{
    m_labelState = 3;
    m_mode = 0;
    m_pAnswer = 0;
    connect( this, SIGNAL( stateChanged(int) ), this, SLOT( setLabelState(int) ) );
    initUI();
}

NSSMutiSubject::~NSSMutiSubject()
{
}

void NSSMutiSubject::initUI()
{
    m_pTitle = new MyCDQLabel( m_pContent );
    m_pTitle->setBackgroundColor( white );
    m_pGroup = new QButtonGroup( m_pContent );
    m_pGroup->setFrameStyle( QFrame::NoFrame );
    m_pGroup->setExclusive( false );
    QVBoxLayout *layout = new QVBoxLayout( m_pContent );
    layout->addWidget( m_pTitle );
    layout->addWidget( m_pGroup );
    connect( m_pGroup, SIGNAL( clicked(int) ), this, SLOT( btnGroupClicked(int) ) );
}

void NSSMutiSubject::setContent( void *data )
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
    setCheckBoxText( test->options );
    update();
}

void NSSMutiSubject::setCheckBoxText( const QStringList &list )
{
    QVBoxLayout *layout = new QVBoxLayout( m_pGroup );
    int n = list.count();
    QString text = "";
    for ( int i = 0; i < n; i++ ) {
        NMCheckBox *box = new NMCheckBox( m_pGroup, 0 );
        box->setBackgroundColor( white );
        box->setFixedWidth( 30 );
        text = list[i];
        int pos = text.find( '\r' );
        while ( pos != -1 ) {
            text.replace( pos, 1, "<br>" );
            pos = text.find( '\r' );
        }
        MyCDQLabel *label = new MyCDQLabel( m_pGroup );
        label->show();
        label->setText( tr( text.latin1() ) );
        label->setBackgroundColor( white );
        label->setTextFormat( RichText );
        QVBoxLayout *column = new QVBoxLayout();
        column->addSpacing( 5 );
        column->addWidget( box );
        column->addStretch();
        QHBoxLayout *row = new QHBoxLayout();
        row->addLayout( column );
        row->addSpacing( 5 );
        row->addWidget( label );
        layout->addStretch();
        layout->addLayout( row );
    }
    m_pGroup->setBackgroundColor( white );
}

void NSSMutiSubject::btnGroupClicked( int )
{
    QString text = getSelectedText();
    setAnswerText( text );
    m_userAnswer = text;
    NSSExerciseBase::saveAnswerFile();
}

void NSSMutiSubject::setAnswerText( QString text )
{
    if ( m_pAnswer )
        m_pAnswer->setText( text );
}

void NSSMutiSubject::setUserAnswer( const QString &answer )
{
    m_userAnswer = answer;
    setSelectedBtn( answer );
    calculateScore();
}

void NSSMutiSubject::setSelectedBtn( const QString &answer )
{
    QString text = answer.stripWhiteSpace();
    int len = text.length();
    QList<int> list;
    list.setAutoDelete( true );
    for ( int i = 0; i < len; i++ ) {
        unsigned short c = text.at( i ).unicode();
        unsigned int small = c - 'a';
        unsigned int big = c - 'A';
        int id;
        if ( big <= 26 )
            id = big;
        else if ( small <= 26 )
            id = small;
        else
            break;
        list.append( new int( id ) );
    }
    int n = m_pGroup->count();
    int m = list.count();
    for ( int i = 0; i < m; i++ ) {
        int id = *list.at( i );
        if ( id < n )
            ( (QCheckBox *)m_pGroup->find( id ) )->setChecked( true );
    }
    list.clear();
    setAnswerText( answer );
}

QString NSSMutiSubject::getSelectedText()
{
    QString text = "";
    QList<int> list;
    list.setAutoDelete( true );
    int n = m_pGroup->count();
    for ( int i = 0; i < n; i++ )
        if ( ( (QCheckBox *)m_pGroup->find( i ) )->isChecked() )
            list.append( new int( i ) );
    int m = list.count();
    for ( int i = 0; i < m; i++ )
        text += getIntToQString( *list.at( i ) + 'A' );
    list.clear();
    return text;
}

int NSSMutiSubject::calculateScore()
{
    QString answer = m_userAnswer;
    int len = answer.length();
    int full = m_parseAnswer.stripWhiteSpace().length();
    if ( len <= 0 ) {
        m_labelState = WRONG;
        return 0;
    }
    if ( len < full ) {
        for ( int i = 0; i < len; i++ ) {
            // Vendor bug: always the first letter.
            if ( m_parseAnswer.find( answer.left( 1 ) ) == -1 ) {
                m_labelState = WRONG;
                return 0;
            }
        }
        m_labelState = HALFRIGHT;
        return m_fullScore / 2;
    }
    if ( len == full ) {
        for ( int i = 0; i < len; i++ ) {
            if ( m_parseAnswer.find( answer.mid( i, 1 ) ) == -1 ) {
                m_labelState = WRONG;
                return 0;
            }
        }
        m_labelState = RIGHT;
        return m_fullScore;
    }
    m_labelState = WRONG;
    return 0;
}

void NSSMutiSubject::setLabelState( int state )
{
    if ( state == FINISHED )
        m_pAnswer->setLabelState( m_labelState );
}

void NSSMutiSubject::setExamEnabled( bool on )
{
    int n = m_pGroup->count();
    for ( int i = 0; i < n; i++ )
        m_pGroup->find( i )->setEnabled( on );
}
