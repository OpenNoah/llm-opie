#ifndef MSEXAMMARKINGSCORE_H
#define MSEXAMMARKINGSCORE_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qlist.h>
#include <qstring.h>
#include <qlist.h>
#include <iostream>

class ExamAnswer;
class MSButton;
class MSNoteSheet;
class MSSubjectThemeMarking;
class MSThemeLookingback;
class MyQTextView;
class NK2PushButton;
class PressLabel;
class QCloseEvent;
class QFrame;
class QKeyEvent;
class QLabel;
class QScrollView;
class QTabWidget;
class QVBox;
class QWidget;

class MSExamMarkingScore : public NMQDialog
{
    Q_OBJECT
public:
    MSExamMarkingScore(ExamAnswer *, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~MSExamMarkingScore();
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual void keyPressEvent(QKeyEvent *);
    void readExamPar();
    void addNoMarkingWrongTheme();
    virtual void closeEvent(QCloseEvent *);
    void initSelectFrameUI();
    void initExerciseTotalScoreUI();
    void initExerciseLblPixmapUI();
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    void initExerciseThemeUI(int);
    void initExerciseUI();
    void setDecAddBtnState();
    void initOtherObjectThemeFrameUI();
    void initFillFrameUI();
    void initMulSelectFrameUI();
    void initExamUI();
    void loadDraftWidget();
    void subjectThemeMarkingUI(QString, QString);
    void themeDisplayUI(int, int);
    void getThemeText(int, int, QString &, QString &, int &, int &);

public slots:
    void selMarkingScoreBtnClicked();
    void mulSelMarkingScoreBtnClicked();
    void fillMarkingScoreBtnClicked();
    void objectThemeMarkingScoreBtnClicked();
    void totalScoreBtnClicked();
    void scoreDecBtnClicked();
    void scoreAddBtnClicked();
    void themeScoreBtnClicked();
    void saveTheme();
    void selLableClicked();
    void exerciseSelLableClicked();
    void clearRecordBtnClicked();
    void markingOnCurrentChanged(QWidget *);
    void lookbackOnCurrentChanged(QWidget *);
    void onLookingBackABCDClicked();

signals:
    void clearRecordClick();

public:
    QTabWidget *m_pMarkTab;
    QTabWidget *m_pLookTab;
    MSNoteSheet *m_pNoteSheet;
    MSSubjectThemeMarking *m_pThemeMarking;
    MSThemeLookingback *m_pLookingback;
    int m_iReserved[12];
    int m_iMarkType;
    int m_iMarkIndex;
    int m_iReadIndex;
    int m_iMarkScore;
    int m_iTestIndex;
    QScrollView *m_pScroll;
    QVBox *m_pBox;
    ExamAnswer *m_pExamAnswer;
    NK2PushButton *m_pScoreDecBtn;
    NK2PushButton *m_pScoreAddBtn;
    MSButton *m_pSelBtn;
    QFrame *m_pSelFrame;
    QList<PressLabel> m_selMark;
    QList<PressLabel> m_selLabel;
    int m_iSelCount;
    MSButton *m_pMulSelBtn;
    QFrame *m_pMulSelFrame;
    QList<PressLabel> m_mulSelMark;
    QList<PressLabel> m_mulSelLabel;
    int m_iMulSelCount;
    MSButton *m_pFillBtn;
    QFrame *m_pFillFrame;
    QList<PressLabel> m_fillMark;
    QList<PressLabel> m_fillLabel;
    int m_iFillCount;
    MSButton *m_pOtherBtn;
    QFrame *m_pOtherFrame;
    QList<PressLabel> m_otherMark;
    QList<PressLabel> m_otherLabel;
    int m_iOtherCount;
    MyQTextView *m_pMainView;
    MyQTextView *m_pAnswerView;
    QLabel *m_pScore;
    QLabel *m_pScoreText;
    MSButton *m_pTotalBtn;
    int m_iBaseCount;
    int m_iStrongCount;
    int m_iExtendCount;
    QList<int> m_baseIndex;
    QList<int> m_strongIndex;
    QList<int> m_extendIndex;
    QList<PressLabel> m_exerciseLabel;
    QList<PressLabel> m_exerciseMark;
    int m_iReserved2[2];
};

#endif
