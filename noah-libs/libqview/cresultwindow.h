// The questions that a search has found (libqview.so).
#ifndef CRESULTWINDOW_H
#define CRESULTWINDOW_H

#include <qlist.h>
#include "ctrunkwindow.h"

class CResultWindow : public CTrunkWindow
{
    Q_OBJECT
public:
    CResultWindow(QList<CRubricIndex> *l, QWidget *parent = 0, const char *name = 0);
    ~CResultWindow();

protected:
    void timerEvent(QTimerEvent *e);
    void showEvent(QShowEvent *e);

public slots:
    void slot_piror();
    void slot_next();

private slots:
    void load();

private:
    void initUI();
    void showStatusMessage();

    QList<CRubricIndex> *list;  // 244
    int current;                // 248
    CRubricIndex item;          // 252
};

#endif
