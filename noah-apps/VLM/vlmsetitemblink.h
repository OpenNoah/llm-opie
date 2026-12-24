#ifndef VLMSETITEMBLINK_H
#define VLMSETITEMBLINK_H

#include <qwidget.h>
#include "vlmthingtype.h"
#include "nk2pub.h"

class QLabel;
class QWidget;
class VLMNumLineEdit;
class vlmCheckBox;
class vlmLineLabel;
class vlmTabLabelItem;

/* vlmSetItemBlink: the 闪照设置 page of vlmSportObjectSet
 * Vendor unit from 0x4d22b0; 516 bytes. */
class vlmSetItemBlink : public QWidget
{
    Q_OBJECT
public:
    ~vlmSetItemBlink();
    int saveData();
    void createLabelQTL();
    void createLabelBDL();
    void createLabelJSD();
    void createLabelSD();
    void createLabelWY();
    void createLeftTab();
    vlmSetItemBlink(int w, int h, THINGTYPE type, QWidget* parent = 0, const char* name = 0);

public slots:
    void drawRangle(int);
    void isShow();

private:
    int              m_i156; /* +156 */
    int              m_i160; /* +160 */
    int              m_i164; /* +164 */
    int              m_i168; /* +168 */
    VLMNumLineEdit*  m_edit172; /* +172 */
    vlmCheckBox*     m_check176[64]; /* +176 */
    vlmTabLabelItem* m_tab432; /* +432 */
    vlmTabLabelItem* m_tab436; /* +436 */
    vlmTabLabelItem* m_tab440; /* +440 */
    vlmTabLabelItem* m_tab444; /* +444 */
    vlmTabLabelItem* m_tab448; /* +448 */
    vlmLineLabel*    m_line452; /* +452 */
    vlmLineLabel*    m_line456; /* +456 */
    vlmLineLabel*    m_line460; /* +460 */
    vlmLineLabel*    m_line464[7]; /* +464 */
    vlmLineLabel*    m_line492; /* +492 */
    QLabel*          m_label496; /* +496 */
    QLabel*          m_label500; /* +500 */
    QLabel*          m_label504; /* +504 */
    QLabel*          m_label508; /* +508 */
    QLabel*          m_label512; /* +512 */
};

#endif /* VLMSETITEMBLINK_H */
