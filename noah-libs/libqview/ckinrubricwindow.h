// The questions that are like the one shown (libqview.so).
#ifndef CKINRUBRICWINDOW_H
#define CKINRUBRICWINDOW_H

#include <qlist.h>
#include "ctrunkwindow.h"

class CKinRubricWindow : public CTrunkWindow
{
    Q_OBJECT
public:
    CKinRubricWindow(CRubric *r, QWidget *parent = 0, const char *name = 0);
    CKinRubricWindow(QList<CRubricIndex> *l, int i, bool b, QWidget *parent = 0, const char *name = 0);
    ~CKinRubricWindow();

protected:
    void showEvent(QShowEvent *e);

public slots:
    void slot_piror();
    void slot_next();

private:
    void initUI();
    void load();

    QList<CRubricIndex> *list;  // 244
    int current;                // 248
    bool kin;                   // 252
};

#endif
