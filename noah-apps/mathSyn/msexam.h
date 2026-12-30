#ifndef MSEXAM_H
#define MSEXAM_H

#include "nmqdialog.h"
#include <qstring.h>
#include <iostream>

class ExamAnswer;
class MSExamMarkingScore;
class MSExamOperation;
class MSExamResultCommentsDlg;
class MSMenuForFun;
class QCloseEvent;
class QWidget;

class MSExam : public NMQDialog
{
    Q_OBJECT
public:
    MSExam(int, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~MSExam();
    virtual void closeEvent(QCloseEvent *);
    void setExamType(int);
    QString getScore(QString, QString, QString, QString);
    QString getState(QString, QString, QString, QString);
    bool saveMedal(QString);
    void disResultContinueClicked();
    void clearAnswerFiles();
    void displayExamResult();
    void startExamMarking();
    int continueExamClicked();

public slots:
    void examClicked();
    void startExamClicked();
    void ExamContinueClicked();
    void omExamFinished();
    void omExamMarkingFinished(int);
    void examStartOrContinueClicked(int);

public:
    QString m_strReserved;
    int m_iType;
    MSMenuForFun *m_pMenu;
    ExamAnswer *m_pExamAnswer;
    MSExamOperation *m_pOperation;
    MSExamMarkingScore *m_pMarking;
    int m_iReserved1[2];
    MSExamResultCommentsDlg *m_pComments;
    int m_iReserved2[6];
};

#endif
