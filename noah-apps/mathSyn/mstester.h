#ifndef MSTESTER_H
#define MSTESTER_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qlist.h>
#include <qstring.h>
#include "testinfo.h"
#include "msbutton.h"
#include <iostream>

class ExamAnswer;
class MSDialog;
class MSNoteSheet;
class MathConfigTestClass;
class MathTestClass;
class MyQTextView;
class NK2PushButton;
class QCloseEvent;
class QEvent;
class QKeyEvent;
class QLabel;
class QObject;
class QScrollView;
class QTabWidget;
class QTimerEvent;
class QWidget;
class TestLoadArg;

// Which exercises of the lesson are shown, both ends included
struct TestRange
{
    TestRange()
    {
        m_iLast = 0;
        m_iFirst = 0;
    }
    void setRange(int first, int last)
    {
        m_iFirst = first;
        m_iLast = last;
    }

    int m_iFirst;
    int m_iLast;
};

class MSTester : public NMQDialog
{
    Q_OBJECT
public:
    MSTester(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~MSTester();
    void reserved1();
    void reserved2();
    void saveExamScore(int, QChar);
    int getRangeCount();
    int getCount();
    QScrollView * getCurrentScrollView();
    void setText(QString);
    void clearPages();
    MSDialog * getInfoPad(QString);
    void connectForTrain();
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    int AddLoadArg(TestLoadArg *);
    int getTypeIndex(int);
    void updateTitle();
    void setABCDState(char);
    void LoadErrConfigTest(int, int);
    void CallQuit(bool);
    void checkTestState();
    void updateABCD(bool, int);
    int getLeft_Backward();
    uint getLeft_Forward();
    int getTestLeft();
    virtual bool eventFilter(QObject *, QEvent *);
    MSButton * getBtn(QWidget *, int);
    void setDecAddBtnState();
    void autoSaveNote();
    void addAnswerPage(bool);
    void addNotePage(bool);
    void addMainTextPage(bool);
    virtual void closeEvent(QCloseEvent *);
    CheckResult checkAnswer(QString);
    void iniBtns(int);
    static void AddtoFav(int, int &, QWidget *);
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    void SetInco(int);
    CheckResult CheckAndScoreSubject(QString);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    void makeBarOnPage(QWidget**, QWidget**);
    virtual CheckResult SingleSelecttionCheck(QString);
    virtual CheckResult MultSelectionCheck(QString);
    virtual CheckResult FillSpaceCheck(QString);
    virtual CheckResult OtherSubjectCheck(QString);
    void iniAnswerPage(bool, bool);
    virtual void timerEvent(QTimerEvent *);
    static void clearMyAnswerFile(int, ExamAnswer *);
    static void clearAnswerFiles(int, ExamAnswer *);
    void initPages();
    void readyAndShow();
    void iniData(MathConfigTestClass *);
    void LoadFavConfigTest(int, int);
    void iniData(MathTestClass *);
    void LoadTest(int, bool = false);
    void CheckAndLoad(int, bool);
    void CheckAndLoad(TestLoadArg *, bool);
    int loadTestArg(int);

public slots:
    void onBtn();
    void onNext();
    void onPrev();
    void scoreAddBtnClicked();
    void scoreDecBtnClicked();
    void submitTest();
    void onLeaveThisTest();
    void onTabchanged(QWidget *);

protected slots:
    virtual void languageChange();
    virtual void keyPressEvent(QKeyEvent *);

signals:
    void prev();
    void next();
    void removeErrIndex(int, int, int);

public:
    MyQTextView *m_pTextView;
    QTabWidget *m_pTab;
    ExamAnswer *m_pExamAnswer;
    TestInfo m_info;
    TestAnswer m_answer;
    int m_iCurrTest;
    int m_iCurrArg;
    QList<MSButton> m_buttons;
    QList<TestLoadArg> m_args;
    int m_iCorrect;
    int m_iTimeCount;
    TestRange m_range;
    int m_iMode;
    QLabel *m_pResultPic;
    int m_iAllDone;
    bool m_bQuit;
    MyQTextView *m_pAnswerView;
    int m_iConfigIndex;
    int m_iConfig;
    QWidget *m_pMainPage;
    QWidget *m_pAnswerPage;
    QWidget *m_pNotePage;
    bool m_bMainPage;
    bool m_bAnswerPage;
    bool m_bNotePage;
    QWidget *m_pMainBar;
    QWidget *m_pAnswerBar;
    QWidget *m_pNoteBar;
    NK2PushButton *m_pScoreDecBtn;
    NK2PushButton *m_pScoreAddBtn;
    QLabel *m_pScore;
    QLabel *m_pScoreText;
    int m_iReserved;
    QLabel *m_pMinus;
    QLabel *m_pPlus;
};

#endif
