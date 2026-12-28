#include <qhbox.h>
#include <qlayout.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include "removefiledlg.h"
#include "file.xpm"

void RemoveFileDlg::verify()
{
    if ( m_list->text( m_list->currentItem() ).isEmpty() ) {
        QMessageBox::warning( this, "Noah-IDE", tr( "Please choose a file to remove\n" ) );
        return;
    }
    m_proj->removeFile( m_list->text( m_list->currentItem() ) );
    m_proj->save();
    accept();
}

RemoveFileDlg::RemoveFileDlg( QWidget *parent, IdeProj *proj, const char *name )
    : NMQDialog( parent, name, true, 0, true )
{
    QVBoxLayout *layout = new QVBoxLayout( this, 0, -1, "vbox" );
    m_list = new QListBox( this );
    m_proj = proj;
    for ( uint i = 0; i < proj->m_files.count(); i++ )
        m_list->insertItem( QPixmap( (const char **)file_xpm ), proj->m_files[i] );
    layout->addWidget( m_list );

    QHBox *buttons = new QHBox( this );
    buttons->setMaximumWidth( 200 );
    QPushButton *remove = new QPushButton( tr( "Remove" ), buttons );
    remove->setDefault( true );
    QPushButton *cancel = new QPushButton( tr( "Cancel" ), buttons );
    connect( remove, SIGNAL( clicked() ), this, SLOT( verify() ) );
    connect( cancel, SIGNAL( clicked() ), this, SLOT( reject() ) );
    resize( 300, 180 );
    layout->addWidget( buttons );
    setCaption( tr( "Remove Project File" ) );
}

int RemoveFileDlg::exec()
{
    return NMQDialog::exec( false );
}
