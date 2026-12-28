#ifndef FINDDLG_H
#define FINDDLG_H

#include <nmqdialog.h>
#include <qcheckbox.h>
#include <qlineedit.h>

class FindDlg : public NMQDialog
{
    Q_OBJECT
public:
    FindDlg( QWidget *parent = 0, const char *name = 0 );
    int exec();

public slots:
    void verify();
public:
    QLineEdit *m_text;
    QCheckBox *m_case;
};

#endif
