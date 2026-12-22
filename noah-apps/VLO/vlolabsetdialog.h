#ifndef VLOLABSETDIALOG_H
#define VLOLABSETDIALOG_H

/* vloLabSetDialog: the 实验属性 (experiment settings) dialog (vendor TU
 * 0x5089D0..0x50D180, moc unit 0x55F260..). Edits the experiment-wide
 * globals (intro text, origin, line width, speed, colours, which
 * auxiliary lines to draw).
 *
 * Object layout (304 B; NK2Dialog ends at +236):
 *   +236 VLLineEdit*   m_editX          origin x (g_iCentreX)
 *   +240 VLLineEdit*   m_editY
 *   +244 VLLineEdit*   m_editLineWidth
 *   +248 vlColorLabel* m_colorAxis      坐标轴颜色 (g_iUtensilColor)
 *   +252 vlColorLabel* m_colorBg
 *   +256 vlColorLabel* m_colorNormal
 *   +260 QLineEdit*    m_editIntro
 *   +264 QSlider*      m_slider         speed
 *   +268 QCheckBox*    m_chk[6]         the s_strCheck lines
 *   +292 QPushButton*  m_btnOk
 *   +296 QPushButton*  m_btnCancel
 *   +300 int           m_iSuDu          createSuDu; never initialised */

#include "nk2dialog.h"

class QLineEdit;
class QSlider;
class QCheckBox;
class QPushButton;
class VLLineEdit;
class vlColorLabel;

class vloLabSetDialog : public NK2Dialog
{
    Q_OBJECT
public:
    vloLabSetDialog(QWidget* parent = 0, const char* name = 0);
    ~vloLabSetDialog();

public slots:
    void createSuDu(int v);
    void btnClickOk();

public:
    VLLineEdit*   m_editX;          /* +236 */
    VLLineEdit*   m_editY;          /* +240 */
    VLLineEdit*   m_editLineWidth;  /* +244 */
    vlColorLabel* m_colorAxis;      /* +248 */
    vlColorLabel* m_colorBg;        /* +252 */
    vlColorLabel* m_colorNormal;    /* +256 */
    QLineEdit*    m_editIntro;      /* +260 */
    QSlider*      m_slider;         /* +264 */
    QCheckBox*    m_chk[6];         /* +268 */
    QPushButton*  m_btnOk;          /* +292 */
    QPushButton*  m_btnCancel;      /* +296 */
    int           m_iSuDu;          /* +300 */
};

#endif /* VLOLABSETDIALOG_H */
