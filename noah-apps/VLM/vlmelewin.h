#ifndef VLMELEWIN_H
#define VLMELEWIN_H

#include <nmqdialog.h>

class QComboBox;
class QPushButton;
class QSlider;
class QWidget;
class vlColorLabel;
class vlmCheckBox;

/* vlmEleWin: the 电场线绘制设置 dialog, over dian_li_xian[]
 * Vendor unit from 0x48a5b0; 248 bytes. */
class vlmEleWin : public NMQDialog
{
    Q_OBJECT
public:
    ~vlmEleWin();
    vlmEleWin(QWidget* parent = 0, const char* name = 0, bool modal = false,
        WFlags fl = 0, bool hasTaskBar = false);

public slots:
    void saveData();
    void clearData();
    void setPosen(int);

private:
    vlColorLabel*    m_color212; /* +212 */
    QSlider*         m_slider216; /* +216 */
    QComboBox*       m_combo220; /* +220 */
    QComboBox*       m_combo224; /* +224 */
    vlmCheckBox*     m_check228; /* +228 */
    QPushButton*     m_button232; /* +232 */
    QPushButton*     m_button236; /* +236 */
    QPushButton*     m_button240; /* +240 */
    int              m_i244; /* +244 */
};

#endif /* VLMELEWIN_H */
