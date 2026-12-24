#ifndef VLPLIANGTONG_H
#define VLPLIANGTONG_H

/* vlpLiangTong: the settings of a VLPGraduatedFlask, its liquid and how much. 256 bytes. */

#include "nk2dialog.h"
#include "nk2pub.h"

class VLPGraduatedFlask;
class VLLineEdit;
class QComboBox;
class QPushButton;

class vlpLiangTong : public NK2Dialog
{
    Q_OBJECT
public:
    vlpLiangTong(VLPGraduatedFlask* vessel, QWidget* parent = 0, const char* name = 0);
    ~vlpLiangTong();

public slots:
    void btnClickOk();

private:
    VLLineEdit*  m_pVolume;        /* +236 */
    QComboBox*   m_pLiquid;        /* +240 */
    QPushButton* m_pOk;            /* +244 */
    QPushButton* m_pCancel;        /* +248 */
    VLPGraduatedFlask* m_pVessel;  /* +252 */
};

#endif /* VLPLIANGTONG_H */
