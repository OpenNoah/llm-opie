#ifndef SNINPUTDLG_H
#define SNINPUTDLG_H
#include "nmqdialog.h"
#include <qstring.h>

class QLabel;
class QPushButton;
class QHBoxLayout;
class QVBoxLayout;
class SnInput;

class SnInputDlg : public NMQDialog
{
    Q_OBJECT
public:
    SnInputDlg(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = false);
    ~SnInputDlg();
    QString serial();

protected:
    void keyPressEvent(QKeyEvent *e);
    void initSn();
    void changeState();
    int CheckKeyFile();
    bool CheckSN(QString serial);
    QString searchFile();
    QString CrcString(QString text);

protected slots:
    void saveSn();

private:
    bool m_editing;
    int m_keys[4];              // the last four keys
    QString m_serial;
    QLabel *m_name;
    SnInput *m_input;
    QPushButton *m_save;
    QHBoxLayout *m_row;
    QHBoxLayout *m_buttons;
    QVBoxLayout *m_layout;
};

#endif
