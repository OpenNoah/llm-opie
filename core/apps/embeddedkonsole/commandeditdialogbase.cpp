// commandeditdialogbase.cpp
// RE: vendor: no longer made from the .ui file: based on NMQDialog and laid
// out for the 320x240 screen, so this is a source file of its own.
#include "commandeditdialogbase.h"

#include <qheader.h>
#include <qlabel.h>
#include <qlistview.h>
#include <qtoolbutton.h>
#include "playlistselection.h"
#include <qlayout.h>
#include <qvariant.h>
#include <qtooltip.h>
#include <qwhatsthis.h>

CmdEditDlgBase::CmdEditDlgBase( QWidget* parent,  const char* name, bool modal, WFlags fl )
    : NMQDialog( parent, name, modal, fl )
{
    if ( !name )
	setName( "CmdEditDlgBase" );
    resize( 239, 306 );
    setCaption( QObject::tr( "Commands" ) );

    TextLabel1 = new QLabel( this, "TextLabel1" );
    TextLabel1->setText( QObject::tr( "<B>Commands</B>:" ) );

    TextLabel1_2 = new QLabel( this, "TextLabel1_2" );
    TextLabel1_2->setText( QObject::tr( "<B>Suggested Commands</B>:" ) );

    labelLayout = new QHBoxLayout;
    labelLayout->addWidget( TextLabel1 );
    labelLayout->addWidget( TextLabel1_2 );

    buttonLayout = new QVBoxLayout;
    buttonLayout->setSpacing( 4 );
    buttonLayout->setMargin( 0 );

    ToolButton1 = new QToolButton( this, "ToolButton1" );
    ToolButton1->setSizePolicy( QSizePolicy( (QSizePolicy::SizeType)0, (QSizePolicy::SizeType)0, ToolButton1->sizePolicy().hasHeightForWidth() ) );
    ToolButton1->setMinimumSize( QSize( 20, 20 ) );
    buttonLayout->addWidget( ToolButton1 );

    ToolButton2 = new QToolButton( this, "ToolButton2" );
    ToolButton2->setSizePolicy( QSizePolicy( (QSizePolicy::SizeType)0, (QSizePolicy::SizeType)0, ToolButton2->sizePolicy().hasHeightForWidth() ) );
    ToolButton2->setMinimumSize( QSize( 20, 20 ) );
    buttonLayout->addWidget( ToolButton2 );

    ToolButton3 = new QToolButton( this, "ToolButton3" );
    ToolButton3->setSizePolicy( QSizePolicy( (QSizePolicy::SizeType)0, (QSizePolicy::SizeType)0, ToolButton3->sizePolicy().hasHeightForWidth() ) );
    ToolButton3->setMinimumSize( QSize( 20, 20 ) );
    buttonLayout->addWidget( ToolButton3 );

    ToolButton4 = new QToolButton( this, "ToolButton4" );
    ToolButton4->setSizePolicy( QSizePolicy( (QSizePolicy::SizeType)0, (QSizePolicy::SizeType)0, ToolButton4->sizePolicy().hasHeightForWidth() ) );
    ToolButton4->setMinimumSize( QSize( 20, 20 ) );
    buttonLayout->addWidget( ToolButton4 );

    ToolButton5 = new QToolButton( this, "ToolButton5" );
    ToolButton5->setSizePolicy( QSizePolicy( (QSizePolicy::SizeType)0, (QSizePolicy::SizeType)0, ToolButton5->sizePolicy().hasHeightForWidth() ) );
    ToolButton5->setMinimumSize( QSize( 20, 20 ) );
    buttonLayout->addWidget( ToolButton5 );

    m_PlayListSelection = new PlayListSelection( this, "m_PlayListSelection" );
    m_PlayListSelection->setSizePolicy( QSizePolicy( (QSizePolicy::SizeType)7, (QSizePolicy::SizeType)7, m_PlayListSelection->sizePolicy().hasHeightForWidth() ) );
    m_PlayListSelection->setMaximumSize( QSize( 32767, 32767 ) );

    m_SuggestedCommandList = new QListView( this, "m_SuggestedCommandList" );
    m_SuggestedCommandList->setSizePolicy( QSizePolicy( (QSizePolicy::SizeType)7, (QSizePolicy::SizeType)7, m_SuggestedCommandList->sizePolicy().hasHeightForWidth() ) );

    listLayout = new QHBoxLayout;
    listLayout->setSpacing( 4 );
    listLayout->setMargin( 0 );
    listLayout->addWidget( m_PlayListSelection );
    listLayout->addLayout( buttonLayout );
    listLayout->addWidget( m_SuggestedCommandList );

    mainLayout = new QVBoxLayout( this );
    mainLayout->setSpacing( 4 );
    mainLayout->setMargin( 4 );
    mainLayout->addLayout( labelLayout );
    mainLayout->addLayout( listLayout );
}
