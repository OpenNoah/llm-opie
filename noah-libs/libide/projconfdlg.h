#ifndef PROJCONFDLG_H
#define PROJCONFDLG_H

#include <nmqdialog.h>
#include <qcheckbox.h>
#include <qlineedit.h>
#include "ideproj.h"

class ProjConfDlg : public NMQDialog
{
    Q_OBJECT
public:
    ProjConfDlg( QWidget *parent, IdeProj *proj );

public slots:
    int exec();

public:
    QLineEdit *m_copt;
    QLineEdit *m_bopt;      // these two only for C and C++
    QCheckBox *m_autoMake;
};

#endif
