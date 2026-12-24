#ifndef VLPLABSETDIALOG_H
#define VLPLABSETDIALOG_H

/* vlpLabSetDialog: 实验室环境设置, the surroundings (g_db...). 260 bytes. */

#include "nk2dialog.h"
#include "nk2pub.h"

class VLLineEdit;
class QPushButton;

class vlpLabSetDialog : public NK2Dialog
{
    Q_OBJECT
public:
    vlpLabSetDialog(QWidget* parent = 0, const char* name = 0);
    ~vlpLabSetDialog();

public slots:
    void btnClickOk();

private:
    VLLineEdit*  m_pTemperature;   /* +236 */
    VLLineEdit*  m_pPressure;      /* +240 */
    VLLineEdit*  m_pDensity;       /* +244 */
    VLLineEdit*  m_pGravity;       /* +248 */
    QPushButton* m_pOk;            /* +252 */
    QPushButton* m_pCancel;        /* +256 */
};

#endif /* VLPLABSETDIALOG_H */
