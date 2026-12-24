#ifndef VLMSETITEMPHYSIC_H
#define VLMSETITEMPHYSIC_H

#include <qwidget.h>
#include <qbuttongroup.h>
#include <qcolor.h>
#include <qimage.h>
#include <qstring.h>
#include "vlmthingtype.h"
#include "nk2pub.h"

class QComboBox;
class QLabel;
class QLineEdit;
class QRadioButton;
class QTabWidget;
class QVBox;
class QWidget;
class VLMNumLineEdit;
class vlColorLabel;
class vlmCheckBox;
class vlmLineLabel;
class vlmTabLabelItem;

/* vlmSetItemPhysic: the 物理属性 page of vlmSportObjectSet
 * Vendor unit from 0x494b50; 2896 bytes. */
class vlmSetItemPhysic : public QWidget
{
    Q_OBJECT
public:
    void createData_CWY();
    QString getName();
    void write_temp();
    void createData_JBSX();
    void createData_lianjieganggan();
    void creareData_xuanguaganggan();
    void createData_lianjiexisheng();
    void createData_xuanguaxisheng();
    void createData_lianjietanhuang();
    void createData_xuanguatanhuang();
    void createData_hualun();
    void createData_dingzi();
    void createData_yuanhuguidao();
    void createData_zunijiezhi();
    void createData_cichang();
    void createData_dianchang();
    void createData_dianhe();
    void createData_yinli();
    void createData_value();
    int savePic();
    int drawPic();
    void createData_QTWL();
    void createData_CSD();
    void createData_ACTIONLESS();
    void createData_fuzhudian();
    void re_set();
    void initComBox(QComboBox* a1);
    void createLabelForYL();
    void vlmSetFont(vlmTabLabelItem* a1, bool a2);
    void moveLable(int a1, int a2, int a3);
    void createLabelForCWY();
    void createLeftTab();
    ~vlmSetItemPhysic();
    void createLabelForJBSX();
    void createDianHe();
    void createLabelForHK();
    void crateFuZhuDian();
    void crateDingZi();
    void crateYuanHuGuiDao();
    void crateZhiXianGuiDao();
    void crateLianJieXiSheng();
    void crateXuanGuaXiSheng();
    void crateLianJieTanHuang();
    void crateXuanGuaTanHuang();
    void setRangeRect(int y, int dy, int x, double a4, double a5, double a6, double a7, QWidget* a8);
    void crateJieZhi();
    void setRotundity(int y, int dy, int x, double a4, double a5, double a6, QWidget* a7);
    void crateChiChang();
    void crateDianChang();
    void createOneWidget();
    void createData_zhixianguidao();
    void createData();
    int isIsIdName(QLineEdit* a1);
    int ifIsZero(VLMNumLineEdit* e, QString text, int key, bool neg, bool zero, bool pos);
    int isIsIdName(QLineEdit* a1, QString a2);
    int saveData_lianjieganggan();
    int saveData_lianjiexisheng();
    int ifValidDouble(VLMNumLineEdit* a1);
    int saveData_CWY();
    int saveData_JBSX();
    int saveData_xuanguaganggan();
    int saveData_xuanguaxisheng();
    int saveData_lianjietanhuang();
    int saveData_xuanguatanhuang();
    int saveData_hualun();
    int saveData_dingzi();
    int saveData_yuanhuguidao();
    int saveData_zhixianguidao();
    int saveData_zunijiezhi();
    int saveData_cichang();
    int saveData_dianchang();
    int saveData_dianhe();
    int saveData_yinli();
    int saveData_QTWL();
    void createLabelForQTWLZY();
    int saveData_CSD();
    void createLabelForCSD();
    vlmSetItemPhysic(int w, int h, THINGTYPE type, QWidget* parent = 0, const char* name = 0);
    int saveData_fuzhudian();
    int saveData_VALUE();
    int saveData_ACTIONLESS();
    bool saveData();

signals:
    void getString(const QString&);
    void retrnColor(QColor);
    void getTabId(int);

public slots:
    void drawRangle(int);
    void drawRangleHK(int);
    void CSDcoorChoice(int);
    void QTWLZYcoorChoice(int);
    void ZhiXianGuiDaoZuoBiaoFangShi(int);
    void getWidgetId(QWidget*);
    void setMobileColor(QColor);
    void setBackgroundColor(QColor);
    void setDrawModle(int);
    void setClarity(int);
    void setPicFileName(QString);
    void setR(const QString&);
    void setNumTextA(const QString&);
    void setNumTextB(const QString&);
    void setNumTextC(const QString&);
    void setNumTextD(const QString&);

private:
    int              m_i156; /* +156 */
    int              m_i160; /* +160 */
    vlmTabLabelItem* m_tab164[7]; /* +164 */
    vlmLineLabel*    m_line192; /* +192 */
    vlmLineLabel*    m_line196; /* +196 */
    vlmLineLabel*    m_line200; /* +200 */
    vlmLineLabel*    m_line204[7]; /* +204 */
    vlmLineLabel*    m_line232; /* +232 */
    QLabel*          m_label236; /* +236 */
    QLabel*          m_label240; /* +240 */
    QLabel*          m_label244; /* +244 */
    QLabel*          m_label248; /* +248 */
    QLabel*          m_label252; /* +252 */
    QLabel*          m_label256; /* +256 */
    THINGTYPE        m_type260; /* +260 */
    QLineEdit*       m_edit264; /* +264 */
    VLMNumLineEdit*  m_edit268; /* +268 */
    VLMNumLineEdit*  m_edit272; /* +272 */
    VLMNumLineEdit*  m_edit276; /* +276 */
    VLMNumLineEdit*  m_edit280; /* +280 */
    QColor           m_qcolor284; /* +284 */
    QColor           m_qcolor292; /* +292 */
    int              m_i300; /* +300 */
    QString          m_s304; /* +304 */
    bool             m_b308; /* +308 */
    QImage           m_image312; /* +312 */
    VLMNumLineEdit*  m_edit316; /* +316 */
    VLMNumLineEdit*  m_edit320; /* +320 */
    vlmCheckBox*     m_check324; /* +324 */
    VLMNumLineEdit*  m_edit328; /* +328 */
    VLMNumLineEdit*  m_edit332; /* +332 */
    QRadioButton*    m_radio336; /* +336 */
    QRadioButton*    m_radio340; /* +340 */
    VLMNumLineEdit*  m_edit344; /* +344 */
    QButtonGroup     m_group348; /* +348 */
    VLMNumLineEdit*  m_edit592; /* +592 */
    VLMNumLineEdit*  m_edit596; /* +596 */
    QButtonGroup     m_group600; /* +600 */
    QLabel*          m_label844; /* +844 */
    QLabel*          m_label848; /* +848 */
    QLabel*          m_label852; /* +852 */
    QLabel*          m_label856; /* +856 */
    VLMNumLineEdit*  m_edit860; /* +860 */
    VLMNumLineEdit*  m_edit864; /* +864 */
    VLMNumLineEdit*  m_edit868; /* +868 */
    VLMNumLineEdit*  m_edit872; /* +872 */
    QButtonGroup     m_group876; /* +876 */
    QLabel*          m_label1120; /* +1120 */
    QLabel*          m_label1124; /* +1124 */
    QLabel*          m_label1128; /* +1128 */
    QLabel*          m_label1132; /* +1132 */
    VLMNumLineEdit*  m_edit1136; /* +1136 */
    VLMNumLineEdit*  m_edit1140; /* +1140 */
    VLMNumLineEdit*  m_edit1144; /* +1144 */
    VLMNumLineEdit*  m_edit1148; /* +1148 */
    VLMNumLineEdit*  m_edit1152; /* +1152 */
    VLMNumLineEdit*  m_edit1156; /* +1156 */
    VLMNumLineEdit*  m_edit1160; /* +1160 */
    VLMNumLineEdit*  m_edit1164; /* +1164 */
    VLMNumLineEdit*  m_edit1168; /* +1168 */
    VLMNumLineEdit*  m_edit1172; /* +1172 */
    VLMNumLineEdit*  m_edit1176; /* +1176 */
    VLMNumLineEdit*  m_edit1180; /* +1180 */
    QButtonGroup     m_group1184; /* +1184 */
    QTabWidget*      m_tabs1428; /* +1428 */
    QVBox*           m_box1432; /* +1432 */
    QVBox*           m_box1436; /* +1436 */
    VLMNumLineEdit*  m_edit1440; /* +1440 */
    VLMNumLineEdit*  m_edit1444; /* +1444 */
    int              m_i1448; /* +1448 */
    QButtonGroup     m_group1452; /* +1452 */
    VLMNumLineEdit*  m_edit1696; /* +1696 */
    VLMNumLineEdit*  m_edit1700; /* +1700 */
    QComboBox*       m_combo1704; /* +1704 */
    VLMNumLineEdit*  m_edit1708; /* +1708 */
    QButtonGroup     m_group1712; /* +1712 */
    QComboBox*       m_combo1956; /* +1956 */
    QComboBox*       m_combo1960; /* +1960 */
    QLabel*          m_label1964; /* +1964 */
    QLabel*          m_label1968; /* +1968 */
    QButtonGroup     m_group1972; /* +1972 */
    VLMNumLineEdit*  m_edit2216; /* +2216 */
    VLMNumLineEdit*  m_edit2220; /* +2220 */
    VLMNumLineEdit*  m_edit2224; /* +2224 */
    VLMNumLineEdit*  m_edit2228; /* +2228 */
    VLMNumLineEdit*  m_edit2232; /* +2232 */
    VLMNumLineEdit*  m_edit2236; /* +2236 */
    VLMNumLineEdit*  m_edit2240; /* +2240 */
    VLMNumLineEdit*  m_edit2244; /* +2244 */
    VLMNumLineEdit*  m_edit2248; /* +2248 */
    VLMNumLineEdit*  m_edit2252; /* +2252 */
    VLMNumLineEdit*  m_edit2256; /* +2256 */
    QLineEdit*       m_edit2260; /* +2260 */
    QLineEdit*       m_edit2264; /* +2264 */
    QLineEdit*       m_edit2268; /* +2268 */
    vlColorLabel*    m_color2272; /* +2272 */
    vlmCheckBox*     m_check2276; /* +2276 */
    QString          m_s2280; /* +2280 */
    QColor           m_qcolor2284; /* +2284 */
    QColor           m_qcolor2292; /* +2292 */
    QColor           m_qcolor2300; /* +2300 */
    QString          m_s2308; /* +2308 */
    QString          m_s2312; /* +2312 */
    QString          m_s2316; /* +2316 */
    double           m_d2320[10]; /* +2320 */
    double           m_d2400[10]; /* +2400 */
    double           m_d2480[10]; /* +2480 */
    double           m_d2560[10]; /* +2560 */
    double           m_d2640[24]; /* +2640 */
    int              m_i2832; /* +2832 */
    int              m_i2836; /* +2836 */
    int              m_i2840; /* +2840, not used */
    int              m_i2844; /* +2844, not used */
    bool             m_b2848; /* +2848 */
    double           m_d2856; /* +2856 */
    double           m_d2864; /* +2864 */
    double           m_d2872; /* +2872 */
    double           m_d2880; /* +2880 */
    bool             m_b2888; /* +2888 */
    bool             m_b2889; /* +2889 */
    bool             m_b2890; /* +2890 */
    bool             m_b2891; /* +2891 */
};

#endif /* VLMSETITEMPHYSIC_H */
