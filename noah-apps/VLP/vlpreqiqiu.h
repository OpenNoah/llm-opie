#ifndef VLPREQIQIU_H
#define VLPREQIQIU_H

/* vlpReQiQiu: the settings of a VLPFireBallon. 260 bytes. */

#include "nk2dialog.h"
#include "nk2pub.h"

class VLPFireBallon;
class VLLineEdit;
class QPushButton;

class vlpReQiQiu : public NK2Dialog
{
    Q_OBJECT
public:
    vlpReQiQiu(VLPFireBallon* ballon, QWidget* parent = 0, const char* name = 0);
    ~vlpReQiQiu();

public slots:
    void btnClickOk();

private:
    VLLineEdit*  m_pWeight;        /* +236 */
    VLLineEdit*  m_pVolume;        /* +240 */
    VLLineEdit*  m_pDensity;       /* +244 */
    QPushButton* m_pOk;            /* +248 */
    QPushButton* m_pCancel;        /* +252 */
    VLPFireBallon* m_pBallon;      /* +256 */
};

#endif /* VLPREQIQIU_H */
