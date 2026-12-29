#ifndef NSSTESTER_H
#define NSSTESTER_H

#include <iostream>
#include <qdatetime.h>
#include <qlist.h>
#include <qpixmap.h>
#include <qstring.h>
#include "NSSErrorFile.h"
#include "NSSQDialog.h"

class MyCDQLabel;
class MyNMQTextView;
class NSSDriver;
class NSSExerciseBase;
class NSSManuscriptDlg;
class NSSPushButton;
class NSSTestClass;
class QScrollView;
class QVBoxLayout;

// One question of the test
struct TesterData
{
    TesterData()
    {
        file = "";
        path = "";
        directory = "";
        bookId = 0;
        tips = "";
        text = "";
        answer = "";
        parse = "";
        state = 0;
        type = 0;
        fullScore = 0;
        score = 0;
        subject = 0;
        totalScore = 0;
        subQuestion = 0;
    }

    QString file;           // the package
    QString path;           // the exercise in it
    QString directory;      // the question
    int     bookId;
    QString tips;
    QString text;
    QString answer;
    QString parse;
    int     state;          // NSSExerciseBase::State
    int     type;           // NSSTestType
    int     fullScore;
    int     score;
    int     subject;
    int     totalScore;     // of the exercise
    int     subQuestion;
};

// What came of a test
struct NSSExerciseResult
{
    NSSExerciseResult() : type( 0 ), time( 0 ), integral( 0 ), captured( 0 ), full( 0 ) {}

    int type;
    int time;
    int integral;
    int captured;
    int full;
};

// The questions of an exercise, one after the other.
class NSSTester : public NSSQDialog
{
    Q_OBJECT
public:
    enum Mode { EXERCISE, MOREEXERCISE, STUDY, ERRORBOOK, COLLECTION };

    NSSTester( int mode, NSSDriver *driver, QWidget *parent = 0, const char *name = 0 );
    ~NSSTester();

    void initData( int state, int mode, QString path );
    void loadOneData( int state, int mode, QString path, int index );
    void setTestList( QList<ErrorSubject> list );

    NSSExerciseResult m_result;

signals:
    void closeTester();

public slots:
    void close();
    void showManuscript();
    void showTips();
    void submit();
    void nextQuestion();
    void chooseRight();
    void chooseError();
    void complete();
    void showHand( int id );
    void setResult( QString &text );

protected:
    virtual bool eventFilter( QObject *o, QEvent *e );
    virtual void keyPressEvent( QKeyEvent *e );

private:
    void initUI();
    void initBtn( int mode );
    int getTestScore( int count, int index );
    void getNewScore();
    int calculateIntegral( int minutes );
    void setDataList( NSSTestClass *test, QString file, QString path, QString directory, int subject, int fullScore, int totalScore,
                      int bookId, int subQuestion );
    void loadData( int index );
    QPixmap getPixmap( const QString &name );   // RE: not called, name free

    NSSPushButton      *m_pHelp;
    NSSPushButton      *m_pClose;
    NSSPushButton      *m_pManuscript;
    NSSPushButton      *m_pTips;
    NSSPushButton      *m_pSubmit;
    NSSPushButton      *m_pNext;
    QScrollView        *m_pScrollView;
    MyCDQLabel         *m_pTitle;
    NSSExerciseBase    *m_pExercise;
    NSSPushButton      *m_pComplete;
    QWidget            *m_pContent;
    QVBoxLayout        *m_pLayout;
    NSSManuscriptDlg   *m_pPaper;
    int                 m_current;
    QList<ErrorSubject> m_errors;
    QList<TesterData>   m_data;
    NSSDriver          *m_pDriver;
    QTime              *m_pTime;
    QString             m_name;
    bool                m_bAllCaptured;     // the last errors that were due
    int                 m_dueCount;
    int                 m_oldScore;         // from the times before
    int                 m_rightCount;
    int                 m_score;
    Mode                m_mode;
    int                 m_state;            // NSSManageDlg::m_state
    int                 m_single;           // one question only
    int                 m_captured;
    QString             m_reserved1;
    QString             m_reserved2;
    int                 m_handId;
};

// A hint to a question
class NSSTipsDlg : public NSSQDialog
{
    Q_OBJECT
public:
    NSSTipsDlg( QWidget *parent = 0, const char *name = 0 );
    ~NSSTipsDlg();

    void setText( QString text );

protected:
    virtual bool eventFilter( QObject *o, QEvent *e );
    virtual void keyPressEvent( QKeyEvent *e );

private:
    void initUI();

    MyNMQTextView *m_pView;
    NSSPushButton *m_pOk;
    int            m_x;
    int            m_y;
    QPixmap        m_back;
};

#endif
