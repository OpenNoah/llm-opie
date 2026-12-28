// The questions of a list, one after the other (libqview.so).
#ifndef CREVIEWRUBRICWINDOW_H
#define CREVIEWRUBRICWINDOW_H

#include <qlist.h>

#include "clistviewitem.h"
#include "ctrunkwindow.h"

class CReviewRubricWindow : public CTrunkWindow
{
    Q_OBJECT
public:
    // favorite: with the button for the favourites
    CReviewRubricWindow(QList<CReviewItem> *l, int i, bool favorite, QWidget *parent = 0, const char *name = 0);
    ~CReviewRubricWindow();

protected:
    void showEvent(QShowEvent *e);

public slots:
    void slot_piror();
    void slot_next();

private:
    void initUI();
    void load();
    int getRubric(CReviewItem *item, int *offset, int *size);

    QList<CReviewItem> *list;   // 244
    int current;                // 248
    bool favorite;              // 252
};

#endif
