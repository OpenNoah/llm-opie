// smallcommandeditdialogbase.h
// RE: vendor: no longer made from the .ui file: based on NMQDialog and laid
// out for the 320x240 screen, so this is a source file of its own.
#ifndef EDITCOMMANDBASE_H
#define EDITCOMMANDBASE_H

#include <qvariant.h>
#include <nmqdialog.h>
class QVBoxLayout;
class QHBoxLayout;
class QGridLayout;
class QLabel;
class QLineEdit;
class QPushButton;

class editCommandBase : public NMQDialog
{
    Q_OBJECT

public:
    editCommandBase( QWidget* parent = 0, const char* name = 0, bool modal = FALSE, WFlags fl = 0 );

    QLabel* TextLabel;
    QLineEdit* commandEdit;
    QPushButton* okButton;
    QPushButton* cancelButton;
};

#endif // EDITCOMMANDBASE_H
