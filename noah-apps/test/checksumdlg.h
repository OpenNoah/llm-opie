#ifndef CHECKSUMDLG_H
#define CHECKSUMDLG_H
#include "nmqdialog.h"

class QLabel;
class QGridLayout;
class QHBoxLayout;

class CheckSumDlg : public NMQDialog
{
    Q_OBJECT
public:
    CheckSumDlg(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = false);
    ~CheckSumDlg();

protected:

protected slots:
    void readCheckSum();

private:
    QLabel *m_nowTitle;
    QLabel *m_rightTitle;
    QLabel *m_resultTitle;
    QLabel *m_name0;
    QLabel *m_now0;
    QLabel *m_right0;
    QLabel *m_result0;
    QLabel *m_name1;
    QLabel *m_now1;
    QLabel *m_right1;
    QLabel *m_result1;
    QLabel *m_name2;
    QLabel *m_now2;
    QLabel *m_right2;
    QLabel *m_result2;
    QLabel *m_name3;
    QLabel *m_now3;
    QLabel *m_right3;
    QLabel *m_result3;
    QLabel *m_name4;
    QLabel *m_now4;
    QLabel *m_right4;
    QLabel *m_result4;
    QLabel *m_name5;
    QLabel *m_now5;
    QLabel *m_right5;
    QLabel *m_result5;
    QLabel *m_name6;
    QLabel *m_now6;
    QLabel *m_right6;
    QLabel *m_result6;
    QLabel *m_name7;
    QLabel *m_now7;
    QLabel *m_right7;
    QLabel *m_result7;
    QGridLayout *m_grid;
    QHBoxLayout *m_layout;
};

#endif
