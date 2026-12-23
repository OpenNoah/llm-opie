// MainWindow: the drawing window of libdms. Only what bin/dms uses is declared; the class
// itself belongs to the reconstruction of libdms (sizeof 552, members unknown so far).
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "nmqmainwindow.h"
#include <qstring.h>

class MainWindow : public NMQMainWindow
{
public:
    MainWindow(bool flag, QString fileName, QWidget *parent = 0, const char *name = 0,
               WFlags f = 0);
    MainWindow(int record, QString fileName, QWidget *parent = 0, const char *name = 0,
               WFlags f = 0);
    MainWindow(QString xmlFile, QString fileName, QWidget *parent = 0, const char *name = 0,
               WFlags f = 0);
    ~MainWindow();
    void createFunBtn();

private:
    char m_members[552 - sizeof(NMQMainWindow)];    // stand-in
};

#endif
