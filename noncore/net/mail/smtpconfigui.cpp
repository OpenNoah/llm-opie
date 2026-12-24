/* The form SMTPconfigUI. np1501: taken out of Qt Designer and laid out for a 320x240 screen; smtpconfigui.ui is no longer used. */
#include "smtpconfigui.h"

#include <qcheckbox.h>
#include <qcombobox.h>
#include <qframe.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qlayout.h>
#include <qvariant.h>
#include <qtooltip.h>
#include <qwhatsthis.h>

/* 
 *  Constructs a SMTPconfigUI which is a child of 'parent', with the 
 *  name 'name' and widget flags set to 'f' 
 *
 *  The dialog will by default be modeless, unless you set 'modal' to
 *  TRUE to construct a modal dialog.
 */
SMTPconfigUI::SMTPconfigUI( QWidget* parent,  const char* name, bool modal, WFlags fl )
    : QDialog( parent, name, modal, fl )
{
    if ( !name )
	setName( "SMTPconfigUI" );
    resize( 320, 240 ); 
    setCaption( tr( "Configure SMTP" ) );
    SMTPconfigUILayout = new QVBoxLayout( this ); 
    SMTPconfigUILayout->setSpacing( 3 );
    SMTPconfigUILayout->setMargin( 3 );

    accountLayout = new QHBoxLayout; 
    accountLayout->setSpacing( 6 );
    accountLayout->setMargin( 0 );

    accountLabel = new QLabel( this, "accountLabel" );
    accountLabel->setText( tr( "Account" ) );
    accountLayout->addWidget( accountLabel );

    accountLine = new QLineEdit( this, "accountLine" );
    QToolTip::add(  accountLine, tr( "Name of the Account" ) );
    accountLayout->addWidget( accountLine );

    SMTPconfigUILayout->addLayout( accountLayout );

    line1 = new QFrame( this, "line1" );
    line1->setSizePolicy( QSizePolicy( (QSizePolicy::SizeType)1, (QSizePolicy::SizeType)0, line1->sizePolicy().hasHeightForWidth() ) );
    line1->setFrameStyle( QFrame::HLine | QFrame::Sunken );
    SMTPconfigUILayout->addWidget( line1 );

    serverLayout = new QHBoxLayout; 
    serverLayout->setSpacing( 6 );
    serverLayout->setMargin( 0 );

    serverLabel = new QLabel( this, "serverLabel" );
    serverLabel->setText( tr( "Server" ) );
    serverLayout->addWidget( serverLabel );

    serverLine = new QLineEdit( this, "serverLine" );
    QToolTip::add(  serverLine, tr( "Name of the SMTP Server" ) );
    serverLayout->addWidget( serverLine );

    portLabel = new QLabel( this, "portLabel" );
    portLabel->setText( tr( "Port" ) );
    serverLayout->addWidget( portLabel );

    portLine = new QLineEdit( this, "portLine" );
    QToolTip::add(  portLine, tr( "Port of the SMTP Server" ) );
    serverLayout->addWidget( portLine );

    SMTPconfigUILayout->addLayout( serverLayout );

    secureLayout = new QHBoxLayout; 
    secureLayout->setSpacing( 6 );
    secureLayout->setMargin( 0 );

    TextLabel1 = new QLabel( this, "TextLabel1" );
    TextLabel1->setText( tr( "Use secure sockets:" ) );
    secureLayout->addWidget( TextLabel1 );

    ComboBox1 = new QComboBox( FALSE, this, "ComboBox1" );
    secureLayout->addWidget( ComboBox1 );
    SMTPconfigUILayout->addLayout( secureLayout );

    loginLayout = new QHBoxLayout; 
    loginLayout->setSpacing( 6 );
    loginLayout->setMargin( 0 );

    loginBox = new QCheckBox( this, "loginBox" );
    loginBox->setText( tr( "Use Login" ) );
    loginLayout->addWidget( loginBox );

    CommandEdit = new QLineEdit( this, "CommandEdit" );
    CommandEdit->setText( tr( "ssh $SERVER exec" ) );
    loginLayout->addWidget( CommandEdit );
    SMTPconfigUILayout->addLayout( loginLayout );

    line2 = new QFrame( this, "line2" );
    line2->setSizePolicy( QSizePolicy( (QSizePolicy::SizeType)1, (QSizePolicy::SizeType)0, line2->sizePolicy().hasHeightForWidth() ) );
    line2->setFrameStyle( QFrame::HLine | QFrame::Sunken );
    SMTPconfigUILayout->addWidget( line2 );

    userLayout = new QHBoxLayout; 
    userLayout->setSpacing( 6 );
    userLayout->setMargin( 0 );

    userLabel = new QLabel( this, "userLabel" );
    userLabel->setText( tr( "User" ) );
    userLayout->addWidget( userLabel );

    userLine = new QLineEdit( this, "userLine" );
    userLine->setEnabled( FALSE );
    userLayout->addWidget( userLine );

    passLabel = new QLabel( this, "passLabel" );
    passLabel->setText( tr( "Password" ) );
    userLayout->addWidget( passLabel );

    passLine = new QLineEdit( this, "passLine" );
    passLine->setEnabled( FALSE );
    passLine->setEchoMode( QLineEdit::Password );
    userLayout->addWidget( passLine );

    SMTPconfigUILayout->addLayout( userLayout );

    QSpacerItem* spacer = new QSpacerItem( 20, 20, QSizePolicy::Minimum, QSizePolicy::Expanding );
    SMTPconfigUILayout->addItem( spacer );

    // tab order
    setTabOrder( accountLine, serverLine );
    setTabOrder( serverLine, portLine );
    setTabOrder( portLine, loginBox );
    setTabOrder( loginBox, userLine );
    setTabOrder( userLine, passLine );
}

/*  
 *  Destroys the object and frees any allocated resources
 */
SMTPconfigUI::~SMTPconfigUI()
{
    // no need to delete child widgets, Qt does it all for us
}
