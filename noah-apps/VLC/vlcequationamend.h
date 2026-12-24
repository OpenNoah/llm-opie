/* vlcequationamend.h: the condition, the rate, the constant and the direction of an equation in a container (修改);
 * it works on tmp_myrq. */
#ifndef VLCEQUATIONAMEND_H
#define VLCEQUATIONAMEND_H

#include "nk2dialog.h"
#include "vlcpub.h"

class QComboBox;
class QPushButton;
class VLMNumLineEdit;

class vlcEquationAmend : public NK2Dialog
{
    Q_OBJECT
public:
    vlcEquationAmend(int no, QWidget* parent = 0, const char* name = 0);
    ~vlcEquationAmend();

public slots:
    void saveData();

private:
    void setFYTJ(int no);

    VLMNumLineEdit* m_mol;           /* +236 反应速度 */
    VLMNumLineEdit* m_balance;       /* +240 平衡常数 */
    QComboBox*      m_tiaojian;      /* +244 反应条件 */
    QComboBox*      m_balanceType;   /* +248 平衡方式 */
    QPushButton*    m_ok;            /* +252 */
    QPushButton*    m_cancel;        /* +256 */
    int             m_no;            /* +260 the equation in the container */
    int             m_w264;          /* +264 not used */
};

#endif /* VLCEQUATIONAMEND_H */
