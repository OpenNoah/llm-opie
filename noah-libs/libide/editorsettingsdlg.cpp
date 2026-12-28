#include <qhbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include "confmgr.h"
#include "editorsettingsdlg.h"

void EditorSettingsDlg::verify()
{
    EditorConfMgr conf;
    conf.load();
    conf.m_fontSize.setNum( m_fontSize->currentText().toInt() );
    conf.save();
    accept();
}

EditorSettingsDlg::EditorSettingsDlg( QWidget *parent, const char *name )
    : NMQDialog( parent, name, true, 0, true )
{
    setFixedSize( 150, 100 );
    QVBoxLayout *layout = new QVBoxLayout( this, 0, -1, "vbox" );
    layout->addWidget( new QLabel( tr( "Font Size" ), this ) );
    m_fontSize = new QComboBox( this );
    m_fontSize->setMaximumWidth( 80 );
    QString size( "" );
    int i;
    for ( i = 8; i < 25; i++ ) {
        size.setNum( i );
        m_fontSize->insertItem( size );
    }

    EditorConfMgr conf;
    conf.load();
    size.setNum( conf.m_fontSize.toInt() );
    for ( i = 0; i < m_fontSize->count(); i++ ) {
        if ( m_fontSize->text( i ) == size ) {
            m_fontSize->setCurrentItem( i );
            break;
        }
    }
    layout->addWidget( m_fontSize );

    QHBox *buttons = new QHBox( this );
    buttons->setMaximumWidth( 200 );
    QPushButton *ok = new QPushButton( tr( "OK" ), buttons );
    ok->setDefault( true );
    ok->setFixedSize( 58, 24 );
    QPushButton *cancel = new QPushButton( tr( "Cancel" ), buttons );
    cancel->setFixedSize( 58, 24 );
    layout->addWidget( buttons );
    connect( ok, SIGNAL( clicked() ), this, SLOT( verify() ) );
    connect( cancel, SIGNAL( clicked() ), this, SLOT( reject() ) );
    setCaption( tr( "Editor Settings" ) );
}

int EditorSettingsDlg::exec()
{
    return NMQDialog::exec( false );
}
