#ifndef MSCHOOSE_H
#define MSCHOOSE_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qstring.h>
#include <iostream>

class MSFontButton;

class MSChoose : public NMQDialog
{
    Q_OBJECT
public:
    MSChoose(QWidget *parent = 0, const char *name = 0);
    ~MSChoose();
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);

private slots:
    void m_pFirstBtnClicked();
    void m_pLastBtnClicked();

signals:
    void BtnIndex(int);

public:
    MSFontButton *m_pFirstBtn;
    MSFontButton *m_pLastBtn;
};

#endif
