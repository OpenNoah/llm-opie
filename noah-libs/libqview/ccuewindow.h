// The hint of a question (libqview.so).
#ifndef CCUEWINDOW_H
#define CCUEWINDOW_H

#include "crubricwindow.h"

class CCueWindow : public CRubricWindow
{
    Q_OBJECT
public:
    CCueWindow(CRubric *r, int number, QWidget *parent = 0, const char *name = 0);
    ~CCueWindow();

protected:
    void showEvent(QShowEvent *e);

private:
    void initUI();
};

#endif
