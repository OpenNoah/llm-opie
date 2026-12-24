
#include "composemail.h"

/* OPIE */
#include <qpe/config.h>
#include <qpe/qpeapplication.h>

/* QT */
#include <qpushbutton.h>
#include <qmessagebox.h>
#include <qlayout.h>
#include <qlistview.h>

/* STD */
#include <stdio.h>
#include <stdlib.h>

// np1501
AddressPicker::AddressPicker( QWidget *parent, const char *name, bool modal, WFlags flags )
        : QDialog( parent, name, modal, flags )
{
    resize( 320, 240 );
    setCaption( tr( "Address picker" ) );
    m_layout = new QVBoxLayout( this );
    m_layout->setSpacing( 3 );
    m_layout->setMargin( 3 );
    m_buttonLayout = new QHBoxLayout();
    m_buttonLayout->setSpacing( 6 );

    addressList = new QListView( this );
    okButton = new QPushButton( tr( "OK" ), this );
    deleteButton = new QPushButton( tr( "delete" ), this );
    m_buttonLayout->addWidget( okButton );
    m_buttonLayout->addWidget( deleteButton );
    m_layout->addWidget( addressList );
    m_layout->addLayout( m_buttonLayout );

    connect( okButton, SIGNAL( clicked() ), SLOT( accept() ) );
    connect( deleteButton, SIGNAL( clicked() ), SLOT( del() ) );

    addressList->addColumn( tr( "ID" ), 50 );
    addressList->addColumn( tr( "address" ), 257 );
    addressList->setAllColumnsShowFocus( true );

    QString file = QString( getenv( "HOME" ) ) + "/mnt/UsrDisk/" + tr( "E-mail" ) + "/address";
    Config *cfg = new Config( file, Config::File );
    cfg->setGroup( "address" );
    char key[100];
    for ( int i = 1; i < 51; i++ )
    {
        sprintf( key, "%d%c", i, 0 );
        QString value = cfg->readEntry( key, "" );
        if ( "" != value )
        {
            m_item = new QListViewItem( addressList, key, value );
            addressList->insertItem( m_item );
        }
    }
    if ( cfg )
        delete cfg;
}

// np1501
void AddressPicker::del()
{
    m_item = addressList->currentItem();
    QString names;
    QString file = QString( getenv( "HOME" ) ) + "/mnt/UsrDisk/" + tr( "E-mail" ) + "/address";
    Config *cfg = new Config( file, Config::File );
    cfg->setGroup( "address" );
    if ( m_item )
    {
        cfg->writeEntry( m_item->text( 0 ), "" );
        addressList->takeItem( m_item );
    }
    if ( cfg )
        delete cfg;
}

void AddressPicker::accept()
{
    m_item = addressList->firstChild();
    QString names;

    while ( m_item )
    {
        if ( m_item->isSelected() )
            names += m_item->text( 1 ) + ", ";
        m_item = m_item->nextSibling();
    }
    names.replace( names.length() - 2, 2, "" );

    if ( names.isEmpty() )
    {
        QMessageBox::information(this, tr("Error"), tr("<p>You have to select"
                                 " at least one address entry.</p>"), tr("Ok"));
        return;
    }

    selectedNames = names;
    QDialog::accept();
}

QString AddressPicker::getNames()
{
    QString names = 0;

    AddressPicker picker(0, "email_address", true, WStyle_ContextHelp);

    int ret = QPEApplication::execDialog( &picker );
    if ( QDialog::Accepted == ret )
    {
        return picker.selectedNames;
    }

    return 0;
}

