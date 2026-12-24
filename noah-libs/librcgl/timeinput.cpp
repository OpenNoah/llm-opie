#include <qlabel.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include "timeedit.h"
#include "timeinput.h"

TimeInput::TimeInput( MyTime &start, MyTime &end, QWidget *parent, char *name )
    : NMQDialog( parent, name, TRUE, WStyle_Customize | WStyle_DialogBorder, TRUE ),
      m_unused2( 0 ), m_unused3( 0 )
{
    clearWFlags( WStyle_ContextHelp );
    m_start = new TimeEditor( this );
    m_start->setTime( start );
    m_end = new TimeEditor( this );
    m_end->setTime( end );
    createChildWidget();
    layoutChildWidget();
    connect( m_ok, SIGNAL(clicked()), this, SLOT(accept()) );
    connect( m_cancel, SIGNAL(clicked()), this, SLOT(reject()) );
}

TimeInput::~TimeInput()
{
    delete m_startLabel;
    delete m_start;
    delete m_endLabel;
    delete m_end;
    delete m_ok;
    delete m_cancel;
    delete m_startBox;
    delete m_endBox;
    delete m_buttonBox;
    delete m_layout;
}

void TimeInput::createChildWidget()
{
    m_startLabel = new QLabel( tr( "start time" ), this );
    m_startLabel->setAlignment( AlignCenter );
    m_endLabel = new QLabel( tr( "end time" ), this );
    m_endLabel->setAlignment( AlignCenter );
    m_ok = new QPushButton( tr( "&OK" ), this );
    m_cancel = new QPushButton( tr( "&Cancel" ), this );
    m_startBox = new QHBoxLayout();
    m_endBox = new QHBoxLayout();
    m_buttonBox = new QHBoxLayout();
    m_buttonBox->setAlignment( AlignCenter );
    m_layout = new QVBoxLayout( this, 11, 14 );
}

void TimeInput::layoutChildWidget()
{
    m_startBox->addWidget( m_startLabel );
    m_startBox->addWidget( m_start );
    m_endBox->addWidget( m_endLabel );
    m_endBox->addWidget( m_end );
    m_buttonBox->addWidget( m_ok );
    m_buttonBox->addWidget( m_cancel );
    m_layout->addLayout( m_startBox );
    m_layout->addLayout( m_endBox );
    m_layout->addLayout( m_buttonBox );
}

MyTime TimeInput::startTime()
{
    return m_start->time();
}

MyTime TimeInput::endTime()
{
    return m_end->time();
}

void TimeInput::keyPressEvent( QKeyEvent *e )
{
if ( e->key() == Key_Prior )
        focusNextPrevChild( FALSE );
    else if ( e->key() == Key_Next )
        focusNextPrevChild( TRUE );
    else if ( e->key() == Key_Return )
        close();
    else
        QDialog::keyPressEvent( e );
}
