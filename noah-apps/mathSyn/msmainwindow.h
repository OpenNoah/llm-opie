#ifndef MSMAINWINDOW_H
#define MSMAINWINDOW_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qpixmap.h>
#include <qstring.h>
#include <iostream>

class ExamAnswer;
class MSButton;
class MSFontButton;
class MSHeadLabel;
class MSMenuForFun;
class MSTextViewerDialog;
class QCloseEvent;
class QGroupBox;
class QKeyEvent;
class QWidget;

class MSMainWindow : public NMQDialog
{
    Q_OBJECT
public:
    MSMainWindow(QWidget *parent = 0, const char *name = 0);
    ~MSMainWindow();
    virtual void keyPressEvent(QKeyEvent *);
    void waitSoundStopToLoopLast(int);
    int getTotal();
    int showScoreDlg(ExamAnswer *);
    MSTextViewerDialog * getTextViewer(bool);
    bool userLogin();
    bool startInterface();
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual void keyReleaseEvent(QKeyEvent *);
    void CallExit();
    int onContinue();
    void updateFunBtnState();
    void playBranchSound();
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    QString searchResource(QString);
    void setGradeAndChapter(int);
    bool initLibFileDriver(QString);
    bool tryToOpenPackage(QString);
    void updateMainTitle();
    void ReadyToGo();
    bool Run(QString);
    virtual int GetButtonWidth(WindowDecorationInterface::Button);

public slots:
    virtual void closeEvent(QCloseEvent *);
    void onPoints();
    void onTraining();
    void onSelectedPoint(int);
    void onTrainingCMD(int);
    void qizqimoExamBtnClicked();
    void zkaogkaoExamBtnClicked();
    void preLoadKnowedgeClum(int);
    void onManageScoreRequest();
    void clearRecord();
    void onResourceSelected(int);
    void addFileName(const QString &);
    void loadResourceFile(QString);
    void loopLastSound();
    void updateImage();
    void Start();

private slots:
    virtual void languageChange();
    QPixmap getPixmap(QString);
    void headProtrait();
    void errorTrain();
    void myCollect();

public:
    MSHeadLabel *m_pHeadLabel;
    MSButton *m_pErrorTrainBtn;
    MSButton *m_pMyCollectBtn;
    MSFontButton *m_pPointsBtn;
    MSFontButton *m_pTrainingBtn;
    MSFontButton *m_pQizqimoBtn;
    MSFontButton *m_pZkaogkaoBtn;
    QGroupBox *m_pStateBox;
    MSMenuForFun *m_pTrainingMenu;
    int m_iCurrPoint;
    int m_iCurrTest;
    ExamAnswer *m_pExamAnswer;
    int m_iContinue;
    QString m_strFile;
};

#endif
