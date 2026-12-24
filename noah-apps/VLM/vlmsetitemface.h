#ifndef VLMSETITEMFACE_H
#define VLMSETITEMFACE_H

#include <qwidget.h>
#include <qbuttongroup.h>
#include <qcolor.h>
#include "vlmthingtype.h"
#include "nk2pub.h"

class NMFileBrowser;
class QComboBox;
class QLabel;
class QPushButton;
class QSlider;
class QWidget;
class vlColorLabel;
class vlmCheckBox;

/* vlmSetItemFace: the 外观属性 page of vlmSportObjectSet
 * Vendor unit from 0x4c3a90; 792 bytes. */
class vlmSetItemFace : public QWidget
{
    Q_OBJECT
public:
    QColor getMobileColor();
    void createData_waiguan();
    int saveData_huakuai();
    ~vlmSetItemFace();
    void createFanceForMobile();
    void createFanceForHuaKuai();
    int saveData_lianjieganggan();
    void createData_lianjieganggan();
    int saveData_xuanguaganggan();
    void creareData_xuanguaganggan();
    int saveData_lianjiexisheng();
    void createData_lianjiexisheng();
    int saveData_xuanguaxisheng();
    void createData_xuanguaxisheng();
    int saveData_lianjietanhuang();
    void createData_lianjietanhuang();
    int saveData_hualun();
    void createData_hualun();
    int saveData_dingzi();
    void createData_dingzi();
    int saveData_xuanguatanhuang();
    void createData_xuanguatanhuang();
    int saveData_guidao();
    void createData_guidao();
    int saveData_zunijiezhi();
    void createData_zunijiezhi();
    int saveData_cichang();
    void createData_cichang();
    int saveData_dianchang();
    void createData_dianchang();
    int saveData_yinli();
    void createData_yinli();
    int saveData_dianhe();
    bool saveData();
    void createData_dianhe();
    void createData();
    void createFanceForDianHe();
    vlmSetItemFace(int w, int h, THINGTYPE type, QWidget* parent = 0, const char* name = 0);

signals:
    void returnMobileColor(QColor);
    void returnBackgroundColor(QColor);
    void returnDrawModle(int);
    void returnPicName(QString);
    void returnClarityModle(int);

public slots:
    void newValue(int);
    void newValueO(int);
    void drawMobileColor(QColor);
    void drawBackgroundColor(QColor);
    void returnModle(int);
    void getPicFileName();
    void getClarityModle();
    void endOpenFile();

private:
    int              m_i156; /* +156 */
    int              m_i160; /* +160 */
    QButtonGroup     m_group164; /* +164 */
    int              m_i408; /* +408, not used */
    QLabel*          m_label412; /* +412 */
    vlColorLabel*    m_color416; /* +416 */
    vlColorLabel*    m_color420; /* +420 */
    vlmCheckBox*     m_check424; /* +424 */
    QButtonGroup     m_group428; /* +428 */
    vlColorLabel*    m_color672; /* +672 */
    vlColorLabel*    m_color676; /* +676 */
    vlColorLabel*    m_color680; /* +680 */
    QComboBox*       m_combo684; /* +684 */
    QComboBox*       m_combo688; /* +688 */
    QComboBox*       m_combo692; /* +692 */
    QSlider*         m_slider696; /* +696 */
    QSlider*         m_slider700; /* +700 */
    int              m_i704; /* +704, not used */
    QPushButton*     m_button708; /* +708 */
    THINGTYPE        m_type712; /* +712 */
    NMFileBrowser*   m_browser716; /* +716 */
    QColor           m_qcolor720; /* +720 */
    QColor           m_qcolor728; /* +728 */
    QColor           m_qcolor736; /* +736 */
    int              m_i744; /* +744 */
    int              m_i748; /* +748 */
    int              m_i752; /* +752 */
    int              m_i756; /* +756, not used */
    int              m_i760; /* +760 */
    int              m_i764; /* +764 */
    int              m_i768; /* +768 */
    int              m_i772; /* +772 */
    int              m_i776; /* +776 */
    int              m_i780; /* +780 */
    int              m_i784; /* +784 */
    int              m_i788; /* +788 */
};

#endif /* VLMSETITEMFACE_H */
