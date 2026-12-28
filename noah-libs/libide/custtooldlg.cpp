#include <qhbox.h>
#include <qlayout.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include "addtooldlg.h"
#include "custtooldlg.h"
#include "ideglobal.h"

void CustToolDlg::onRemBttn()
{
    QListViewItem *item = m_list->currentItem();
    if ( item ) {
        QString file = g_ide_cfg_path + "conf" + "/" + "custtools";
        m_tools->remove( item->text( 0 ) );
        m_tools->save( file );
        m_list->takeItem( item );
    }
}

void CustToolDlg::onAddBttn()
{
    AddToolDlg dlg( this );
    if ( m_list->childCount() == 8 ) {
        QMessageBox::information( this, tr( "Maximum Tools" ),
                                  tr( "No more custom tools can be added. The maximum has been reached." ) );
        return;
    }
    if ( dlg.exec() == QDialog::Accepted ) {
        // Another directory than in onRemBttn, load and save
        QString file = g_ide_work_path + "conf" + "/" + "custtools";
        // The vendor never makes the row: adding a tool ends the program.
        QListViewItem *item = 0;
#ifndef __mips__
        item = new QListViewItem( m_list );
#endif
        item->setText( 0, dlg.m_tool->text() );
        item->setText( 1, dlg.m_alias->text() );
        m_tools->add( dlg.m_tool->text(), dlg.m_alias->text() );
        m_tools->save( file );
    }
}

CustToolDlg::CustToolDlg( QWidget *parent, CustToolMgr *tools )
    : NMQDialog( parent, "CustToolDlg", true, 0, true ), m_tools( tools )
{
    QVBoxLayout *layout = new QVBoxLayout( this, 0, -1, "vbox" );
    m_list = new QListView( this );
    m_list->setSorting( -1 );
    m_list->addColumn( tr( "Tool" ), 100 );
    m_list->addColumn( tr( "Menu Alias" ), 100 );
    layout->addWidget( m_list );

    QHBox *buttons = new QHBox( this );
    QPushButton *add = new QPushButton( tr( "Add.." ), buttons );
    QPushButton *remove = new QPushButton( tr( "Remove" ), buttons );
    QPushButton *close = new QPushButton( tr( "Close" ), buttons );
    layout->addWidget( buttons );
    setCaption( tr( "Custom Tool Settings" ) );
    connect( add, SIGNAL( clicked() ), this, SLOT( onAddBttn() ) );
    connect( remove, SIGNAL( clicked() ), this, SLOT( onRemBttn() ) );
    connect( close, SIGNAL( clicked() ), this, SLOT( accept() ) );
}

int CustToolDlg::exec()
{
    return NMQDialog::exec( false );
}
