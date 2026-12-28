#ifndef NK2RECRENAME_H
#define NK2RECRENAME_H

#include "nmqdialog.h"

class QHBoxLayout;
class QLabel;
class QLineEdit;
class QPushButton;
class QVBoxLayout;

/* Asks for the name of a new recording */
class NK2RecRename : public NMQDialog
{
    Q_OBJECT
public:
    NK2RecRename(QString &fileName, QWidget *parent = 0, const char *name = 0, bool modal = FALSE,
                 WFlags f = 0, bool hasTaskBar = FALSE);
    ~NK2RecRename();

signals:
    void renameOK(QString &fileName);

private slots:
    void enterBtnClicked();
    void CancelBtnClicked();

private:
    bool isLegalFile(QString &name);

    QString oldName;
    QString newName;
    QLabel *label;
    QLineEdit *edit;
    QPushButton *enterBtn;
    QPushButton *cancelBtn;
    QHBoxLayout *labelLayout;
    QHBoxLayout *editLayout;
    QVBoxLayout *layout;
};

#endif
