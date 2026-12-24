/* vlcequationamendmain.h: adds an equation to the equation file or amends one (添加方程式, 修改方程式). */
#ifndef VLCEQUATIONAMENDMAIN_H
#define VLCEQUATIONAMENDMAIN_H

#include "nk2dialog.h"
#include "vlcpub.h"

class QComboBox;
class QPushButton;
class QTable;
class VLMNumLineEdit;

class vlcEquationAmendMain : public NK2Dialog
{
    Q_OBJECT
public:
    vlcEquationAmendMain(QString title, int no, QWidget* parent = 0, const char* name = 0);
    ~vlcEquationAmendMain();

public slots:
    void saveData();
    void wenDuSet(int no);

private:
    int  find_chong_fu(int no);
    void setFYTJ(int no);
    void createData(int no);

    QWidget*        m_wenDuLabel;    /* +236 never created, like the next two: for wenDuSet(), which nothing calls */
    QWidget*        m_wenDu;         /* +240 */
    QWidget*        m_wenDuUnit;     /* +244 */
    VLMNumLineEdit* m_mol;           /* +248 反应速度 */
    VLMNumLineEdit* m_balance;       /* +252 平衡常数 */
    QComboBox*      m_tiaojian;      /* +256 反应条件 */
    QComboBox*      m_balanceType;   /* +260 平衡方式 */
    QComboBox*      m_fanyingType;   /* +264 方程式类型 */
    QTable*         m_fyw;           /* +268 反应物 */
    QTable*         m_scw;           /* +272 生成物 */
    QPushButton*    m_ok;            /* +276 */
    QPushButton*    m_cancel;        /* +280 */
    int             m_no;            /* +284 the equation, -1: a new one */
};

#endif /* VLCEQUATIONAMENDMAIN_H */
