/* The form POP3configUI. np1501: taken out of Qt Designer and laid out for a 320x240 screen; pop3configui.ui is no longer used. */
#ifndef POP3CONFIGUI_H
#define POP3CONFIGUI_H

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
class QSpinBox;

class POP3configUI : public QDialog
{ 
    Q_OBJECT

public:
    POP3configUI( QWidget* parent = 0, const char* name = 0, bool modal = FALSE, WFlags fl = 0 );
    ~POP3configUI();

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
    QLabel* userLabel;
    QLabel* passLabel;
    QLineEdit* userLine;
    QLineEdit* passLine;
    QCheckBox* m_CheckSize;
    QLabel* m_MailLimitLabel;
    QSpinBox* m_MailLimitBox;

protected:
    QVBoxLayout* POP3configUILayout;
    QHBoxLayout* accountLayout;
    QHBoxLayout* serverLayout;
    QHBoxLayout* secureLayout;
    QHBoxLayout* sizeLayout;
    QHBoxLayout* userLayout;
};

#endif // POP3CONFIGUI_H
