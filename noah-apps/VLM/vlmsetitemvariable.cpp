/* vlmsetitemvariable.cpp: vlmSetItemVariable: the 变量列表 page of vlmSportObjectSet, see vlmsetitemvariable.h. */

#include "nk2skinbutton.h"
#include "nk2table.h"
#include <qbutton.h>
#include "vlmsetitemvariable.h"
#include <qcombobox.h>
#include <qfont.h>
#include <qframe.h>
#include <qstringlist.h>
#include <qtable.h>
#include <qvaluelist.h>

#include <qheader.h>

extern QString pIdName;   /* vlmsportobjectset.cpp */

/* @0x4d78b0 */
void vlmSetItemVariable::createName()
{
    m_table168->setNumRows(m_i164);
    int i = 0;
    for (QStringList::Iterator it = m_list172.begin(); it != m_list172.end(); ++it) {
        m_table168->setText(i++, 0, *it);
    }
}

/* @0x4d7c5c */
void vlmSetItemVariable::init()
{
    switch (m_i184) {
    case 1: case 2: case 3: case 4:
        m_i164 = 11;
        m_list172.append(tr("\xd6\xca\xc1\xbf"));   /* 质量 */
        m_list172.append(tr("\xb5\xe7\xc1\xbf"));   /* 电量 */
        m_list172.append(tr("\xb5\xaf\xd0\xd4\xcf\xb5\xca\xfd"));   /* 弹性系数 */
        m_list172.append(tr("\xce\xbb\xd2\xc6x"));   /* 位移x */
        m_list172.append(tr("\xce\xbb\xd2\xc6y"));   /* 位移y */
        m_list172.append(tr("\xcb\xd9\xb6\xc8vx"));   /* 速度vx */
        m_list172.append(tr("\xcb\xd9\xb6\xc8vy"));   /* 速度vy */
        m_list172.append(tr("\xbc\xd3\xcb\xd9\xb6\xc8""ax"));   /* 加速度ax */
        m_list172.append(tr("\xbc\xd3\xcb\xd9\xb6\xc8""ay"));   /* 加速度ay */
        m_list172.append(tr("\xc6\xe4\xcb\xfc\xcd\xe2\xc1\xa6""fx"));   /* 其它外力fx */
        m_list172.append(tr("\xc6\xe4\xcb\xfc\xcd\xe2\xc1\xa6""fy"));   /* 其它外力fy */
        m_list176.append("m");
        m_list176.append("q");
        m_list176.append("k");
        m_list176.append("x");
        m_list176.append("y");
        m_list176.append("vx");
        m_list176.append("vy");
        m_list176.append("ax");
        m_list176.append("ay");
        m_list176.append("fx");
        m_list176.append("fy");
        break;
    case 5: case 6:
        m_i164 = 3;
        m_list172.append(tr("\xd7\xf8\xb1\xeax"));   /* 坐标x */
        m_list172.append(tr("\xd7\xf8\xb1\xeay"));   /* 坐标y */
        if (m_i184 != 5) {
            m_list172.append(tr("\xd6\xca\xc1\xbf"));   /* 质量 */
        } else {
            m_list172.append(tr("\xb5\xe7\xc1\xbf"));   /* 电量 */
        }
        m_list176.append("x");
        m_list176.append("y");
        if (m_i184 != 5) {
            m_list176.append("m");
        } else {
            m_list176.append("q");
        }
        break;
    case 7:
        m_i164 = 6;
        m_list172.append(tr("\xc9\xcf\xb1\xdf\xbd\xe7"));   /* 上边界 */
        m_list172.append(tr("\xcf\xc2\xb1\xdf\xbd\xe7"));   /* 下边界 */
        m_list172.append(tr("\xd7\xf3\xb1\xdf\xbd\xe7"));   /* 左边界 */
        m_list172.append(tr("\xd3\xd2\xb1\xdf\xbd\xe7"));   /* 右边界 */
        if (m_i184 != 7) {
            m_list172.append(tr("\xb4\xc5\xb8\xd0\xd3\xa6\xc7\xbf\xb6\xc8"));   /* 磁感应强度 */
            m_list172.append(tr("\xb4\xc5\xb3\xa1\xb7\xbd\xcf\xf2"));   /* 磁场方向 */
        } else {
            m_list172.append(tr("\xb5\xe7\xb3\xa1\xc7\xbf\xb6\xc8"));   /* 电场强度 */
            m_list172.append(tr("\xb5\xe7\xb3\xa1\xb7\xbd\xcf\xf2(\xb6\xc8)"));   /* 电场方向(度) */
        }
        m_list176.append("top");
        m_list176.append("bottom");
        m_list176.append("left");
        m_list176.append("right");
        if (m_i184 != 7) {
            m_list176.append("b");
        } else {
            m_list176.append("e");
        }
        m_list176.append("deg");
        break;
    case 9:
        m_i164 = 7;
        m_list172.append(tr("\xc9\xcf\xb1\xdf\xbd\xe7"));   /* 上边界 */
        m_list172.append(tr("\xcf\xc2\xb1\xdf\xbd\xe7"));   /* 下边界 */
        m_list172.append(tr("\xd7\xf3\xb1\xdf\xbd\xe7"));   /* 左边界 */
        m_list172.append(tr("\xd3\xd2\xb1\xdf\xbd\xe7"));   /* 右边界 */
        m_list172.append(tr("\xbc\xc6\xcb\xe3\xc0\xe0\xd0\xcd"));   /* 计算类型 */
        m_list172.append(tr("\xb2\xce\xca\xfdn"));   /* 参数n */
        m_list172.append(tr("\xb2\xce\xca\xfdk"));   /* 参数k */
        m_list176.append("top");
        m_list176.append("bottom");
        m_list176.append("left");
        m_list176.append("right");
        m_list176.append("type");
        m_list176.append("n");
        m_list176.append("k");
        break;
    case 10:
        m_i164 = 5;
        m_list172.append(tr("\xb9\xcc\xb6\xa8\xb6\xcb\xd7\xf8\xb1\xeax"));   /* 固定端坐标x */
        m_list172.append(tr("\xb9\xcc\xb6\xa8\xb6\xcb\xd7\xf8\xb1\xeay"));   /* 固定端坐标y */
        m_list172.append(tr("\xbe\xf3\xc7\xbf\xcf\xb5\xca\xfd"));   /* 倔强系数 */
        m_list172.append(tr("\xb5\xaf\xbb\xc9\xd4\xad\xb3\xa4"));   /* 弹簧原长 */
        m_list172.append(tr("\xd7\xf7\xd3\xc3\xc0\xe0\xd0\xcd"));   /* 作用类型 */
        m_list176.append("x");
        m_list176.append("y");
        m_list176.append("k");
        m_list176.append("l");
        m_list176.append("type");
        break;
    case 11:
        m_i164 = 3;
        m_list172.append(tr("\xbe\xf3\xc7\xbf\xcf\xb5\xca\xfd"));   /* 倔强系数 */
        m_list172.append(tr("\xb5\xaf\xbb\xc9\xd4\xad\xb3\xa4"));   /* 弹簧原长 */
        m_list172.append(tr("\xd7\xf7\xd3\xc3\xc0\xe0\xd0\xcd"));   /* 作用类型 */
        m_list176.append("k");
        m_list176.append("l");
        m_list176.append("type");
        break;
    case 12: case 14:
        m_i164 = 3;
        m_list172.append(tr("\xb9\xcc\xb6\xa8\xb6\xcb\xd7\xf8\xb1\xeax"));   /* 固定端坐标x */
        m_list172.append(tr("\xb9\xcc\xb6\xa8\xb6\xcb\xd7\xf8\xb1\xeay"));   /* 固定端坐标y */
        if (m_i184 != 12) {
            m_list172.append(tr("\xb8\xd5\xb8\xcb\xb3\xa4\xb6\xc8"));   /* 刚杆长度 */
        } else {
            m_list172.append(tr("\xcf\xb8\xc9\xfe\xb3\xa4\xb6\xc8"));   /* 细绳长度 */
        }
        m_list176.append("x");
        m_list176.append("y");
        m_list176.append("l");
        break;
    case 16:
        m_i164 = 6;
        m_list172.append(tr("\xb6\xcb\xb5\xe3""1\xd7\xf8\xb1\xeax"));   /* 端点1坐标x */
        m_list172.append(tr("\xb6\xcb\xb5\xe3""1\xd7\xf8\xb1\xeay"));   /* 端点1坐标y */
        m_list172.append(tr("\xb6\xcb\xb5\xe3""2\xd7\xf8\xb1\xeax"));   /* 端点2坐标x */
        m_list172.append(tr("\xb6\xcb\xb5\xe3""2\xd7\xf8\xb1\xeay"));   /* 端点2坐标y */
        m_list172.append(tr("\xc4\xa6\xb2\xc1\xcf\xb5\xca\xfd"));   /* 摩擦系数 */
        m_list172.append(tr("\xbe\xb2\xc4\xa6\xb2\xc1\xcf\xb5\xca\xfd"));   /* 静摩擦系数 */
        m_list176.append("x1");
        m_list176.append("y1");
        m_list176.append("x2");
        m_list176.append("y2");
        m_list176.append("u");
        m_list176.append("u0");
        break;
    case 17:
        m_i164 = 5;
        m_list172.append(tr("\xd6\xd0\xd0\xc4\xd7\xf8\xb1\xeax"));   /* 中心坐标x */
        m_list172.append(tr("\xd6\xd0\xd0\xc4\xd7\xf8\xb1\xeay"));   /* 中心坐标y */
        m_list172.append(tr("\xb0\xeb\xbe\xb6"));   /* 半径 */
        m_list172.append(tr("\xc6\xf0\xca\xbc\xbd\xc7(\xb6\xc8)"));   /* 起始角(度) */
        m_list172.append(tr("\xd6\xd5\xd6\xb9\xbd\xc7(\xb6\xc8)"));   /* 终止角(度) */
        m_list176.append("x");
        m_list176.append("y");
        m_list176.append("r");
        m_list176.append("s_deg");
        m_list176.append("e_deg");
        break;
    case 18: case 19:
        m_i164 = 2;
        m_list172.append(tr("\xce\xbb\xd6\xc3\xd7\xf8\xb1\xeax"));   /* 位置坐标x */
        m_list172.append(tr("\xce\xbb\xd6\xc3\xd7\xf8\xb1\xeay"));   /* 位置坐标y */
        m_list176.append("x");
        m_list176.append("y");
        break;
    }
    if (m_i184 < 3 || m_i184 >= 5) {
        m_list172.append(tr("\xd3\xd0\xd0\xa7\xd0\xd4"));   /* 有效性 */
    }
    m_list172.append(tr("\xbf\xc9\xbc\xfb\xd0\xd4"));   /* 可见性 */
    if (m_i184 < 3 || m_i184 >= 5) {
        m_list176.append("enable");
    }
    m_list176.append("visible");
    if (m_i184 < 3 || m_i184 >= 5)
        m_i164 = m_i164 + 2;
    else
        m_i164 = m_i164 + 1;
}

/* @0x4ddf74 */
vlmSetItemVariable::~vlmSetItemVariable()
{
}

/* @0x4de664 */
vlmSetItemVariable::vlmSetItemVariable(int w, int h, THINGTYPE type, QWidget* parent, const char* name)
    : QWidget(parent, name), m_i156(h), m_i160(w)
{
    m_i184 = type;
    QFont f;
    f = font();
    f.setPointSize(12);
    setFont(f);
    m_table168 = new NK2Table(64, 2, this);
    m_table168->setLeftMargin(0);
    m_table168->verticalHeader()->hide();
    m_table168->setGeometry(20, 0, 280, 140);
    m_table168->setColumnWidth(0, 110);
    m_table168->setColumnWidth(1, 150);
    m_table168->horizontalHeader()->setLabel(0, tr("\xb1\xe4\xc1\xbf\xcb\xb5\xc3\xf7"));   /* 变量说明 */
    m_table168->horizontalHeader()->setLabel(1, tr("\xb1\xe4\xc1\xbf\xc3\xfb"));   /* 变量名 */
    m_table168->setSelectionMode(QTable::NoSelection);
    m_table168->m_flag328 = true;
    m_i164 = 0;
    init();
    createName();
}

/* @0x4dfb20 */
void vlmSetItemVariable::setString(const QString& a1)
{
    QString s;
    int i = 0;
    for (QStringList::Iterator it = m_list176.begin(); it != m_list176.end(); ++it) {
        s = a1 + "." + (*it).latin1();
        m_table168->setText(i++, 1, s);
    }
}

/* @0x4e0308 */
void vlmSetItemVariable::setId(int a1)
{
    if (m_i184 != 8)
        return;
    if (!m_list172.isEmpty())
        m_list172.clear();
    if (!m_list176.isEmpty())
        m_list176.clear();
    if (a1 == 0) {
        m_i164 = 6;
        m_list172.append(tr("\xc9\xcf\xb1\xdf\xbd\xe7"));   /* 上边界 */
        m_list172.append(tr("\xcf\xc2\xb1\xdf\xbd\xe7"));   /* 下边界 */
        m_list172.append(tr("\xd7\xf3\xb1\xdf\xbd\xe7"));   /* 左边界 */
        m_list172.append(tr("\xd3\xd2\xb1\xdf\xbd\xe7"));   /* 右边界 */
        m_list176.append("top");
        m_list176.append("bottom");
        m_list176.append("left");
        m_list176.append("right");
    } else {
        m_i164 = 5;
        m_list172.append(tr("\xd4\xb2\xd0\xc4\xd7\xf8\xb1\xeax"));   /* 圆心坐标x */
        m_list172.append(tr("\xd4\xb2\xd0\xc4\xd7\xf8\xb1\xeay"));   /* 圆心坐标y */
        m_list172.append(tr("\xb0\xeb\xbe\xb6"));   /* 半径 */
        m_list176.append("x");
        m_list176.append("y");
        m_list176.append("r");
    }
    m_list172.append(tr("\xb4\xc5\xb8\xd0\xd3\xa6\xc7\xbf\xb6\xc8"));   /* 磁感应强度 */
    m_list172.append(tr("\xb4\xc5\xb3\xa1\xb7\xbd\xcf\xf2"));   /* 磁场方向 */
    m_list176.append("b");
    m_list176.append("deg");
    m_list172.append(tr("\xd3\xd0\xd0\xa7\xd0\xd4"));   /* 有效性 */
    m_list172.append(tr("\xbf\xc9\xbc\xfb\xd0\xd4"));   /* 可见性 */
    m_list176.append("enable");
    m_list176.append("visible");
    m_i164 = m_i164 + 2;
    createName();
    setString(pIdName);
}

/* @0x4e2590 */
void vlmSetItemVariable::getValbList(QStringList& a1, QStringList& a2)
{
    for (QStringList::Iterator it = m_list176.begin(); it != m_list176.end(); ++it)
        m_list180.append(pIdName + "." + (*it).latin1());
    a1 = m_list172;
    a2 = m_list180;
}
