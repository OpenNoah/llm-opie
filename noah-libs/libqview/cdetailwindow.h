// The explanation of a question (libqview.so).
#ifndef CDETAILWINDOW_H
#define CDETAILWINDOW_H

#include "crubricwindow.h"

class CDetailWindow : public CRubricWindow
{
    Q_OBJECT
public:
    CDetailWindow(CRubric *r, int number, QWidget *parent = 0, const char *name = 0);
    ~CDetailWindow();

protected:
    void showEvent(QShowEvent *e);

private:
    void initUI();
};

#endif
