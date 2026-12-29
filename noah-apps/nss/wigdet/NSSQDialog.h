#ifndef NSSQDIALOG_H
#define NSSQDIALOG_H

#include <qdialog.h>

// A dialog as large as the screen.
class NSSQDialog : public QDialog
{
    Q_OBJECT
public:
    NSSQDialog( QWidget *parent = 0, const char *name = 0, bool modal = false, uint flags = 0 );
    ~NSSQDialog();

    void init();
    virtual int exec();

protected slots:
    void help();
};

#endif
