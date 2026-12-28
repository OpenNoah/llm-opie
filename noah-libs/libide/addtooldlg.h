#ifndef ADDTOOLDLG_H
#define ADDTOOLDLG_H

#include <nmqdialog.h>
#include <qlineedit.h>

class AddToolDlg : public NMQDialog
{
    Q_OBJECT
public:
    AddToolDlg( QWidget *parent = 0, const char *name = 0 );
    int exec();

public slots:
    void verify();
public:
    QLineEdit *m_tool;
    QLineEdit *m_alias;
};

#endif
