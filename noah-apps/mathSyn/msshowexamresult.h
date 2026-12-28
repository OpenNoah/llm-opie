#ifndef MSSHOWEXAMRESULT_H
#define MSSHOWEXAMRESULT_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qstring.h>
#include <iostream>

class MSMoviePlayer;
class QLabel;

class MSShowExamResult : public NMQDialog
{
    Q_OBJECT
public:
    MSShowExamResult(int score, bool upgrade, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~MSShowExamResult();
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    void initUI();

public:
    bool m_bUpgrade;
    int m_iScore;
    QLabel *m_pScore;
    QLabel *m_pUser;
    QLabel *m_pHonor;
    QLabel *m_pSpecial;
    QLabel *m_pErrSub;
    QLabel *m_pStep;
    MSMoviePlayer *m_pMovie;
};

#endif
