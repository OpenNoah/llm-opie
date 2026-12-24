/* The form POP3configUI. np1501: taken out of Qt Designer and laid out for a 320x240 screen; pop3configui.ui is no longer used. */
#include "pop3configui.h"

#include <qcheckbox.h>
#include <qcombobox.h>
#include <qframe.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qspinbox.h>
#include <qlayout.h>
#include <qvariant.h>
#include <qtooltip.h>
#include <qwhatsthis.h>

/* 
 *  Constructs a POP3configUI which is a child of 'parent', with the 
 *  name 'name' and widget flags set to 'f' 
 *
 *  The dialog will by default be modeless, unless you set 'modal' to
 *  TRUE to construct a modal dialog.
 */
POP3configUI::POP3configUI( QWidget* parent,  const char* name, bool modal, WFlags fl )
    : QDialog( parent, name, modal, fl )
{
    if ( !name )
	setName( "POP3configUI" );
    resize( 320, 240 ); 
    setCaption( tr( "Configure POP3" ) );
    POP3configUILayout = new QVBoxLayout( this ); 
    POP3configUILayout->setSpacing( 1 );
    POP3configUILayout->setMargin( 1 );

    accountLayout = new QHBoxLayout; 
    accountLayout->setSpacing( 1 );
    accountLayout->setMargin( 0 );

    accountLabel = new QLabel( this, "accountLabel" );
    accountLabel->setText( tr( "Account" ) );
    accountLayout->addWidget( accountLabel );

    accountLine = new QLineEdit( this, "accountLine" );
    QToolTip::add(  accountLine, tr( "Name of the Account" ) );
    accountLayout->addWidget( accountLine );

    POP3configUILayout->addLayout( accountLayout );

    line1 = new QFrame( this, "line1" );
    line1->setFrameStyle( QFrame::HLine | QFrame::Sunken );
    POP3configUILayout->addWidget( line1 );

    serverLayout = new QHBoxLayout; 
    serverLayout->setSpacing( 1 );
    serverLayout->setMargin( 0 );

    serverLabel = new QLabel( this, "serverLabel" );
    serverLabel->setText( tr( "Server" ) );
    serverLayout->addWidget( serverLabel );

    serverLine = new QLineEdit( this, "serverLine" );
    serverLayout->addWidget( serverLine );

    portLabel = new QLabel( this, "portLabel" );
    portLabel->setText( tr( "Port" ) );
    serverLayout->addWidget( portLabel );

    portLine = new QLineEdit( this, "portLine" );
    serverLayout->addWidget( portLine );

    POP3configUILayout->addLayout( serverLayout );

    secureLayout = new QHBoxLayout; 
    secureLayout->setSpacing( 1 );
    secureLayout->setMargin( 0 );

    TextLabel1 = new QLabel( this, "TextLabel1" );
    TextLabel1->setText( tr( "Use secure sockets:" ) );
    secureLayout->addWidget( TextLabel1 );

    ComboBox1 = new QComboBox( FALSE, this, "ComboBox1" );
    secureLayout->addWidget( ComboBox1 );
    POP3configUILayout->addLayout( secureLayout );

    CommandEdit = new QLineEdit( this, "CommandEdit" );
    CommandEdit->setText( tr( "ssh $SERVER exec imapd" ) );
    POP3configUILayout->addWidget( CommandEdit );

    userLayout = new QHBoxLayout; 
    userLayout->setSpacing( 1 );
    userLayout->setMargin( 0 );

    userLabel = new QLabel( this, "userLabel" );
    userLabel->setText( tr( "User" ) );
    userLayout->addWidget( userLabel );

    userLine = new QLineEdit( this, "userLine" );
    userLayout->addWidget( userLine );

    passLabel = new QLabel( this, "passLabel" );
    passLabel->setText( tr( "Password" ) );
    userLayout->addWidget( passLabel );

    passLine = new QLineEdit( this, "passLine" );
    passLine->setEchoMode( QLineEdit::Password );
    userLayout->addWidget( passLine );

    POP3configUILayout->addLayout( userLayout );

    line2 = new QFrame( this, "line2" );
    line2->setFrameStyle( QFrame::HLine | QFrame::Sunken );
    POP3configUILayout->addWidget( line2 );

    m_CheckSize = new QCheckBox( this, "m_CheckSize" );
    m_CheckSize->setText( tr( "ask before downloading large mails" ) );
    POP3configUILayout->addWidget( m_CheckSize );

    sizeLayout = new QHBoxLayout; 
    sizeLayout->setSpacing( 1 );
    sizeLayout->setMargin( 0 );

    m_MailLimitLabel = new QLabel( this, "m_MailLimitLabel" );
    m_MailLimitLabel->setText( tr( "Large mail size (kb):" ) );
    sizeLayout->addWidget( m_MailLimitLabel );

    m_MailLimitBox = new QSpinBox( this, "m_MailLimitBox" );
    m_MailLimitBox->setSuffix( tr( " kB" ) );
    m_MailLimitBox->setMaxValue( 5120 );
    m_MailLimitBox->setMinValue( 1 );
    sizeLayout->addWidget( m_MailLimitBox );
    POP3configUILayout->addLayout( sizeLayout );

    // tab order
    setTabOrder( accountLine, serverLine );
    setTabOrder( serverLine, portLine );
    setTabOrder( portLine, ComboBox1 );
    setTabOrder( ComboBox1, CommandEdit );
    setTabOrder( CommandEdit, userLine );
    setTabOrder( userLine, passLine );
    setTabOrder( passLine, m_CheckSize );
    setTabOrder( m_CheckSize, m_MailLimitBox );
}

/*  
 *  Destroys the object and frees any allocated resources
 */
POP3configUI::~POP3configUI()
{
    // no need to delete child widgets, Qt does it all for us
}
