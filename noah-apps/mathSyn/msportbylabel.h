#ifndef MSPORTBYLABEL_H
#define MSPORTBYLABEL_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qstring.h>
#include <qlabel.h>
#include <qpixmap.h>
#include <iostream>

class MSFavorites;
class QWidget;
class MSLabel;
class NK2PushButton;
class QPainter;

class MyButton : public QLabel
{
    Q_OBJECT
public:
    MyButton(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~MyButton();
    virtual void drawContents(QPainter *);

public:
    MSLabel *m_pReasonBtn;
    NK2PushButton *m_pHelpBtn;
    QPixmap m_background;
};

class MSPortByLabel : public NMQDialog
{
    Q_OBJECT
public:
    MSPortByLabel(QWidget *parent = 0, const char *name = 0);
    ~MSPortByLabel();
    void connectSlots();
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    virtual int GetButtonWidth(WindowDecorationInterface::Button);
    void init();

private slots:
    virtual void languageChange();

private slots:
    void errorReasonClick();
    void m_pForgottenBtnClicked();
    void m_pDifficultBtnClicked();
    void m_pInadvertenceBtnClicked();
    void m_pClassicaBtnClicked();
    void m_pIllConsideredBtnClicked();
    void m_pOtherBtnClicked();
    void m_pForgottenHelpBtnClicked();
    void m_pDifficultHelpBtnClicked();
    void m_pInadvertenceHelpBtnClicked();
    void m_pClassicaHelpBtnClicked();
    void m_pIllConsideredHelpBtnClicked();
    void m_pOtherHelpBtnClicked();
    void setBtnIsUsable();

public:
    MyButton *m_pForgottenBtn;
    MyButton *m_pDifficultBtn;
    MyButton *m_pInadvertenceBtn;
    MyButton *m_pClassicaBtn;
    MyButton *m_pIllConsideredBtn;
    MyButton *m_pOtherBtn;
    MSFavorites *m_pFavorites;
};

#endif
