#ifndef VLMSELECTOBJECT_H
#define VLMSELECTOBJECT_H

#include "nk2dialog.h"

class QComboBox;
class QListBox;
class QPushButton;
class QWidget;

/* VLMSelectObject: the object chooser, a list of the things of one type
 * Vendor unit from 0x490d60; 256 bytes. */
class VLMSelectObject : public NK2Dialog
{
    Q_OBJECT
public:
    ~VLMSelectObject();
    void initTypeList();
    void initUI();
    VLMSelectObject(QWidget* parent = 0, const char* name = 0);

private slots:
    void procOkClicked();
    void procTypeSelected(int);

private:
    QComboBox*       m_combo236; /* +236 */
    QListBox*        m_listBox240; /* +240 */
    QPushButton*     m_button244; /* +244 */
    QPushButton*     m_button248; /* +248 */
    int              m_i252; /* +252 */
};

#endif /* VLMSELECTOBJECT_H */
