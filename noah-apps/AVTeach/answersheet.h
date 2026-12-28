#ifndef ANSWERSHEET_H
#define ANSWERSHEET_H

#include <qstring.h>
#include <qwidget.h>
#include "avt.h"

class AnswerPanel;
class MyQTextView;
class NK2SkinButton;
class QHBox;
class QPushButton;

struct tagAnswer {
    QString answer;             // the user's
    bool seen;                  // the right one was shown
};

// A tagRubric as HTML
struct tagQuestion {
    char type;                  // see AnswerPanel; 39: no answer to choose
    QString unused;
    QString question;
    QString answer;
    QString explain;
    QString testPoint;
};

// Exercises
class AnswerSheet : public QWidget
{
    Q_OBJECT
public:
    AnswerSheet(tagDir *dir, QWidget *parent = 0, const char *name = 0);
    ~AnswerSheet();

protected:
    void showEvent(QShowEvent *);

protected slots:
    void procAnswerClicked();
    void procQuestionClicked();
    void procResultClicked();
    void procTestPointClicked();
    void procPriorClicked();
    void procNextClicked();
    void procAnswerCommit(QString answer);
    void procMultiAnswerChanged(QString answer);

private:
    void loadRubric(int no);
    void setState(int state);

    tagRubricList *m_list;
    tagAnswer *m_answers;
    int m_no;
    int m_unused;
    MyQTextView *m_view;
    QWidget *m_bottomBar;
    AnswerPanel *m_panel;
    QHBox *m_panelBox;
    QPushButton *m_answerBtn;
    QPushButton *m_questionBtn;
    QPushButton *m_resultBtn;
    QPushButton *m_testPointBtn;
    NK2SkinButton *m_priorBtn;
    NK2SkinButton *m_nextBtn;
    tagQuestion m_question;
    bool m_first;
};

#endif
