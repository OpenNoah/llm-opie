// Asks for the key of a network
#ifndef KEYINPUTDIALOG_H
#define KEYINPUTDIALOG_H

#include "nmqdialog.h"
#include <qstring.h>

class QLabel;
class QLineEdit;
class QPushButton;

class keyInputDialog : public NMQDialog
{
    Q_OBJECT
public:
    keyInputDialog(QString name);
    ~keyInputDialog();

signals:
    void setKeyOver(const QString &key);

private slots:
    void procOKBtnClick();

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    QLabel *label;
    QLineEdit *edit;
    QPushButton *okButton;
    QPushButton *cancelButton;
};

#endif
