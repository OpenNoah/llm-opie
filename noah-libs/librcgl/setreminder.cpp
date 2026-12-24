#include <qcombobox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include "setreminder.h"
#include "timeedit.h"

SetReminder::SetReminder( QWidget *parent, const char *name )
    : NMQDialog( parent, name, TRUE, WStyle_Customize | WStyle_DialogBorder, TRUE )
{
    clearWFlags( WStyle_ContextHelp );
    m_typeLabel = new QLabel( tr( "remind type" ), this );
    m_type = new QComboBox( this );
    m_type->insertItem( tr( "no remind" ) );
    m_type->insertItem( tr( "system ring" ) );
    m_atLabel = new QLabel( tr( "remind at" ), this );
    m_time = new TimeEditor( this );
    m_remindLabel = new QLabel( tr( "remind" ), this );
    m_ok = new QPushButton( tr( "&OK" ), this );
    m_cancel = new QPushButton( tr( "&Cancel" ), this );
    m_typeBox = new QHBoxLayout();
    m_atBox = new QHBoxLayout();
    m_timeBox = new QHBoxLayout();
    m_buttonBox = new QHBoxLayout();
    m_layout = new QVBoxLayout( this, 4, 8 );
    m_typeBox->addWidget( m_typeLabel );
    m_typeBox->addWidget( m_type );
    m_atBox->setAlignment( AlignLeft );
    m_atBox->addWidget( m_atLabel );
    m_timeBox->setAlignment( AlignRight );
    m_timeBox->addWidget( m_time );
    m_time->setSizePolicy( QSizePolicy( QSizePolicy::Minimum, QSizePolicy::Fixed ) );
    m_timeBox->addWidget( m_remindLabel );
    m_buttonBox->setAlignment( AlignCenter );
    m_buttonBox->addWidget( m_ok );
    m_buttonBox->addWidget( m_cancel );
    m_layout->addLayout( m_typeBox );
    m_layout->addLayout( m_atBox );
    m_layout->addLayout( m_timeBox );
    m_layout->addLayout( m_buttonBox );
    connect( m_ok, SIGNAL(clicked()), this, SLOT(accept()) );
    connect( m_cancel, SIGNAL(clicked()), this, SLOT(reject()) );
    connect( m_type, SIGNAL(activated(int)), this, SLOT(remindSelect(int)) );
}

SetReminder::~SetReminder()
{
    delete m_typeLabel;
    delete m_type;
    delete m_atLabel;
    delete m_time;
    delete m_remindLabel;
    delete m_ok;
    delete m_cancel;
    delete m_typeBox;
    delete m_atBox;
    delete m_timeBox;
    delete m_buttonBox;
    delete m_layout;
}

MyTime SetReminder::time()
{
    if ( m_type->currentItem() == 0 )
        return MyTime( 0, 0, 0 );
    return MyTime( m_time->time().hour(), m_time->time().minute(), 1 );
}

void SetReminder::setTime( MyTime time )
{
    // RE: vendor bug: always "system ring", also without a reminder
    m_type->setCurrentItem( 1 );
    if ( time.second() > 0 )
        m_time->setTime( time );
    m_time->setEnabled( TRUE );
}

void SetReminder::remindSelect( int index )
{
    m_time->setEnabled( index == 1 );
}
