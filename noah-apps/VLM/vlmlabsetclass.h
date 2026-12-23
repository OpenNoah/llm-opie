#ifndef VLMLABSETCLASS_H
#define VLMLABSETCLASS_H

#include "nk2dialog.h"
#include <qbuttongroup.h>

class QFrame;
class QPushButton;
class QTabWidget;
class QVBox;
class QWidget;
class VLMNumLineEdit;
class vlColorLabel;
class vlmCheckBox;

/* vlmLabSetClass: the 实验设置 dialog, step, precision, time and display options of the experiment
 * Vendor unit from 0x47adb0; 632 bytes. */
class vlmLabSetClass : public NK2Dialog
{
    Q_OBJECT
public:
    void vectorShowSet();
    ~vlmLabSetClass();
    void setupMainTab();
    void setupTab3();
    void setupTab2();
    void setupTab1();
    vlmLabSetClass(QWidget* parent = 0, const char* name = 0, bool modal = false,
        WFlags fl = 0, bool hasTaskBar = false);

public slots:
    void clickBut(int);
    void resetBut();
    void saveData();

private:
    QTabWidget*      m_tabs236; /* +236 */
    QPushButton*     m_button240; /* +240 */
    QPushButton*     m_button244; /* +244 */
    int              m_i248; /* +248 */
    int              m_i252; /* +252 */
    vlColorLabel*    m_color256; /* +256 */
    vlmCheckBox*     m_check260; /* +260 */
    vlmCheckBox*     m_check264; /* +264 */
    vlmCheckBox*     m_check268; /* +268 */
    vlmCheckBox*     m_check272; /* +272 */
    vlmCheckBox*     m_check276; /* +276 */
    vlmCheckBox*     m_check280; /* +280 */
    vlmCheckBox*     m_check284; /* +284 */
    vlmCheckBox*     m_check288; /* +288 */
    vlmCheckBox*     m_check292; /* +292 */
    void*            m_unused296[8];  /* +296 no unit uses them */
    QVBox*           m_box328; /* +328 */
    QFrame*          m_frame332; /* +332 */
    VLMNumLineEdit*  m_edit336; /* +336 */
    VLMNumLineEdit*  m_edit340; /* +340 */
    VLMNumLineEdit*  m_edit344; /* +344 */
    VLMNumLineEdit*  m_edit348; /* +348 */
    VLMNumLineEdit*  m_edit352; /* +352 */
    QPushButton*     m_button356; /* +356 */
    QVBox*           m_box360; /* +360 */
    QFrame*          m_frame364; /* +364 */
    VLMNumLineEdit*  m_edit368; /* +368 */
    VLMNumLineEdit*  m_edit372; /* +372 */
    VLMNumLineEdit*  m_edit376; /* +376 */
    QPushButton*     m_button380; /* +380 */
    QButtonGroup     m_group384; /* +384 */
};

#endif /* VLMLABSETCLASS_H */
