#ifndef VLPGOUMA_H
#define VLPGOUMA_H

/* vlpGouMa: the settings of a VLPGrapnel. 252 bytes. */

#include "nk2dialog.h"
#include "nk2pub.h"

class VLPGrapnel;
class VLLineEdit;
class QPushButton;

class vlpGouMa : public NK2Dialog
{
    Q_OBJECT
public:
    vlpGouMa(VLPGrapnel* grapnel, QWidget* parent = 0, const char* name = 0);
    ~vlpGouMa();

public slots:
    void btnClickOk();

private:
    VLLineEdit*  m_pWeight;        /* +236 */
    QPushButton* m_pOk;            /* +240 */
    QPushButton* m_pCancel;        /* +244 */
    VLPGrapnel*  m_pGrapnel;       /* +248 */
};

#endif /* VLPGOUMA_H */
