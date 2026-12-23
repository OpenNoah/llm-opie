/* vlmsetitemblink.cpp: vlmSetItemBlink: the 闪照设置 page of vlmSportObjectSet, see vlmsetitemblink.h. */

#include "vlmsetitemblink.h"
#include "nk2messagebox.h"
#include "vlmcheckbox.h"
#include "vlmlinelabel.h"
#include "vlmnumlineedit.h"
#include "vlmtablabelitem.h"
#include <qfont.h>
#include <qlabel.h>
#include "vlmkernel.h"
#include "vlmdraw.h"
#include "vlmguifun.h"
#include "mytoolbar.h"   /* YI_FONT_WIDTH, YI_FONT_HEIGHT */

/* @0x4d22b0 */
void vlmSetItemBlink::isShow()
{
    bool on = m_check176[0]->isChecked();
    m_edit172->setEnabled(on);
    for (int i = 0; i < 63; i++)
        if (m_check176[1 + i])
            m_check176[1 + i]->setEnabled(on);
    if (m_i168 == THING_OBJ)
        return;
    if (m_i168 != THING_PINGBAN && m_i168 != THING_XIEMIAN)
        return;
    for (int i = 0; i < 9; i++)
        if (m_check176[18 + i])
            m_check176[18 + i]->setEnabled(false);
}

/* @0x4d243c */
vlmSetItemBlink::~vlmSetItemBlink()
{
}

/* @0x4d248c */
int vlmSetItemBlink::saveData()
{
    bool ok = true;
    aaaa.d416 = m_edit172->text().toDouble(&ok);
    if (!ok) {
        NK2MessageBox::warning(this, "", tr("\xc9\xc1\xd5\xd5\xd6\xdc\xc6\xda\xc7\xeb\xca\xe4\xc8\xeb\xd2\xbb\xb8\xf6\xca\xb5\xca\xfd\xa1\xa3"));   /* 闪照周期请输入一个实数。 */
        setFocusProxy(m_edit172);
        return 0;
    }
    s_obj[PHY_NO].c412 = m_check176[0]->isChecked();
    if (s_obj[PHY_NO].c412) {
        double n = aaaa.d416 / (pass_p * PHY_S);
        if (n < 1.0 || (int)n < n) {
            NK2MessageBox::setCloseTime(5000);
            NK2MessageBox::warning(this, "", tr("\xc9\xc1\xd5\xd5\xd6\xdc\xc6\xda\xb1\xd8\xd0\xeb\xca\xc7\xd7\xee\xd0\xa1\xc9\xa8\xc3\xe8\xca\xb1\xbc\xe4\xd3\xeb\x9a\xb0\xc2\xf6\xc9\xa8\xc3\xe8\xb4\xce\xca\xfd\xd6\xae\xbb\xfd\xb5\xc4\xd5\xfb\xca\xfd\xb1\xb6"));   /* 闪照周期必须是最小扫描时间与毎脉扫描次数之积的整数倍 */
            NK2MessageBox::setCloseTime(2000);
            setFocusProxy(m_edit172);
            return 0;
        }
    }
    s_obj[PHY_NO].d416 = aaaa.d416;
    s_obj[PHY_NO].c432 = m_check176[1]->isChecked();
    if (m_check176[2] != 0) {
        s_obj[PHY_NO].c433 = m_check176[2]->isChecked();
        if (m_check176[3] != 0)
            s_obj[PHY_NO].c434 = m_check176[3]->isChecked();
    }
    if (m_check176[4] != 0) {
        s_obj[PHY_NO].c436 = m_check176[4]->isChecked();
        if (m_check176[5] != 0) {
            s_obj[PHY_NO].c443 = m_check176[5]->isChecked();
            if (m_check176[6] != 0) {
                s_obj[PHY_NO].c437 = m_check176[6]->isChecked();
                if (m_check176[7] != 0) {
                    s_obj[PHY_NO].c444 = m_check176[7]->isChecked();
                    if (m_check176[8] != 0) {
                        s_obj[PHY_NO].c435 = m_check176[8]->isChecked();
                        if (m_check176[9] != 0) {
                            s_obj[PHY_NO].c445 = m_check176[9]->isChecked();
                            if (m_check176[10] != 0)
                                s_obj[PHY_NO].c438 = m_check176[10]->isChecked();
                        }
                    }
                }
            }
        }
    }
    if (m_check176[11] != 0) {
        s_obj[PHY_NO].c440 = m_check176[11]->isChecked();
        if (m_check176[12] != 0) {
            s_obj[PHY_NO].c446 = m_check176[12]->isChecked();
            if (m_check176[13] != 0) {
                s_obj[PHY_NO].c441 = m_check176[13]->isChecked();
                if (m_check176[14] != 0) {
                    s_obj[PHY_NO].c447 = m_check176[14]->isChecked();
                    if (m_check176[15] != 0) {
                        s_obj[PHY_NO].c439 = m_check176[15]->isChecked();
                        if (m_check176[16] != 0) {
                            s_obj[PHY_NO].c448 = m_check176[16]->isChecked();
                            if (m_check176[17] != 0)
                                s_obj[PHY_NO].c442 = m_check176[17]->isChecked();
                        }
                    }
                }
            }
        }
    }
    if (m_i168 == THING_PINGBAN || m_i168 == THING_XIEMIAN)
        return 1;
    if (m_check176[18] != 0) {
        s_obj[PHY_NO].c456 = m_check176[18]->isChecked();
        if (m_check176[19] != 0) {
            s_obj[PHY_NO].c459 = m_check176[19]->isChecked();
            if (m_check176[20] != 0) {
                s_obj[PHY_NO].c457 = m_check176[20]->isChecked();
                if (m_check176[21] != 0)
                    s_obj[PHY_NO].c458 = m_check176[21]->isChecked();
            }
        }
    }
    if (m_check176[22] != 0) {
        s_obj[PHY_NO].c452 = m_check176[22]->isChecked();
        if (m_check176[23] != 0) {
            s_obj[PHY_NO].c454 = m_check176[23]->isChecked();
            if (m_check176[24] != 0) {
                s_obj[PHY_NO].c451 = m_check176[24]->isChecked();
                if (m_check176[25] != 0) {
                    s_obj[PHY_NO].c449 = m_check176[25]->isChecked();
                    if (m_check176[26] != 0)
                        s_obj[PHY_NO].c450 = m_check176[26]->isChecked();
                }
            }
        }
    }
    return 1;
}

/* @0x4d3174 */
void vlmSetItemBlink::createLabelQTL()
{
    if (m_label512 != 0) {
        m_label512->show();
        return;
    }
    m_i164 = 22;
    m_label512 = new QLabel(this);
    int y = 45;
    int dy = 3;
    m_label512->setGeometry(7 * m_i160 + 20, y, 320 - (7 * m_i160 + 20), 100);
    y = 3;
    m_check176[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xb5\xe7\xb3\xa1\xc1\xa6"), m_label512);   /* 显示电场力 */
    m_check176[m_i164]->setGeometry(30, y, 10 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c452);
    m_i164++;
    y += m_i156 + dy;
    m_check176[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xc2\xe5\xc2\xd8\xd7\xc8\xc1\xa6"), m_label512);   /* 显示洛仑兹力 */
    m_check176[m_i164]->setGeometry(30, y, 10 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c454);
    m_i164++;
    y += m_i156 + dy;
    m_check176[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xd6\xd8\xc1\xa6\xca\xb8\xc1\xbf"), m_label512);   /* 显示重力矢量 */
    m_check176[m_i164]->setGeometry(30, y, 10 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c451);
    m_i164++;
    y += m_i156 + dy;
    m_check176[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xc8\xcb\xce\xaa\xcd\xe2\xc1\xa6\xca\xb8\xc1\xbf"), m_label512);   /* 显示人为外力矢量 */
    m_check176[m_i164]->setGeometry(30, y, 12 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c449);
    m_i164++;
    y += m_i156 + dy;
    m_check176[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xba\xcf\xc1\xa6\xb5\xc4\xca\xb8\xc1\xbf"), m_label512);   /* 显示合力的矢量 */
    m_check176[m_i164]->setGeometry(30, y, 12 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c450);
    m_i164++;
    isShow();
    m_label512->show();
}

/* @0x4d3aa0 */
void vlmSetItemBlink::createLabelBDL()
{
    if (m_label508 != 0) {
        m_label508->show();
        return;
    }
    m_i164 = 18;
    m_label508 = new QLabel(this);
    int y = 45;
    int dy = 5;
    m_label508->setGeometry(7 * m_i160 + 20, y, 320 - (7 * m_i160 + 20), 100);
    y = 5;
    m_check176[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xb5\xaf\xbb\xc9\xb5\xc4\xb5\xaf\xc1\xa6"), m_label508);   /* 显示弹簧的弹力 */
    m_check176[m_i164]->setGeometry(30, y, 12 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c456);
    m_i164++;
    y += m_i156 + dy;
    m_check176[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xc9\xfe\xd7\xd3\xba\xcd\xb8\xd5\xb8\xcb\xb5\xc4\xc1\xa6"), m_label508);   /* 显示绳子和刚杆的力 */
    m_check176[m_i164]->setGeometry(30, y, 14 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c459);
    m_i164++;
    y += m_i156 + dy;
    m_check176[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xd6\xa7\xb3\xd6\xc1\xa6"), m_label508);   /* 显示支持力 */
    m_check176[m_i164]->setGeometry(30, y, 10 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c457);
    m_i164++;
    y += m_i156 + dy;
    m_check176[m_i164] = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xc4\xa6\xb2\xc1\xc1\xa6"), m_label508);   /* 显示摩擦力 */
    m_check176[m_i164]->setGeometry(30, y, 10 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c458);
    m_i164++;
    isShow();
    m_label508->show();
}

/* @0x4d4240 */
void vlmSetItemBlink::createLabelJSD()
{
    if (m_label504 != 0) {
        m_label504->show();
        return;
    }
    m_i164 = 11;
    m_label504 = new QLabel(this);
    int y = 45;
    int dy = 5;
    m_label504->setGeometry(7 * m_i160 + 20, y, 320 - (7 * m_i160 + 20), 100);
    y = 5;
    m_check176[m_i164] = new vlmCheckBox(12, tr("ax \xb7\xd6\xc1\xbf\xd6\xb5"), m_label504);   /* ax 分量值 */
    m_check176[m_i164]->setGeometry(10, y, 8 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c440);
    m_i164++;
    m_check176[m_i164] = new vlmCheckBox(12, tr("\xbc\xd3\xcb\xd9\xb6\xc8\xca\xb8\xc1\xbf"), m_label504);   /* 加速度矢量 */
    m_check176[m_i164]->setGeometry(105, y, 8 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c446);
    m_i164++;
    y += m_i156 + dy;
    m_check176[m_i164] = new vlmCheckBox(12, tr("ay \xb7\xd6\xc1\xbf\xd6\xb5"), m_label504);   /* ay 分量值 */
    m_check176[m_i164]->setGeometry(10, y, 8 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c441);
    m_i164++;
    m_check176[m_i164] = new vlmCheckBox(12, tr("\xbc\xd3\xcb\xd9\xb6\xc8""ax\xb7\xd6\xca\xb8\xc1\xbf"), m_label504);   /* 加速度ax分矢量 */
    m_check176[m_i164]->setGeometry(105, y, 11 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c447);
    m_i164++;
    y += m_i156 + dy;
    m_check176[m_i164] = new vlmCheckBox(12, tr("\xbc\xd3\xcb\xd9\xb6\xc8\xbe\xf8\xb6\xd4\xd6\xb5"), m_label504);   /* 加速度绝对值 */
    m_check176[m_i164]->setGeometry(10, y, 10 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c439);
    m_i164++;
    m_check176[m_i164] = new vlmCheckBox(12, tr("\xbc\xd3\xcb\xd9\xb6\xc8""ay\xb7\xd6\xca\xb8\xc1\xbf"), m_label504);   /* 加速度ay分矢量 */
    m_check176[m_i164]->setGeometry(105, y, 11 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c448);
    m_i164++;
    y += m_i156 + dy;
    m_check176[m_i164] = new vlmCheckBox(12, tr("\xbc\xd3\xcb\xd9\xb6\xc8\xbd\xc7(\")"), m_label504);   /* 加速度角(\") */
    m_check176[m_i164]->setGeometry(10, y, 8 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c442);
    m_i164++;
    isShow();
    m_label504->show();
}

/* @0x4d4e44 */
void vlmSetItemBlink::createLabelSD()
{
    if (m_label500 != 0) {
        m_label500->show();
        return;
    }
    m_i164 = 4;
    m_label500 = new QLabel(this);
    int y = 45;
    int dy = 5;
    m_label500->setGeometry(7 * m_i160 + 20, y, 320 - (7 * m_i160 + 20), 100);
    y = 5;
    m_check176[m_i164] = new vlmCheckBox(12, tr("Vx \xb7\xd6\xc1\xbf\xd6\xb5"), m_label500);   /* Vx 分量值 */
    m_check176[m_i164]->setGeometry(10, y, 8 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c436);
    m_i164++;
    m_check176[m_i164] = new vlmCheckBox(12, tr("\xcb\xd9\xb6\xc8\xca\xb8\xc1\xbf"), m_label500);   /* 速度矢量 */
    m_check176[m_i164]->setGeometry(100, y, 12 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c443);
    m_i164++;
    y += m_i156 + dy;
    m_check176[m_i164] = new vlmCheckBox(12, tr("Vy \xb7\xd6\xc1\xbf\xd6\xb5"), m_label500);   /* Vy 分量值 */
    m_check176[m_i164]->setGeometry(10, y, 8 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c437);
    m_i164++;
    m_check176[m_i164] = new vlmCheckBox(12, tr("\xcb\xd9\xb6\xc8 Vx \xb7\xd6\xca\xb8\xc1\xbf"), m_label500);   /* 速度 Vx 分矢量 */
    m_check176[m_i164]->setGeometry(100, y, 12 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c444);
    m_i164++;
    y += m_i156 + dy;
    m_check176[m_i164] = new vlmCheckBox(12, tr("\xcb\xd9\xb6\xc8\xbe\xf8\xb6\xd4\xd6\xb5"), m_label500);   /* 速度绝对值 */
    m_check176[m_i164]->setGeometry(10, y, 8 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c435);
    m_i164++;
    m_check176[m_i164] = new vlmCheckBox(12, tr("\xcb\xd9\xb6\xc8 Vy \xb7\xd6\xca\xb8\xc1\xbf"), m_label500);   /* 速度 Vy 分矢量 */
    m_check176[m_i164]->setGeometry(100, y, 12 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c445);
    m_i164++;
    y += m_i156 + dy;
    m_check176[m_i164] = new vlmCheckBox(12, tr("\xcb\xd9\xb6\xc8\xbd\xc7(\")"), m_label500);   /* 速度角(\") */
    m_check176[m_i164]->setGeometry(10, y, 8 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c438);
    m_i164++;
    isShow();
    m_label500->show();
}

/* @0x4d5a40 */
void vlmSetItemBlink::createLabelWY()
{
    if (m_label496 != 0) {
        m_label496->show();
        return;
    }
    m_i164 = 2;
    m_label496 = new QLabel(this);
    int y = 45;
    int dy = 7;
    m_label496->setGeometry(7 * m_i160 + 20, y, 320 - (7 * m_i160 + 20), 100);
    y = 10;
    m_check176[m_i164] = new vlmCheckBox(12, tr("X \xb7\xd6\xc1\xbf\xd6\xb5"), m_label496);   /* X 分量值 */
    m_check176[m_i164]->setGeometry(30, y, 12 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c433);
    m_i164++;
    y += m_i156 + dy;
    m_check176[m_i164] = new vlmCheckBox(12, tr("Y \xb7\xd6\xc1\xbf\xd6\xb5"), m_label496);   /* Y 分量值 */
    m_check176[m_i164]->setGeometry(30, y, 14 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c434);
    isShow();
    m_label496->show();
}

/* @0x4d5ec8 */
void vlmSetItemBlink::drawRangle(int a1)
{
    int y;
    switch (a1) {
    case 0:
        y = 44;
        hideAllWidget(m_label500, m_label504, m_label508, m_label512, 0, 0);
        createLabelWY();
        break;
    case 1:
        y = m_i156 + 47;
        hideAllWidget(m_label504, m_label508, m_label512, m_label496, 0, 0);
        createLabelSD();
        break;
    case 2:
        y = 2 * m_i156 + 50;
        hideAllWidget(m_label508, m_label512, m_label496, m_label500, 0, 0);
        createLabelJSD();
        break;
    case 3:
        y = 3 * m_i156 + 53;
        hideAllWidget(m_label512, m_label496, m_label500, m_label504, 0, 0);
        createLabelBDL();
        break;
    case 4:
        y = 4 * m_i156 + 56;
        hideAllWidget(m_label496, m_label500, m_label504, m_label508, 0, 0);
        createLabelQTL();
        break;
    }
    m_line452->move(9, y);
    m_line456->move(9, y);
    m_line460->move(9, m_line452->height() + y);
    for (int i = 0; i < 7; i++) {
        if (a1 == i)
            m_line464[i]->hide();
        else
            m_line464[i]->show();
    }
}

/* @0x4d618c */
void vlmSetItemBlink::createLeftTab()
{
    for (int i = 0; i < 64; i++)
        m_check176[i] = 0;
    m_i164 = 0;
    m_line452 = new vlmLineLabel(1, m_i156+3, this);
    m_line456 = new vlmLineLabel(8*m_i160, 1, this);
    m_line460 = new vlmLineLabel(8*m_i160, 1, this);
    for (int i = 0; i < 7; i++)
        m_line464[i] = new vlmLineLabel(1, m_i156 + 3, this);
    m_line492 = new vlmLineLabel(320 - 8 * m_i160, 1, this);
    for (int i = 0; i < 7; i++)
        m_line464[i]->move(m_line456->width() + 9, i * (m_i156 + 3) + 45);
    m_line492->move(m_line456->width() + 9, 44);
    m_check176[m_i164] = new vlmCheckBox(12, tr("\xbd\xf8\xd0\xd0\xc9\xc1\xd5\xd5\xb4\xa6\xc0\xed"), this);   /* 进行闪照处理 */
    int y = 5;
    m_check176[m_i164]->setGeometry(10, y, 14 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c412);
    connect(m_check176[m_i164], SIGNAL(pReleased ()), this, SLOT(isShow()));
    QLabel* label1 = new QLabel(tr("\xc9\xc1\xd5\xd5\xd6\xdc\xc6\xda:"), this);   /* 闪照周期: */
    label1->setGeometry(m_check176[m_i164]->x() + m_check176[m_i164]->width(), y, 7 * m_i160, m_i156);
    label1->setAlignment(AlignRight);
    m_edit172 = new VLMNumLineEdit(aaaa.d416, this);
    m_edit172->setGeometry(m_check176[m_i164]->x() + m_check176[m_i164]->width() + label1->width(), y, 4 * m_i160, m_i156 + 1);
    QLabel* label2 = new QLabel(tr("(\xc3\xeb)"), this);   /* (秒) */
    label2->setGeometry(m_edit172->x() + m_edit172->width() + 5, y, 2 * m_i160, m_i156);
    m_i164++;
    y += m_i156 + 3;
    m_check176[m_i164] = new vlmCheckBox(12, tr("\xc9\xc1\xd5\xd5\xb5\xe3\xcf\xd4\xca\xbe\xca\xb1\xbc\xe4"), this);   /* 闪照点显示时间 */
    m_check176[m_i164]->setGeometry(10, y, 14 * m_i160, m_i156);
    m_check176[m_i164]->setChecked(s_obj[PHY_NO].c432);
    m_i164++;
    m_tab432 = new vlmTabLabelItem(tr("\xce\xbb\xd2\xc6\xcf\xd4\xca\xbe"), 7*m_i160, m_i156, 0, 12, this);   /* 位移显示 */
    m_tab432->move(10, 45);
    connect(m_tab432, SIGNAL(labelPlace (int)), this, SLOT(drawRangle(int)));
    m_tab436 = new vlmTabLabelItem(tr("\xcb\xd9\xb6\xc8\xcf\xd4\xca\xbe"), 7*m_i160, m_i156, 1, 12, this);   /* 速度显示 */
    m_tab436->move(10, m_i156 + 48);
    connect(m_tab436, SIGNAL(labelPlace (int)), this, SLOT(drawRangle(int)));
    m_tab440 = new vlmTabLabelItem(tr("\xbc\xd3\xcb\xd9\xb6\xc8\xcf\xd4\xca\xbe"), 7*m_i160, m_i156, 2, 12, this);   /* 加速度显示 */
    m_tab440->move(10, 2 * m_i156 + 51);
    connect(m_tab440, SIGNAL(labelPlace (int)), this, SLOT(drawRangle(int)));
    m_tab444 = new vlmTabLabelItem(tr("\xb1\xbb\xb6\xaf\xc1\xa6\xca\xb8\xc1\xbf"), 7*m_i160, m_i156, 3, 12, this);   /* 被动力矢量 */
    m_tab444->move(10, 3 * m_i156 + 54);
    connect(m_tab444, SIGNAL(labelPlace (int)), this, SLOT(drawRangle(int)));
    m_tab448 = new vlmTabLabelItem(tr("\xc6\xe4\xcb\xfc\xc1\xa6\xca\xb8\xc1\xbf"), 7*m_i160, m_i156, 4, 12, this);   /* 其它力矢量 */
    m_tab448->move(10, 4 * m_i156 + 57);
    connect(m_tab448, SIGNAL(labelPlace (int)), this, SLOT(drawRangle(int)));
}

/* @0x4d718c */
vlmSetItemBlink::vlmSetItemBlink(int w, int h, THINGTYPE type, QWidget* parent, const char* name)
    : QWidget(parent, name), m_i156(h), m_i160(w)
{
    QFont f;
    m_i168 = type;
    f = font();
    f.setPointSize(12);
    setFont(f);
    createLeftTab();
    m_label496 = 0;
    m_label500 = 0;
    m_label504 = 0;
    m_label508 = 0;
    m_label512 = 0;
    drawRangle(0);
}
