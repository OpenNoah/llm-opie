#ifndef VLMOBJECTPARA_H
#define VLMOBJECTPARA_H

#include "nk2dialog.h"

class QComboBox;
class QLabel;
class QLineEdit;
class QPushButton;
class vlColorLabel;

/* VLMObjectPara: the settings of an instrument that shows one quantity of a moving
 * object (du_liang[PHY_NO], kind 1, i40 = 1) */
class VLMObjectPara : public NK2Dialog
{
    Q_OBJECT

public:
    VLMObjectPara(QWidget* parent);
    ~VLMObjectPara();

    void initUI();

private slots:
    void saveData();
    void procNameChanged();

private:
    QLabel* m_label236;           /* +236 */
    QLabel* m_label240;           /* +240 */
    QLabel* m_label244;           /* +244 */
    QLabel* m_label248;           /* +248 */
    QLabel* m_label252;           /* +252 */
    QComboBox* m_combo256;        /* +256 */
    QComboBox* m_combo260;        /* +260 */
    QLineEdit* m_edit264;        /* +264 */
    QLineEdit* m_edit268;        /* +268 */
    vlColorLabel* m_color272;     /* +272 */
    QPushButton* m_button276;      /* +276 */
    QPushButton* m_button280;      /* +280 */

    static const QString PARA_LIST[16];   /* 0x6de630 */
};

#endif /* VLMOBJECTPARA_H */
