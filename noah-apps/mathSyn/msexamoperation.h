#ifndef MSEXAMOPERATION_H
#define MSEXAMOPERATION_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qlist.h>
#include <qstring.h>
#include "msbutton.h"
#include <iostream>

class ExamAnswer;
class MSNoteSheet;
class MyQTextView;
class QCloseEvent;
class QFrame;
class QKeyEvent;
class QLabel;
class QTabWidget;
class QTimer;
class QWidget;

class MSExamOperation : public NMQDialog
{
    Q_OBJECT
public:
    MSExamOperation(ExamAnswer *, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~MSExamOperation();
    void initThemeTypeAndIndex();
    virtual int GetButtonWidth(WindowDecorationInterface::Button);
    int getThemeTypeTotalScore(int);
    void saveTheme();
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    void showDraftWidget();
    void seveDraftWidget();
    virtual void closeEvent(QCloseEvent *);
    void commitExam();
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    void initUI();
    virtual void keyReleaseEvent(QKeyEvent *);
    void loadDraftWidget(QString);

public slots:
    void timeReceived();
    void selABtnClicked();
    void selBBtnClicked();
    void selCBtnClicked();
    void selDBtnClicked();
    void selDraftBtnClicked();
    void subAnswerQuestionBtnClicked();
    void lastTheme();
    void nextTheme();
    void loadTheme();
    void onCurrentChanged(QWidget *);
    void showExamThemeTypeGroupBox();

signals:
    void examFinished(int);

public:
    QTabWidget *m_pTab;
    MSNoteSheet *m_pNoteSheet;
    QList<MSButton> m_selBtns;
    ExamAnswer *m_pExamAnswer;
    QFrame *m_pThemePage;
    MyQTextView *m_pThemeView;
    QWidget *m_pSelBox;
    QWidget *m_pAnswerBox;
    QLabel *m_pTypeLabel;
    MSButton *m_pLastBtn;
    MSButton *m_pNextBtn;
    QLabel *m_pTimeLabel;
    QTimer *m_pTimer;
    int m_iTimeState;
    int m_iTime;
    int m_iReserved1;
    int m_iSelect;
    int m_iFill;
    int m_iAnswer;
    int m_iProve;
    int m_iType;
    int m_iIndex;
    int m_iTheme;
    int m_iDraft;
    MSNoteSheet *m_pDraft;
    int m_iReserved2[2];
};

#endif
