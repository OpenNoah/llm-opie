#include <qhbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include "addtooldlg.h"

AddToolDlg::AddToolDlg( QWidget *parent, const char *name )
    : NMQDialog( parent, name, true, 0, true )
{
    m_alias = 0;
    m_tool = 0;
    QVBoxLayout *layout = new QVBoxLayout( this, 0, -1, "vbox" );
    m_tool = new QLineEdit( this );
    m_alias = new QLineEdit( this );
    layout->addWidget( new QLabel( tr( "Tool" ), this ) );
    layout->addWidget( m_tool );
    layout->addWidget( new QLabel( tr( "Menu Alias" ), this ) );
    layout->addWidget( m_alias );

    QHBox *buttons = new QHBox( this );
    buttons->setMaximumWidth( 200 );
    QPushButton *add = new QPushButton( tr( "Add" ), buttons );
    add->setDefault( true );
    QPushButton *cancel = new QPushButton( tr( "Cancel" ), buttons );
    connect( add, SIGNAL( clicked() ), this, SLOT( verify() ) );
    connect( cancel, SIGNAL( clicked() ), this, SLOT( reject() ) );
    layout->addWidget( buttons );
    setCaption( tr( "Add Tool" ) );
}

void AddToolDlg::verify()
{
    if ( m_tool->text() == "" ) {
        QMessageBox::information( this, tr( "Missing Tool" ), tr( "You must enter the name of this tool." ) );
        m_tool->setFocus();
    } else if ( m_alias->text() == "" ) {
        QMessageBox::information( this, tr( "Missing Alias" ), tr( "You must enter a menu alias for this tool." ) );
        m_alias->setFocus();
    } else
        accept();
}

int AddToolDlg::exec()
{
    return NMQDialog::exec( false );
}
