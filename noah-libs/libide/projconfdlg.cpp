#include <qhbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include "projconfdlg.h"

ProjConfDlg::ProjConfDlg( QWidget *parent, IdeProj *proj )
    : NMQDialog( parent, "ideprojconfig", true, 0, true )
{
    QVBoxLayout *layout = new QVBoxLayout( this );
    QLabel *label = new QLabel( tr( "Compile Options" ), this );
    layout->addWidget( label );
    m_copt = new QLineEdit( this );
    layout->addWidget( m_copt );
    if ( proj->getLang() == "C" || proj->getLang() == "C++" ) {
        QLabel *label = new QLabel( tr( "Build Options (Automake Only)" ), this );
        layout->addWidget( label );
        m_bopt = new QLineEdit( this );
        layout->addWidget( m_bopt );
        m_autoMake = new QCheckBox( tr( "Automake (Generate Makefile)" ), this );
        m_autoMake->setChecked( proj->m_autoMake );
        layout->addWidget( m_autoMake );
    }

    QHBox *buttons = new QHBox( this );
    buttons->setMaximumWidth( 200 );
    QPushButton *ok = new QPushButton( tr( "OK" ), buttons );
    ok->setDefault( true );
    QPushButton *cancel = new QPushButton( tr( "Cancel" ), buttons );
    layout->addWidget( buttons );
    layout->setSpacing( 5 );
    connect( ok, SIGNAL( clicked() ), this, SLOT( accept() ) );
    connect( cancel, SIGNAL( clicked() ), this, SLOT( reject() ) );
    resize( 320, 75 );
    setCaption( proj->getLang() + tr( " Project Configuration" ) );
}

int ProjConfDlg::exec()
{
    return NMQDialog::exec( false );
}
