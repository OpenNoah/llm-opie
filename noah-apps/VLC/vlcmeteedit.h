/* vlcmeteedit.h: the editor of the reagent file (药品编辑器). */
#ifndef VLCMETEEDIT_H
#define VLCMETEEDIT_H

#include "nk2dialog.h"
#include "vlcpub.h"
#include <qbuttongroup.h>

class NK2SkinButton;
class QPushButton;
class QRadioButton;
class vlcTable;

class vlcMeteEdit : public NK2Dialog
{
    Q_OBJECT
public:
    vlcMeteEdit(QWidget* parent = 0, const char* name = 0);
    ~vlcMeteEdit();

public slots:
    void addLeechdom();              /* stores the file */
    void amend();
    void add();
    void deleted();
    void searchName();
    void sorteInAZ();
    void setTableData(int state);    /* lists the reagents in a state, 0: all */

private:
    void setButtonEnable();
    int  find_yp_symbol(QString str);
    void addSaveData(QString symbol, double fenziliang, int huahejia, double rongjiedu, QColor color);
    void initTitleWidgets();

    int            m_state;          /* +236 the states listed */
    QPushButton*   m_ok;             /* +240 */
    QPushButton*   m_cancel;         /* +244 */
    QPushButton*   m_search;         /* +248 */
    QPushButton*   m_sort;           /* +252 */
    QRadioButton*  m_radio[6];       /* +256 */
    QButtonGroup   m_group;          /* +280 */
    vlcTable*      m_table;          /* +524 */
    NK2SkinButton* m_buttons[3];     /* +528 */
    int            m_w540[2];        /* +540 not used */
};

#endif /* VLCMETEEDIT_H */
