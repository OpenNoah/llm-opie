// Shows a text file of a pack (libtutorship.so).
#ifndef CSTSHOWFILEWINDOW_H
#define CSTSHOWFILEWINDOW_H

#include "stqdialog.h"

class CSTShowFileWindow : public STQDialog
{
    Q_OBJECT
public:
    CSTShowFileWindow(QString &text, QString title, QWidget *parent = 0, const char *n = 0);
    CSTShowFileWindow(QString &zip, QString &name, QString &title, QWidget *parent = 0, const char *n = 0);
};

#endif
