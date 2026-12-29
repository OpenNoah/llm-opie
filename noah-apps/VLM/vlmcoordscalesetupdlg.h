#ifndef VLMCOORDSCALESETUPDLG_H
#define VLMCOORDSCALESETUPDLG_H

#include "nk2dialog.h"

class QKeyEvent;
class QPushButton;
class VLLineEdit;

/* VLMCoordScaleSetupDlg: asks for the scale of a new experiment (metres per 50 pixels
 * of the picture it draws) */
class VLMCoordScaleSetupDlg : public NK2Dialog
{
    Q_OBJECT

public:
    VLMCoordScaleSetupDlg(QWidget* parent);
    ~VLMCoordScaleSetupDlg();

    double scale();
    void initUI();
    static bool IsNumeric(QString& s);

private slots:
    void checkInput();
    void callInput();
    void akeyPressed(QKeyEvent*);

private:
    double m_d240;            /* +240 */
    char m_reserved248[16];   /* +248, not used by the unit */
    VLLineEdit* m_edit264;       /* +264 */
    QPushButton* m_button268;      /* +268 */
    double m_d272;            /* +272, not used by the unit; the vendor allocates 280 bytes */
};

#endif /* VLMCOORDSCALESETUPDLG_H */
