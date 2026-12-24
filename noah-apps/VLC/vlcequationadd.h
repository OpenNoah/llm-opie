/* vlcequationadd.h: adds an equation of the equation file to a container (添加方程式), in tmp_myrq. */
#ifndef VLCEQUATIONADD_H
#define VLCEQUATIONADD_H

#include "nk2dialog.h"
#include "vlcpub.h"

class QPushButton;
class vlcTable;

class vlcEquationAdd : public NK2Dialog
{
    Q_OBJECT
public:
    vlcEquationAdd(QWidget* parent = 0, const char* name = 0);
    ~vlcEquationAdd();

    int     getAnswer();     /* the place in tmp_myrq.fcs, whether it is new or was there */
    QString getAdd();        /* the text of a new equation */

public slots:
    void clickAdded();

private:
    void createFangChengShi();

    QPushButton* m_ok;         /* +236 */
    QPushButton* m_cancel;     /* +240 */
    vlcTable*    m_table;      /* +244 */
    QString      m_text;       /* +248 */
    int          m_answer;     /* +252 */
};

#endif /* VLCEQUATIONADD_H */
