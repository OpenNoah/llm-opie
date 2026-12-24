#ifndef VLPSHAOBEI_H
#define VLPSHAOBEI_H

/* vlpShaoBei: the settings of a VLPBeaker, its liquid, how much and how warm.
 * 260 bytes. */

#include "nk2dialog.h"
#include "nk2pub.h"

class VLPBeaker;
class VLLineEdit;
class QComboBox;
class QPushButton;

class vlpShaoBei : public NK2Dialog
{
    Q_OBJECT
public:
    vlpShaoBei(VLPBeaker* vessel, QWidget* parent = 0, const char* name = 0);
    ~vlpShaoBei();

public slots:
    void btnClickOk();

private:
    VLLineEdit*  m_pVolume;        /* +236 */
    VLLineEdit*  m_pTemperature;   /* +240 */
    QComboBox*   m_pLiquid;        /* +244 */
    QPushButton* m_pOk;            /* +248 */
    QPushButton* m_pCancel;        /* +252 */
    VLPBeaker*   m_pVessel;        /* +256 */
};

#endif /* VLPSHAOBEI_H */
