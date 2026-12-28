// The usual mistakes of a question (libqview.so).
#ifndef CPARSEWINDOW_H
#define CPARSEWINDOW_H

#include "crubricwindow.h"

class CParseWindow : public CRubricWindow
{
    Q_OBJECT
public:
    CParseWindow(CRubric *r, int number, QWidget *parent = 0, const char *name = 0);
    ~CParseWindow();

protected:
    void showEvent(QShowEvent *e);

private:
    void initUI();
};

#endif
