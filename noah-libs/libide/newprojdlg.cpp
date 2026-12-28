#include "newprojdlg.h"

NewProjDlg::NewProjDlg( QWidget *parent, const char *name, bool modal, WFlags f )
    : NMSaveFileDialog( parent, name, modal, f )
{
}

QString NewProjDlg::GetButtonTip( WindowDecorationInterface::Button b )
{
    if ( b == 5 )
        return tr( "set project param" );
    return NMSaveFileDialog::GetButtonTip( b );
}

QString NewProjDlg::GetButtonImageSrc( WindowDecorationInterface::Button b, int state ) const
{
    if ( b == 5 )
        return "";
    return NMSaveFileDialog::GetButtonImageSrc( b, state );
}

int NewProjDlg::GetButtonIntervalWidth( WindowDecorationInterface::Button b )
{
    if ( b == 5 )
        return 0;
    return NMSaveFileDialog::GetButtonIntervalWidth( b );
}

void NewProjDlg::ButtonClicked( WindowDecorationInterface::Button )
{
}
