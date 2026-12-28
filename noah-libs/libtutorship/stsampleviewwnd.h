// Shows the examples of a knowledge point with their answers (libtutorship.so).
#ifndef STSAMPLEVIEWWND_H
#define STSAMPLEVIEWWND_H

#include <iostream>

#include <qlist.h>

#include "cstrubric.h"
#include "stqdialog.h"

class CTextEdit;

class STSampleViewWnd : public STQDialog
{
    Q_OBJECT
public:
    STSampleViewWnd(QList<CRubricIndex> *l, QWidget *parent = 0, const char *name = 0);

protected:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    void showEvent(QShowEvent *e);
    void timerEvent(QTimerEvent *e);

public slots:
    void procNext();
    void procPrior();

private:
    void initUI();
    void loadRubric();

    QList<CRubricIndex> *list;  // 200
    CTextEdit *view;            // 204
    int current;                // 208
};

#endif
