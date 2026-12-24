#ifndef VLPYISHUIBEI_H
#define VLPYISHUIBEI_H

/* vlpYiShuiBei: the settings of a VLPOverflowCup, its liquid and how much. 256 bytes. */

#include "nk2dialog.h"
#include "nk2pub.h"

class VLPOverflowCup;
class VLLineEdit;
class QComboBox;
class QPushButton;

class vlpYiShuiBei : public NK2Dialog
{
    Q_OBJECT
public:
    vlpYiShuiBei(VLPOverflowCup* vessel, QWidget* parent = 0, const char* name = 0);
    ~vlpYiShuiBei();

public slots:
    void btnClickOk();

private:
    VLLineEdit*  m_pVolume;        /* +236 */
    QComboBox*   m_pLiquid;        /* +240 */
    QPushButton* m_pOk;            /* +244 */
    QPushButton* m_pCancel;        /* +248 */
    VLPOverflowCup* m_pVessel;     /* +252 */
};

#endif /* VLPYISHUIBEI_H */
