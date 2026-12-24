// commandeditdialogbase.h
// RE: vendor: no longer made from the .ui file: based on NMQDialog and laid
// out for the 320x240 screen, so this is a source file of its own.
#ifndef CMDEDITDLGBASE_H
#define CMDEDITDLGBASE_H

#include <qvariant.h>
#include <nmqdialog.h>
class QVBoxLayout;
class QHBoxLayout;
class QGridLayout;
class QLabel;
class QListView;
class QListViewItem;
class QToolButton;
class PlayListSelection;

class CmdEditDlgBase : public NMQDialog
{
    Q_OBJECT

public:
    CmdEditDlgBase( QWidget* parent = 0, const char* name = 0, bool modal = FALSE, WFlags fl = 0 );

    QLabel* TextLabel1;
    QLabel* TextLabel1_2;
    QToolButton* ToolButton1;
    QToolButton* ToolButton2;
    QToolButton* ToolButton3;
    QToolButton* ToolButton4;
    QToolButton* ToolButton5;
    PlayListSelection* m_PlayListSelection;
    QListView* m_SuggestedCommandList;

protected:
    QVBoxLayout* mainLayout;
    QHBoxLayout* listLayout;
    QHBoxLayout* labelLayout;
    QVBoxLayout* buttonLayout;
};

#endif // CMDEDITDLGBASE_H
