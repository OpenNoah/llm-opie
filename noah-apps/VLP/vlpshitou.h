#ifndef VLPSHITOU_H
#define VLPSHITOU_H

/* vlpShiTou: the settings of a VLPStone; weight and volume follow each other. 260
 * bytes. */

#include "nk2dialog.h"
#include "nk2pub.h"

class VLPStone;
class VLLineEdit;
class QPushButton;

class vlpShiTou : public NK2Dialog
{
    Q_OBJECT
public:
    vlpShiTou(VLPStone* stone, QWidget* parent = 0, const char* name = 0);
    ~vlpShiTou();

public slots:
    void btnClickOk();
    void procWeightChanged();
    void procVolumeChanged();

private:
    VLLineEdit*  m_pWeight;        /* +236 */
    VLLineEdit*  m_pVolume;        /* +240 */
    QPushButton* m_pOk;            /* +244 */
    QPushButton* m_pCancel;        /* +248 */
    VLPStone*    m_pStone;         /* +252 */
    int          m_iSetting;       /* +256 the dialog itself changes a text */
};

#endif /* VLPSHITOU_H */
