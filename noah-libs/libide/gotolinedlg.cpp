#include <qhbox.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include <qvalidator.h>
#include "gotolinedlg.h"

GotoLineDlg::GotoLineDlg( QWidget *parent, const char *name )
    : NMQDialog( parent, name, true, 0, true )
{
    QVBoxLayout *layout = new QVBoxLayout( this, 0, 1, "vbox" );
    m_line = new QLineEdit( this );
    QIntValidator *validator = new QIntValidator( m_line );
    m_line->setValidator( validator );
    layout->addWidget( m_line );

    QHBox *buttons = new QHBox( this );
    buttons->setMaximumWidth( 200 );
    QPushButton *ok = new QPushButton( tr( "OK" ), buttons );
    ok->setDefault( true );
    QPushButton *cancel = new QPushButton( tr( "Cancel" ), buttons );
    connect( ok, SIGNAL( clicked() ), this, SLOT( verify() ) );
    connect( cancel, SIGNAL( clicked() ), this, SLOT( reject() ) );
    layout->addWidget( buttons );
    setCaption( tr( "Goto Line" ) );
}

int GotoLineDlg::exec()
{
    return NMQDialog::exec( false );
}

void GotoLineDlg::verify()
{
    accept();
}
