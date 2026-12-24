#ifndef VLMSETITEMDYNAMIC_H
#define VLMSETITEMDYNAMIC_H

#include <qwidget.h>
#include "vlmthingtype.h"
#include "nk2pub.h"

class QLabel;
class QWidget;
class vlmCheckBox;
class vlmLineLabel;
class vlmTabLabelItem;

/* vlmSetItemDynamic: the 动态显示 page of vlmSportObjectSet
 * Vendor unit from 0x4cede0; 760 bytes. */
class vlmSetItemDynamic : public QWidget
{
    Q_OBJECT
public:
    void createData();
    int saveData();
    ~vlmSetItemDynamic();
    void createLabelForQTL();
    void createLabelForJSD();
    void createLabelForBDL();
    void createLeftTab();
    void createLabelForSD();
    vlmSetItemDynamic(int w, int h, THINGTYPE type, QWidget* parent = 0, const char* name = 0);

public slots:
    void drawRangle(int);

private:
    int              m_i156; /* +156 */
    int              m_i160; /* +160 */
    int              m_i164; /* +164 */
    int              m_i168; /* +168 */
    vlmCheckBox*     m_check172[64]; /* +172 */
    vlmTabLabelItem* m_tab428; /* +428 */
    vlmTabLabelItem* m_tab432; /* +432 */
    vlmTabLabelItem* m_tab436; /* +436 */
    vlmTabLabelItem* m_tab440; /* +440 */
    vlmLineLabel*    m_line444; /* +444 */
    vlmLineLabel*    m_line448; /* +448 */
    vlmLineLabel*    m_line452; /* +452 */
    vlmLineLabel*    m_line456[7]; /* +456 */
    vlmLineLabel*    m_line484; /* +484 */
    QLabel*          m_label488; /* +488 */
    QLabel*          m_label492; /* +492 */
    QLabel*          m_label496; /* +496 */
    QLabel*          m_label500; /* +500 */
    int              m_i504[64]; /* +504 */
};

#endif /* VLMSETITEMDYNAMIC_H */
