/* vlcequationedit.h: the editor of the equation file (方程式编辑器). */
#ifndef VLCEQUATIONEDIT_H
#define VLCEQUATIONEDIT_H

#include "nk2dialog.h"
#include "vlcpub.h"
#include <qbuttongroup.h>

class NK2SkinButton;
class QPushButton;
class QRadioButton;
class vlcTable;

class vlcEquationEdit : public NK2Dialog
{
    Q_OBJECT
public:
    vlcEquationEdit(QWidget* parent = 0, const char* name = 0);
    ~vlcEquationEdit();

public slots:
    void addLeechdom();              /* stores the file */
    void amend();
    void add();
    void deleted();
    void searchName();
    void sorteInAZ();
    void setTableData(int kind);     /* lists all equations (0), the ionic (1) or the reversible ones (2) */
    void procRadioClecked(int kind);

protected:
    void keyPressEvent(QKeyEvent*);

private:
    void setButtonEnable();
    void initTitleWidgets();

    QPushButton*   m_ok;             /* +236 */
    QPushButton*   m_cancel;         /* +240 */
    QPushButton*   m_search;         /* +244 */
    QPushButton*   m_sort;           /* +248 */
    QRadioButton*  m_radio[3];       /* +252 */
    QButtonGroup   m_group;          /* +264 */
    vlcTable*      m_table;          /* +508 column 1, of width 0, has the equation's index */
    NK2SkinButton* m_buttons[3];     /* +512 */
    int            m_kind;           /* +524 the equations listed */
};

#endif /* VLCEQUATIONEDIT_H */
