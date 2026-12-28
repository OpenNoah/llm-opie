#include <qhbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include "aboutdlg.h"
#include "ideglobal.h"
// RE: the text names its author with a mail address. It is not in this source; vendorkeys.h takes it from
// the firmware (empty without it).
#include "vendorkeys.h"

AboutDlg::AboutDlg( QWidget *parent, const char *name )
    : NMQDialog( parent, name, true, 0, false )
{
    QVBoxLayout *layout = new QVBoxLayout( this, 0, -1, "vbox" );
    // += : each About box makes the directory of the pictures longer
    QPixmap logo( g_ide_pics_path += "logo.jpg" );
    QLabel *picture = new QLabel( "", this );
    picture->setPixmap( logo );
    layout->addWidget( picture );

    QHBox *buttons = new QHBox( this );
    buttons->setMaximumWidth( 100 );
    QString text( "<br><b>Developed By:</b><br>" IDE_DEVELOPER "<br><br>" );
    QLabel *developer = new QLabel( text, this );
    developer->setTextFormat( RichText );
    layout->addWidget( developer );
    QPushButton *close = new QPushButton( tr( "Close" ), buttons );
    close->setDefault( true );
    connect( close, SIGNAL( clicked() ), this, SLOT( verify() ) );
    layout->addWidget( buttons );
    setCaption( tr( "About Noah-IDE" ) );
}

int AboutDlg::exec()
{
    return NMQDialog::exec( false );
}

void AboutDlg::verify()
{
    accept();
}
