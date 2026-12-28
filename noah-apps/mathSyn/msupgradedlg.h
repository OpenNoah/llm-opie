#ifndef MSUPGRADEDLG_H
#define MSUPGRADEDLG_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qstring.h>

class MSButton;
class MSMoviePlayer;
class QGroupBox;
class QLabel;
class QWidget;

class MSUpGradeDlg : public NMQDialog
{
    Q_OBJECT
public:
    MSUpGradeDlg(QWidget *parent = 0, const char *name = 0, bool = 0, WFlags f = 0);
    ~MSUpGradeDlg();
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    bool isPrompt();
    bool isUpgrade();
    QString getPlayInfo(int, int, bool);
    void iniData(int, int);

protected slots:
    virtual void languageChange();

signals:
    void upgrade();

public:
    QLabel *lblScore;
    QLabel *lblUser;
    QLabel *lblHonor;
    QLabel *lblSpecial;
    QLabel *lblErrSub;
    QLabel *lblStep;
    QLabel *lblPicture;
    QGroupBox *stateLabel;
    MSButton *btnContinue;
    MSMoviePlayer *lblMovie;
    int m_iCurrStep;
    int m_iLastStep;
};

#endif
