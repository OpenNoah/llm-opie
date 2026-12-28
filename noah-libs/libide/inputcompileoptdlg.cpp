#include <qhbox.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include "inputcompileoptdlg.h"

InputCompileOptDlg::InputCompileOptDlg( QString caption, QWidget *parent, const char *name )
    : NMQDialog( parent, name, true, 0, true )
{
    QVBoxLayout *layout = new QVBoxLayout( this, 0, 1, "vbox" );
    m_options = new QLineEdit( this );
    layout->addWidget( m_options );

    QHBox *buttons = new QHBox( this );
    buttons->setMaximumWidth( 200 );
    QPushButton *ok = new QPushButton( tr( "OK" ), buttons );
    ok->setDefault( true );
    QPushButton *cancel = new QPushButton( tr( "Cancel" ), buttons );
    connect( ok, SIGNAL( clicked() ), this, SLOT( verify() ) );
    connect( cancel, SIGNAL( clicked() ), this, SLOT( reject() ) );
    layout->addWidget( buttons );
    setCaption( caption );
}

QString InputCompileOptDlg::getOptions()
{
    return m_options->text();
}

int InputCompileOptDlg::exec()
{
    return NMQDialog::exec( false );
}

void InputCompileOptDlg::verify()
{
    accept();
}
