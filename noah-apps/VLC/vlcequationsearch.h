/* vlcequationsearch.h: looks up equations of the equation file by their reactants, products or both (查询方程式). */
#ifndef VLCEQUATIONSEARCH_H
#define VLCEQUATIONSEARCH_H

#include "nk2dialog.h"
#include "vlcpub.h"
#include <qbuttongroup.h>
#include <qvaluelist.h>

class QPushButton;
class QRadioButton;
class vlcEditTable;

class vlcEquationSearch : public NK2Dialog
{
    Q_OBJECT
public:
    vlcEquationSearch(QWidget* parent = 0, const char* name = 0);
    ~vlcEquationSearch();

    QValueList<int> getAnswer() { return m_answer; }

public slots:
    void addLeechdom();

private:
    int m_find_scw(int no);
    int m_find_fyw(int no);

    QPushButton*    m_ok;            /* +236 */
    QPushButton*    m_cancel;        /* +240 */
    QRadioButton*   m_radio[3];      /* +244 by reactants, products, both */
    QButtonGroup    m_group;         /* +256 */
    vlcEditTable*   m_fyw;           /* +500 反应物 */
    vlcEditTable*   m_scw;           /* +504 生成物 */
    QValueList<int> m_answer;        /* +508 the equations found */
};

#endif /* VLCEQUATIONSEARCH_H */
