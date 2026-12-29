#include <qlabel.h>
#include <qlayout.h>
#include <qregexp.h>
#include "NSSLinkLabel.h"
#include "NSSPublic.h"
#include "NSSReadingComprehension.h"
#include "NSSThemeHandle.h"
#include "mycdqlabel.h"

NSSReadingComprehension::NSSReadingComprehension( QWidget *parent )
    : NSSExerciseBase( parent )
{
    m_questions.setAutoDelete( true );
    initUI();
}

NSSReadingComprehension::~NSSReadingComprehension()
{
    m_questions.clear();
}

void NSSReadingComprehension::initUI()
{
    setShowCollectButton( false );
    m_pToQuestions = new NSSLinkLabel( m_pContent );
    m_pToQuestions->setBackgroundColor( white );
    m_pText = new MyCDQLabel( m_pContent );
    m_pText->setTextFormat( RichText );
    m_pText->setBackgroundColor( white );
    m_pToText = new NSSLinkLabel( m_pContent );
    m_pToQuestions->setText( QObject::tr( "跳到题目" ), m_pToText );
    m_pToQuestions->setFixedSize( m_pToQuestions->sizeHint() );
    m_pToQuestions->setBackgroundColor( white );
    m_pToText->setText( QObject::tr( "跳到文章" ), m_pToQuestions );
    m_pToText->setFixedSize( m_pToQuestions->sizeHint() );
    m_pToText->setBackgroundColor( white );
    QLabel *title = new QLabel( QObject::tr( "请阅读短文并回答问题" ), m_pContent );
    title->setFixedSize( title->sizeHint() );
    title->setBackgroundColor( white );
    m_pLayout = new QVBoxLayout( m_pContent );
    QHBoxLayout *row = new QHBoxLayout( m_pLayout );
    row->addSpacing( 3 );
    row->addWidget( title, 0, AlignLeft | AlignTop );
    row->addStretch( 10 );
    row->addWidget( m_pToQuestions, 0, AlignRight );
    m_pLayout->addWidget( m_pText );
    m_pLayout->addWidget( m_pToText, 0, AlignRight );
}

void NSSReadingComprehension::setContent( void *data )
{
    STReading *test = (STReading *)data;
    m_questions.clear();
    QString text = test->text;
    text.replace( QRegExp( QString( QChar( '\r' ) ) ), tr( "<br>" ) );
    m_pText->setText( text );
    for ( uint i = 0; i < test->questions.count(); i++ ) {
        NSSExerciseBase *widget = NSSPublic::CreateExerciseByID( test->questions.at( i )->type, m_pContent, test->english );
        if ( widget ) {
            widget->setSaveError( false );
            widget->setContent( test->questions.at( i )->data );
            widget->show();
            m_questions.append( widget );
            m_pLayout->addWidget( widget );
        }
    }
}

void NSSReadingComprehension::setExamWidth( int width )
{
    m_pContent->setFixedWidth( width - 6 );
    for ( NSSExerciseBase *widget = m_questions.first(); widget; widget = m_questions.next() )
        widget->setExamWidth( width - 6 );
}
