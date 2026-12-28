// A question with one answer that can be given here, and the window after a wrong one (libtutorship.so).
#ifndef CSTSINGLEANSWERWINDOW_H
#define CSTSINGLEANSWERWINDOW_H

#include <iostream>

#include <qlist.h>

#include <nmqdialog.h>

#include "cstrubric.h"
#include "stqdialog.h"

class CSTJudgeGroup;
class CSTSelectGroup;
class CTextEdit;
class QAccel;
class QHBox;
class QLabel;
class QLineEdit;
class STQSkinButton;

class CSTFailedWindow : public NMQDialog
{
    Q_OBJECT
public:
    CSTFailedWindow(bool detail, QWidget *parent = 0, const char *name = 0);

signals:
    void signal_solution();
    void signal_detail();
};

class CSTSingleAnswerWindow : public STQDialog
{
    Q_OBJECT
public:
    CSTSingleAnswerWindow(QList<CRubricIndex> *l, CSTRubric *r, QString &a, QWidget *parent = 0, const char *name = 0);

public slots:
    void slot_answer();
    void slot_solution();
    void slot_detail();
    void slot_next();

protected:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

private:
    enum EState { StateTrunk, StateSolution, StateDetail };

    void initUI();
    void loadData(QString &text);

protected slots:
    void setState(EState s);

private:
    QList<CRubricIndex> *list;  // 200
    CSTRubric *rubric;          // 204
    QString answer;             // 208
    QLabel *label;              // 212
    CTextEdit *view;            // 216
    QHBox *bar;                 // 220
    STQSkinButton *btnOk;       // 224
    STQSkinButton *btnDetail;   // 228
    EState state;               // 232
    CSTSelectGroup *select;     // 236: one of the three, by the kind of question
    CSTJudgeGroup *judge;       // 240
    QLineEdit *edit;            // 244

public:
    bool next;                  // 248: go on with the next question

private:
    QAccel *accelNext;          // 252
};

#endif
