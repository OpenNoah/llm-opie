// The window of a question with buttons for the next and the prior one and for the favourites (libqview.so).
#ifndef CTRUNKWINDOW_H
#define CTRUNKWINDOW_H

#include "crubricwindow.h"

class CTrunkWindow : public CRubricWindow
{
    Q_OBJECT
public:
    CTrunkWindow(int number, QWidget *parent = 0, const char *name = 0);
    ~CTrunkWindow();

    static void save2db(CRubric *rubric, QString table, bool messages);
    static void save2db(QString &zip, QString &id, QString &text, QString table, bool messages);

protected:
    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    QString GetButtonTip(WindowDecorationInterface::Button b);

public slots:
    virtual void slot_favorite();

private:
    void initUI();

protected:
    CRubricIndex *index;        // 236
    bool hasNext;               // 240
    bool hasPrior;              // 241
};

#endif
