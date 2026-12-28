#ifndef MSFINALDLG_H
#define MSFINALDLG_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qstring.h>

class MSButton;
class QLabel;
class QTextView;
class QWidget;

class MSFinalDlg : public NMQDialog
{
    Q_OBJECT
public:
    MSFinalDlg(QWidget *parent = 0, const char *name = 0, bool = 0, WFlags f = 0);
    ~MSFinalDlg();
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    void showText(QString);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    void iniUI();

protected slots:
    virtual void languageChange();
    void onBtn();

public:
    MSButton *btnPoints;
    MSButton *btnWrong;
    MSButton *btnMorePractice;
    QTextView *m_pText;
    QLabel *m_pTeacher;
    int m_iResult;
};

#endif
