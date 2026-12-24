/* vlmsportobjectset.cpp: vlmSportObjectSet: the attribute dialog of a thing on the canvas, see vlmsportobjectset.h. */

#include "vlmsportobjectset.h"
#include "nk2dialog.h"
#include "nk2messagebox.h"
#include "vlcolorlabel.h"
#include "vlmprogramwnd.h"
#include "vlmsetitemblink.h"
#include "vlmsetitemdynamic.h"
#include "vlmsetitemface.h"
#include "vlmsetitemhelp.h"
#include "vlmsetitemphysic.h"
#include "vlmsetitemvariable.h"
#include "vlmsetitemvector.h"
#include <qaccel.h>
#include <qcheckbox.h>
#include <qcolor.h>
#include <qcombobox.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qgroupbox.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qmultilineedit.h>
#include <qpainter.h>
#include <qpushbutton.h>
#include <qstringlist.h>
#include <qtabwidget.h>
#include <qvbox.h>
#include "vlmkernel.h"
#include "vlmdraw.h"
#include "vlmguifun.h"
#include <qpe/qpeapplication.h>
#include <math.h>
#include "mytoolbar.h"   /* YI_FONT_WIDTH, YI_FONT_HEIGHT */

/* the object new ones are copied from, and the name being edited */
S_OBJ aaaa;
QString pIdName;
QString old_name;

/* @0x474db0 */
THINGTYPE vlmSportObjectSet::getThingType(E_CREATE_KEY key, THINGTYPE type)
{
    THINGTYPE t = THING_OBJ;
    if (key == 1) {
        if (type < THING_EE && type != THING_NONE)
            t = type;
        return t;
    } else if (key > 1 && type == THING_NONE) {
        switch (key) {
        case 2:
            return THING_EE;
        case 3:
            return THING_EA;
        case 5:
            return THING_BA;
        case 6:
            return THING_MM;
        case 7:
            return THING_ZZ;
        case 12:
            return THING_TH;
        case 13:
            return THING_E_TH;
        case 14:
            return THING_TB;
        case 15:
            return THING_CT;
        case 16:
            return THING_SH;
        case 17:
            return THING_E_SH;
        case 18:
            return THING_GAN;
        case 19:
            return THING_E_GAN;
        case 20:
            return THING_DINGZI;
        case 21:
            return THING_HUALUN;
        case 51:
            return THING_FUZHUDIAN;
        case 62:
            return THING_DONGZHU;
        case 300:
            return THING_CURVE;
        case 1000:
            return THING_DUOZHU;
        }
    }
    return THING_OBJ;
}

/* @0x474f9c */
void vlmSportObjectSet::getValbList(QStringList& a1, QStringList& a2)
{
    m_variable304->getValbList(a1, a2);
}

/* @0x474fbc */
void vlmSportObjectSet::createProgEdit()
{
    VLMProgramWnd::edit(PHY_NO + 1, this);
}

/* @0x474fe4 */
void vlmSportObjectSet::setId(int a1)
{
    m_i280 = a1;
    if (m_variable304 != 0)
        m_variable304->setId(a1);
}

/* @0x475014 */
void vlmSportObjectSet::setString(const QString& a1)
{
    pIdName = a1;
    if (m_variable304 != 0)
        m_variable304->setString(a1);
}

/* @0x475088 */
void vlmSportObjectSet::setJianToColor(QColor a1)
{
    m_vector312->setJianTouColor(QColor(a1));
}

/* @0x47514c */
vlmSportObjectSet::~vlmSportObjectSet()
{
}

/* @0x4751ac */
void vlmSportObjectSet::createDongZhuData()
{
    m_edit320->setText(zhu_shi[PHY_NO].s44);
    m_check328->setChecked(zhu_shi[PHY_NO].i40 == 2);
    m_color316->setBackgroundColor(QColor(zhu_shi[PHY_NO].i20));
}

/* @0x4752a8 */
void vlmSportObjectSet::createDuoZhuData()
{
    m_memo324->setText(zhu_shi_s[PHY_NO].l48.join("\n"));
    qDebug(">>>>>zhu_shi_s[PHY_NO].color == %d", zhu_shi_s[PHY_NO].i24);
    m_color316->setBackgroundColor(QColor(zhu_shi_s[PHY_NO].i24));
}

/* @0x475558 */
int vlmSportObjectSet::saveDongZhuData()
{
    QString s = m_edit320->text();
    if (s.isEmpty()) {
        NK2MessageBox::warning(this, "", tr("\xc7\xeb\xcc\xee\xc8\xeb\xd7\xa2\xca\xcd!"));   /* 请填入注释! */
        return 0;
    }
    zhu_shi[PHY_NO].s44 = s;
    if (m_check328->isChecked())
        zhu_shi[PHY_NO].i40 = 2;
    else
        zhu_shi[PHY_NO].i40 = 1;
    QFont f(font());
    f.setPointSize(12);
    QFontMetrics fm(f);
    zhu_shi[PHY_NO].i20 = qcolorToInt(m_color316->backgroundColor());
    zhu_shi[PHY_NO].i24 = fm.height();
    zhu_shi[PHY_NO].i32 = 12;
    return 1;
}

/* @0x475a44 */
void vlmSportObjectSet::dealPubValue(int save)
{
    int i;
    if (!(m_type260 < THING_FUZHUDIAN))
        return;
    switch (m_type260) {
    case THING_EE:
        i = sub_struct_name_to_index(EE_name[PHY_NO]);
        break;
    case THING_MM:
        i = sub_struct_name_to_index(MMM_name[PHY_NO]);
        break;
    case THING_EA:
        i = sub_struct_name_to_index(EA_name[PHY_NO]);
        break;
    case THING_BA:
        i = sub_struct_name_to_index(BA_name[PHY_NO]);
        break;
    case THING_ZZ:
        i = sub_struct_name_to_index(ZZ_name[PHY_NO]);
        break;
    case THING_TB:
        i = sub_struct_name_to_index(TB_name[PHY_NO]);
        break;
    case THING_CT:
        i = sub_struct_name_to_index(CT_name[PHY_NO]);
        break;
    case THING_TH:
        i = sub_struct_name_to_index(TH_name[PHY_NO]);
        break;
    case THING_E_TH:
        i = sub_struct_name_to_index(E_TH_name[PHY_NO]);
        break;
    case THING_SH:
        i = sub_struct_name_to_index(SH_name[PHY_NO]);
        break;
    case THING_E_SH:
        i = sub_struct_name_to_index(E_SH_name[PHY_NO]);
        break;
    case THING_GAN:
        i = sub_struct_name_to_index(GAN_name[PHY_NO]);
        break;
    case THING_E_GAN:
        i = sub_struct_name_to_index(E_GAN_name[PHY_NO]);
        break;
    case THING_DINGZI:
        i = sub_struct_name_to_index(ding_zi[PHY_NO].s24);
        break;
    case THING_HUALUN:
        i = sub_struct_name_to_index(hua_lun[PHY_NO].s28);
        break;
    }
    if (save == 0) {
        if (m_type260 >= THING_OBJ && m_type260 <= THING_XIEMIAN) {
            m_i272 = s_obj[PHY_NO].i116;
            m_i276 = s_obj[PHY_NO].i120;
        } else {
            m_i272 = sub_struct[i]->i4;
            m_i276 = sub_struct[i]->i8;
        }
    } else {
        if (m_type260 >= THING_OBJ && m_type260 <= THING_XIEMIAN) {
            s_obj[PHY_NO].i116 = m_check256->isChecked();
            s_obj[PHY_NO].i120 = m_check252->isChecked();
        } else {
            sub_struct[i]->i4 = m_check256->isChecked();
            sub_struct[i]->i8 = m_check252->isChecked();
        }
    }
}

/* @0x4763a8 */
void vlmSportObjectSet::procVariantSelected(int a1)
{
    if (a1 <= 0)
        return;
    QString s = "{" + myallbl.b[a1 - 1].name + "}";
    m_edit320->insert(s);
    m_combo332->setCurrentItem(0);
}

/* @0x476734 */
void vlmSportObjectSet::setupTab8()
{
    if (m_type260 < 21 || m_type260 >= 23)
        return;
    QLabel* label1 = new QLabel(this);
    label1->setGeometry(10, 10, 200, 20);
    if (m_type260 == THING_DONGZHU) {
        label1->setText(tr("\xd7\xa2\xca\xcd\xd7\xd6\xb6\xce:"));   /* 注释字段: */
        m_edit320 = new QLineEdit(this);
        m_edit320->setDefInputMethods(31, 8);
        m_edit320->setGeometry(10, 40, 300, 20);
        m_edit320->setFocus();
        m_check328 = new QCheckBox(tr("\xcf\xd4\xca\xbe\xb1\xdf\xbf\xf2"), this);   /* 显示边框 */
        m_check328->setGeometry(10, 70, 70, 20);
        QLabel* label2 = new QLabel(tr("\xd7\xd6\xcc\xe5\xd1\xd5\xc9\xab:"), this);   /* 字体颜色: */
        label2->setGeometry(120, 70, 60, 22);
        m_color316 = new vlColorLabel(this);
        m_color316->setGeometry(label2->x() + label2->width(), 70, 30, 20);
        m_button248 = new QPushButton(tr("\xb1\xe0\xbc\xad\xb3\xcc\xd0\xf2"), this);   /* 编辑程序 */
        m_button248->setGeometry(20, 100, 80, 22);
        connect(m_button248, SIGNAL(clicked()), this, SLOT(createProgEdit()));
        m_combo332 = new QComboBox(this);
        m_combo332->setGeometry(120, 100, 180, 22);
        m_combo332->clear();
        m_combo332->insertItem(tr("\xd1\xa1\xd4\xf1\xb1\xe4\xc1\xbf\xb2\xe5\xc8\xeb\xb5\xb1\xc7\xb0\xce\xbb\xd6\xc3"));   /* 选择变量插入当前位置 */
        if (myallbl.num > 0) {
            for (int i = 0; i < myallbl.num; i++)
                m_combo332->insertItem(myallbl.b[i].name);
        }
        connect(m_combo332, SIGNAL(activated(int)), this, SLOT(procVariantSelected(int)));
        m_combo332->setCurrentItem(0);
        createDongZhuData();
    } else {
        m_groupBox284 = new QGroupBox(this);
        m_groupBox284->setGeometry(10, 3, 300, 90);
        m_memo324 = new QMultiLineEdit(m_groupBox284);
        m_memo324->setGeometry(1, 1, m_groupBox284->width() - 2, m_groupBox284->height() - 2);
        m_memo324->setFrameStyle(0);
        m_memo324->setWordWrap(QMultiLineEdit::WidgetWidth);
        m_memo324->setFocus();
        m_memo324->setDefInputMethods(29, 16);
        QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
        label1->setText(tr("\xd7\xd6\xcc\xe5\xd1\xd5\xc9\xab"));   /* 字体颜色 */
        label1->move(10, 130);
        m_color316 = new vlColorLabel(this);
        m_color316->setGeometry(label1->x() + label1->width(), label1->y(), 30, 20);
        createDuoZhuData();
    }
}

/* @0x477278 */
void vlmSportObjectSet::setupTab7()
{
    if (m_type260 != 20)
        return;
    QVBox* box1 = new QVBox(m_tabs236, 0, 0, 1);
    m_vector312 = new vlmSetItemVector(m_corner, m_i264, m_type260, box1);
    connect(m_physic288, SIGNAL(retrnColor(QColor)), this, SLOT(setJianToColor(QColor)));
    m_tabs236->addTab(box1, tr("\xca\xb8\xc1\xbf\xc9\xe8\xd6\xc3"));   /* 矢量设置 */
}

/* @0x4774b0 */
void vlmSportObjectSet::setupTab6()
{
    if (m_type260 < 5 || (m_type260 >= THING_DINGZI && m_type260 <= THING_DUOZHU))
        return;
    QVBox* box1 = new QVBox(m_tabs236, 0, 0, 1);
    m_help308 = new vlmSetItemHelp(m_corner, m_i264, m_type260, box1);
    m_tabs236->addTab(box1, tr("\xb0\xef\xd6\xfa\xd0\xc5\xcf\xa2"));   /* 帮助信息 */
}

/* @0x4776f0 */
void vlmSportObjectSet::setupTab5()
{
    if (m_type260 >= 20)
        return;
    QVBox* box1 = new QVBox(m_tabs236, 0, 0, 1);
    m_variable304 = new vlmSetItemVariable(m_corner, m_i264, m_type260, box1);
    setString(pIdName);
    setId(m_i280);
    m_tabs236->addTab(box1, tr("\xb1\xe4\xc1\xbf\xc1\xd0\xb1\xed"));   /* 变量列表 */
}

/* @0x477934 */
void vlmSportObjectSet::setupTab4()
{
    if (m_type260 >= THING_FUZHUDIAN)
        return;
    if (m_type260 < THING_OBJ || m_type260 > THING_XIEMIAN)
        return;
    QVBox* box1 = new QVBox(m_tabs236, 0, 0, 1);
    m_blink300 = new vlmSetItemBlink(m_corner, m_i264, m_type260, box1);
    m_tabs236->addTab(box1, tr("\xc9\xc1\xd5\xd5\xc9\xe8\xd6\xc3"));   /* 闪照设置 */
}

/* @0x477b74 */
void vlmSportObjectSet::setupTab3()
{
    if (m_type260 >= THING_FUZHUDIAN)
        return;
    if (m_type260 < THING_OBJ || m_type260 > THING_XIEMIAN)
        return;
    QVBox* box1 = new QVBox(m_tabs236, 0, 0, 1);
    m_dynamic296 = new vlmSetItemDynamic(m_corner, m_i264, m_type260, box1);
    m_tabs236->addTab(box1, tr("\xb6\xaf\xcc\xac\xcf\xd4\xca\xbe"));   /* 动态显示 */
}

/* @0x477db4 */
void vlmSportObjectSet::setupTab2()
{
    if (m_type260 >= 20)
        return;
    QVBox* box1 = new QVBox(m_tabs236, 0, 0, 1);
    m_face292 = new vlmSetItemFace(m_corner, m_i264, m_type260, box1);
    m_tabs236->addTab(box1, tr("\xcd\xe2\xb9\xdb\xca\xf4\xd0\xd4"));   /* 外观属性 */
    if (m_type260 < 5) {
        connect(m_face292, SIGNAL(returnMobileColor (QColor)), m_physic288, SLOT(setMobileColor(QColor)));
        m_physic288->setMobileColor(m_face292->getMobileColor());
    }
    if (m_type260 == 1) {
        connect(m_face292, SIGNAL(returnBackgroundColor (QColor)), m_physic288, SLOT(setBackgroundColor(QColor)));
        connect(m_face292, SIGNAL(returnDrawModle (int)), m_physic288, SLOT(setDrawModle(int)));
        connect(m_face292, SIGNAL(returnPicName(QString)), m_physic288, SLOT(setPicFileName(QString)));
        connect(m_face292, SIGNAL(returnClarityModle(int)), m_physic288, SLOT(setClarity(int)));
    }
}

/* @0x4780f8 */
void vlmSportObjectSet::setupTab1()
{
    if ((m_type260 >= 21 && m_type260 < 23))
        return;
    QVBox* box1 = new QVBox(m_tabs236, 0, 0, 1);
    m_physic288 = new vlmSetItemPhysic(m_corner, m_i264, m_type260, box1);
    m_tabs236->addTab(box1, tr("\xce\xef\xc0\xed\xca\xf4\xd0\xd4"));   /* 物理属性 */
    connect(m_physic288, SIGNAL(getString (const QString &)), this, SLOT(setString(const QString &)));
    connect(m_physic288, SIGNAL(getTabId (int)), this, SLOT(setId(int)));
    pIdName = m_physic288->getName();
}

/* @0x4783ec */
void vlmSportObjectSet::setupMainTab()
{
    QFont f;
    switch (m_type260) {
    case 1:
        setCaption(tr("\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xc9\xe8\xd6\xc3"));   /* 运动对象设置 */
        break;
    case 2:
        setCaption(tr("\xbb\xac\xbf\xe9\xca\xf4\xd0\xd4\xc9\xe8\xd6\xc3"));   /* 滑块属性设置 */
        break;
    case 3:
        setCaption(tr("\xc6\xbd\xb0\xe5\xca\xf4\xd0\xd4\xc9\xe8\xd6\xc3"));   /* 平板属性设置 */
        break;
    case 4:
        setCaption(tr("\xd0\xb1\xc3\xe6\xca\xf4\xd0\xd4\xc9\xe8\xd6\xc3"));   /* 斜面属性设置 */
        break;
    case 5:
        setCaption(tr("\xb5\xe3\xb5\xe7\xba\xc9\xc9\xe8\xd6\xc3"));   /* 点电荷设置 */
        break;
    case 6:
        setCaption(tr("\xcd\xf2\xd3\xd0\xd2\xfd\xc1\xa6\xc9\xe8\xd6\xc3"));   /* 万有引力设置 */
        break;
    case 7:
        setCaption(tr("\xbe\xf9\xd4\xc8\xb5\xe7\xb3\xa1\xc9\xe8\xd6\xc3"));   /* 均匀电场设置 */
        break;
    case 8:
        setCaption(tr("\xbe\xf9\xd4\xc8\xb4\xc5\xb3\xa1\xc9\xe8\xd6\xc3"));   /* 均匀磁场设置 */
        break;
    case 9:
        setCaption(tr("\xd7\xe8\xc4\xe1\xbd\xe9\xd6\xca\xc9\xe8\xd6\xc3"));   /* 阻尼介质设置 */
        break;
    case 10:
        setCaption(tr("\xd0\xfc\xb9\xd2\xb5\xaf\xbb\xc9\xc9\xe8\xd6\xc3"));   /* 悬挂弹簧设置 */
        break;
    case 11:
        setCaption(tr("\xc1\xac\xbd\xd3\xb5\xaf\xbb\xc9\xc9\xe8\xd6\xc3"));   /* 连接弹簧设置 */
        break;
    case 12:
        setCaption(tr("\xd0\xfc\xb9\xd2\xcf\xb8\xc9\xfe\xc9\xe8\xd6\xc3"));   /* 悬挂细绳设置 */
        break;
    case 13:
        setCaption(tr("\xc1\xac\xbd\xd3\xcf\xb8\xc9\xfe\xc9\xe8\xd6\xc3"));   /* 连接细绳设置 */
        break;
    case 14:
        setCaption(tr("\xd0\xfc\xb9\xd2\xb8\xd5\xb8\xcb\xc9\xe8\xd6\xc3"));   /* 悬挂刚杆设置 */
        break;
    case 15:
        setCaption(tr("\xc1\xac\xbd\xd3\xb8\xd5\xb8\xcb\xc9\xe8\xd6\xc3"));   /* 连接刚杆设置 */
        break;
    case 16:
        setCaption(tr("\xd6\xb1\xcf\xdf\xb9\xec\xb5\xc0\xc9\xe8\xd6\xc3"));   /* 直线轨道设置 */
        break;
    case 17:
        setCaption(tr("\xd4\xb2\xbb\xa1\xb9\xec\xb5\xc0\xc9\xe8\xd6\xc3"));   /* 圆弧轨道设置 */
        break;
    case 18:
        setCaption(tr("\xb6\xa4\xd7\xd3\xc9\xe8\xd6\xc3"));   /* 钉子设置 */
        break;
    case 19:
        setCaption(tr("\xbb\xac\xc2\xd6\xc9\xe8\xd6\xc3"));   /* 滑轮设置 */
        break;
    case 20:
        setCaption(tr("\xb8\xa8\xd6\xfa\xb5\xe3\xc9\xe8\xd6\xc3"));   /* 辅助点设置 */
        break;
    case 21:
        setCaption(tr("\xb6\xaf\xcc\xac\xd7\xa2\xca\xcd\xc9\xe8\xd6\xc3"));   /* 动态注释设置 */
        break;
    case 22:
        setCaption(tr("\xb6\xe0\xd0\xd0\xd7\xa2\xca\xcd\xbf\xf2"));   /* 多行注释框 */
        break;
    case 23:
        setCaption(tr("\xb1\xe4\xc1\xbf\xc7\xfa\xcf\xdf\xc9\xe8\xd6\xc3"));   /* 变量曲线设置 */
        break;
    default:
        setCaption(tr("\xca\xf4\xd0\xd4\xc9\xe8\xd6\xc3"));   /* 属性设置 */
        break;
    }
    m_tabs236 = new QTabWidget(this);
    m_tabs236->setFixedSize(320, 170);
    f = font();
    f.setPointSize(12);
    setFont(f);
    QPainter p(this);
    m_i264 = YI_FONT_HEIGHT;
    m_corner = YI_FONT_WIDTH/2;
    m_button240 = new QPushButton(this);
    m_button240->setText(tr("\xc8\xb7\xb6\xa8"));   /* 确定 */
    m_button240->setGeometry(160, 168, 60, 24);
    m_button244 = new QPushButton(this);
    m_button244->setText(tr("\xc8\xa1\xcf\xfb"));   /* 取消 */
    m_button244->setGeometry(240, 168, 60, 24);
    connect(m_button240, SIGNAL(clicked ()), this, SLOT(saveData()));
    connect(m_button244, SIGNAL(clicked ()), this, SLOT(reject ()));
    QAccel* accel1 = new QAccel(this);
    if (m_type260 != 22)
        accel1->connectItem(accel1->insertItem(0x1005), this, SLOT(saveData()));
    accel1->connectItem(accel1->insertItem(0x1000), this, SLOT(reject()));
    if (!(m_type260 < 20))
        return;
    m_check256 = new QCheckBox(tr("\xd3\xd0\xd0\xa7"), this);   /* 有效 */
    m_check256->setGeometry(30, 168, 50, 24);
    m_check256->setChecked(m_i272);
    if ((m_type260 >= 3 && m_type260 < 5))
        m_check256->hide();
    m_check252 = new QCheckBox(tr("\xbf\xc9\xbc\xfb"), this);   /* 可见 */
    m_check252->setGeometry(90, 168, 50, 24);
    m_check252->setChecked(m_i276);
}

/* @0x4796dc */
vlmSportObjectSet::vlmSportObjectSet(E_CREATE_KEY key, THINGTYPE type, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, 1)
{
    setFixedSize(320, 214);
    move(0, 0);
    m_type260 = getThingType(key, type);
    m_physic288 = 0;
    m_face292 = 0;
    m_dynamic296 = 0;
    m_blink300 = 0;
    m_variable304 = 0;
    m_help308 = 0;
    m_vector312 = 0;
    m_combo332 = 0;
    dealPubValue(0);
    setupMainTab();
    setupTab1();
    setupTab2();
    setupTab3();
    setupTab4();
    setupTab5();
    setupTab6();
    setupTab7();
    setupTab8();
}

/* @0x479afc */
int vlmSportObjectSet::saveDuoZhuData()
{
    QString s = m_memo324->text();
    if (s.isEmpty()) {
        NK2MessageBox::warning(this, "", tr("\xc7\xeb\xcc\xee\xc8\xeb\xd7\xa2\xca\xcd!"));   /* 请填入注释! */
        return 0;
    }
    QFont f(font());
    f.setPointSize(12);
    QFontMetrics fm(f);
    zhu_shi_s[PHY_NO].i0 = 1;
    qDebug("1<<<<<<<<<<,zhu_shi_s[PHY_NO].color == %d", zhu_shi_s[PHY_NO].i24);
    zhu_shi_s[PHY_NO].i24 = qcolorToInt(m_color316->backgroundColor());
    qDebug("2<<<<<<<<<<,zhu_shi_s[PHY_NO].color == %d", zhu_shi_s[PHY_NO].i24);
    zhu_shi_s[PHY_NO].i28 = fm.height();
    zhu_shi_s[PHY_NO].i36 = 12;
    zhu_shi_s[PHY_NO].l48 = QStringList::split("\n", s, false);
    int n = zhu_shi_s[PHY_NO].l48.count();
    zhu_shi_s[PHY_NO].i12 = m_memo324->maxLineWidth();
    zhu_shi_s[PHY_NO].i16 = (int)fabs(zhu_shi_s[PHY_NO].i28 * 1.1 * n);
    qDebug("3<<<<<<<<<<,zhu_shi_s[PHY_NO].color == %d", zhu_shi_s[PHY_NO].i24);
    return 1;
}

/* @0x47a568 */
void vlmSportObjectSet::saveData()
{
    dealPubValue(1);
    if (m_physic288 != 0 && !m_physic288->saveData())
        return;
    if (m_face292 != 0 && !m_face292->saveData())
        return;
    if (m_dynamic296 != 0 && !m_dynamic296->saveData())
        return;
    if (m_vector312 != 0 && !m_vector312->saveData())
        return;
    if (m_blink300 != 0 && !m_blink300->saveData())
        return;
    if (m_type260 == THING_DONGZHU) {
        if (!saveDongZhuData())
            return;
    } else if (m_type260 == THING_DUOZHU) {
        if (!saveDuoZhuData())
            return;
    }
    accept();
}
