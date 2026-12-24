/* The form ComposeMailUI. np1501: taken out of Qt Designer and laid out for a 320x240 screen; composemailui.ui is no longer used. */
#ifndef COMPOSEMAILUI_H
#define COMPOSEMAILUI_H

#include <qvariant.h>
#include <qdialog.h>
class QVBoxLayout; 
class QHBoxLayout; 
class QGridLayout; 
class QCheckBox;
class QComboBox;
class QLabel;
class QLineEdit;
class QListView;
class QListViewItem;
class QMultiLineEdit;
class QPushButton;
class QTabWidget;
class QWidget;

class ComposeMailUI : public QDialog
{ 
    Q_OBJECT

public:
    ComposeMailUI( QWidget* parent = 0, const char* name = 0, bool modal = FALSE, WFlags fl = 0 );
    ~ComposeMailUI();

    QCheckBox* checkBoxLater;
    QLabel* accountLabel;
    QComboBox* smtpAccountBox;
    QTabWidget* tabWidget;
    QWidget* mailTab;
    QComboBox* fromBox;
    QLineEdit* senderNameEdit;
    QLineEdit* subjectLine;
    QLineEdit* toLine;
    QLabel* subjectLabel;
    QLabel* fromLabel;
    QPushButton* toButton;
    QMultiLineEdit* message;
    QWidget* optionsTab;
    QPushButton* replyButton;
    QPushButton* bccButton;
    QLineEdit* ccLine;
    QLineEdit* bccLine;
    QLineEdit* replyLine;
    QMultiLineEdit* sigMultiLine;
    QLabel* sigLabel;
    QPushButton* ccButton;
    QWidget* attachTab;
    QListView* attList;
    QPushButton* deleteButton;
    QPushButton* addButton;

protected:
    QVBoxLayout* ComposeMailUILayout;
    QGridLayout* Layout4;
    QVBoxLayout* mailTabLayout;
    QGridLayout* Layout10;
    QGridLayout* Layout9;
    QGridLayout* optionsTabLayout;
    QGridLayout* attachTabLayout;
};

#endif // COMPOSEMAILUI_H
