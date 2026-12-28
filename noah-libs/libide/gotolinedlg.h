#ifndef GOTOLINEDLG_H
#define GOTOLINEDLG_H

#include <nmqdialog.h>
#include <qlineedit.h>

class GotoLineDlg : public NMQDialog
{
    Q_OBJECT
public:
    GotoLineDlg( QWidget *parent = 0, const char *name = 0 );
    int exec();

public slots:
    void verify();
public:
    QLineEdit *m_line;
};

#endif
