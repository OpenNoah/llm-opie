// A question with several answers: the question, the table for the answers, the mark behind an answer (libtutorship.so).
#ifndef CSTMULTIANSWER_H
#define CSTMULTIANSWER_H

#include <iostream>

#include <qframe.h>
#include <qlist.h>
#include <qstringlist.h>

#include "cstrubric.h"
#include "stqdialog.h"

class CTable;
class CTextEdit;
class QLabel;
class STQSkinButton;

// Right or wrong
class CSTStatePixmap : public QFrame
{
    Q_OBJECT
public:
    CSTStatePixmap(bool right, QWidget *parent = 0, const char *name = 0);
};

class CSTMultiAnswer : public STQDialog
{
    Q_OBJECT
public:
    CSTMultiAnswer(CSTRubric *r, QStringList *a, QWidget *parent = 0, const char *name = 0);

signals:
    void signal_detail();

public slots:
    void slot_cancel();
    void slot_redo();
    void slot_answer();
    void slot_ok();
    void slot_accept();

protected:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

private:
    enum EState { StateAnswer, StateSolution, StateWrong };

    void initUI();
    void setState(EState s);

    CSTRubric *rubric;          // 200
    QStringList *answers;       // 204
    STQSkinButton *btnOk;       // 208
    STQSkinButton *btnReturn;   // 212
    STQSkinButton *btnRedo;     // 216
    STQSkinButton *btnSolution; // 220
    STQSkinButton *btnDetail;   // 224
    EState state;               // 228
    CTable *table;              // 232

public:
    bool next;                  // 236: go on with the next question
};

class CSTMultiAnswerWindow : public STQDialog
{
    Q_OBJECT
public:
    CSTMultiAnswerWindow(QList<CRubricIndex> *l, CSTRubric *r, QStringList *a, QWidget *parent = 0, const char *name = 0);

public slots:
    void slot_answer();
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
    void setState(EState s);

    QList<CRubricIndex> *list;  // 200
    CSTRubric *rubric;          // 204
    QStringList *answers;       // 208
    CTextEdit *view;            // 212
    QLabel *hint;               // 216
    EState state;               // 220

public:
    bool next;                  // 224: go on with the next question
};

#endif
