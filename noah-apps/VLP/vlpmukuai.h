#ifndef VLPMUKUAI_H
#define VLPMUKUAI_H

/* vlpMuKuai: the settings of a VLPWood; its weight follows from its size. 260
 * bytes. */

#include "nk2dialog.h"
#include "nk2pub.h"

class VLPWood;
class VLLineEdit;
class QPushButton;

class vlpMuKuai : public NK2Dialog
{
    Q_OBJECT
public:
    vlpMuKuai(VLPWood* wood, QWidget* parent = 0, const char* name = 0);
    ~vlpMuKuai();

public slots:
    void btnClickOk();
    void procValueChanged(const QString&);

private:
    VLLineEdit*  m_pWeight;        /* +236 only shown */
    VLLineEdit*  m_pHeight;        /* +240 */
    VLLineEdit*  m_pArea;          /* +244 */
    QPushButton* m_pOk;            /* +248 */
    QPushButton* m_pCancel;        /* +252 */
    VLPWood*     m_pWood;          /* +256 */
};

#endif /* VLPMUKUAI_H */
