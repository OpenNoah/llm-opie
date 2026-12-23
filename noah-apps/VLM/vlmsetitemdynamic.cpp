/* vlmsetitemdynamic.cpp: vlmSetItemDynamic: the 动态显示 page of vlmSportObjectSet, see vlmsetitemdynamic.h. */

#include "vlmsetitemdynamic.h"
#include "vlmcheckbox.h"
#include "vlmlinelabel.h"
#include "vlmtablabelitem.h"
#include <qfont.h>
#include <qlabel.h>
#include "vlmkernel.h"
#include "vlmdraw.h"
#include "vlmguifun.h"
#include "mytoolbar.h"   /* YI_FONT_WIDTH, YI_FONT_HEIGHT */

/* @0x4cede0 */
void vlmSetItemDynamic::createData()
{
    for (int i = 0; i < 64; i++)
        m_check172[i] = 0;
    if (creating_key == 1 && aaaa.i0 == 1)
        m_i504[0] = 1;
    else if (aaaa.i376 == 1)
        m_i504[0] = 1;
    else
        m_i504[0] = 0;
    m_i504[1] = s_obj[PHY_NO].c460;
    m_i504[2] = s_obj[PHY_NO].c461;
    m_i504[3] = s_obj[PHY_NO].c462;
    m_i504[4] = s_obj[PHY_NO].c463;
    m_i504[5] = s_obj[PHY_NO].c464;
    m_i504[6] = s_obj[PHY_NO].c465;
    m_i504[7] = s_obj[PHY_NO].c473;
    m_i504[8] = s_obj[PHY_NO].c476;
    m_i504[9] = s_obj[PHY_NO].c474;
    m_i504[10] = s_obj[PHY_NO].c475;
    m_i504[11] = s_obj[PHY_NO].c469;
    m_i504[12] = s_obj[PHY_NO].c471;
    m_i504[13] = s_obj[PHY_NO].c468;
    m_i504[14] = s_obj[PHY_NO].c466;
    m_i504[15] = s_obj[PHY_NO].c467;
}

/* @0x4cef44 */
int vlmSetItemDynamic::saveData()
{
    s_obj[PHY_NO].i376 = m_check172[0]->isChecked();
    if (m_check172[1] != 0) {
        s_obj[PHY_NO].c460 = m_check172[1]->isChecked();
        if (m_check172[2] != 0) {
            s_obj[PHY_NO].c461 = m_check172[2]->isChecked();
            if (m_check172[3] != 0)
                s_obj[PHY_NO].c462 = m_check172[3]->isChecked();
        }
    }
    if (m_check172[4] != 0) {
        s_obj[PHY_NO].c463 = m_check172[4]->isChecked();
        if (m_check172[5] != 0) {
            s_obj[PHY_NO].c464 = m_check172[5]->isChecked();
            if (m_check172[6] != 0)
                s_obj[PHY_NO].c465 = m_check172[6]->isChecked();
        }
    }
    if (m_i168 != THING_PINGBAN && m_i168 != THING_XIEMIAN) {
        if (m_check172[7] != 0) {
            s_obj[PHY_NO].c473 = m_check172[7]->isChecked();
            if (m_check172[8] != 0) {
                s_obj[PHY_NO].c476 = m_check172[8]->isChecked();
                if (m_check172[9] != 0) {
                    s_obj[PHY_NO].c474 = m_check172[9]->isChecked();
                    if (m_check172[10] != 0)
                        s_obj[PHY_NO].c475 = m_check172[10]->isChecked();
                }
            }
        }
        if (m_check172[11] != 0) {
            s_obj[PHY_NO].c469 = m_check172[11]->isChecked();
            if (m_check172[12] != 0) {
                s_obj[PHY_NO].c471 = m_check172[12]->isChecked();
                if (m_check172[13] != 0) {
                    s_obj[PHY_NO].c468 = m_check172[13]->isChecked();
                    if (m_check172[14] != 0) {
                        s_obj[PHY_NO].c466 = m_check172[14]->isChecked();
                        if (m_check172[15] != 0)
                            s_obj[PHY_NO].c467 = m_check172[15]->isChecked();
                    }
                }
            }
        }
    }
    return 1;
}

/* @0x4cf44c */
vlmSetItemDynamic::~vlmSetItemDynamic()
{
}

/* @0x4cf49c */
void vlmSetItemDynamic::createLabelForQTL()
{
    m_i164 = 11;
    if (m_label500 != 0) {
        m_label500->show();
        return;
    }
    m_label500 = new QLabel(this);
    int y = m_i156 + 10;
    int dy = 7;
    m_label500->setGeometry(7 * m_i160 + 30, y, 320 - (7 * m_i160 + 30), 140);
    y = 10;
    m_check172[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xb5\xe7\xb3\xa1\xc1\xa6\xca\xb8\xc1\xbf"), m_label500);   /* 显示电场力矢量 */
    m_check172[m_i164]->setGeometry(30, y, 12 * m_i160, m_i156);
    m_check172[m_i164++]->setChecked(m_i504[11]);
    y += m_i156 + dy;
    m_check172[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xc2\xe5\xc2\xd8\xd7\xc8\xc1\xa6\xca\xb8\xc1\xbf"), m_label500);   /* 显示洛仑兹力矢量 */
    m_check172[m_i164]->setGeometry(30, y, 14 * m_i160, m_i156);
    m_check172[m_i164++]->setChecked(m_i504[12]);
    y += m_i156 + dy;
    m_check172[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xd6\xd8\xc1\xa6\xca\xb8\xc1\xbf"), m_label500);   /* 显示重力矢量 */
    m_check172[m_i164]->setGeometry(30, y, 14 * m_i160, m_i156);
    m_check172[m_i164++]->setChecked(m_i504[13]);
    y += m_i156 + dy;
    m_check172[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xc8\xcb\xce\xaa\xcd\xe2\xc1\xa6\xca\xb8\xc1\xbf"), m_label500);   /* 显示人为外力矢量 */
    m_check172[m_i164]->setGeometry(30, y, 14 * m_i160, m_i156);
    m_check172[m_i164++]->setChecked(m_i504[14]);
    y += m_i156 + dy;
    m_check172[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xba\xcf\xc1\xa6\xb5\xc4\xca\xb8\xc1\xbf"), m_label500);   /* 显示合力的矢量 */
    m_check172[m_i164]->setGeometry(30, y, 14 * m_i160, m_i156);
    m_check172[m_i164]->setChecked(m_i504[15]);
    if (m_i168 == THING_PINGBAN || m_i168 == THING_XIEMIAN)
        for (int i = 0; i < 5; i++)
            m_check172[11 + i]->setEnabled(false);
    m_label500->show();
}

/* @0x4cfd54 */
void vlmSetItemDynamic::createLabelForJSD()
{
    m_i164 = 4;
    if (m_label492 != 0) {
        m_label492->show();
        return;
    }
    m_label492 = new QLabel(this);
    int y = m_i156 + 10;
    int dy = 7;
    m_label492->setGeometry(7 * m_i160 + 30, y, 320 - (7 * m_i160 + 30), 140);
    y = 10;
    m_check172[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xbc\xd3\xcb\xd9\xb6\xc8\xca\xb8\xc1\xbf"), m_label492);   /* 显示加速度矢量 */
    m_check172[m_i164]->setGeometry(30, y, 12 * m_i160, m_i156);
    m_check172[m_i164++]->setChecked(m_i504[4]);
    y += m_i156 + dy;
    m_check172[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xbc\xd3\xcb\xd9\xb6\xc8 ax \xb7\xd6\xca\xb8\xc1\xbf"), m_label492);   /* 显示加速度 ax 分矢量 */
    m_check172[m_i164]->setGeometry(30, y, 14 * m_i160, m_i156);
    m_check172[m_i164++]->setChecked(m_i504[5]);
    y += m_i156 + dy;
    m_check172[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xbc\xd3\xcb\xd9\xb6\xc8 ay \xb7\xd6\xca\xb8\xc1\xbf"), m_label492);   /* 显示加速度 ay 分矢量 */
    m_check172[m_i164]->setGeometry(30, y, 14 * m_i160, m_i156);
    m_check172[m_i164]->setChecked(m_i504[6]);
    m_label492->show();
}

/* @0x4d02e8 */
void vlmSetItemDynamic::createLabelForBDL()
{
    m_i164 = 7;
    if (m_label496 != 0) {
        m_label496->show();
        return;
    }
    m_label496 = new QLabel(this);
    int y = m_i156 + 10;
    int dy = 7;
    m_label496->setGeometry(7 * m_i160 + 30, y, 320 - (7 * m_i160 + 30), 140);
    y = 10;
    m_check172[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xb5\xaf\xbb\xc9\xb5\xc4\xb5\xaf\xc1\xa6\xca\xb8\xc1\xbf"), m_label496);   /* 显示弹簧的弹力矢量 */
    m_check172[m_i164]->setGeometry(30, y, 14 * m_i160, m_i156);
    m_check172[m_i164++]->setChecked(m_i504[7]);
    y += m_i156 + dy;
    m_check172[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xc9\xfe\xd7\xd3\xba\xcd\xb8\xd5\xb8\xcb\xb5\xc4\xc1\xa6\xca\xb8\xc1\xbf"), m_label496);   /* 显示绳子和刚杆的力矢量 */
    m_check172[m_i164]->setGeometry(30, y, 16 * m_i160, m_i156);
    m_check172[m_i164++]->setChecked(m_i504[8]);
    y += m_i156 + dy;
    m_check172[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xd6\xa7\xb3\xd6\xc1\xa6\xca\xb8\xc1\xbf"), m_label496);   /* 显示支持力矢量 */
    m_check172[m_i164]->setChecked(m_i504[9]);
    m_check172[m_i164++]->setGeometry(30, y, 14 * m_i160, m_i156);
    y += m_i156 + dy;
    m_check172[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xc4\xa6\xb2\xc1\xc1\xa6\xca\xb8\xc1\xbf"), m_label496);   /* 显示摩擦力矢量 */
    m_check172[m_i164]->setGeometry(30, y, 14 * m_i160, m_i156);
    m_check172[m_i164]->setChecked(m_i504[10]);
    if (m_i168 == THING_PINGBAN || m_i168 == THING_XIEMIAN)
        for (int i = 0; i < 4; i++)
            m_check172[7 + i]->setEnabled(false);
    m_label496->show();
}

/* @0x4d0d28 */
void vlmSetItemDynamic::createLeftTab()
{
    m_line444 = new vlmLineLabel(1, m_i156+5, this);
    m_line448 = new vlmLineLabel(8*m_i160, 1, this);
    m_line452 = new vlmLineLabel(8*m_i160, 1, this);
    for (int i = 0; i < 7; i++)
        m_line456[i] = new vlmLineLabel(1, m_i156 + 5, this);
    m_line484 = new vlmLineLabel(320 - 8 * m_i160, 1, this);
    for (int i = 0; i < 7; i++)
        m_line456[i]->move(m_line448->width() + 9, m_i156 + i * (m_i156 + 5) + 10);
    m_line484->move(m_line448->width() + 9, m_i156 + 9);
    createData();
    m_check172[0] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xd4\xcb\xb6\xaf\xb9\xec\xbc\xa3"), this);   /* 显示运动轨迹 */
    m_check172[0]->setGeometry(10, 5, 24 * m_i160, m_i156);
    m_check172[0]->setChecked(m_i504[0]);
    m_tab428 = new vlmTabLabelItem(tr("\xcb\xd9\xb6\xc8\xca\xb8\xc1\xbf"), 7*m_i160, m_i156, 0, 12, this);   /* 速度矢量 */
    m_tab428->move(10, m_i156 + 10);
    connect(m_tab428, SIGNAL(labelPlace (int)), this, SLOT(drawRangle(int)));
    m_tab432 = new vlmTabLabelItem(tr("\xbc\xd3\xcb\xd9\xb6\xc8\xca\xb8\xc1\xbf"), 7*m_i160, m_i156, 1, 12, this);   /* 加速度矢量 */
    m_tab432->move(10, 2 * m_i156 + 15);
    connect(m_tab432, SIGNAL(labelPlace (int)), this, SLOT(drawRangle(int)));
    m_tab436 = new vlmTabLabelItem(tr("\xb1\xbb\xb6\xaf\xc1\xa6\xca\xb8\xc1\xbf"), 7*m_i160, m_i156, 2, 12, this);   /* 被动力矢量 */
    m_tab436->move(10, 3 * m_i156 + 20);
    connect(m_tab436, SIGNAL(labelPlace (int)), this, SLOT(drawRangle(int)));
    m_tab440 = new vlmTabLabelItem(tr("\xc6\xe4\xcb\xfc\xc1\xa6\xca\xb8\xc1\xbf"), 7*m_i160, m_i156, 3, 12, this);   /* 其它力矢量 */
    m_tab440->move(10, 4 * m_i156 + 25);
    connect(m_tab440, SIGNAL(labelPlace (int)), this, SLOT(drawRangle(int)));
}

/* @0x4d1678 */
void vlmSetItemDynamic::createLabelForSD()
{
    m_i164 = 1;
    if (m_label488 != 0) {
        m_label488->show();
        return;
    }
    m_label488 = new QLabel(this);
    int y = m_i156 + 10;
    int dy = 7;
    m_label488->setGeometry(7 * m_i160 + 30, y, 320 - (7 * m_i160 + 30), 140);
    y = 10;
    m_check172[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xcb\xd9\xb6\xc8\xca\xb8\xc1\xbf"), m_label488);   /* 显示速度矢量 */
    m_check172[m_i164]->setGeometry(30, y, 12 * m_i160, m_i156);
    m_check172[m_i164++]->setChecked(m_i504[1]);
    y += m_i156 + dy;
    m_check172[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xcb\xd9\xb6\xc8 Vx \xb7\xd6\xca\xb8\xc1\xbf"), m_label488);   /* 显示速度 Vx 分矢量 */
    m_check172[m_i164]->setGeometry(30, y, 14 * m_i160, m_i156);
    m_check172[m_i164++]->setChecked(m_i504[2]);
    y += m_i156 + dy;
    m_check172[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xcb\xd9\xb6\xc8 Vy \xb7\xd6\xca\xb8\xc1\xbf"), m_label488);   /* 显示速度 Vy 分矢量 */
    m_check172[m_i164]->setGeometry(30, y, 14 * m_i160, m_i156);
    m_check172[m_i164]->setChecked(m_i504[3]);
    m_label488->show();
}

/* @0x4d1c0c */
void vlmSetItemDynamic::drawRangle(int a1)
{
    int y;
    switch (a1) {
    case 0:
        y = m_i156 + 9;
        hideAllWidget(m_label492, m_label496, m_label500, 0, 0, 0);
        createLabelForSD();
        break;
    case 1:
        y = 2 * m_i156 + 14;
        hideAllWidget(m_label488, m_label496, m_label500, 0, 0, 0);
        createLabelForJSD();
        break;
    case 2:
        y = 3 * m_i156 + 19;
        hideAllWidget(m_label488, m_label492, m_label500, 0, 0, 0);
        createLabelForBDL();
        break;
    case 3:
        y = 4 * m_i156 + 24;
        hideAllWidget(m_label488, m_label492, m_label496, 0, 0, 0);
        createLabelForQTL();
        break;
    }
    m_line444->move(9, y);
    m_line448->move(9, y);
    m_line452->move(9, m_line444->height() + y);
    for (int i = 0; i < 7; i++) {
        if (a1 == i)
            m_line456[i]->hide();
        else
            m_line456[i]->show();
    }
}

/* @0x4d1e90 */
vlmSetItemDynamic::vlmSetItemDynamic(int w, int h, THINGTYPE type, QWidget* parent, const char* name)
    : QWidget(parent, name), m_i156(h), m_i160(w)
{
    QFont f;
    m_i168 = type;
    f = font();
    f.setPointSize(12);
    setFont(f);
    createLeftTab();
    m_label488 = 0;
    m_label492 = 0;
    m_label496 = 0;
    m_label500 = 0;
    drawRangle(0);
}
