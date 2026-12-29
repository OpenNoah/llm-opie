#include <qpe/global.h>
#include "NSSPublic.h"
#include "NSSQDialog.h"

// Always modal, whatever the caller says.
NSSQDialog::NSSQDialog( QWidget *parent, const char *name, bool, uint flags )
    : QDialog( parent, name, true, flags | WStyle_Customize )
{
}

NSSQDialog::~NSSQDialog()
{
}

// RE: empty, not called.
void NSSQDialog::init()
{
}

int NSSQDialog::exec()
{
    resize( NSSPublic::getDesktopSize() );
    return QDialog::exec();
}

// The help page of a dialog goes by the name of the dialog.
void NSSQDialog::help()
{
    QString file = QString( "nss-" ) + name( "no name" ) + ".html";
    Global::execute( "helpbrowser", file );
}
