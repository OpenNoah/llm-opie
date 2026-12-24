/* The form SMTPconfigUI. np1501: taken out of Qt Designer and laid out for a 320x240 screen; smtpconfigui.ui is no longer used. */
#ifndef SMTPCONFIGUI_H
#define SMTPCONFIGUI_H

#include <qvariant.h>
#include <qdialog.h>
class QVBoxLayout; 
class QHBoxLayout; 
class QGridLayout; 
class QCheckBox;
class QComboBox;
class QFrame;
class QLabel;
class QLineEdit;

class SMTPconfigUI : public QDialog
{ 
    Q_OBJECT

public:
    SMTPconfigUI( QWidget* parent = 0, const char* name = 0, bool modal = FALSE, WFlags fl = 0 );
    ~SMTPconfigUI();

    QLabel* accountLabel;
    QLineEdit* accountLine;
    QFrame* line1;
    QLabel* serverLabel;
    QLabel* portLabel;
    QLineEdit* serverLine;
    QLineEdit* portLine;
    QLabel* TextLabel1;
    QComboBox* ComboBox1;
    QLineEdit* CommandEdit;
    QFrame* line2;
    QCheckBox* loginBox;
    QLabel* userLabel;
    QLabel* passLabel;
    QLineEdit* userLine;
    QLineEdit* passLine;

protected:
    QVBoxLayout* SMTPconfigUILayout;
    QHBoxLayout* serverLayout;
    QHBoxLayout* userLayout;
    QHBoxLayout* m_unused; // never set or read
    QHBoxLayout* accountLayout;
    QHBoxLayout* secureLayout;
    QHBoxLayout* loginLayout;
};

#endif // SMTPCONFIGUI_H
