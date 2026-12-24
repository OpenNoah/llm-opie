/* vlcsearchequation.h: the options of the automatic search for equations (搜索方程式). */
#ifndef VLCSEARCHEQUATION_H
#define VLCSEARCHEQUATION_H

#include "nk2dialog.h"
#include "vlcpub.h"
#include <qbuttongroup.h>

class QCheckBox;
class QPushButton;
class QRadioButton;

class vlcSearchEquation : public NK2Dialog
{
    Q_OBJECT
public:
    vlcSearchEquation(QWidget* parent = 0, const char* name = 0);
    ~vlcSearchEquation();

    /* with the equations between ions; with the 扩展 ones; 0: by the sources, 1: by sources and targets */
    void getSearchSet(bool* lizi, bool* kuozhan, int* way);

public slots:
    void saveData();

private:
    QPushButton*  m_cancel;       /* +236 */
    QPushButton*  m_ok;           /* +240 */
    QCheckBox*    m_liziCheck;    /* +244 */
    QCheckBox*    m_kuozhanCheck; /* +248 */
    QRadioButton* m_source;       /* +252 */
    QRadioButton* m_both;         /* +256 */
    QButtonGroup  m_group;        /* +260 */
    bool          m_lizi;         /* +504 */
    bool          m_kuozhan;      /* +505 */
    int           m_way;          /* +508 */
};

#endif /* VLCSEARCHEQUATION_H */
