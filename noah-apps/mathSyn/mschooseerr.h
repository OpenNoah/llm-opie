#ifndef MSCHOOSEERR_H
#define MSCHOOSEERR_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qlist.h>
#include <qstring.h>
#include "msheadlabel.h"

class MSErrFavorite;
class MSTester;
class NK2PushButton;
class QScrollView;
class QWidget;

class MSChooseErr : public NMQDialog
{
    Q_OBJECT
public:
    MSChooseErr(QWidget *parent = 0, const char *name = 0);
    ~MSChooseErr();
    int getSubTestNum(int);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    void setSubIndexFlag(int);
    void setListContent(int);
    void getListSubNum(MSErrFavorite *, int);

private slots:
    virtual void languageChange();

private slots:
    void guideBtnClicked();
    void m_pOldSubClicked();
    void m_pNewOneClicked();
    void m_pNewTwoClicked();
    void setErrIndex(int, int, int);
    void upgrade();

signals:
    void captureAllSub();

public:
    NK2PushButton *m_pGuideBtn;
    QScrollView *m_pView;
    QList<MSLabel> m_indexs;
    QList<MSLabel> m_oldSubs;
    QList<MSLabel> m_newOnes;
    QList<MSLabel> m_oneMarks;
    QList<MSLabel> m_newTwos;
    QList<MSLabel> m_twoMarks;
    QWidget *m_pPage;
    MSLabel *m_pIndex;
    MSLabel *m_pOldSub;
    MSLabel *m_pNewOne;
    MSLabel *m_pOneMark;
    MSLabel *m_pNewTwo;
    MSLabel *m_pTwoMark;
    MSErrFavorite *m_pErrFavorite;
    MSTester *m_pTest;
    int m_iCount;
    int m_iCurrTest;
    bool *m_pOneRight;
    bool *m_pTwoRight;
    bool m_bUpgrade;
};

#endif
