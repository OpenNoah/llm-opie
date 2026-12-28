#ifndef GLOBALSETTINGSDLG_H
#define GLOBALSETTINGSDLG_H

#include <nmqdialog.h>
#include <qcheckbox.h>

class GlobalSettingsDlg : public NMQDialog
{
    Q_OBJECT
public:
    GlobalSettingsDlg( QWidget *parent = 0, const char *name = 0 );
    int exec();

public slots:
    void verify();
public:
    QCheckBox *m_openLastProj;
    QCheckBox *m_emptyProj;     // hidden
};

#endif
