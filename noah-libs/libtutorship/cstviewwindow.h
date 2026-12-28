// A question that is only shown, with its answer and its explanations (libtutorship.so).
#ifndef CSTVIEWWINDOW_H
#define CSTVIEWWINDOW_H

#include <iostream>

#include <qlist.h>

#include "cstrubric.h"
#include "stqdialog.h"

class CTextEdit;
class QHBox;
class STQSkinButton;

class CSTViewWindow : public STQDialog
{
    Q_OBJECT
public:
    CSTViewWindow(QList<CRubricIndex> *l, CSTRubric *r, QWidget *parent = 0, const char *name = 0);

public slots:
    void slot_trunk();
    void slot_clew();
    void slot_solution();
    void slot_parse();
    void slot_detail();
    void slot_next();

protected:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

private:
    enum EState { StateTrunk, StateClew, StateSolution, StateParse, StateDetail };

    void initUI();
    void loadData(QString &text);

protected slots:
    void setState(EState s);

private:
    QList<CRubricIndex> *list;  // 200
    CSTRubric *rubric;          // 204
    CTextEdit *view;            // 208
    QHBox *bar;                 // 212
    STQSkinButton *btnTrunk;    // 216
    STQSkinButton *btnSolution; // 220
    STQSkinButton *btnDetail;   // 224
    EState state;               // 228

public:
    bool next;                  // 232: go on with the next question
};

#endif
