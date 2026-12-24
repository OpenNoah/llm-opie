/* The form IMAPconfigUI. np1501: taken out of Qt Designer and laid out for a 320x240 screen; imapconfigui.ui is no longer used. */
#ifndef IMAPCONFIGUI_H
#define IMAPCONFIGUI_H

#include <qvariant.h>
#include <qdialog.h>
class QVBoxLayout; 
class QHBoxLayout; 
class QGridLayout; 
class QComboBox;
class QFrame;
class QLabel;
class QLineEdit;

class IMAPconfigUI : public QDialog
{ 
    Q_OBJECT

public:
    IMAPconfigUI( QWidget* parent = 0, const char* name = 0, bool modal = FALSE, WFlags fl = 0 );
    ~IMAPconfigUI();

    QLineEdit* serverLine;
    QLabel* portLabel;
    QLabel* serverLabel;
    QLineEdit* portLine;
    QLineEdit* accountLine;
    QLabel* accountLabel;
    QFrame* line1;
    QLineEdit* userLine;
    QLineEdit* passLine;
    QLabel* prefixLabel;
    QLineEdit* prefixLine;
    QLabel* userLabel;
    QFrame* line2;
    QFrame* Line3;
    QLabel* passLabel;
    QLineEdit* CommandEdit;
    QComboBox* ComboBox1;
    QLabel* TextLabel1;

protected:
    QVBoxLayout* IMAPconfigUILayout;
    QHBoxLayout* accountLayout;
    QHBoxLayout* serverLayout;
    QHBoxLayout* secureLayout;
    QHBoxLayout* userLayout;
    QHBoxLayout* prefixLayout;
};

#endif // IMAPCONFIGUI_H
