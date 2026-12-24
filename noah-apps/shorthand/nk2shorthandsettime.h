#ifndef NK2SHORTHANDSETTIME_H
#define NK2SHORTHANDSETTIME_H

#include <nmqdialog.h>

class QHBoxLayout;
class QPushButton;
class QRadioButton;
class QVBoxLayout;

// Asks for the time after which a word is finished.
class NK2ShortHandSetTime : public NMQDialog
{
    Q_OBJECT
public:
    NK2ShortHandSetTime(int time, QWidget *parent = 0, const char *name = 0);
    ~NK2ShortHandSetTime();

    int getIntervalTime() const;

public slots:
    void DealEnterBtn();
    void DealCancelBtn();
    void setIntervalTime(int id);

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    void initUI();
    void setCheckedRadioBtn(int &time);

    QRadioButton *m_pFastBtn;
    QRadioButton *m_pNormalBtn;
    QRadioButton *m_pSlowBtn;
    QPushButton *m_pEnterBtn;
    QPushButton *m_pCancelBtn;
    int m_oldId;
    int m_id;                   // 0: fast, 1: normal, 2: slow
    int m_oldTime;
    int m_time;
    QVBoxLayout *m_pBtnLayout;
    QHBoxLayout *m_pMainLayout;
};

#endif
