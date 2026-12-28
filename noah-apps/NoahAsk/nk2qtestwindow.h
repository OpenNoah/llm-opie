// NK2QTestWindow (试题验证程序): the vendor's test window: questions of a package by their number.

#ifndef NK2QTESTWINDOW_H
#define NK2QTESTWINDOW_H

#include <nmqdialog.h>
#include "askpublic.h"

class QLineEdit;

class NK2QTestWindow : public NMQDialog
{
    Q_OBJECT
public:
    NK2QTestWindow(QString &path, QWidget *parent = 0, const char *name = 0);
    ~NK2QTestWindow();

public slots:
    void searchByID();
    void searchByOrderID();

private:
    QString m_path;
    QLineEdit *m_id;
    QLineEdit *m_first;
    QLineEdit *m_count;
};

#endif
