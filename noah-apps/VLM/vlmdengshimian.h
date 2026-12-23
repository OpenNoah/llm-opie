#ifndef VLMDENGSHIMIAN_H
#define VLMDENGSHIMIAN_H

#include <nmqdialog.h>

class QComboBox;
class QPushButton;
class QSlider;
class QWidget;
class vlColorLabel;
class vlmCheckBox;

/* vlmDengShiMian: the 等势面绘制设置 dialog, over deng_shi_mian[]
 * Vendor unit from 0x48d880; 256 bytes. */
class vlmDengShiMian : public NMQDialog
{
    Q_OBJECT
public:
    ~vlmDengShiMian();
    vlmDengShiMian(QWidget* parent = 0, const char* name = 0, bool modal = false,
        WFlags fl = 0, bool hasTaskBar = false);

public slots:
    void saveData();
    void clearData();
    void setPosenA(int);
    void setPosenB(int);

private:
    vlColorLabel*    m_color212; /* +212 */
    QSlider*         m_slider216; /* +216 */
    QSlider*         m_slider220; /* +220 */
    QComboBox*       m_combo224; /* +224 */
    vlmCheckBox*     m_check228; /* +228 */
    QPushButton*     m_button232; /* +232 */
    QPushButton*     m_button236; /* +236 */
    QPushButton*     m_button240; /* +240 */
    int              m_i244; /* +244 */
    int              m_i248; /* +248 */
};

#endif /* VLMDENGSHIMIAN_H */
