#ifndef VLPWENDUKA_H
#define VLPWENDUKA_H

/* vlpWenDuKa: the settings of a VLPTempCard, its time. 252 bytes. */

#include "nk2dialog.h"
#include "nk2pub.h"

class VLPTempCard;
class VLLineEdit;
class QPushButton;

class vlpWenDuKa : public NK2Dialog
{
    Q_OBJECT
public:
    vlpWenDuKa(VLPTempCard* card, QWidget* parent = 0, const char* name = 0);
    ~vlpWenDuKa();

public slots:
    void btnClickOk();

private:
    VLLineEdit*  m_pTime;          /* +236 */
    QPushButton* m_pOk;            /* +240 */
    QPushButton* m_pCancel;        /* +244 */
    VLPTempCard* m_pCard;          /* +248 */
};

#endif /* VLPWENDUKA_H */
