#include <qlayout.h>
#include "NSSLineBase.h"
#include "NSSLineWidget.h"
#include "NSSThemeHandle.h"
#include "mycdqlabel.h"

NSSLineBase::NSSLineBase( int type, QWidget *parent )
    : NSSExerciseBase( parent )
{
    m_lineType = type;
    m_mode = 0;
    initUI();
}

NSSLineBase::~NSSLineBase()
{
    if ( m_pTitle )
        delete m_pTitle;
    if ( m_pLines )
        delete m_pLines;
}

void NSSLineBase::initUI()
{
    m_pTitle = 0;
    m_pLines = 0;
    m_pTitle = new MyCDQLabel( m_pContent );
    m_pTitle->setBackgroundColor( white );
    m_pLines = new NSSLineWidget( m_lineType, m_pContent );
    QVBoxLayout *layout = new QVBoxLayout( m_pContent );
    layout->addWidget( m_pTitle );
    layout->addSpacing( 10 );
    layout->addWidget( m_pLines );
    connect( m_pLines, SIGNAL( lineClicked() ), this, SLOT( setAnswer() ) );
}

void NSSLineBase::setContent( void *data )
{
    STLineTest *test = (STLineTest *)data;
    QString title = test->title;
    m_pTitle->setText( tr( title.latin1() ) );
    m_pLines->setContent( test );
}

void NSSLineBase::setAnswer()
{
    m_userAnswer = "";
    QStringList list = m_pLines->getAnswerList();
    m_userAnswer = list.join( ";" );
    NSSExerciseBase::saveAnswerFile();
}

void NSSLineBase::setUserAnswer( const QString &answer )
{
    m_userAnswer = answer;
    QStringList list = QStringList::split( ";", answer );
    m_pLines->setAnswerLine( list );
}

int NSSLineBase::calculateScore()
{
    return m_pLines->getScore( m_fullScore );
}

void NSSLineBase::setExamEnabled( bool on )
{
    m_pLines->setLineEnabled( on );
}
