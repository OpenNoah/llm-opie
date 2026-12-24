#ifndef VLMSETITEMVECTOR_H
#define VLMSETITEMVECTOR_H

#include <qwidget.h>
#include <qbuttongroup.h>
#include <qfont.h>
#include "vlmthingtype.h"
#include "nk2pub.h"

class QComboBox;
class QLabel;
class QWidget;
class VLMNumLineEdit;
class vlmCheckBox;

/* vlmSetItemVector: the 矢量设置 page of vlmSportObjectSet, the vector of a fixed point
 * Vendor unit from 0x4e62b0; 460 bytes. */
class vlmSetItemVector : public QWidget
{
    Q_OBJECT
public:
    ~vlmSetItemVector();
    int saveData();
    void setJianTouColor(QColor a1);
    void createData_fuzhudian();
    vlmSetItemVector(int w, int h, THINGTYPE type, QWidget* parent = 0, const char* name = 0);

public slots:
    void bianLiangFangShi(int);

private:
    QLabel*          m_label156; /* +156 */
    QLabel*          m_label160; /* +160 */
    QLabel*          m_label164; /* +164 */
    QLabel*          m_label168; /* +168 */
    int              m_i172; /* +172 */
    int              m_i176; /* +176 */
    vlmCheckBox*     m_check180; /* +180 */
    QLabel*          m_label184; /* +184 */
    VLMNumLineEdit*  m_edit188; /* +188 */
    QFont            m_font192; /* +192 */
    QButtonGroup     m_group196; /* +196 */
    QComboBox*       m_combo440; /* +440 */
    QComboBox*       m_combo444; /* +444 */
    QComboBox*       m_combo448; /* +448 */
    QComboBox*       m_combo452; /* +452 */
    int              m_i456; /* +456 */
};

#endif /* VLMSETITEMVECTOR_H */
