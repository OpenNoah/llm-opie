/* vlmsetitemface.cpp: vlmSetItemFace: the 外观属性 page of vlmSportObjectSet, see vlmsetitemface.h. */

#include "vlmsetitemface.h"
#include "vlcolorlabel.h"
#include "vldeps.h"
#include "vlmcheckbox.h"
#include "vlnmfilebrowser.h"
#include <qbuttongroup.h>
#include <qcolor.h>
#include <qcombobox.h>
#include <qfont.h>
#include <qlabel.h>
#include <qpushbutton.h>
#include <qradiobutton.h>
#include <qslider.h>
#include "vlmkernel.h"
#include "vlmdraw.h"
#include "vlmguifun.h"
#include "mytoolbar.h"   /* YI_FONT_WIDTH, YI_FONT_HEIGHT */

extern QString VLM_PASTEPICTURE_DIR;   /* vlfree.cpp */

/* @0x4c3a90 */
void vlmSetItemFace::newValue(int a1)
{
    m_i760 = a1;
}

/* @0x4c3a98 */
void vlmSetItemFace::newValueO(int a1)
{
    m_i764 = a1;
}

/* @0x4c3aa0 */
QColor vlmSetItemFace::getMobileColor()
{
    return m_color416->backgroundColor();
}

/* @0x4c3ae8 */
void vlmSetItemFace::drawBackgroundColor(QColor a1)
{
    returnBackgroundColor(a1);
}

/* @0x4c3b4c */
void vlmSetItemFace::drawMobileColor(QColor a1)
{
    returnMobileColor(a1);
}

/* @0x4c3bb0 */
void vlmSetItemFace::returnModle(int a1)
{
    returnDrawModle(a1);
}

/* @0x4c3bcc */
void vlmSetItemFace::createData_waiguan()
{
    if (creating_key == 1 && aaaa.i0 == 1)
        m_qcolor720 = green;
    else
        m_qcolor720.setRgb(s_obj[PHY_NO].i364[0], s_obj[PHY_NO].i364[1], s_obj[PHY_NO].i364[2]);
    m_qcolor728 = QColor(s_obj[PHY_NO].i404);
}

/* @0x4c3cf0 */
int vlmSetItemFace::saveData_huakuai()
{
    QColor c = m_color416->getColor();
    s_obj[PHY_NO].i364[0] = c.red();
    s_obj[PHY_NO].i364[1] = c.green();
    s_obj[PHY_NO].i364[2] = c.blue();
    s_obj[PHY_NO].i360 = qcolorToInt(c);
    return 1;
}

/* @0x4c3dc0 */
void vlmSetItemFace::getClarityModle()
{
    returnClarityModle(m_check424->isChecked());
}

/* @0x4c3efc */
vlmSetItemFace::~vlmSetItemFace()
{
}

/* @0x4c4398 */
void vlmSetItemFace::getPicFileName()
{
    if (m_browser716 == 0) {
        m_browser716 = new NMFileBrowser(this, 0, 1);
        m_browser716->setFixedSize(320, 214);
        connect(m_browser716, SIGNAL(lostFocus()), this, SLOT(endOpenFile()));
        m_browser716->setMultiSelection(0);
        m_browser716->changeCaption(tr("\xcc\xf9\xcd\xbc\xce\xc4\xbc\xfe"));   /* 贴图文件 */
        m_browser716->setDir(VLM_PASTEPICTURE_DIR);
        m_browser716->setNameFilter("*.bmp;*.png;*.jpg");
    }
    m_browser716->show();
}

/* @0x4c466c */
void vlmSetItemFace::createFanceForMobile()
{
    m_browser716 = 0;
    createData_waiguan();
    QRadioButton* radio1 = new QRadioButton(tr("\xc4\xac\xc8\xcf\xd0\xa1\xc7\xf2"), this);   /* 默认小球 */
    int y = 20;
    int dy = 20;
    radio1->setGeometry(7, y, 10 * m_i160, m_i156);
    m_group428.insert(radio1);
    m_label412 = new QLabel(tr("\xd1\xd5\xc9\xab:"), this);   /* 颜色: */
    m_label412->setGeometry(radio1->x() + radio1->width() + 7, y, 4 * m_i160, m_i156);
    m_color416 = new vlColorLabel(m_qcolor720, this);
    m_color416->setGeometry(m_label412->x() + m_label412->width() + 7, y, 3 * m_i160, m_i156);
    connect(m_color416, SIGNAL(retrnColor (QColor)), this, SLOT(drawMobileColor(QColor)));
    drawMobileColor(m_qcolor720);
    y += m_i156 + dy;
    QRadioButton* radio2 = new QRadioButton(tr("\xca\xb9\xd3\xc3\xcc\xf9\xcd\xbc"), this);   /* 使用贴图 */
    radio2->setGeometry(7, y, 8 * m_i160, m_i156);
    m_group428.insert(radio2);
    m_button708 = new QPushButton(tr("\xbc\xd3\xd4\xd8\xcc\xf9\xcd\xbc"), this);   /* 加载贴图 */
    m_button708->setGeometry(radio2->x() + radio2->width() + 7, y, 6 * m_i160, m_i156 + 4);
    connect(m_button708, SIGNAL(released()), this, SLOT(getPicFileName()));
    connect(&m_group428, SIGNAL(released(int)), this, SLOT(returnModle(int)));
    y += m_i156 + dy;
    m_check424 = new vlmCheckBox(12, tr("\xb1\xb3\xbe\xb0\xcd\xb8\xc3\xf7"), this);   /* 背景透明 */
    m_check424->setGeometry(7, y, 10 * m_i160, m_i156);
    connect(m_check424, SIGNAL(released()), this, SLOT(getClarityModle()));
    m_label412 = new QLabel(tr("\xb1\xb3\xbe\xb0\xc9\xab:"), this);   /* 背景色: */
    m_label412->setGeometry(m_check424->x() + m_check424->width() + 7, y, 6 * m_i160, m_i156);
    m_color420 = new vlColorLabel(m_qcolor728, this);
    m_color420->setGeometry(m_label412->x() + m_label412->width(), y, 3 * m_i160, m_i156);
    connect(m_color420, SIGNAL(retrnColor (QColor)), this, SLOT(drawBackgroundColor(QColor)));
    m_check424->hide();
    m_label412->hide();
    m_color420->hide();
    m_group428.setButton(s_obj[PHY_NO].i384);
}

/* @0x4c5140 */
void vlmSetItemFace::createFanceForHuaKuai()
{
    createData_waiguan();
    m_label412 = new QLabel(tr("\xb9\xec\xbc\xa3\xd1\xd5\xc9\xab:"), this);   /* 轨迹颜色: */
    int y = 20;
    m_label412->setGeometry(7, y, 6 * m_i160, m_i156);
    m_color416 = new vlColorLabel(m_qcolor720, this);
    m_color416->setGeometry(m_label412->x() + m_label412->width() + 7, y, 4 * m_i160, m_i156);
    connect(m_color416, SIGNAL(retrnColor (QColor)), this, SLOT(drawMobileColor(QColor)));
    drawMobileColor(m_qcolor720);
}

/* @0x4c5414 */
void vlmSetItemFace::endOpenFile()
{
    QString s;
    if (m_browser716->result() == 1) {
        s = ((NMFileItem*)m_browser716->selectedItem())->getFilePath();
        returnPicName(s);
    }
}

/* @0x4c56dc */
int vlmSetItemFace::saveData_lianjieganggan()
{
    sub_struct[sub_struct_name_to_index(E_GAN_name[PHY_NO])]->i32 = qcolorToInt(m_color676->backgroundColor());
    sub_struct[sub_struct_name_to_index(E_GAN_name[PHY_NO])]->i16 = m_combo688->currentItem();
    return 1;
}

/* @0x4c5930 */
void vlmSetItemFace::createData_lianjieganggan()
{
    m_qcolor728 = QColor(sub_struct[sub_struct_name_to_index(E_GAN_name[PHY_NO])]->i32);
    m_i748 = sub_struct[sub_struct_name_to_index(E_GAN_name[PHY_NO])]->i16;
}

/* @0x4c5b64 */
int vlmSetItemFace::saveData_xuanguaganggan()
{
    int i = sub_struct_name_to_index(GAN_name[PHY_NO]);
    sub_struct[i]->i28 = qcolorToInt(m_color672->backgroundColor());
    sub_struct[i]->i32 = qcolorToInt(m_color676->backgroundColor());
    sub_struct[i]->i12 = m_combo684->currentItem();
    sub_struct[i]->i16 = m_combo688->currentItem();
    return 1;
}

/* @0x4c5d5c */
void vlmSetItemFace::creareData_xuanguaganggan()
{
    int i = sub_struct_name_to_index(GAN_name[PHY_NO]);
    m_qcolor720 = QColor(sub_struct[i]->i28);
    m_qcolor728 = QColor(sub_struct[i]->i32);
    m_i744 = sub_struct[i]->i12;
    m_i748 = sub_struct[i]->i16;
}

/* @0x4c5f24 */
int vlmSetItemFace::saveData_lianjiexisheng()
{
    sub_struct[sub_struct_name_to_index(E_SH_name[PHY_NO])]->i32 = qcolorToInt(m_color676->backgroundColor());
    sub_struct[sub_struct_name_to_index(E_SH_name[PHY_NO])]->i16 = m_combo688->currentItem();
    return 1;
}

/* @0x4c6178 */
void vlmSetItemFace::createData_lianjiexisheng()
{
    m_qcolor728 = QColor(sub_struct[sub_struct_name_to_index(E_SH_name[PHY_NO])]->i32);
    m_i748 = sub_struct[sub_struct_name_to_index(E_SH_name[PHY_NO])]->i16;
}

/* @0x4c63ac */
int vlmSetItemFace::saveData_xuanguaxisheng()
{
    int i = sub_struct_name_to_index(SH_name[PHY_NO]);
    sub_struct[i]->i28 = qcolorToInt(m_color672->backgroundColor());
    sub_struct[i]->i32 = qcolorToInt(m_color676->backgroundColor());
    sub_struct[i]->i12 = m_combo684->currentItem();
    sub_struct[i]->i16 = m_combo688->currentItem();
    return 1;
}

/* @0x4c65a4 */
void vlmSetItemFace::createData_xuanguaxisheng()
{
    int i = sub_struct_name_to_index(SH_name[PHY_NO]);
    m_qcolor720 = QColor(sub_struct[i]->i28);
    m_qcolor728 = QColor(sub_struct[i]->i32);
    m_i744 = sub_struct[i]->i12;
    m_i748 = sub_struct[i]->i16;
}

/* @0x4c676c */
int vlmSetItemFace::saveData_lianjietanhuang()
{
    int i = sub_struct_name_to_index(E_TH_name[PHY_NO]);
    sub_struct[i]->i32 = qcolorToInt(m_color676->backgroundColor());
    sub_struct[i]->i16 = m_combo688->currentItem();
    sub_struct[i]->i20 = m_i760;
    sub_struct[i]->i24 = m_i764;
    return 1;
}

/* @0x4c6920 */
void vlmSetItemFace::createData_lianjietanhuang()
{
    int i = sub_struct_name_to_index(E_TH_name[PHY_NO]);
    m_qcolor728 = QColor(sub_struct[i]->i32);
    m_i748 = sub_struct[i]->i16;
    m_i760 = sub_struct[i]->i20;
    m_i764 = sub_struct[i]->i24;
}

/* @0x4c6abc */
int vlmSetItemFace::saveData_hualun()
{
    int i = sub_struct_name_to_index(hua_lun[PHY_NO].s28);
    sub_struct[i]->i28 = qcolorToInt(m_color672->backgroundColor());
    sub_struct[i]->i32 = qcolorToInt(m_color676->backgroundColor());
    sub_struct[i]->i12 = m_combo684->currentItem();
    sub_struct[i]->i16 = m_combo688->currentItem();
    sub_struct[i]->i24 = m_i760;
    return 1;
}

/* @0x4c6ccc */
void vlmSetItemFace::createData_hualun()
{
    int i = sub_struct_name_to_index(hua_lun[PHY_NO].s28);
    m_qcolor720 = QColor(sub_struct[i]->i28);
    m_qcolor728 = QColor(sub_struct[i]->i32);
    m_i744 = sub_struct[i]->i12;
    m_i748 = sub_struct[i]->i16;
    m_i760 = sub_struct[i]->i24;
}

/* @0x4c6eac */
int vlmSetItemFace::saveData_dingzi()
{
    int i = sub_struct_name_to_index(ding_zi[PHY_NO].s24);
    sub_struct[i]->i28 = qcolorToInt(m_color672->backgroundColor());
    sub_struct[i]->i32 = qcolorToInt(m_color676->backgroundColor());
    sub_struct[i]->i36 = qcolorToInt(m_color680->backgroundColor());
    sub_struct[i]->i12 = m_combo684->currentItem();
    sub_struct[i]->i16 = m_combo688->currentItem();
    sub_struct[i]->i20 = m_combo692->currentItem();
    sub_struct[i]->i24 = m_i760;
    return 1;
}

/* @0x4c7100 */
void vlmSetItemFace::createData_dingzi()
{
    int i = sub_struct_name_to_index(ding_zi[PHY_NO].s24);
    m_qcolor720 = QColor(sub_struct[i]->i28);
    m_qcolor728 = QColor(sub_struct[i]->i32);
    m_qcolor736 = QColor(sub_struct[i]->i36);
    m_i744 = sub_struct[i]->i12;
    m_i748 = sub_struct[i]->i16;
    m_i752 = sub_struct[i]->i20;
    m_i760 = sub_struct[i]->i24;
}

/* @0x4c731c */
int vlmSetItemFace::saveData_xuanguatanhuang()
{
    int i = sub_struct_name_to_index(TH_name[PHY_NO]);
    sub_struct[i]->i28 = qcolorToInt(m_color672->backgroundColor());
    sub_struct[i]->i32 = qcolorToInt(m_color676->backgroundColor());
    sub_struct[i]->i12 = m_combo684->currentItem();
    sub_struct[i]->i16 = m_combo688->currentItem();
    sub_struct[i]->i20 = m_i760;
    sub_struct[i]->i24 = m_i764;
    return 1;
}

/* @0x4c752c */
void vlmSetItemFace::createData_xuanguatanhuang()
{
    int i = sub_struct_name_to_index(TH_name[PHY_NO]);
    m_qcolor720 = QColor(sub_struct[i]->i28);
    m_qcolor728 = QColor(sub_struct[i]->i32);
    m_i744 = sub_struct[i]->i12;
    m_i748 = sub_struct[i]->i16;
    m_i760 = sub_struct[i]->i20;
    m_i764 = sub_struct[i]->i24;
}

/* @0x4c770c */
int vlmSetItemFace::saveData_guidao()
{
    int i = 0;
    if (m_type712 == THING_TB)
        i = sub_struct_name_to_index(TB_name[PHY_NO]);
    if (m_type712 == THING_CT)
        i = sub_struct_name_to_index(CT_name[PHY_NO]);
    sub_struct[i]->i28 = qcolorToInt(m_color676->backgroundColor());
    sub_struct[i]->i12 = m_combo688->currentItem();
    return 1;
}

/* @0x4c797c */
void vlmSetItemFace::createData_guidao()
{
    int i = 0;
    if (m_type712 == THING_TB)
        i = sub_struct_name_to_index(TB_name[PHY_NO]);
    if (m_type712 == THING_CT)
        i = sub_struct_name_to_index(CT_name[PHY_NO]);
    m_qcolor728 = QColor(sub_struct[i]->i28);
    m_i748 = sub_struct[i]->i12;
}

/* @0x4c7bd8 */
int vlmSetItemFace::saveData_zunijiezhi()
{
    int i = sub_struct_name_to_index(ZZ_name[PHY_NO]);
    sub_struct[i]->i28 = qcolorToInt(m_color672->backgroundColor());
    sub_struct[i]->i32 = qcolorToInt(m_color676->backgroundColor());
    sub_struct[i]->i36 = qcolorToInt(m_color680->backgroundColor());
    sub_struct[i]->i12 = m_combo684->currentItem();
    sub_struct[i]->i16 = m_combo688->currentItem();
    sub_struct[i]->i20 = m_combo692->currentItem();
    sub_struct[i]->i24 = m_i760;
    return 1;
}

/* @0x4c7e28 */
void vlmSetItemFace::createData_zunijiezhi()
{
    int i = sub_struct_name_to_index(ZZ_name[PHY_NO]);
    m_qcolor720 = QColor(sub_struct[i]->i28);
    m_qcolor728 = QColor(sub_struct[i]->i32);
    m_qcolor736 = QColor(sub_struct[i]->i36);
    m_i744 = sub_struct[i]->i12;
    m_i748 = sub_struct[i]->i16;
    m_i752 = sub_struct[i]->i20;
    m_i760 = sub_struct[i]->i24;
}

/* @0x4c8040 */
int vlmSetItemFace::saveData_cichang()
{
    int i = sub_struct_name_to_index(BA_name[PHY_NO]);
    sub_struct[i]->i28 = qcolorToInt(m_color672->backgroundColor());
    sub_struct[i]->i32 = qcolorToInt(m_color676->backgroundColor());
    sub_struct[i]->i12 = m_combo684->currentItem();
    sub_struct[i]->i16 = m_combo688->currentItem();
    sub_struct[i]->i24 = 20 - m_i760;
    return 1;
}

/* @0x4c824c */
void vlmSetItemFace::createData_cichang()
{
    int i = sub_struct_name_to_index(BA_name[PHY_NO]);
    m_qcolor720 = QColor(sub_struct[i]->i28);
    m_qcolor728 = QColor(sub_struct[i]->i32);
    m_i744 = sub_struct[i]->i12;
    m_i748 = sub_struct[i]->i16;
    m_i760 = 20 - sub_struct[i]->i24;
}

/* @0x4c8424 */
int vlmSetItemFace::saveData_dianchang()
{
    int i = sub_struct_name_to_index(EA_name[PHY_NO]);
    sub_struct[i]->i28 = qcolorToInt(m_color672->backgroundColor());
    sub_struct[i]->i32 = qcolorToInt(m_color676->backgroundColor());
    sub_struct[i]->i36 = qcolorToInt(m_color680->backgroundColor());
    sub_struct[i]->i12 = m_combo684->currentItem();
    sub_struct[i]->i16 = m_combo688->currentItem();
    sub_struct[i]->i20 = m_combo692->currentItem();
    sub_struct[i]->i24 = 20 - m_i760;
    return 1;
}

/* @0x4c867c */
void vlmSetItemFace::createData_dianchang()
{
    int i = sub_struct_name_to_index(EA_name[PHY_NO]);
    m_qcolor720 = QColor(sub_struct[i]->i28);
    m_qcolor728 = QColor(sub_struct[i]->i32);
    m_qcolor736 = QColor(sub_struct[i]->i36);
    m_i744 = sub_struct[i]->i12;
    m_i748 = sub_struct[i]->i16;
    m_i752 = sub_struct[i]->i20;
    m_i760 = 20 - sub_struct[i]->i24;
}

/* @0x4c8898 */
int vlmSetItemFace::saveData_yinli()
{
    int i = sub_struct_name_to_index(MMM_name[PHY_NO]);
    sub_struct[i]->i28 = qcolorToInt(m_color672->backgroundColor());
    sub_struct[i]->i32 = qcolorToInt(m_color676->backgroundColor());
    sub_struct[i]->i36 = qcolorToInt(m_color680->backgroundColor());
    sub_struct[i]->i12 = m_combo684->currentItem();
    sub_struct[i]->i16 = m_combo688->currentItem();
    sub_struct[i]->i20 = m_combo692->currentItem();
    sub_struct[i]->i24 = m_i760;
    return 1;
}

/* @0x4c8ae8 */
void vlmSetItemFace::createData_yinli()
{
    int i = sub_struct_name_to_index(MMM_name[PHY_NO]);
    m_qcolor720 = QColor(sub_struct[i]->i28);
    m_qcolor728 = QColor(sub_struct[i]->i32);
    m_qcolor736 = QColor(sub_struct[i]->i36);
    m_i744 = sub_struct[i]->i12;
    m_i748 = sub_struct[i]->i16;
    m_i752 = sub_struct[i]->i20;
    m_i760 = sub_struct[i]->i24;
}

/* @0x4c8d00 */
int vlmSetItemFace::saveData_dianhe()
{
    int i = sub_struct_name_to_index(EE_name[PHY_NO]);
    sub_struct[i]->i28 = qcolorToInt(m_color672->backgroundColor());
    sub_struct[i]->i32 = qcolorToInt(m_color676->backgroundColor());
    sub_struct[i]->i36 = qcolorToInt(m_color680->backgroundColor());
    sub_struct[i]->i12 = m_combo684->currentItem();
    sub_struct[i]->i16 = m_combo688->currentItem();
    sub_struct[i]->i24 = m_i760;
    return 1;
}

/* @0x4c8f3c */
bool vlmSetItemFace::saveData()
{
    switch (m_type712) {
    case 2: case 3: case 4:
        return saveData_huakuai();
    case 5:
        return saveData_dianhe();
    case 6:
        return saveData_yinli();
    case 7:
        return saveData_dianchang();
    case 8:
        return saveData_cichang();
    case 9:
        return saveData_zunijiezhi();
    case 10:
        return saveData_xuanguatanhuang();
    case 11:
        return saveData_lianjietanhuang();
    case 12:
        return saveData_xuanguaxisheng();
    case 13:
        return saveData_lianjiexisheng();
    case 14:
        return saveData_xuanguaganggan();
    case 15:
        return saveData_lianjieganggan();
    case 16: case 17:
        return saveData_guidao();
    case 18:
        return saveData_dingzi();
    case 19:
        return saveData_hualun();
    }
    return true;
}

/* @0x4c9148 */
void vlmSetItemFace::createData_dianhe()
{
    int i = sub_struct_name_to_index(EE_name[PHY_NO]);
    m_qcolor720 = QColor(sub_struct[i]->i28);
    m_qcolor728 = QColor(sub_struct[i]->i32);
    m_qcolor736 = QColor(sub_struct[i]->i36);
    m_i744 = sub_struct[i]->i12;
    m_i748 = sub_struct[i]->i16;
    m_i760 = sub_struct[i]->i24;
}

/* @0x4c9354 */
void vlmSetItemFace::createData()
{
    m_i776 = 20;
    m_i784 = 1;
    m_i780 = 20;
    m_i768 = 0;
    m_i772 = 0;
    m_i788 = 1;
    switch (m_type712) {
    case 5:
        createData_dianhe();
        break;
    case 6:
        createData_yinli();
        break;
    case 7:
        createData_dianchang();
        break;
    case 8:
        createData_cichang();
        break;
    case 9:
        createData_zunijiezhi();
        break;
    case 10:
        createData_xuanguatanhuang();
        break;
    case 11:
        createData_lianjietanhuang();
        break;
    case 12:
        createData_xuanguaxisheng();
        break;
    case 13:
        createData_lianjiexisheng();
        break;
    case 14:
        creareData_xuanguaganggan();
        break;
    case 15:
        createData_lianjieganggan();
        break;
    case 16: case 17:
        createData_guidao();
        break;
    case 18:
        createData_dingzi();
        break;
    case 19:
        createData_hualun();
        break;
    }
}

/* @0x4c94a0 */
void vlmSetItemFace::createFanceForDianHe()
{
    int y = 20;
    if (m_type712 != THING_E_TH && m_type712 != THING_E_SH && m_type712 != THING_E_GAN && m_type712 != THING_TB && m_type712 != THING_CT) {
        switch (m_type712) {
        case THING_TH:
        case THING_SH:
        case THING_GAN:
            m_label412 = new QLabel(tr("\xb9\xcc\xb6\xa8\xb6\xcb\xd1\xd5\xc9\xab:"), this);   /* 固定端颜色: */
            break;
        case THING_HUALUN:
            m_label412 = new QLabel(tr("\xcd\xe2\xd4\xb2\xd1\xd5\xc9\xab:"), this);   /* 外圆颜色: */
            break;
        default:
            m_label412 = new QLabel(tr("\xb1\xdf\xd4\xb5\xd1\xd5\xc9\xab:"), this);   /* 边缘颜色: */
            break;
        }
        m_label412->setGeometry(7, y, 7 * m_i160, m_i156);
        m_color672 = new vlColorLabel(m_qcolor720, this);
        m_color672->setGeometry(m_label412->x() + m_label412->width() + 7, y, 5 * m_i160, m_i156);
        switch (m_type712) {
        case THING_TH:
        case THING_SH:
        case THING_GAN:
            m_label412 = new QLabel(tr("\xb9\xcc\xb6\xa8\xb6\xcb\xd1\xf9\xca\xbd:"), this);   /* 固定端样式: */
            break;
        case THING_HUALUN:
            m_label412 = new QLabel(tr("\xcd\xe2\xd4\xb2\xd1\xf9\xca\xbd:"), this);   /* 外圆样式: */
            break;
        default:
            m_label412 = new QLabel(tr("\xb1\xdf\xbf\xf2\xd1\xf9\xca\xbd:"), this);   /* 边框样式: */
            break;
        }
        m_label412->setGeometry(m_color672->x() + m_color672->width() + 14, y, 7 * m_i160, m_i156);
        m_combo684 = new QComboBox(this);
        m_combo684->setGeometry(m_label412->x() + m_label412->width(), y, 6 * m_i160 + 3, m_i156 + 3);
        switch (m_type712) {
        case THING_TH:
        case THING_SH:
        case THING_GAN:
            m_combo684->insertItem(tr("\xce\xde"));   /* 无 */
            m_combo684->insertItem(tr("\xb5\xe3"));   /* 点 */
            m_combo684->insertItem(tr("\xd4\xb2"));   /* 圆 */
            m_combo684->insertItem(tr("\xbe\xd8\xd0\xce"));   /* 矩形 */
            m_combo684->insertItem(tr("\xbd\xbb\xb2\xe6\xcf\xdf"));   /* 交叉线 */
            break;
        case THING_HUALUN:
            m_combo684->insertItem(tr("\xce\xde"));   /* 无 */
            m_combo684->insertItem(tr("\xbf\xd5\xd0\xc4\xd4\xb2"));   /* 空心圆 */
            m_combo684->insertItem(tr("\xca\xb5\xd0\xc4\xd4\xb2"));   /* 实心圆 */
            break;
        default:
            m_combo684->insertItem(tr("\xce\xde"));   /* 无 */
            m_combo684->insertItem(tr("\xca\xb5\xcf\xdf"));   /* 实线 */
            m_combo684->insertItem(tr("\xb4\xd6\xca\xb5\xcf\xdf"));   /* 粗实线 */
            m_combo684->insertItem(tr("\xd0\xe9\xcf\xdf"));   /* 虚线 */
            break;
        }
        if (m_combo684)
            m_combo684->setCurrentItem(m_i744);
        y += m_i156 + 10;
    }
    switch (m_type712) {
    case THING_EA:
        m_label412 = new QLabel(tr("\xb5\xe7\xb3\xa1\xcf\xdf\xd1\xd5\xc9\xab:"), this);   /* 电场线颜色: */
        break;
    case THING_BA:
        m_label412 = new QLabel(tr("\xb4\xc5\xc1\xa6\xcf\xdf\xd1\xd5\xc9\xab:"), this);   /* 磁力线颜色: */
        break;
    case THING_TH:
    case THING_E_TH:
        m_label412 = new QLabel(tr("\xb5\xaf\xbb\xc9\xd1\xd5\xc9\xab:"), this);   /* 弹簧颜色: */
        break;
    case THING_SH:
    case THING_E_SH:
        m_label412 = new QLabel(tr("\xcf\xb8\xc9\xfe\xd1\xd5\xc9\xab:"), this);   /* 细绳颜色: */
        break;
    case THING_GAN:
    case THING_E_GAN:
        m_label412 = new QLabel(tr("\xb8\xd5\xb8\xcb\xd1\xd5\xc9\xab:"), this);   /* 刚杆颜色: */
        break;
    case THING_TB:
    case THING_CT:
        m_label412 = new QLabel(tr("\xb9\xec\xb5\xc0\xd1\xd5\xc9\xab:"), this);   /* 轨道颜色: */
        break;
    case THING_HUALUN:
        m_label412 = new QLabel(tr("\xc4\xda\xd4\xb2\xd1\xd5\xc9\xab:"), this);   /* 内圆颜色: */
        break;
    default:
        m_label412 = new QLabel(tr("\xcc\xee\xb3\xe4\xd1\xd5\xc9\xab:"), this);   /* 填充颜色: */
        break;
    }
    m_label412->setGeometry(7, y, 7 * m_i160, m_i156);
    m_color676 = new vlColorLabel(m_qcolor728, this);
    m_color676->setGeometry(m_label412->x() + m_label412->width() + 7, y, 5 * m_i160, m_i156);
    switch (m_type712) {
    case THING_EA:
        m_label412 = new QLabel(tr("\xb5\xe7\xb3\xa1\xcf\xdf\xd1\xf9\xca\xbd:"), this);   /* 电场线样式: */
        break;
    case THING_BA:
        m_label412 = new QLabel(tr("\xb4\xc5\xc1\xa6\xcf\xdf\xd1\xf9\xca\xbd:"), this);   /* 磁力线样式: */
        break;
    case THING_TH:
    case THING_E_TH:
        m_label412 = new QLabel(tr("\xb5\xaf\xbb\xc9\xd1\xf9\xca\xbd:"), this);   /* 弹簧样式: */
        break;
    case THING_SH:
    case THING_E_SH:
        m_label412 = new QLabel(tr("\xcf\xb8\xc9\xfe\xd1\xf9\xca\xbd:"), this);   /* 细绳样式: */
        break;
    case THING_GAN:
    case THING_E_GAN:
        m_label412 = new QLabel(tr("\xb8\xd5\xb8\xcb\xd1\xf9\xca\xbd:"), this);   /* 刚杆样式: */
        break;
    case THING_TB:
    case THING_CT:
        m_label412 = new QLabel(tr("\xb9\xec\xb5\xc0\xd1\xf9\xca\xbd:"), this);   /* 轨道样式: */
        break;
    case THING_HUALUN:
        m_label412 = new QLabel(tr("\xc4\xda\xd4\xb2\xd1\xf9\xca\xbd:"), this);   /* 内圆样式: */
        break;
    default:
        m_label412 = new QLabel(tr("\xcc\xee\xb3\xe4\xd1\xf9\xca\xbd:"), this);   /* 填充样式: */
        break;
    }
    m_label412->setGeometry(m_color676->x() + m_color676->width() + 14, y, 7 * m_i160, m_i156);
    m_combo688 = new QComboBox(this);
    m_combo688->setGeometry(m_label412->x() + m_label412->width(), y, 6 * m_i160 + 3, m_i156 + 3);
    switch (m_type712) {
    case THING_EA:
    case THING_SH:
    case THING_E_SH:
    case THING_GAN:
    case THING_E_GAN:
    case THING_TB:
    case THING_CT:
        m_combo688->insertItem(tr("\xce\xde"));   /* 无 */
        m_combo688->insertItem(tr("\xca\xb5\xcf\xdf"));   /* 实线 */
        m_combo688->insertItem(tr("\xb4\xd6\xca\xb5\xcf\xdf"));   /* 粗实线 */
        m_combo688->insertItem(tr("\xd0\xe9\xcf\xdf"));   /* 虚线 */
        break;
    case THING_BA:
        m_combo688->insertItem(tr("\xce\xde"));   /* 无 */
        m_combo688->insertItem(tr("\xca\xb5\xcf\xdf"));   /* 实线 */
        m_combo688->insertItem(tr("\xb4\xd6\xca\xb5\xcf\xdf"));   /* 粗实线 */
        break;
    case THING_TH:
    case THING_E_TH:
        m_combo688->insertItem(tr("\xce\xde"));   /* 无 */
        m_combo688->insertItem(tr("\xcf\xb8\xcf\xdf"));   /* 细线 */
        m_combo688->insertItem(tr("\xb4\xd6\xcf\xdf"));   /* 粗线 */
        m_combo688->insertItem(tr("\xd0\xe9\xcf\xdf"));   /* 虚线 */
        break;
    case THING_HUALUN:
        m_combo688->insertItem(tr("\xce\xde"));   /* 无 */
        m_combo688->insertItem(tr("\xbf\xd5\xd0\xc4\xd4\xb2"));   /* 空心圆 */
        m_combo688->insertItem(tr("\xca\xb5\xd0\xc4\xd4\xb2"));   /* 实心圆 */
        break;
    default:
        m_combo688->insertItem(tr("\xb2\xbb\xcc\xee\xb3\xe4"));   /* 不填充 */
        m_combo688->insertItem(tr("\xcc\xee\xb3\xe4"));   /* 填充 */
        break;
    }
    if (m_combo688)
        m_combo688->setCurrentItem(m_i748);
    if (m_type712 >= THING_SH && m_type712 <= THING_CT)
        return;
    if (m_type712 != THING_BA && m_type712 != THING_TH && m_type712 != THING_E_TH && m_type712 != THING_HUALUN) {
        y += m_i156 + 10;
        switch (m_type712) {
        case THING_EA:
            m_label412 = new QLabel(tr("\xbc\xfd\xcd\xb7\xd1\xd5\xc9\xab:"), this);   /* 箭头颜色: */
            break;
        case THING_ZZ:
            m_label412 = new QLabel(tr("\xd4\xd3\xb5\xe3\xd1\xd5\xc9\xab:"), this);   /* 杂点颜色: */
            break;
        default:
            m_label412 = new QLabel(tr("\xb1\xea\xbc\xc7\xd1\xd5\xc9\xab:"), this);   /* 标记颜色: */
            break;
        }
        m_label412->setGeometry(7, y, 7 * m_i160, m_i156);
        m_color680 = new vlColorLabel(m_qcolor736, this);
        m_color680->setGeometry(m_label412->x() + m_label412->width() + 7, y, 5 * m_i160, m_i156);
        m_combo692 = 0;
        switch (m_type712) {
        case THING_MM:
            m_label412 = new QLabel(tr("\xb1\xea\xbc\xc7\xd1\xf9\xca\xbd:"), this);   /* 标记样式: */
            m_label412->setGeometry(m_color680->x() + m_color680->width() + 14, y, 7 * m_i160, m_i156);
            m_combo692 = new QComboBox(this);
            m_combo692->setGeometry(m_label412->x() + m_label412->width(), y, 6 * m_i160, m_i156 + 3);
            m_combo692->insertItem(tr("\xce\xde"));   /* 无 */
            m_combo692->insertItem(tr("M"));
            m_combo692->insertItem(tr("m"));
            break;
        case THING_EA:
            m_label412 = new QLabel(tr("\xbc\xfd\xcd\xb7\xd1\xf9\xca\xbd:"), this);   /* 箭头样式: */
            m_label412->setGeometry(m_color680->x() + m_color680->width() + 14, y, 7 * m_i160, m_i156);
            m_combo692 = new QComboBox(this);
            m_combo692->setGeometry(m_label412->x() + m_label412->width(), y, 6 * m_i160, m_i156 + 3);
            m_combo692->insertItem(tr("\xce\xde"));   /* 无 */
            m_combo692->insertItem(tr("\xca\xb5\xd0\xc4"));   /* 实心 */
            m_combo692->insertItem(tr("\xbf\xd5\xd0\xc4"));   /* 空心 */
            break;
        case THING_ZZ:
            m_label412 = new QLabel(tr("\xd4\xd3\xb5\xe3\xd1\xf9\xca\xbd:"), this);   /* 杂点样式: */
            m_label412->setGeometry(m_color680->x() + m_color680->width() + 14, y, 7 * m_i160, m_i156);
            m_combo692 = new QComboBox(this);
            m_combo692->setGeometry(m_label412->x() + m_label412->width(), y, 6 * m_i160 + 3, m_i156 + 3);
            m_combo692->insertItem(tr("\xce\xde\xd4\xd3\xb5\xe3"));   /* 无杂点 */
            m_combo692->insertItem(tr("\xd3\xd0\xd4\xd3\xb5\xe3"));   /* 有杂点 */
            break;
        case THING_DINGZI:
            m_label412 = new QLabel(tr("\xb1\xea\xbc\xc7\xd1\xf9\xca\xbd:"), this);   /* 标记样式: */
            m_label412->setGeometry(m_color680->x() + m_color680->width() + 14, y, 7 * m_i160, m_i156);
            m_combo692 = new QComboBox(this);
            m_combo692->setGeometry(m_label412->x() + m_label412->width(), y, 6 * m_i160, m_i156 + 3);
            m_combo692->insertItem(tr("\xce\xde"));   /* 无 */
            m_combo692->insertItem(tr("\xb5\xe3"));   /* 点 */
            m_combo692->insertItem(tr("\xb2\xe6"));   /* 叉 */
            break;
        }
        if (m_combo692)
            m_combo692->setCurrentItem(m_i752);
    }
    y += m_i156 + 20;
    switch (m_type712) {
    case THING_EA:
        m_label412 = new QLabel(tr("\xb5\xe7\xb3\xa1\xcf\xdf\xc3\xdc\xb6\xc8: \xca\xe8"), this);   /* 电场线密度: 疏 */
        break;
    case THING_BA:
        m_label412 = new QLabel(tr("\xb4\xc5\xc1\xa6\xcf\xdf\xc3\xdc\xb6\xc8: \xca\xe8"), this);   /* 磁力线密度: 疏 */
        break;
    case THING_ZZ:
        m_label412 = new QLabel(tr("\xd4\xd3\xb5\xe3\xc3\xdc\xb6\xc8: \xca\xe8"), this);   /* 杂点密度: 疏 */
        break;
    case THING_TH:
    case THING_E_TH:
        m_label412 = new QLabel(tr("\xb5\xaf\xbb\xc9\xc3\xdc\xb6\xc8: \xca\xe8"), this);   /* 弹簧密度: 疏 */
        break;
    default:
        m_label412 = new QLabel(tr("\xbb\xe6\xd6\xc6\xb4\xf3\xd0\xa1: \xd0\xa1"), this);   /* 绘制大小: 小 */
        break;
    }
    m_label412->setGeometry(7, y, 8 * m_i160, m_i156);
    m_slider696 = new QSlider(m_i768, m_i776, m_i784, m_i760, QSlider::Horizontal, this);
    m_slider696->setGeometry(m_label412->x() + m_label412->width() + 5, y, 20 * m_i160, m_i156 + m_i156 / 2);
    m_slider696->setTickmarks(QSlider::Below);
    connect(m_slider696, SIGNAL(valueChanged(int)), this, SLOT(newValue(int)));
    switch (m_type712) {
    case THING_EA:
    case THING_BA:
    case THING_ZZ:
    case THING_TH:
    case THING_E_TH:
        m_label412 = new QLabel(tr("\xc3\xdc"), this);   /* 密 */
        break;
    default:
        m_label412 = new QLabel(tr("\xb4\xf3"), this);   /* 大 */
        break;
    }
    m_label412->setGeometry(m_slider696->x() + m_slider696->width() + 7, y, 2 * m_i160, m_i156);
    if (m_type712 == THING_TH || m_type712 == THING_E_TH) {
        y += m_i156 + 10;
        m_label412 = new QLabel(tr("\xb5\xaf\xbb\xc9\xb4\xd6\xcf\xb8: \xcf\xb8"), this);   /* 弹簧粗细: 细 */
        m_label412->setGeometry(7, y, 8 * m_i160, m_i156);
        m_slider700 = new QSlider(m_i772, m_i780, m_i788, m_i764, QSlider::Horizontal, this);
        m_slider700->setGeometry(m_label412->x() + m_label412->width() + 5, y, 20 * m_i160, m_i156 + m_i156 / 2);
        m_slider700->setTickmarks(QSlider::Below);
        connect(m_slider700, SIGNAL(valueChanged(int)), this, SLOT(newValueO(int)));
        m_label412 = new QLabel(tr("\xb4\xd6"), this);   /* 粗 */
        m_label412->setGeometry(m_slider696->x() + m_slider696->width() + 7, y, 2 * m_i160, m_i156);
    }
}

/* @0x4ce7ac */
vlmSetItemFace::vlmSetItemFace(int w, int h, THINGTYPE type, QWidget* parent, const char* name)
    : QWidget(parent, name), m_i156(h), m_i160(w)
{
    m_type712 = type;
    QFont f;
    f = font();
    f.setPointSize(12);
    setFont(f);
    createData();
    switch (m_type712) {
    case THING_OBJ:
        createFanceForMobile();
        break;
    case THING_HUAKUAI:
    case THING_PINGBAN:
    case THING_XIEMIAN:
        createFanceForHuaKuai();
        break;
    case THING_EE:
    case THING_MM:
    case THING_EA:
    case THING_BA:
    case THING_ZZ:
    case THING_TH:
    case THING_E_TH:
    case THING_SH:
    case THING_E_SH:
    case THING_GAN:
    case THING_E_GAN:
    case THING_TB:
    case THING_CT:
    case THING_DINGZI:
    case THING_HUALUN:
        createFanceForDianHe();
        break;
    }
}
