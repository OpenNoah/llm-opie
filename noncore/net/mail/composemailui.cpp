/* The form ComposeMailUI. np1501: taken out of Qt Designer and laid out for a 320x240 screen; composemailui.ui is no longer used. */
#include "composemailui.h"

#include <qcheckbox.h>
#include <qcombobox.h>
#include <qheader.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qlistview.h>
#include <qmultilineedit.h>
#include <qpushbutton.h>
#include <qtabwidget.h>
#include <qwidget.h>
#include <qlayout.h>
#include <qvariant.h>
#include <qtooltip.h>
#include <qwhatsthis.h>

/* 
 *  Constructs a ComposeMailUI which is a child of 'parent', with the 
 *  name 'name' and widget flags set to 'f' 
 *
 *  The dialog will by default be modeless, unless you set 'modal' to
 *  TRUE to construct a modal dialog.
 */
ComposeMailUI::ComposeMailUI( QWidget* parent,  const char* name, bool modal, WFlags fl )
    : QDialog( parent, name, modal, fl )
{
    if ( !name )
	setName( "ComposeMailUI" );
    setFixedSize( 320, 220 ); 
    setCaption( tr( "Compose Message" ) );
    ComposeMailUILayout = new QVBoxLayout( this ); 
    ComposeMailUILayout->setSpacing( 0 );
    ComposeMailUILayout->setMargin( 0 );

    Layout4 = new QGridLayout; 
    Layout4->setSpacing( 0 );
    Layout4->setMargin( 0 );

    checkBoxLater = new QCheckBox( this, "checkBoxLater" );
    checkBoxLater->setText( tr( "send later" ) );

    Layout4->addWidget( checkBoxLater, 0, 0 );

    accountLabel = new QLabel( this, "accountLabel" );
    accountLabel->setText( tr( "use:" ) );

    Layout4->addWidget( accountLabel, 0, 1 );

    smtpAccountBox = new QComboBox( FALSE, this, "smtpAccountBox" );
    smtpAccountBox->setSizePolicy( QSizePolicy( (QSizePolicy::SizeType)3, (QSizePolicy::SizeType)0, smtpAccountBox->sizePolicy().hasHeightForWidth() ) );
    accountLabel->hide();
    smtpAccountBox->hide();

    Layout4->addWidget( smtpAccountBox, 0, 2 );
    ComposeMailUILayout->addLayout( Layout4 );

    tabWidget = new QTabWidget( this, "tabWidget" );

    mailTab = new QWidget( tabWidget, "mailTab" );
    mailTabLayout = new QVBoxLayout( mailTab ); 
    mailTabLayout->setSpacing( 0 );
    mailTabLayout->setMargin( 0 );

    Layout10 = new QGridLayout; 
    Layout10->setSpacing( 0 );
    Layout10->setMargin( 0 );

    Layout9 = new QGridLayout; 
    Layout9->setSpacing( 0 );
    Layout9->setMargin( 0 );

    fromBox = new QComboBox( FALSE, mailTab, "fromBox" );
    fromBox->setSizePolicy( QSizePolicy( (QSizePolicy::SizeType)3, (QSizePolicy::SizeType)0, fromBox->sizePolicy().hasHeightForWidth() ) );
    fromBox->setEditable( TRUE );
    fromBox->setDuplicatesEnabled( FALSE );

    Layout9->addWidget( fromBox, 0, 1 );

    senderNameEdit = new QLineEdit( mailTab, "senderNameEdit" );
    senderNameEdit->setSizePolicy( QSizePolicy( (QSizePolicy::SizeType)0, (QSizePolicy::SizeType)0, senderNameEdit->sizePolicy().hasHeightForWidth() ) );
    senderNameEdit->setMinimumSize( QSize( 70, 0 ) );
    senderNameEdit->setMaximumSize( QSize( 70, 32767 ) );

    Layout9->addWidget( senderNameEdit, 0, 0 );

    Layout10->addLayout( Layout9, 0, 1 );

    subjectLine = new QLineEdit( mailTab, "subjectLine" );
    subjectLine->setSizePolicy( QSizePolicy( (QSizePolicy::SizeType)3, (QSizePolicy::SizeType)0, subjectLine->sizePolicy().hasHeightForWidth() ) );

    Layout10->addWidget( subjectLine, 2, 1 );

    toLine = new QLineEdit( mailTab, "toLine" );
    toLine->setSizePolicy( QSizePolicy( (QSizePolicy::SizeType)3, (QSizePolicy::SizeType)0, toLine->sizePolicy().hasHeightForWidth() ) );

    Layout10->addWidget( toLine, 1, 1 );

    subjectLabel = new QLabel( mailTab, "subjectLabel" );
    subjectLabel->setText( tr( "Subject" ) );

    Layout10->addWidget( subjectLabel, 2, 0 );

    fromLabel = new QLabel( mailTab, "fromLabel" );
    fromLabel->setText( tr( "From" ) );

    Layout10->addWidget( fromLabel, 0, 0 );

    toButton = new QPushButton( mailTab, "toButton" );
    toButton->setText( tr( "To" ) );

    Layout10->addWidget( toButton, 1, 0 );
    mailTabLayout->addLayout( Layout10 );

    message = new QMultiLineEdit( mailTab, "message" );
    mailTabLayout->addWidget( message );
    tabWidget->insertTab( mailTab, tr( "Mail" ) );

    optionsTab = new QWidget( tabWidget, "optionsTab" );
    optionsTabLayout = new QGridLayout( optionsTab ); 
    optionsTabLayout->setSpacing( 0 );
    optionsTabLayout->setMargin( 0 );

    replyButton = new QPushButton( optionsTab, "replyButton" );
    replyButton->setText( tr( "Reply-To" ) );

    optionsTabLayout->addWidget( replyButton, 3, 0 );

    bccButton = new QPushButton( optionsTab, "bccButton" );
    bccButton->setText( tr( "BCC" ) );

    optionsTabLayout->addWidget( bccButton, 2, 0 );

    ccLine = new QLineEdit( optionsTab, "ccLine" );

    optionsTabLayout->addWidget( ccLine, 1, 1 );

    bccLine = new QLineEdit( optionsTab, "bccLine" );

    optionsTabLayout->addWidget( bccLine, 2, 1 );

    replyLine = new QLineEdit( optionsTab, "replyLine" );

    optionsTabLayout->addWidget( replyLine, 3, 1 );

    sigMultiLine = new QMultiLineEdit( optionsTab, "sigMultiLine" );

    optionsTabLayout->addMultiCellWidget( sigMultiLine, 6, 6, 0, 1 );

    sigLabel = new QLabel( optionsTab, "sigLabel" );
    sigLabel->setText( tr( "Signature" ) );

    optionsTabLayout->addWidget( sigLabel, 5, 0 );
    QSpacerItem* spacer = new QSpacerItem( 20, 20, QSizePolicy::Minimum, QSizePolicy::Expanding );
    optionsTabLayout->addItem( spacer, 4, 0 );

    ccButton = new QPushButton( optionsTab, "ccButton" );
    ccButton->setText( tr( "CC" ) );

    optionsTabLayout->addWidget( ccButton, 1, 0 );
    tabWidget->insertTab( optionsTab, tr( "Options" ) );

    attachTab = new QWidget( tabWidget, "attachTab" );
    attachTabLayout = new QGridLayout( attachTab ); 
    attachTabLayout->setSpacing( 0 );
    attachTabLayout->setMargin( 0 );

    attList = new QListView( attachTab, "attList" );
    attList->setSelectionMode( QListView::Single );
    attList->setAllColumnsShowFocus( TRUE );
    attList->setShowSortIndicator( TRUE );

    attachTabLayout->addMultiCellWidget( attList, 0, 0, 0, 2 );

    deleteButton = new QPushButton( attachTab, "deleteButton" );
    deleteButton->setText( tr( "Delete File" ) );

    attachTabLayout->addWidget( deleteButton, 1, 2 );

    addButton = new QPushButton( attachTab, "addButton" );
    addButton->setText( tr( "Add File" ) );

    attachTabLayout->addWidget( addButton, 1, 0 );
    tabWidget->insertTab( attachTab, tr( "Attachment" ) );
    ComposeMailUILayout->addWidget( tabWidget );

    // tab order
    setTabOrder( fromBox, toButton );
    setTabOrder( toButton, toLine );
    setTabOrder( toLine, subjectLine );
    setTabOrder( subjectLine, message );
    setTabOrder( message, tabWidget );
    setTabOrder( tabWidget, ccButton );
    setTabOrder( ccButton, ccLine );
    setTabOrder( ccLine, bccButton );
    setTabOrder( bccButton, bccLine );
    setTabOrder( bccLine, replyButton );
    setTabOrder( replyButton, replyLine );
    setTabOrder( replyLine, sigMultiLine );
    setTabOrder( sigMultiLine, attList );
    setTabOrder( attList, addButton );
    setTabOrder( addButton, deleteButton );
}

/*  
 *  Destroys the object and frees any allocated resources
 */
ComposeMailUI::~ComposeMailUI()
{
    // no need to delete child widgets, Qt does it all for us
}
