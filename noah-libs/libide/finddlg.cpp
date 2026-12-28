#include <qhbox.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include "finddlg.h"

FindDlg::FindDlg( QWidget *parent, const char *name )
    : NMQDialog( parent, name, true, 0, true )
{
    QVBoxLayout *layout = new QVBoxLayout( this, 0, -1, "vbox" );
    m_text = new QLineEdit( this );
    m_case = new QCheckBox( tr( "Match Case" ), this );
    layout->addWidget( m_text );
    layout->addWidget( m_case );

    QHBox *buttons = new QHBox( this );
    buttons->setMaximumWidth( 200 );
    QPushButton *search = new QPushButton( tr( "Search" ), buttons );
    search->setDefault( true );
    QPushButton *cancel = new QPushButton( tr( "Cancel" ), buttons );
    connect( search, SIGNAL( clicked() ), this, SLOT( verify() ) );
    connect( cancel, SIGNAL( clicked() ), this, SLOT( reject() ) );
    layout->addWidget( buttons );
    setCaption( tr( "Find" ) );
}

int FindDlg::exec()
{
    return NMQDialog::exec( false );
}

void FindDlg::verify()
{
    accept();
}
