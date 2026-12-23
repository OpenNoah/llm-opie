#ifndef VLCEQUATIONEDIT_H
#define VLCEQUATIONEDIT_H

#include "nk2dialog.h"
#include <qbuttongroup.h>

class QPushButton;
class QRadioButton;
class QGroupBox;
class NK2SkinButton;
class vlcTable;
class vlcTabLabel;

/* vlcEquationEdit */
class vlcEquationEdit : public NK2Dialog
{
    Q_OBJECT
public:
    void setButtonEnable();
    ~vlcEquationEdit();
    void setTableData(int a1);
    void add();
    void procRadioClecked(int a1);
    void searchName();
    void initTitleWidgets();
    vlcEquationEdit(QWidget* parent = 0, const char* name = 0);
    void addLeechdom();
    void keyPressEvent(QKeyEvent* a1);
    void deleted();
    void sorteInAZ();
    void amend();

private:
    QPushButton*     m236;          /* +236 */
    QPushButton*     m240;          /* +240 */
    QPushButton*     m244;          /* +244 */
    QPushButton*     m248;          /* +248 */
    QRadioButton*    m252;          /* +252 */
    QRadioButton*    m256;          /* +256 */
    QRadioButton*    m260;          /* +260 */
    QButtonGroup     m264;          /* +264 */
    vlcTable*        m508;          /* +508 */
    NK2SkinButton*   m512;          /* +512 */
    int              m516;          /* +516 */
    QWidget*         m520;          /* +520 */
    int              m524;          /* +524 */
};

#endif /* VLCEQUATIONEDIT_H */
