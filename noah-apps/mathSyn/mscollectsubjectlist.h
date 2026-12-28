#ifndef MSCOLLECTSUBJECTLIST_H
#define MSCOLLECTSUBJECTLIST_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qlist.h>
#include <qstring.h>
#include "mscheckbox.h"
#include <qtextview.h>
#include <iostream>

class MSButton;
class MSFavorites;
class MSReadTest;
class MSTester;
class QLabel;
class QScrollView;
class QWidget;
class QWidgetStack;

class MSCollectSubjectList : public NMQDialog
{
    Q_OBJECT
public:
    MSCollectSubjectList(QWidget *parent = 0, const char *name = 0);
    ~MSCollectSubjectList();
    void getDeleteIndex(int *, int);
    void getListSubNum(MSFavorites *, int);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    bool setCollectAll();
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    QString getLabelString(QString);
    virtual int GetButtonWidth(WindowDecorationInterface::Button);
    QString getSubLabel(int);
    QString getCurrChapter(QString);
    QString getChapterString(int);
    QString getSectionString(int);
    int getSubTestNum(int);
    void setListContent(int);

private slots:
    virtual void languageChange();

private slots:
    void openBtnClicked();
    void deleteBtnClicked();
    void previousBtnClicked();
    void nextBtnClicked();
    void getSubNum(bool);
    void subIsChecked(int);
    void previousSub();
    void nextSub();
    QString readSubContent(int, int);
    void setBtnIsabled();
    void setViewContent(int);

signals:
    void usableFalse();

public:
    QWidgetStack *m_pStack;
    QList<MSCheckBox> m_checks;
    QList<QTextView> m_contents;
    QList<QTextView> m_labels;
    QScrollView *m_pView;
    QWidget *m_pPage;
    MSCheckBox *m_pCheck;
    QTextView *m_pContent;
    QTextView *m_pLabel;
    QLabel *m_pNumLabel;
    MSButton *m_pOpenBtn;
    MSButton *m_pDeleteBtn;
    MSButton *m_pPreviousBtn;
    MSButton *m_pNextBtn;
    int *m_pSelected;
    int m_iSelected;
    int m_iConfig;
    QString m_strChapter;
    QString m_strSection;
    int m_iCount;
    int m_iPages;
    int m_iPage;
    int m_iPageCount;
    MSReadTest *m_pReadTest;
    MSFavorites *m_pFavorites;
    MSTester *m_pTester;
    int m_iCurr;
    int m_iTest;
    QString m_strPath;
    bool *m_pAllSelected;
    bool *m_pLoaded;
    static QString s_strSection;
    static int s_iErrorType;
};

#endif
