#include <iostream>
#include <string.h>
#include <qbuttongroup.h>
#include <qlayout.h>
#include "../../noah-libs/libnm/nmradiobutton.h"
#include "NSSJudgeWidget.h"
#include "NSSPublic.h"
#include "NSSThemeHandle.h"
#include "mycdqlabel.h"

NSSJudgeWidget::NSSJudgeWidget( QWidget *parent, bool english )
    : NSSExerciseBase( parent )
{
    m_bEnglish = english;
    m_mode = 0;
    init();
}

NSSJudgeWidget::~NSSJudgeWidget()
{
}

void NSSJudgeWidget::init()
{
    m_pTitle = new MyCDQLabel( m_pContent );
    m_pTitle->setBackgroundColor( white );
    m_pGroup = new QButtonGroup( m_pContent );
    m_pGroup->setFrameStyle( QFrame::NoFrame );
    m_pGroup->setExclusive( false );
    QVBoxLayout *layout = new QVBoxLayout( m_pContent );
    layout->addWidget( m_pTitle );
    layout->addWidget( m_pGroup );
    NMRadioButton *right = new NMRadioButton( m_pGroup, 0 );
    NMRadioButton *wrong = new NMRadioButton( m_pGroup, 0 );
    if ( m_bEnglish ) {
        right->setText( " T " );
        wrong->setText( " F " );
    } else {
        right->setText( tr( "对" ) );
        wrong->setText( tr( "错" ) );
    }
    connect( m_pGroup, SIGNAL( clicked(int) ), this, SLOT( groupClicked(int) ) );
    QHBoxLayout *row = new QHBoxLayout( m_pGroup );
    row->addSpacing( 5 );
    row->addWidget( right );
    row->addStretch();
    row->addWidget( wrong );
    row->addStretch();
    QPalette pal = right->palette();
    pal.setColor( QColorGroup::Background, white );
    pal.setColor( QColorGroup::Foreground, black );
    right->setPalette( pal );
    wrong->setPalette( pal );
    right->setBackgroundColor( white );
    wrong->setBackgroundColor( white );
    right->setFixedWidth( 50 );
    wrong->setFixedWidth( right->width() );
    m_pGroup->setBackgroundColor( white );
}

void NSSJudgeWidget::setContent( void *data )
{
    QString text = ( (STJudge *)data )->title;
    int pos = text.find( '\r' );
    while ( pos != -1 ) {
        text.replace( pos, 1, "<br>" );
        pos = text.find( '\r' );
    }
    m_pTitle->setTextFormat( RichText );
    text = NSSPublic::setImageContent( text, m_pContent );
    m_pTitle->setText( tr( text.latin1() ) );
}

// RE: not called.
void NSSJudgeWidget::setParse( const QString &, const QString &parse )
{
    m_parse = parse;
}

void NSSJudgeWidget::groupClicked( int id )
{
    m_userAnswer = QString::number( id );
    NSSExerciseBase::saveAnswerFile();
}

void NSSJudgeWidget::setUserAnswer( const QString &answer )
{
    m_userAnswer = answer;
    setSelectedBtn( answer );
}

void NSSJudgeWidget::setSelectedBtn( QString answer )
{
    if ( answer.length() == 0 )
        return;
    if ( answer.toInt() == 0 )
        ( (QRadioButton *)m_pGroup->find( 0 ) )->setChecked( true );
    else
        ( (QRadioButton *)m_pGroup->find( 1 ) )->setChecked( true );
}

int NSSJudgeWidget::calculateScore()
{
    int answer;
    if ( m_bEnglish ) {
        if ( strcmp( m_parseAnswer.stripWhiteSpace().latin1(), "T" ) == 0 )
            answer = 0;
        else
            answer = 1;
    } else {
        if ( strcmp( m_parseAnswer.stripWhiteSpace().latin1(), "正确" ) == 0 )
            answer = 0;
        else
            answer = 1;
    }
    if ( m_userAnswer != "" && m_userAnswer.toInt() == answer )
        return m_fullScore;
    return 0;
}

void NSSJudgeWidget::setExamEnabled( bool on )
{
    int n = m_pGroup->count();
    for ( int i = 0; i < n; i++ )
        m_pGroup->find( i )->setEnabled( on );
}
