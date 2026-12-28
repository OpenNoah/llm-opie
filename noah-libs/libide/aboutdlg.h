#ifndef ABOUTDLG_H
#define ABOUTDLG_H

#include <nmqdialog.h>

class AboutDlg : public NMQDialog
{
    Q_OBJECT
public:
    AboutDlg( QWidget *parent = 0, const char *name = 0 );
    int exec();

public slots:
    void verify();
};

#endif
