// YccChoiceExe: how many exercises?

#ifndef YCCCHOICEEXE_H
#define YCCCHOICEEXE_H

#include <qstring.h>
#include <nmqdialog.h>

class QLabel;
class QLineEdit;
class yccButton;

class YccChoiceExe : public NMQDialog
{
    Q_OBJECT
public:
    YccChoiceExe(QWidget *parent = 0, QString title = QString::null, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE);
    ~YccChoiceExe();

    int getReturn();                // 1: a number was chosen

public slots:
    void clickOK();
    void clickDec();
    void clickAdd();
    void setButEnabel();

private:
    yccButton *m_ok;                // +212
    yccButton *m_cancel;            // +216
    yccButton *m_add;               // +220
    yccButton *m_dec;               // +224
    QLineEdit *m_edit;              // +228
    QLabel *m_label;                // +232
    int m_return;                   // +236
};

#endif
