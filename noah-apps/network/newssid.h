// Makes a network between two devices
#ifndef NEWSSID_H
#define NEWSSID_H

#include "nmqdialog.h"
#include <qbuttongroup.h>
#include <qiconview.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qradiobutton.h>

class NewSSID : public NMQDialog
{
    Q_OBJECT
public:
    NewSSID(QString name);
    ~NewSSID();

signals:
    void newSSIDOver();

private slots:
    void procOKBtnClick();
    void activateIPEdit();
    void activateWEPEdit();

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    void initMenuList();

    QIconView *back;
    QLabel *ssidLabel;
    QLabel *ipLabel;
    QLabel *safetyLabel;
    QLineEdit *ssidEdit;
    QLineEdit *ipEdit;
    QLineEdit *keyEdit;
    QButtonGroup *ipGroup;
    QButtonGroup *safetyGroup;
    QRadioButton *autoButton;
    QRadioButton *manualButton;
    QRadioButton *noneButton;
    QRadioButton *wepButton;
    QPushButton *cancelButton;
    QPushButton *okButton;
};

#endif
