// The window in which a question is answered (libqview.so).
#ifndef CANSWERWINDOW_H
#define CANSWERWINDOW_H

#include <iostream>

#include <qaccel.h>
#include <qcheckbox.h>
#include <qframe.h>
#include <qhbox.h>
#include <qlineedit.h>
#include <qlist.h>
#include <qradiobutton.h>
#include <qstringlist.h>
#include <qvbox.h>

#include <nmqdialog.h>

#include "vmqdialog.h"

class CRubric;
class CTable;
class CTextEdit;
class VMQSkinButton;

// The window for a wrong answer
class CFailedWindow : public NMQDialog
{
    Q_OBJECT
public:
    CFailedWindow(bool detail, QWidget *parent = 0);

signals:
    void signal_solution();
    void signal_detail();
    void signal_showover();

protected:
    void showEvent(QShowEvent *e);
};

// A message with a moving picture, for two seconds
class CResultMessage : public NMQDialog
{
    Q_OBJECT
public:
    CResultMessage(QString movie, QString text, QWidget *parent = 0, const char *name = 0);

protected:
    bool eventFilter(QObject *o, QEvent *e);
    void timerEvent(QTimerEvent *e);
    void showEvent(QShowEvent *e);
};

// The mark for a right or wrong answer
class CStatePixmap : public QFrame
{
    Q_OBJECT
public:
    CStatePixmap(bool ok, QWidget *parent = 0, const char *name = 0);
};

// Right or wrong
class CJudgeGroup : public QFrame
{
    Q_OBJECT
public:
    CJudgeGroup(QWidget *parent = 0, const char *name = 0);

    QString result()
    {
        if (right->isChecked())
            return tr("对");
        else
            return tr("错");
    }

public slots:
    void right_state();
    void wrong_state();

private:
    QRadioButton *right;        // 188
    QRadioButton *wrong;        // 192
};

// Check boxes A, B, C ...
class CSelectGroup : public QFrame
{
    Q_OBJECT
public:
    CSelectGroup(int n, QWidget *parent = 0, const char *name = 0);

    QString result();           // the letters of the checked ones

private:
    int count;                  // 188
    QList<QCheckBox> boxes;     // 192
};

// What all kinds of answers have: the bar with the buttons
class CAnswerFrame : public QVBox
{
    Q_OBJECT
public:
    // The kinds of answers
    enum { Select = 1, Judge = 3 };

    CAnswerFrame(int t, QStringList *a, bool detail, QWidget *parent = 0, const char *name = 0);

    void showButtonBar();

signals:
    void signal_seeAnswer();
    void signal_explain();
    void signal_answererror();

public slots:
    virtual void slot_ok();
    virtual void slot_redo();

protected:
    void showButtons();

    int type;                   // 192
    QStringList *answers;       // 196
    QHBox *bar;                 // 200
    QHBox *box;                 // 204
    VMQSkinButton *btOk;        // 208
    VMQSkinButton *btRedo;      // 212
    VMQSkinButton *btAnswer;    // 216
    VMQSkinButton *btReturn;    // 220
    VMQSkinButton *btExplain;   // 224
    bool done;                  // 228
    bool hasDetail;             // 229
};

// A question with more than one
class CMultiAnswerFrame : public CAnswerFrame
{
    Q_OBJECT
public:
    CMultiAnswerFrame(CRubric *r, int t, QStringList *a, bool detail, QWidget *parent = 0, const char *name = 0);

public slots:
    void slot_ok();
    void slot_redo();

private:
    void initFrame();

    CTable *table;              // 232
    CRubric *rubric;            // 236
    QAccel *accel;              // 240
};

// A question with one answer
class CSingleAnswerFrame : public CAnswerFrame
{
    Q_OBJECT
public:
    CSingleAnswerFrame(CRubric *r, int t, QStringList *a, bool detail, QWidget *parent = 0, const char *name = 0);

public slots:
    void slot_ok();
    void slot_redo();

protected:
    void showEvent(QShowEvent *e);

private:
    void initFrame();

    QHBox *group;               // 232
    QLineEdit *line;            // 236
    CJudgeGroup *judge;         // 240
    CSelectGroup *select;       // 244
    CRubric *rubric;            // 248
    CTextEdit *edit;            // 252
};

class CAnswerWindow : public VMQDialog
{
    Q_OBJECT
public:
    CAnswerWindow(CRubric *r, int number, QWidget *parent = 0, const char *name = 0);

signals:
    void signal_answer();
    void signal_detail();

public slots:
    void slot_saveError2DB();
    void slot_answer();
    void slot_explain();

private:
    void parse();

    int type;                   // 200
    int number;                 // 204
    CRubric *rubric;            // 208
    QStringList answers;        // 212
};

#endif
