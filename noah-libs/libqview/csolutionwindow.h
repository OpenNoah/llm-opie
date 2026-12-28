// The answer of a question (libqview.so).
#ifndef CSOLUTIONWINDOW_H
#define CSOLUTIONWINDOW_H

#include "crubricwindow.h"

class CSolutionWindow : public CRubricWindow
{
    Q_OBJECT
public:
    CSolutionWindow(CRubric *r, int number, QWidget *parent = 0, const char *name = 0);
    ~CSolutionWindow();

protected:
    void showEvent(QShowEvent *e);

private:
    void initUI();
};

#endif
