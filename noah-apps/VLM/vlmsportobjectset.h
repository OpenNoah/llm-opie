#ifndef VLMSPORTOBJECTSET_H
#define VLMSPORTOBJECTSET_H

#include "nk2dialog.h"
#include "vlmthingtype.h"
#include "vlmcanvasview.h"   /* E_CREATE_KEY */
#include <qstringlist.h>

class QCheckBox;
class QComboBox;
class QGroupBox;
class QLineEdit;
class QMultiLineEdit;
class QPushButton;
class QTabWidget;
class QWidget;
class vlColorLabel;
class vlmSetItem;
class vlmSetItemBlink;
class vlmSetItemDynamic;
class vlmSetItemFace;
class vlmSetItemHelp;
class vlmSetItemPhysic;
class vlmSetItemVariable;
class vlmSetItemVector;

/* vlmSportObjectSet: the attribute dialog of a thing on the canvas, a QTabWidget over the vlmSetItem* pages
 * Vendor unit from 0x474db0; 336 bytes. */
class vlmSportObjectSet : public NK2Dialog
{
    Q_OBJECT
public:
    THINGTYPE getThingType(E_CREATE_KEY key, THINGTYPE type);
    void getValbList(QStringList& a1, QStringList& a2);
    ~vlmSportObjectSet();
    void createDongZhuData();
    void createDuoZhuData();
    int saveDongZhuData();
    void dealPubValue(int save);
    void setupTab8();
    void setupTab7();
    void setupTab6();
    void setupTab5();
    void setupTab4();
    void setupTab3();
    void setupTab2();
    void setupTab1();
    void setupMainTab();
    vlmSportObjectSet(E_CREATE_KEY key, THINGTYPE type, QWidget* parent, const char* name = 0);
    int saveDuoZhuData();

public slots:
    void setString(const QString&);
    void setId(int);
    void setJianToColor(QColor);
    void saveData();
    void createProgEdit();
    void procVariantSelected(int);

private:
    QTabWidget*      m_tabs236; /* +236 */
    QPushButton*     m_button240; /* +240 */
    QPushButton*     m_button244; /* +244 */
    QPushButton*     m_button248; /* +248 */
    QCheckBox*       m_check252; /* +252 */
    QCheckBox*       m_check256; /* +256 */
    THINGTYPE        m_type260; /* +260 */
    int              m_i264; /* +264 */
    int              m_corner; /* +268 */
    int              m_i272; /* +272 */
    int              m_i276; /* +276 */
    int              m_i280; /* +280 */
    QGroupBox*       m_groupBox284; /* +284 */
    vlmSetItemPhysic* m_physic288; /* +288 */
    vlmSetItemFace*  m_face292; /* +292 */
    vlmSetItemDynamic* m_dynamic296; /* +296 */
    vlmSetItemBlink* m_blink300; /* +300 */
    vlmSetItemVariable* m_variable304; /* +304 */
    vlmSetItemHelp*  m_help308; /* +308 */
    vlmSetItemVector* m_vector312; /* +312 */
    vlColorLabel*    m_color316; /* +316 */
    QLineEdit*       m_edit320; /* +320 */
    QMultiLineEdit*  m_memo324; /* +324 */
    QCheckBox*       m_check328; /* +328 */
    QComboBox*       m_combo332; /* +332 */
};

#endif /* VLMSPORTOBJECTSET_H */
