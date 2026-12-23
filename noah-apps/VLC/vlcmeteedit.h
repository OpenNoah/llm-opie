#ifndef VLCMETEEDIT_H
#define VLCMETEEDIT_H

#include "nk2dialog.h"
#include <qbuttongroup.h>

class QPushButton;
class QRadioButton;
class QGroupBox;
class NK2SkinButton;
class vlcTable;
class vlcTabLabel;

/* vlcMeteEdit */
class vlcMeteEdit : public NK2Dialog
{
    Q_OBJECT
public:
    void setButtonEnable();
    ~vlcMeteEdit();
    int find_yp_symbol(QString a1);
    void deleted();
    void setTableData(int a1);
    void addSaveData(QString a1, double a2, int a3, double a4, QColor a5);
    void add();
    void amend();
    void sorteInAZ();
    void initTitleWidgets();
    void addLeechdom();
    void searchName();
    vlcMeteEdit(QWidget* parent = 0, const char* name = 0);

private:
    int              m236;          /* +236 */
    QPushButton*     m240;          /* +240 */
    QPushButton*     m244;          /* +244 */
    QPushButton*     m248;          /* +248 */
    QPushButton*     m252;          /* +252 */
    QRadioButton*    m256;          /* +256 */
    QRadioButton*    m260;          /* +260 */
    QRadioButton*    m264;          /* +264 */
    QRadioButton*    m268;          /* +268 */
    QRadioButton*    m272;          /* +272 */
    QRadioButton*    m276;          /* +276 */
    QButtonGroup     m280;          /* +280 */
    vlcTable*        m524;          /* +524 */
    NK2SkinButton*   m528;          /* +528 */
    int              m532;          /* +532 */
    QWidget*         m536;          /* +536 */
    int              m540[2];       /* +540 */
};

#endif /* VLCMETEEDIT_H */
