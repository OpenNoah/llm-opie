#ifndef MSMENUFORFUN_H
#define MSMENUFORFUN_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qlist.h>
#include <qstring.h>
#include "msfontbutton.h"
#include <iostream>

class MSButton;
class NK2PushButton;
class QScrollView;
class QWidget;

class MSMenuForFun : public NMQDialog
{
    Q_OBJECT
public:
    MSMenuForFun(QWidget *parent = 0, const char *name = 0);
    ~MSMenuForFun();
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    void setGuideMedia(int, QString);
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    void insertViewAndManageBtn();
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    int AddItem(QString);

public slots:
    void onButtonClicked();
    void ExecGuideCMD();

signals:
    void ButtonClicked(int);

public:
    QList<MSFontButton> m_buttons;
    QWidget *m_pBox;
    QScrollView *m_pView;
    NK2PushButton *m_pGuideBtn;
    MSButton *m_pManageBtn;
    int m_iTop;
    int m_iSpacing;
    int m_iBtnWidth;
    int m_iBtnHeight;
    int m_iSelected;
    QString m_strGuide;
    int m_iGuide;
};

#endif
