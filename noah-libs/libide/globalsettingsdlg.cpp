#include <qhbox.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include "confmgr.h"
#include "globalsettingsdlg.h"

void GlobalSettingsDlg::verify()
{
    GlobalConfMgr conf;
    conf.load();
    conf.m_openLastProj = m_openLastProj->isChecked();
    g_bEmptyPrj = m_emptyProj->isChecked();
    conf.save();
    accept();
}

GlobalSettingsDlg::GlobalSettingsDlg( QWidget *parent, const char *name )
    : NMQDialog( parent, name, true, 0, true )
{
    QVBoxLayout *layout = new QVBoxLayout( this, 0, -1, "vbox" );
    m_openLastProj = new QCheckBox( tr( "Open Last Project on Startup" ), this );
    m_emptyProj = new QCheckBox( tr( "Create project is empty" ), this );
    layout->addWidget( m_openLastProj );
    layout->addWidget( m_emptyProj );

    GlobalConfMgr conf;
    conf.load();
    m_openLastProj->setChecked( conf.m_openLastProj );
    m_emptyProj->setChecked( g_bEmptyPrj );

    QHBox *buttons = new QHBox( this );
    buttons->setMaximumWidth( 200 );
    QPushButton *ok = new QPushButton( tr( "OK" ), buttons );
    ok->setDefault( true );
    ok->setFixedSize( 58, 24 );
    QPushButton *cancel = new QPushButton( tr( "Cancel" ), buttons );
    cancel->setFixedSize( 58, 24 );
    connect( ok, SIGNAL( clicked() ), this, SLOT( verify() ) );
    connect( cancel, SIGNAL( clicked() ), this, SLOT( reject() ) );
    layout->addWidget( buttons );
    setCaption( tr( "Global Settings" ) );
    m_emptyProj->hide();
}

int GlobalSettingsDlg::exec()
{
    return NMQDialog::exec( false );
}
