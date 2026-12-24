#ifndef NK2RENFILEDLG_H
#define NK2RENFILEDLG_H

#include "nmqdialog.h"

class QLabel;
class QLineEdit;
class QPushButton;

/* Asks for the name of a recording */
class NK2RenFileDlg : public NMQDialog
{
    Q_OBJECT
public:
    NK2RenFileDlg(QString &fileName, QWidget *parent = 0, const char *name = 0);
    ~NK2RenFileDlg();

    QString getFileName() { return fileName; }

public slots:
    void enterBtnClicked();

protected:
    void keyPressEvent(QKeyEvent *);

private:
    void initUI();

    QLabel *label;
    QLineEdit *edit;
    QString fileName;
    QPushButton *enterBtn;
};

#endif
