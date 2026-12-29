#include <config.h>
#if defined(ENABLE_BOOKMARKS)
#include <klocale.h>   
/****************************************************************************
** Form implementation generated from reading ui file '../../../../src/kdenox/konq-embed/src/bookmarkedit.ui'
**
** Created: Mon Mar 11 10:36:22 2002
**      by:  The User Interface Compiler (uic)
**
** WARNING! All changes made in this file will be lost!
****************************************************************************/
#include "bookmarkedit.h"    

#include <qlabel.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qlayout.h>
#include <qvariant.h>
#include <qtooltip.h>
#include <qwhatsthis.h>
#include "gbkstring.h"            // vendor:
#include <qpe/qpeapplication.h>   // vendor:
#include <qpe/global.h>           // vendor:
#include <qpe/qcopenvelope_qws.h> // vendor:

/* 
 *  Constructs a BookmarkEditBase which is a child of 'parent', with the 
 *  name 'name' and widget flags set to 'f' 
 *
 *  The dialog will by default be modeless, unless you set 'modal' to
 *  TRUE to construct a modal dialog.
 */
BookmarkEditBase::BookmarkEditBase( QWidget* parent,  const char* name, bool modal, WFlags fl )
    : NMQDialog( parent, name, modal, fl )
{
    clearWFlags( WStyle_Minimize | WStyle_ContextHelp ); // vendor:
    qt_vendor_reserved = FALSE; // vendor: see qwidget.h
    if ( !name )
	setName( "BookmarkEditBase" );
    resize( 289, 232 ); 
    BookmarkEditBaseLayout = new QGridLayout( this ); 
    BookmarkEditBaseLayout->setSpacing( 6 );
    BookmarkEditBaseLayout->setMargin( 11 );

    TextLabel1 = new QLabel( this, "TextLabel1" );
    TextLabel1->setText( GBK( "标签:" ) ); // vendor:

    BookmarkEditBaseLayout->addMultiCellWidget( TextLabel1, 0, 0, 0, 1 );

    title = new QLineEdit( this, "title" );

    BookmarkEditBaseLayout->addMultiCellWidget( title, 1, 1, 0, 3 );

    TextLabel2 = new QLabel( this, "TextLabel2" );
    TextLabel2->setText( GBK( "地址:" ) ); // vendor:

    location = new QLineEdit( this, "location" );

    BookmarkEditBaseLayout->addMultiCellWidget( location, 3, 3, 0, 3 );

    BookmarkEditBaseLayout->addWidget( TextLabel2, 2, 0 );

    okButton = new QPushButton( this, "okButton" );
    okButton->setText( GBK( "确定" ) ); // vendor:

    BookmarkEditBaseLayout->addMultiCellWidget( okButton, 5, 5, 1, 2 );

    cancelButton = new QPushButton( this, "cancelButton" );
    cancelButton->setText( GBK( "取消" ) );

    BookmarkEditBaseLayout->addWidget( cancelButton, 5, 3 );

    QSpacerItem* spacer = new QSpacerItem( 10, 20, QSizePolicy::Expanding, QSizePolicy::Minimum ); // vendor:
    BookmarkEditBaseLayout->addItem( spacer, 5, 0 );
    QSpacerItem* spacer_2 = new QSpacerItem( 20, 20, QSizePolicy::Minimum, QSizePolicy::Expanding );
    BookmarkEditBaseLayout->addItem( spacer_2, 4, 2 );

    // signals and slots connections
    connect( okButton, SIGNAL( clicked() ), this, SLOT( accept() ) );
    connect( cancelButton, SIGNAL( clicked() ), this, SLOT( reject() ) );

    // vendor: the keyboard stays open, the address starts with letters
    QPEApplication::setInputMethodHint( this, QPEApplication::AlwaysOn );
    location->setDefInputMethods( 0x3a1f, 1 );
}

/*  
 *  Destroys the object and frees any allocated resources
 */
BookmarkEditBase::~BookmarkEditBase()
{
    // no need to delete child widgets, Qt does it all for us
}

// vendor: the task bar is shown whenever the dialog is painted
void BookmarkEditBase::paintEvent( QPaintEvent *e )
{
    QCopEnvelope( "QPE/TaskBar", "showTaskBar()" );
    NMQDialog::paintEvent( e );
}

// vendor: the keyboard opens when one of the two fields gets the focus
bool BookmarkEditBase::eventFilter( QObject *o, QEvent *e )
{
    if ( ( o == title || o == location ) && e->type() == QEvent::FocusIn )
    {
        Global::showInputMethod();
        return true;
    }
    if ( o == this && e->type() == QEvent::WindowDeactivate )
    {
        Global::hideInputMethod();
        return true;
    }
    return NMQDialog::eventFilter( o, e );
}

#include "bookmarkedit.moc"
#endif
