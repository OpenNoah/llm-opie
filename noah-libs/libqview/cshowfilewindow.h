// Shows a text file of a pack (libqview.so).
#ifndef CSHOWFILEWINDOW_H
#define CSHOWFILEWINDOW_H

#include "vmqdialog.h"

class CShowFileWindow : public VMQDialog
{
    Q_OBJECT
public:
    CShowFileWindow(QString &zip, QString &name, QString &title, QWidget *parent = 0, const char *n = 0);
};

#endif
