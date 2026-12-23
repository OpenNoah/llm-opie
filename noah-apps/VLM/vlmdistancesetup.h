#ifndef VLMDISTANCESETUP_H
#define VLMDISTANCESETUP_H

#include "nk2dialog.h"

class QCheckBox;
class QLabel;
class QLineEdit;
class QPushButton;
class vlColorLabel;

/* VLMDistanceSetup: the settings of a distance instrument between two objects
 * (du_liang[PHY_NO], kind 2) */
class VLMDistanceSetup : public NK2Dialog
{
    Q_OBJECT

public:
    VLMDistanceSetup(QWidget* parent);
    ~VLMDistanceSetup();

    void initUI();

private slots:
    void saveData();

private:
    QLabel* m_label236;           /* +236 */
    QLabel* m_label240;           /* +240 */
    QLabel* m_label244;           /* +244 */
    QLabel* m_label248;           /* +248 */
    QLabel* m_label252;           /* +252 */
    QLabel* m_label256;           /* +256 */
    QLabel* m_label260;           /* +260 */
    QLineEdit* m_edit264;        /* +264 */
    QLineEdit* m_edit268;        /* +268 */
    vlColorLabel* m_color272;     /* +272 */
    QCheckBox* m_check276;        /* +276 */
    QPushButton* m_button280;      /* +280 */
    QPushButton* m_button284;      /* +284 */
};

#endif /* VLMDISTANCESETUP_H */
