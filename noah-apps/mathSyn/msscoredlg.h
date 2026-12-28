#ifndef MSSCOREDLG_H
#define MSSCOREDLG_H

#include "nmqdialog.h"

class MSButton;
class QLabel;
class QWidget;

class MSScoreDlg : public NMQDialog
{
    Q_OBJECT
public:
    MSScoreDlg(QWidget *parent = 0, const char *name = 0);
    ~MSScoreDlg();

public slots:
    void scoreDecBtnClicked();
    void scoreAddBtnClicked();
    void onOK();
    void Extend(int, int);

public:
    MSButton *m_pScoreDecBtn;
    MSButton *m_pScoreAddBtn;
    MSButton *m_pOkBtn;
    QLabel *m_pScoreLabel;
    QLabel *m_pTextLabel;
    int m_iScore;
    int m_iMaxScore;
    int m_iMinScore;
};

#endif
