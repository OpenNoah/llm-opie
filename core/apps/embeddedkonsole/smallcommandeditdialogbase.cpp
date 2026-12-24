// smallcommandeditdialogbase.cpp
// RE: vendor: no longer made from the .ui file: based on NMQDialog and laid
// out for the 320x240 screen, so this is a source file of its own.
#include "smallcommandeditdialogbase.h"

#include <qlabel.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qlayout.h>
#include <qvariant.h>
#include <qtooltip.h>
#include <qwhatsthis.h>

editCommandBase::editCommandBase( QWidget* parent,  const char* name, bool modal, WFlags fl )
    : NMQDialog( parent, name, modal, fl )
{
    if ( !name )
	setName( "editCommandBase" );
    resize( 222, 100 );
    setCaption( QObject::tr( "Add command" ) );

    TextLabel = new QLabel( this, "TextLabel" );
    TextLabel->setGeometry( QRect( 10, 10, 151, 20 ) );
    TextLabel->setText( QObject::tr( "Enter command to add:" ) );

    commandEdit = new QLineEdit( this, "commandEdit" );
    commandEdit->setGeometry( QRect( 10, 35, 201, 22 ) );

    okButton = new QPushButton( QObject::tr( "OK" ), this );
    okButton->setGeometry( 40, 65, 60, 25 );
    connect( okButton, SIGNAL( clicked() ), this, SLOT( accept() ) );

    cancelButton = new QPushButton( QObject::tr( "Cancel" ), this );
    cancelButton->setGeometry( 130, 65, 60, 25 );
    connect( cancelButton, SIGNAL( clicked() ), this, SLOT( close() ) );
}
