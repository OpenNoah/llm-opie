#ifndef INPUTCOMPILEOPTDLG_H
#define INPUTCOMPILEOPTDLG_H

#include <nmqdialog.h>
#include <qlineedit.h>

class InputCompileOptDlg : public NMQDialog
{
    Q_OBJECT
public:
    InputCompileOptDlg( QString caption, QWidget *parent = 0, const char *name = 0 );
    QString getOptions();
    int exec();

public slots:
    void verify();
public:
    QLineEdit *m_options;
};

#endif
