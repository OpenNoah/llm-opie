/* The form IMAPconfigUI. np1501: taken out of Qt Designer and laid out for a 320x240 screen; imapconfigui.ui is no longer used. */
#include "imapconfigui.h"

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
 *  Constructs a IMAPconfigUI which is a child of 'parent', with the 
 *  name 'name' and widget flags set to 'f' 
 *
 *  The dialog will by default be modeless, unless you set 'modal' to
 *  TRUE to construct a modal dialog.
 */
IMAPconfigUI::IMAPconfigUI( QWidget* parent,  const char* name, bool modal, WFlags fl )
    : QDialog( parent, name, modal, fl )
{
    if ( !name )
	setName( "IMAPconfigUI" );
    resize( 320, 240 ); 
    setCaption( tr( "Configure IMAP" ) );
    IMAPconfigUILayout = new QVBoxLayout( this ); 
    IMAPconfigUILayout->setSpacing( 3 );
    IMAPconfigUILayout->setMargin( 3 );

    accountLayout = new QHBoxLayout; 
    accountLayout->setSpacing( 6 );
    accountLayout->setMargin( 0 );

    accountLabel = new QLabel( this, "accountLabel" );
    accountLabel->setText( tr( "Account" ) );
    accountLayout->addWidget( accountLabel );

    accountLine = new QLineEdit( this, "accountLine" );
    QToolTip::add(  accountLine, tr( "Name of the Account" ) );
    accountLayout->addWidget( accountLine );

    IMAPconfigUILayout->addLayout( accountLayout );

    line1 = new QFrame( this, "line1" );
    line1->setFrameStyle( QFrame::HLine | QFrame::Sunken );
    IMAPconfigUILayout->addWidget( line1 );

    serverLayout = new QHBoxLayout; 
    serverLayout->setSpacing( 6 );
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

    IMAPconfigUILayout->addLayout( serverLayout );

    secureLayout = new QHBoxLayout; 
    secureLayout->setSpacing( 6 );
    secureLayout->setMargin( 0 );

    TextLabel1 = new QLabel( this, "TextLabel1" );
    TextLabel1->setText( tr( "Use secure sockets:" ) );
    secureLayout->addWidget( TextLabel1 );

    ComboBox1 = new QComboBox( FALSE, this, "ComboBox1" );
    secureLayout->addWidget( ComboBox1 );
    IMAPconfigUILayout->addLayout( secureLayout );

    CommandEdit = new QLineEdit( this, "CommandEdit" );
    CommandEdit->setText( tr( "ssh $SERVER exec" ) );
    IMAPconfigUILayout->addWidget( CommandEdit );
    QSpacerItem* spacer = new QSpacerItem( 20, 20, QSizePolicy::Minimum, QSizePolicy::Expanding );
    IMAPconfigUILayout->addItem( spacer );

    line2 = new QFrame( this, "line2" );
    line2->setEnabled( TRUE );
    line2->setCaption( tr( "" ) );
    line2->setFrameStyle( QFrame::HLine | QFrame::Sunken );
    IMAPconfigUILayout->addWidget( line2 );

    userLayout = new QHBoxLayout; 
    userLayout->setSpacing( 6 );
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

    IMAPconfigUILayout->addLayout( userLayout );

    Line3 = new QFrame( this, "Line3" );
    Line3->setFrameStyle( QFrame::HLine | QFrame::Sunken );
    IMAPconfigUILayout->addWidget( Line3 );

    prefixLayout = new QHBoxLayout; 
    prefixLayout->setSpacing( 6 );
    prefixLayout->setMargin( 0 );

    prefixLabel = new QLabel( this, "prefixLabel" );
    prefixLabel->setText( tr( "Prefix" ) );
    prefixLayout->addWidget( prefixLabel );

    prefixLabel->hide();

    prefixLine = new QLineEdit( this, "prefixLine" );
    prefixLayout->addWidget( prefixLine );

    prefixLine->hide();
    IMAPconfigUILayout->addLayout( prefixLayout );

    // tab order
    setTabOrder( accountLine, serverLine );
    setTabOrder( serverLine, portLine );
    setTabOrder( portLine, userLine );
    setTabOrder( userLine, passLine );
}

/*  
 *  Destroys the object and frees any allocated resources
 */
IMAPconfigUI::~IMAPconfigUI()
{
    // no need to delete child widgets, Qt does it all for us
}
