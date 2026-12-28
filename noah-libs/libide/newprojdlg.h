#ifndef NEWPROJDLG_H
#define NEWPROJDLG_H

#include "nmdialogs.h"

// Not used: the main window takes NMSaveFileDialog itself
class NewProjDlg : public NMSaveFileDialog
{
    Q_OBJECT
public:
    NewProjDlg( QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0 );
    void ButtonClicked( WindowDecorationInterface::Button );
    int GetButtonIntervalWidth( WindowDecorationInterface::Button );
    QString GetButtonImageSrc( WindowDecorationInterface::Button, int state ) const;
    QString GetButtonTip( WindowDecorationInterface::Button );
};

#endif
