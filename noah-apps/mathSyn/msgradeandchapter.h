#ifndef MSGRADEANDCHAPTER_H
#define MSGRADEANDCHAPTER_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qlist.h>
#include <qstring.h>
#include "mskecbutton.h"
#include "nk2pushbutton.h"
#include <iostream>

class MSButton;
class MSTextBox;
class MathDirClass;
class MyQTextView;
class QKeyEvent;
class QLabel;
class QScrollView;
class QVBox;
class QWidget;

class MSGradeAndChapter : public NMQDialog
{
    Q_OBJECT
public:
    MSGradeAndChapter(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~MSGradeAndChapter();
    virtual int GetButtonWidth(WindowDecorationInterface::Button);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void keyReleaseEvent(QKeyEvent *);
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    void refleshLittleChapterNameAreaUI();
    void initChapterLbl(QString);
    void initChapterLbl(int);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    void initUI();
    void setGrade();

public slots:
    void studiedBtnClicked();
    void notstudiedBtnClicked();
    void chapterBtnClicked();
    void gradeBtnClicked();
    void reflashChapter();
    void chapterBtnEnterClicked(int);

public:
    QList<MSKecButton> m_chapterBtns;
    QList<NK2PushButton> m_gradeBtns;
    MyQTextView *m_pTextView;
    QWidget *m_pReserved1;
    MSButton *m_pContinueBtn;
    MSButton *m_pChooseBtn;
    QString m_strReserved;
    MSTextBox *m_pChapterBox;
    QScrollView *m_pScrollView;
    QWidget *m_pReserved2[5];
    QVBox *m_pBtnBox;
    NMQDialog *m_pGradeDlg;
    MathDirClass *m_pDir;
    int m_iReserved3;
    bool m_bCancel;
    int m_iState;
    int m_iReserved4;
    int m_iGrade;
    int m_iChapter;
    int m_iBtnCount;
    int m_iCurrBtn;
    QLabel *m_pTeacher;
};

#endif
