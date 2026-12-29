/* vlopropdialog.cpp -- vloPropDialog, the utensil properties dialog
 * (vendor TU 0x4F6240..0x5089D0, static initialiser 0x506130). See
 * vlopropdialog.h. Functions are in the vendor's address order.
 *
 * Verification: checked against the disassembly only (first pass). */

#include <qfile.h>
#include "vlodotlamphouse.h"
#include "vlopropdialog.h"
#include "vloutensil.h"
#include "vlolightbeam.h"
#include "vlolightobject.h"
#include "vlorealconcave.h"
#include "vlolinesegment.h"
#include "vloanimationbutton.h"
#include "vllineedit.h"
#include "vlcolorlabel.h"
#include "nk2messagebox.h"
#include "mytoolbar.h"
#include <qlabel.h>
#include <qlineedit.h>
#include <qcheckbox.h>
#include <qcombobox.h>
#include <qgroupbox.h>
#include <qmultilineedit.h>
#include <qtabwidget.h>
#include <qvbox.h>
#include <qframe.h>
#include <qpushbutton.h>
#include <qslider.h>
#include <qpainter.h>
#include <qpe/qpeapplication.h>
#include <stdlib.h>

/* Exported row texts (.data 0x5D3FE0..0x5D4028). */
int y_b = 8;
const char* checkBoxItem_DianGuangYuan[4] = {
    "\xba\xcd\xba\xe1\xd7\xf8\xb1\xea\xb9\xd8\xc1\xaa" /* GBK "和横坐标关联" */, "\xb9\xd8\xc1\xaa\xca\xb5\xce\xef" /* GBK "关联实物" */, "\xcf\xd4\xca\xbe\xb9\xd8\xc1\xaa\xb8\xdf\xb6\xc8" /* GBK "显示关联高度" */, "\xcf\xd4\xca\xbe\xcf\xf1\xb9\xec\xbc\xa3" /* GBK "显示像轨迹" */
};
const char* checkBoxItem_WuTi[1] = { "\xcf\xd4\xca\xbe\xb3\xa4\xb6\xc8" /* GBK "显示长度" */ };
const char* comboboxItem_XianXing[2] = { "\xca\xb5\xcf\xdf" /* GBK "实线" */, "\xd0\xe9\xcf\xdf" /* GBK "虚线" */ };
const char* tabItem_DongHua[4] = {
    "\xb0\xb4\xc5\xa5\xca\xf4\xd0\xd4" /* GBK "按钮属性" */, "\xd2\xc6\xb6\xaf\xb6\xaf\xbb\xad" /* GBK "移动动画" */, "\xd7\xaa\xb6\xaf\xb6\xaf\xbb\xad" /* GBK "转动动画" */, "\xcd\xac\xca\xb1\xb6\xaf\xbb\xad" /* GBK "同时动画" */
};
const char* comboboxItem_YiDongDongHua[3] = { "\xb5\xa5\xcf\xf2" /* GBK "单向" */, "\xcb\xab\xcf\xf2" /* GBK "双向" */, "\xd2\xbb\xb4\xce" /* GBK "一次" */ };

/* The gap between two rows. Never written, so GCC replaces it by 3, but only
 * after it has folded the expressions ((h + gap) * 2 stays undistributed). */
static int s_iRowGap = 3;
/* The x of the right-hand column. The vendor stores it at static
 * initialisation time, so its initialiser was not a constant expression;
 * only the value (138) is known. */
static int s_iRightX = 135 + s_iRowGap;         /* 0x5d77f4 */
static QString s_strNullInput = "\xca\xe4\xc8\xeb\xca\xfd\xbe\xdd\xb2\xbb\xc4\xdc\xce\xaa\xbf\xd5!" /* GBK "输入数据不能为空!" */;
static QString s_strBadInput = "\xca\xe4\xc8\xeb\xca\xfd\xbe\xdd\xd3\xd0\xce\xf3!" /* GBK "输入数据有误!" */;
static QString s_strOneRelate = "\xd6\xbb\xc4\xdc\xd3\xd0\xd2\xbb\xb8\xf6\xb5\xe3\xb9\xe2\xd4\xb4\xbd\xf8\xd0\xd0\xca\xb5\xce\xef\xb9\xd8\xc1\xaa!" /* GBK "只能有一个点光源进行实物关联!" */;

void vloPropDialog::closeDialog()
{
    close();
}

void vloPropDialog::newValue_y(int v)
{
    m_iMoveSpeed = v;
}

void vloPropDialog::newValue_z(int v)
{
    m_iRotateSpeed = v;
}

vloPropDialog::~vloPropDialog()
{
}

/* Undoes changeCheckNum's count when the 关联实物 box differs from the
 * lamp's saved state (cancel). Also runs after OK, when they agree. */
void vloPropDialog::closeEvent(QCloseEvent* e)
{
    if (m_iType == UT_DOT_LAMP_HOUSE) {
        bool rel = ((VLODotLampHouse*)m_pUtensil)->getRelatingRealObject();
        bool chk = m_chk[1]->isChecked();
        if (rel != chk) {
            if (m_chk[1]->isChecked())
                gnCheckNum--;
            else
                gnCheckNum++;
        }
    }
    NK2Dialog::closeEvent(e);
}

void vloPropDialog::changeCheckNum()
{
    if (m_chk[1]->isChecked())
        gnCheckNum++;
    else
        gnCheckNum--;
}

/* Digits, '.' anywhere and a leading '-'. */
bool vloPropDialog::IsNumeric(QString& s)
{
    QString str = s;
    int len = str.length();
    if (len == 0)
        return false;
    for (int i = 0; i < len; i++) {
        if (str.at(i) >= '0' && str.at(i) <= '9')
            continue;
        if (str.at(i) == '.')
            continue;
        if (i == 0 && str.at(i) == '-')
            continue;
        return false;
    }
    return true;
}

/* Uncalled; its name is not in the binary. */
QString vloPropDialog::lineText()
{
    const QString& s = m_editLineText->text();
    return s;
}

void vloPropDialog::vloSetCaption()
{
    switch (m_iType) {
    case UT_SQU_MEDIUM:     setCaption(tr("\xb7\xbd\xd0\xce\xbd\xe9\xd6\xca" /* GBK "方形介质" */)); break;
    case UT_TRI_MEDIUM:     setCaption(tr("\xc8\xfd\xbd\xc7\xbd\xe9\xd6\xca" /* GBK "三角介质" */)); break;
    case UT_REAL_CONVEX:    setCaption(tr("\xd5\xe6\xca\xb5\xcd\xb9\xcd\xb8\xbe\xb5" /* GBK "真实凸透镜" */)); break;
    case UT_REAL_CONCAVE:   setCaption(tr("\xd5\xe6\xca\xb5\xb0\xbc\xcd\xb8\xbe\xb5" /* GBK "真实凹透镜" */)); break;
    case UT_IDEAL_CONVEX:   setCaption(tr("\xc0\xed\xcf\xeb\xcd\xb9\xcd\xb8\xbe\xb5" /* GBK "理想凸透镜" */)); break;
    case UT_IDEAL_CONCAVE:  setCaption(tr("\xc0\xed\xcf\xeb\xb0\xbc\xcd\xb8\xbe\xb5" /* GBK "理想凹透镜" */)); break;
    case UT_CONVEX_MIRROR:  setCaption(tr("\xcd\xb9\xc3\xe6\xbe\xb5" /* GBK "凸面镜" */)); break;
    case UT_CONCAVE_MIRROR: setCaption(tr("\xb0\xbc\xc3\xe6\xbe\xb5" /* GBK "凹面镜" */)); break;
    case UT_PLANE_MIRROR:   setCaption(tr("\xbe\xb5\xd7\xd3" /* GBK "镜子" */)); break;
    case UT_DOT_LAMP_HOUSE: setCaption(tr("\xb5\xe3\xb9\xe2\xd4\xb4" /* GBK "点光源" */)); break;
    case UT_LIGHT_OBJECT:   setCaption(tr("\xce\xef\xcc\xe5" /* GBK "物体" */)); break;
    case UT_RAY:            setCaption(tr("\xb9\xe2\xcf\xdf" /* GBK "光线" */)); break;
    case UT_LIGHT_BEAM:     setCaption(tr("\xc6\xbd\xd0\xd0\xb9\xe2\xca\xf8" /* GBK "平行光束" */)); break;
    case UT_LINE_SEGMENT:   setCaption(tr("\xc6\xd5\xcd\xa8\xcf\xdf\xb6\xce" /* GBK "普通线段" */)); break;
    case UT_WHITE_SCREEN:   setCaption(tr("\xb0\xd7\xc6\xc1" /* GBK "白屏" */)); break;
    case UT_NOTE:           setCaption(tr("\xd7\xa2\xca\xcd" /* GBK "注释" */)); break;
    case UT_BUTTON:         setCaption(tr("\xb6\xaf\xbb\xad" /* GBK "动画" */)); break;
    case UT_PROTRACTOR:     setCaption(tr("\xc1\xbf\xbd\xc7\xc6\xf7" /* GBK "量角器" */)); break;
    default: break;
    }
}

/* Lens and mirror radius. For types 3, 7 and 8 the row sits at
 * y_b + h/2 (vendor layout). */
void vloPropDialog::drawRadii()
{
    if (m_iType != UT_REAL_CONVEX && m_iType != UT_REAL_CONCAVE
        && m_iType != UT_CONVEX_MIRROR && m_iType != UT_CONCAVE_MIRROR)
        return;
    m_lblR = new QLabel(tr("r:"), this);
    m_lblR->setFixedSize(m_iFontW, m_iFontH);
    switch (m_iType) {
    case UT_REAL_CONVEX: case UT_CONVEX_MIRROR: case UT_CONCAVE_MIRROR:
        m_lblR->move(s_iRightX, m_iFontH / 2 + y_b);
        break;
    case UT_REAL_CONCAVE:
        m_lblR->move(10, (m_iFontH + s_iRowGap) * 2 + y_b);
        break;
    default:
        return;
    }
    m_editR = new VLLineEdit(0, this);
    m_editR->setGeometry(m_lblR->x() + m_lblR->width(), m_lblR->y(), m_iFontW * 4, m_iFontH);
}

void vloPropDialog::drawOpintC()
{
    if (m_iType != UT_TRI_MEDIUM && m_iType != UT_PROTRACTOR)
        return;
    int y1 = (m_iFontH + s_iRowGap) * 2 + y_b;
    int y2 = m_iFontH + s_iRowGap + y1;
    m_lblPt[4] = new QLabel(tr("X3:"), this);
    m_lblPt[5] = new QLabel(tr("Y3:"), this);
    m_lblPt[4]->setFixedSize(m_iFontW, m_iFontH);
    m_lblPt[5]->setFixedSize(m_iFontW, m_iFontH);
    m_editX[2] = new VLLineEdit(0, this);
    m_editY[2] = new VLLineEdit(0, this);
    m_editX[2]->setFixedSize(m_iFontW * 4, m_iFontH);
    m_editY[2]->setFixedSize(m_iFontW * 4, m_iFontH);
    m_lblPt[4]->move(10, y1);
    m_lblPt[5]->move(10, y2);
    m_editX[2]->move(10 + m_lblPt[4]->width(), y1);
    m_editY[2]->move(10 + m_lblPt[5]->width(), y2);
}

void vloPropDialog::drawOpintB()
{
    if (m_iType == UT_REAL_CONVEX || m_iType == UT_REAL_CONCAVE
        || m_iType == UT_CONVEX_MIRROR || m_iType == UT_CONCAVE_MIRROR
        || m_iType == UT_DOT_LAMP_HOUSE)
        return;
    int x, y1, y2;
    if (m_iType == UT_NOTE) {
        x = s_iRightX;
        y1 = y_b + 63;
        y2 = y_b + 66 + m_iFontH;
    } else {
        x = s_iRightX;
        y1 = y_b;
        y2 = y1 + 3 + m_iFontH;
    }
    m_lblPt[2] = new QLabel(tr("X2:"), this);
    m_lblPt[3] = new QLabel(tr("Y2:"), this);
    m_lblPt[2]->setFixedSize(m_iFontW, m_iFontH);
    m_lblPt[3]->setFixedSize(m_iFontW, m_iFontH);
    m_editX[1] = new VLLineEdit(0, this);
    m_editY[1] = new VLLineEdit(0, this);
    m_editX[1]->setFixedSize(m_iFontW * 4, m_iFontH);
    m_editY[1]->setFixedSize(m_iFontW * 4, m_iFontH);
    m_lblPt[2]->move(x, y1);
    m_lblPt[3]->move(x, y2);
    m_editX[1]->move(x + m_lblPt[2]->width(), y1);
    m_editY[1]->move(x + m_lblPt[3]->width(), y2);
}

void vloPropDialog::drawOpintA()
{
    int y1, x2, y2;
    if (m_iType == UT_DOT_LAMP_HOUSE) {
        y1 = y2 = m_iFontH + s_iRowGap + y_b;
        x2 = 160;
    } else if (m_iType == UT_NOTE) {
        x2 = 10;
        y1 = y_b + 63;
        y2 = y_b + 69 + m_iFontH;
    } else {
        x2 = 10;
        y1 = y_b;
        y2 = y1 + 3 + m_iFontH;
    }
    m_lblPt[0] = new QLabel(tr("X1:"), this);
    m_lblPt[1] = new QLabel(tr("Y1:"), this);
    m_lblPt[0]->setFixedSize(m_iFontW, m_iFontH);
    m_lblPt[1]->setFixedSize(m_iFontW, m_iFontH);
    m_editX[0] = new VLLineEdit(0, this);
    m_editY[0] = new VLLineEdit(0, this);
    if (m_iType == UT_DOT_LAMP_HOUSE) {
        m_editX[0]->setFixedSize(m_iFontW * 5, m_iFontH);
        m_editY[0]->setFixedSize(m_iFontW * 5, m_iFontH);
    } else {
        m_editX[0]->setFixedSize(m_iFontW * 4, m_iFontH);
        m_editY[0]->setFixedSize(m_iFontW * 4, m_iFontH);
    }
    m_lblPt[0]->move(10, y1);
    m_lblPt[1]->move(x2, y2);
    m_editX[0]->move(10 + m_lblPt[0]->width(), y1);
    m_editY[0]->move(x2 + m_lblPt[1]->width(), y2);
}

void vloPropDialog::drawColor()
{
    int y, x;
    switch (m_iType) {
    case UT_IDEAL_CONVEX: case UT_IDEAL_CONCAVE:
    case UT_CONVEX_MIRROR: case UT_CONCAVE_MIRROR:
        x = 10;
        y = (m_iFontH + s_iRowGap) * 4 + y_b;
        break;
    case UT_SQU_MEDIUM: case UT_PLANE_MIRROR:
    case UT_LIGHT_OBJECT: case UT_PROTRACTOR:
        x = s_iRightX;
        y = (m_iFontH + s_iRowGap) * 2 + y_b;
        break;
    case UT_TRI_MEDIUM: case UT_REAL_CONVEX: case UT_REAL_CONCAVE:
    case UT_LIGHT_BEAM: case UT_LINE_SEGMENT:
        x = s_iRightX;
        y = (m_iFontH + s_iRowGap) * 3 + y_b;
        break;
    case UT_RAY:
        x = 10;
        y = (m_iFontH + s_iRowGap) * 3 + y_b;
        break;
    case UT_DOT_LAMP_HOUSE:
        x = 160;
        y = y_b;
        break;
    default:
        return;
    }
    m_lblColor = new QLabel(tr("\xd1\xd5\xc9\xab:" /* GBK "颜色:" */), this);
    m_lblColor->setFixedSize(m_iFontW * 2, m_iFontH);
    m_colorLabel = new vlColorLabel(Qt::red, this);
    m_colorLabel->setFixedSize(m_iFontW * 3, m_iFontH);
    m_lblColor->move(x, y);
    m_colorLabel->move(x + m_lblColor->width(), y);
}

void vloPropDialog::drawZheSheLv()
{
    int x, y;
    switch (m_iType) {
    case UT_SQU_MEDIUM:
        x = 10;
        y = (m_iFontH + s_iRowGap) * 2 + y_b;
        break;
    case UT_TRI_MEDIUM: case UT_REAL_CONVEX: case UT_REAL_CONCAVE:
        x = s_iRightX;
        y = (m_iFontH + s_iRowGap) * 2 + y_b;
        break;
    default:
        return;
    }
    m_lblZheSheLv = new QLabel(tr("\xd5\xdb\xc9\xe4\xc2\xca:" /* GBK "折射率:" */), this);
    m_lblZheSheLv->setFixedSize(m_iFontW * 2, m_iFontH);
    m_editZheSheLv = new VLLineEdit(0, this);
    m_editZheSheLv->setFixedSize(m_iFontW * 3, m_iFontH);
    m_lblZheSheLv->move(x, y);
    m_editZheSheLv->move(x + m_lblZheSheLv->width(), y);
}

/* The arc angles 从 .. 到 of the real lenses and curved mirrors. */
void vloPropDialog::drawJiaoDuA()
{
    int y, x;
    switch (m_iType) {
    case UT_REAL_CONCAVE:
        x = s_iRightX;
        y = y_b;
        break;
    case UT_REAL_CONVEX: case UT_CONVEX_MIRROR: case UT_CONCAVE_MIRROR:
        x = 10;
        y = (m_iFontH + s_iRowGap) * 2 + y_b;
        break;
    default:
        return;
    }
    m_lblJiaoDu = new QLabel(tr("\xbd\xc7\xb6\xc8:" /* GBK "角度:" */), this);
    m_lblJiaoDu->setFixedSize(m_iFontW * 2, m_iFontH);
    m_lblJiaoDu->move(x, y);
    m_lblFrom = new QLabel(tr("\xb4\xd3" /* GBK "从" */), this);
    m_lblFrom->setGeometry(m_lblJiaoDu->x(), m_lblJiaoDu->y() + m_lblJiaoDu->height() + s_iRowGap,
                           m_iFontW, m_iFontH);
    m_editFrom = new VLLineEdit(60, this);
    m_editFrom->setGeometry(m_lblFrom->x() + m_lblFrom->width(), m_lblFrom->y(),
                            m_iFontW + m_iFontW / 2, m_iFontH);
    m_lblTo = new QLabel(tr("\xb5\xbd" /* GBK "到" */), this);
    m_lblTo->setGeometry(m_editFrom->x() + m_editFrom->width() + 5, m_editFrom->y(),
                         m_iFontW, m_iFontH);
    m_editTo = new VLLineEdit(60, this);
    m_editTo->setGeometry(m_lblTo->x() + m_lblTo->width(), m_lblTo->y(),
                          m_iFontW + m_iFontW / 2, m_iFontH);
}

/* The rotation angle. */
void vloPropDialog::drawJiaoDuB()
{
    int x, y;
    switch (m_iType) {
    case UT_IDEAL_CONVEX: case UT_IDEAL_CONCAVE: case UT_PLANE_MIRROR:
    case UT_RAY: case UT_LIGHT_OBJECT:
        x = 10;
        y = (m_iFontH + s_iRowGap) * 2 + y_b;
        break;
    case UT_LINE_SEGMENT:
        x = s_iRightX;
        y = (m_iFontH + s_iRowGap) * 2 + y_b;
        break;
    default:
        return;
    }
    m_lblJiaoDuB = new QLabel(tr("\xbd\xc7\xb6\xc8:" /* GBK "角度:" */), this);
    m_lblJiaoDuB->setFixedSize(m_iFontW + m_iFontW / 2, m_iFontH);
    m_lblJiaoDuB->move(x, y);
    m_editJiaoDuB = new VLLineEdit(60, this);
    m_editJiaoDuB->setFixedSize(m_iFontW * 3 + m_iFontW / 2, m_iFontH);
    connect(m_editJiaoDuB, SIGNAL(textChanged(const QString &)),
            this, SLOT(judgeJJChange(const QString &)));
    switch (m_iType) {
    case UT_IDEAL_CONVEX: case UT_IDEAL_CONCAVE:
        m_editJiaoDuB->move(m_lblJiaoDuB->x() + m_lblJiaoDuB->width(),
                            m_lblJiaoDuB->y() + m_lblJiaoDuB->height() + s_iRowGap);
        break;
    default:
        m_editJiaoDuB->move(m_lblJiaoDuB->x() + m_lblJiaoDuB->width(), m_lblJiaoDuB->y());
        break;
    }
}

/* The focal length (ideal lenses, curved mirrors). */
void vloPropDialog::drawJiaoJu()
{
    int x, y;
    switch (m_iType) {
    case UT_IDEAL_CONVEX: case UT_IDEAL_CONCAVE:
    case UT_CONVEX_MIRROR: case UT_CONCAVE_MIRROR:
        x = s_iRightX;
        y = (m_iFontH + s_iRowGap) * 2 + y_b;
        break;
    default:
        return;
    }
    m_lblJiaoJu = new QLabel(tr("\xbd\xb9\xbe\xe0:" /* GBK "焦距:" */), this);
    m_lblJiaoJu->setFixedSize(m_iFontW + m_iFontW / 2, m_iFontH);
    m_lblJiaoJu->move(x, y);
    m_editJiaoJu = new VLLineEdit(0, this);
    m_editJiaoJu->setFixedSize(m_iFontW * 3 + m_iFontW / 2, m_iFontH);
    m_editJiaoJu->move(m_lblJiaoJu->x() + m_lblJiaoJu->width(),
                       m_lblJiaoJu->y() + m_lblJiaoJu->height() + s_iRowGap);
    connect(m_editJiaoJu, SIGNAL(textChanged(const QString &)),
            this, SLOT(judgeJJChange(const QString &)));
}

void vloPropDialog::drawZheSheLvBeiShu()
{
    int x, y;
    switch (m_iType) {
    case UT_RAY:
        x = s_iRightX;
        y = (m_iFontH + s_iRowGap) * 2 + y_b;
        break;
    case UT_LIGHT_BEAM:
        x = 10;
        y = (m_iFontH + s_iRowGap) * 3 + y_b;
        break;
    default:
        return;
    }
    m_lblBeiShu = new QLabel(tr("\xd5\xdb\xc9\xe4\xc2\xca\xb1\xb6\xca\xfd:" /* GBK "折射率倍数:" */), this);
    m_lblBeiShu->setGeometry(x, y, m_iFontW * 3, m_iFontH);
    m_editBeiShu = new VLLineEdit(0, this);
    m_editBeiShu->setGeometry(m_lblBeiShu->x() + m_lblBeiShu->width(), m_lblBeiShu->y(),
                              m_iFontW * 2, m_iFontH);
}

/* The type-specific rows. */
void vloPropDialog::drawOther()
{
    switch (m_iType) {
    case UT_REAL_CONCAVE:
        m_lblHouDu = new QLabel(tr("\xba\xf1\xb6\xc8:" /* GBK "厚度:" */), this);
        m_lblHouDu->setGeometry(10, (m_iFontH + s_iRowGap) * 3 + y_b, m_iFontW * 2, m_iFontH);
        m_editHouDu = new VLLineEdit(0, this);
        m_editHouDu->setGeometry(m_lblHouDu->x() + m_lblHouDu->width(), m_lblHouDu->y(),
                                 m_iFontW * 3, m_iFontH);
        break;

    case UT_DOT_LAMP_HOUSE: {
        m_lblBiaoQian = new QLabel(tr("\xb1\xea\xc7\xa9:" /* GBK "标签:" */), this);
        m_lblBiaoQian->setGeometry(10, y_b, m_iFontW * 2, m_iFontH);
        m_editBiaoQian = new QLineEdit(this);
        m_editBiaoQian->setGeometry(m_lblBiaoQian->x() + m_lblBiaoQian->width(), m_lblBiaoQian->y(),
                                    m_iFontW * 4, m_iFontH);
        m_editBiaoQian->setDefInputMethods(31, 8);
        m_lblLightNum = new QLabel(tr("\xb9\xe2\xcf\xdf\xca\xfd\xc1\xbf:(\xd7\xee\xb4\xf3\xce\xaa" "50\xa3\xac\xd7\xee\xd0\xa1\xce\xaa" "2)" /* GBK "光线数量:(最大为50，最小为2)" */), this);
        m_lblLightNum->setGeometry(10, (m_iFontH + s_iRowGap) * 2 + y_b, m_iFontW * 8, m_iFontH);
        m_editLightNum = new VLLineEdit(0, this);
        m_editLightNum->setGeometry(m_lblLightNum->x() + m_lblLightNum->width(), m_lblLightNum->y(),
                                    m_iFontW * 4, m_iFontH);
        m_lblLightAngle = new QLabel(tr("\xb9\xe2\xcf\xdf\xbd\xc7\xb6\xc8:" /* GBK "光线角度:" */), this);
        m_lblLightAngle->setGeometry(10, m_editLightNum->y() + m_editLightNum->height() + s_iRowGap,
                                     m_iFontW * 4, m_iFontH);
        m_gbAngle = new QGroupBox(this);
        m_gbAngle->setGeometry(10, m_lblLightAngle->y() + m_lblLightAngle->height() + s_iRowGap,
                               m_iFontW * 8 - m_iFontW * 2, m_iFontH * 3);
        m_mleAngle = new QMultiLineEdit(m_gbAngle);
        m_mleAngle->setGeometry(2, 2, m_gbAngle->width() - 4, m_gbAngle->height() - 4);
        m_mleAngle->setWordWrap(QMultiLineEdit::WidgetWidth);
        m_mleAngle->setFrameStyle(QFrame::NoFrame);
        m_mleAngle->setWrapPolicy(QMultiLineEdit::Anywhere);
        m_mleAngle->setDefInputMethods(29, 16);
        QPEApplication::setInputMethodHint(m_mleAngle, QPEApplication::AlwaysOn);
        int x = m_gbAngle->x() + m_gbAngle->width() + m_iFontW;
        int y = m_lblLightAngle->y();
        for (int i = 0; i < 4; i++) {
            m_chk[i] = new QCheckBox(tr(checkBoxItem_DianGuangYuan[i]), this);
            m_chk[i]->setGeometry(x, y, QString(checkBoxItem_DianGuangYuan[i]).length() * m_iFontW / 2,
                                  m_iFontH);
            y += m_iFontH + 1;
        }
        connect(m_chk[1], SIGNAL(clicked()), this, SLOT(changeCheckNum()));
        m_lblPianCha = new QLabel(tr("\xd4\xca\xd0\xed\xd7\xee\xb4\xf3\xb3\xc9\xcf\xf1\xc6\xab\xb2\xee\xd6\xb5:" /* GBK "允许最大成像偏差值:" */), this);
        m_lblPianCha->setGeometry(20, m_gbAngle->y() + m_gbAngle->height(),
                                  m_iFontW * 8 - m_iFontW * 2, m_iFontH);
        m_editPianCha = new VLLineEdit(0, this);
        m_editPianCha->setGeometry(m_lblPianCha->x() + m_lblPianCha->width(), m_lblPianCha->y(),
                                   m_iFontW * 4, m_iFontH);
        break;
    }

    case UT_LIGHT_OBJECT:
        m_chk[0] = new QCheckBox(tr(checkBoxItem_WuTi[0]), this);
        m_chk[0]->setGeometry(10, (m_iFontH + s_iRowGap) * 3 + y_b, m_iFontW * 4, m_iFontH);
        break;

    case UT_LIGHT_BEAM:
        m_lblBeamNum = new QLabel(tr("\xb9\xe2\xcf\xdf\xca\xfd\xc1\xbf:" /* GBK "光线数量:" */), this);
        m_lblBeamNum->setGeometry(10, (m_iFontH + s_iRowGap) * 2 + y_b,
                                  m_iFontW * 2 + m_iFontW / 2, m_iFontH);
        m_editLightNum = new VLLineEdit(0, this);
        m_editLightNum->setGeometry(m_lblBeamNum->x() + m_lblBeamNum->width(), m_lblBeamNum->y(),
                                    m_iFontW * 2 + m_iFontW / 2, m_iFontH);
        m_lblBeamGap = new QLabel(tr("\xb9\xe2\xcf\xdf\xbc\xe4\xb8\xf4:" /* GBK "光线间隔:" */), this);
        m_lblBeamGap->setGeometry(s_iRightX, (m_iFontH + s_iRowGap) * 2 + y_b,
                                  m_iFontW * 2 + m_iFontW / 2, m_iFontH);
        m_editBeamGap = new VLLineEdit(0, this);
        m_editBeamGap->setGeometry(m_lblBeamGap->x() + m_lblBeamGap->width(), m_lblBeamGap->y(),
                                   m_iFontW * 2 + m_iFontW / 2, m_iFontH);
        break;

    case UT_LINE_SEGMENT:
        m_lblXianXing = new QLabel(tr("\xcf\xdf\xd0\xcd:" /* GBK "线型:" */), this);
        m_lblXianXing->setGeometry(10, (m_iFontH + s_iRowGap) * 2 + y_b, m_iFontW * 2, m_iFontH);
        m_cbXianXing = new QComboBox(this);
        m_cbXianXing->setGeometry(m_lblXianXing->x() + m_lblXianXing->width(), m_lblXianXing->y(),
                                  m_iFontW * 3, m_iFontH);
        m_cbXianXing->insertItem(tr(comboboxItem_XianXing[0]));
        m_cbXianXing->insertItem(tr(comboboxItem_XianXing[1]));
        m_lblLength = new QLabel(tr("\xb3\xa4\xb6\xc8:" /* GBK "长度:" */), this);
        m_lblLength->setGeometry(10, (m_iFontH + s_iRowGap) * 3 + y_b, m_iFontW * 2, m_iFontH);
        m_editLength = new VLLineEdit(0, this);
        m_editLength->setGeometry(m_lblLength->x() + m_lblLength->width(), m_lblLength->y(),
                                  m_iFontW * 3, m_iFontH);
        connect(m_editLength, SIGNAL(textChanged(const QString &)),
                this, SLOT(judgePDChange(const QString &)));
        break;

    case UT_NOTE:
        m_lblText = new QLabel(tr("\xce\xc4\xd7\xd6" /* GBK "文字" */), this);
        m_lblText->setGeometry(2, 2, m_iFontW * 2, m_iFontH);
        m_gbText = new QGroupBox(this);
        m_gbText->setGeometry(m_lblText->x() + m_lblText->width(), m_lblText->y(),
                              width() - m_lblText->x() - m_lblText->width() - 10, 60);
        m_mleText = new QMultiLineEdit(m_gbText);
        m_mleText->setGeometry(2, 2, m_gbText->width() - 4, m_gbText->height() - 4);
        m_mleText->setWordWrap(QMultiLineEdit::WidgetWidth);
        m_mleText->setFrameStyle(QFrame::NoFrame);
        m_mleText->setWrapPolicy(QMultiLineEdit::Anywhere);
        /* Vendor bug: m_mleAngle (the lamp's angle list, never built
         * for a note, so an uninitialised pointer) instead of m_mleText. */
#ifdef __mips__
        m_mleAngle->setDefInputMethods(29, 16);
        QPEApplication::setInputMethodHint(m_mleText, QPEApplication::AlwaysOn);
#else
        m_mleText->setDefInputMethods(29, 16);
        QPEApplication::setInputMethodHint(m_mleText, QPEApplication::AlwaysOn);
#endif
        break;

    default:
        break;
    }
}

void vloPropDialog::createTongShiDongHua(QWidget* parent)
{
    m_lblBeiShu = new QLabel(tr("\xc7\xeb\xd1\xa1\xd4\xf1\xd2\xaa\xcd\xac\xca\xb1\xc6\xf0\xd7\xf7\xd3\xc3\xb5\xc4\xb6\xaf\xbb\xad\xb0\xb4\xc5\xa5:" /* GBK "请选择要同时起作用的动画按钮:" */), parent);
    m_lblBeiShu->setGeometry(10, m_iFontH * 2 + y_b, m_iFontW * 8, m_iFontH);
    m_editTSButton = new QLineEdit(parent);
    m_editTSButton->setGeometry(10, m_iFontH * 3 + y_b + 3, m_iFontW * 13, m_iFontH);
    m_btnTSReselect = new QPushButton(tr("\xd6\xd8\xd0\xc2\xd1\xa1\xd4\xf1" /* GBK "重新选择" */), parent);
    m_btnTSReselect->setGeometry(s_iRightX, m_iFontH * 5 + y_b, m_iFontW * 4, m_iFontH);
}

void vloPropDialog::createZhuanDongDongHua(QWidget* parent)
{
    m_iRotateSpeed = 4;
    m_lblJiaoDu = new QLabel(tr("\xc6\xf7\xbc\xfe:" /* GBK "器件:" */), parent);
    m_lblJiaoDu->setGeometry(10, m_iFontH + y_b, m_iFontW * 2, m_iFontH);
    m_editRotateQiJian = new QLineEdit(parent);
    m_editRotateQiJian->setGeometry(m_lblJiaoDu->x() + m_lblJiaoDu->width(), m_lblJiaoDu->y(),
                                    m_iFontW * 4, m_iFontH);
    m_lblFrom = new QLabel(tr("\xb7\xbd\xca\xbd:" /* GBK "方式:" */), parent);
    m_lblFrom->setGeometry(width() / 2 + 10, m_iFontH + y_b, m_iFontW * 2, m_iFontH);
    m_cbRotateWay = new QComboBox(parent);
    m_cbRotateWay->setGeometry(m_lblFrom->x() + m_lblFrom->width(), m_lblFrom->y(),
                               m_iFontW * 4, m_iFontH);
    for (int i = 0; i < 3; i++)
        m_cbRotateWay->insertItem(tr(comboboxItem_YiDongDongHua[i]));
    m_lblTo = new QLabel(tr("\xbf\xaa\xca\xbc\xbd\xc7:" /* GBK "开始角:" */), parent);
    m_lblTo->setGeometry(10, (m_iFontH + s_iRowGap) * 2 + y_b, m_iFontW * 3, m_iFontH);
    m_editStartAngle = new VLLineEdit(0, parent);
    m_editStartAngle->setGeometry(m_lblTo->x() + m_lblTo->width(), m_lblTo->y(),
                                  m_iFontW * 3, m_iFontH);
    m_lblJiaoDuB = new QLabel(tr("\xd6\xd5\xd6\xb9\xbd\xc7:" /* GBK "终止角:" */), parent);
    m_lblJiaoDuB->setGeometry(width() / 2 + 10, (m_iFontH + s_iRowGap) * 2 + y_b, m_iFontW * 3, m_iFontH);
    m_editEndAngle = new VLLineEdit(0, parent);
    m_editEndAngle->setGeometry(m_lblJiaoDuB->x() + m_lblJiaoDuB->width(), m_lblJiaoDuB->y(),
                                m_iFontW * 3, m_iFontH);
    m_lblJiaoJu = new QLabel(tr("\xcb\xd9\xb6\xc8:" /* GBK "速度:" */), parent);
    m_lblJiaoJu->setGeometry(10, (m_iFontH + s_iRowGap) * 3 + y_b, m_iFontW * 2, m_iFontH);
    /* Vendor bug: starts at the move speed, not m_iRotateSpeed. */
#ifndef __mips__
    m_iMoveSpeed = 0;
#endif
    m_sliderRotate = new QSlider(0, 10, 1, m_iMoveSpeed, QSlider::Horizontal, parent);
    m_sliderRotate->setGeometry(m_lblJiaoJu->x() + m_lblJiaoJu->width(), m_lblJiaoJu->y(),
                                m_iFontW * 11, m_iFontH + m_iFontH / 2);
    m_sliderRotate->setTickmarks(QSlider::Below);
    connect(m_sliderRotate, SIGNAL(valueChanged(int)), this, SLOT(newValue_z(int)));
    m_btnRotateReselect = new QPushButton(tr("\xd6\xd8\xd0\xc2\xd1\xa1\xd4\xf1" /* GBK "重新选择" */), parent);
    m_btnRotateReselect->setGeometry(s_iRightX, (m_iFontH + s_iRowGap) * 5 + y_b, m_iFontW * 4, m_iFontH);
}

void vloPropDialog::createYiDongDongHua(QWidget* parent)
{
    m_iMoveSpeed = 4;
    m_lblPt[5] = new QLabel(tr("\xc6\xf7\xbc\xfe:" /* GBK "器件:" */), parent);
    m_lblPt[5]->setGeometry(10, m_iFontH + y_b, m_iFontW * 2, m_iFontH);
    m_editMoveQiJian = new QLineEdit(parent);
    m_editMoveQiJian->setGeometry(m_lblPt[5]->x() + m_lblPt[5]->width(), m_lblPt[5]->y(),
                                  m_iFontW * 4, m_iFontH);
    m_lblR = new QLabel(tr("\xb2\xbf\xb7\xd6:" /* GBK "部分:" */), parent);
    m_lblR->setGeometry(width() / 2 + 10, m_iFontH + y_b, m_iFontW * 2, m_iFontH);
    m_editPartMoveQiJian = new QLineEdit(parent);
    m_editPartMoveQiJian->setGeometry(m_lblR->x() + m_lblR->width(), m_lblR->y(),
                                      m_iFontW * 4, m_iFontH);
    m_lblText = new QLabel(tr("\xd1\xd8\xd7\xc5:" /* GBK "沿着:" */), parent);
    m_lblText->setGeometry(10, (m_iFontH + s_iRowGap) * 2 + y_b, m_iFontW * 2, m_iFontH);
    m_editAlongQiJian = new QLineEdit(parent);
    m_editAlongQiJian->setGeometry(m_lblText->x() + m_lblText->width(), m_lblText->y(),
                                   m_iFontW * 4, m_iFontH);
    m_lblColor = new QLabel(tr("\xb7\xbd\xca\xbd:" /* GBK "方式:" */), parent);
    m_lblColor->setGeometry(m_lblR->x(), (m_iFontH + s_iRowGap) * 2 + y_b, m_iFontW * 2, m_iFontH);
    m_cbMoveWay = new QComboBox(parent);
    m_cbMoveWay->setGeometry(m_lblColor->x() + m_lblColor->width(), m_lblColor->y(),
                             m_iFontW * 4, m_iFontH);
    for (int i = 0; i < 3; i++)
        m_cbMoveWay->insertItem(tr(comboboxItem_YiDongDongHua[i]));
    m_lblZheSheLv = new QLabel(tr("\xcb\xd9\xb6\xc8:" /* GBK "速度:" */), parent);
    m_lblZheSheLv->setGeometry(10, (m_iFontH + s_iRowGap) * 3 + y_b, m_iFontW * 2, m_iFontH);
#ifndef __mips__
    m_iMoveSpeed = 0;
#endif
    m_sliderMove = new QSlider(0, 10, 1, m_iMoveSpeed, QSlider::Horizontal, parent);
    m_sliderMove->setGeometry(m_lblZheSheLv->x() + m_lblZheSheLv->width(), m_lblZheSheLv->y(),
                              m_iFontW * 11, m_iFontH + m_iFontH / 2);
    m_sliderMove->setTickmarks(QSlider::Below);
    connect(m_sliderMove, SIGNAL(valueChanged(int)), this, SLOT(newValue_y(int)));
    m_btnMoveReselect = new QPushButton(tr("\xd6\xd8\xd0\xc2\xd1\xa1\xd4\xf1" /* GBK "重新选择" */), parent);
    m_btnMoveReselect->setGeometry(s_iRightX, (m_iFontH + s_iRowGap) * 5 + y_b, m_iFontW * 4, m_iFontH);
}

/* The angle rows compare against the utensil (types 7 and 8 against the
 * focal length, R / 2). For types 5 and 6 both the angle and the focal
 * edits come here and are compared against the angle (vendor code). */
void vloPropDialog::judgeJJChange(const QString& s)
{
    switch (m_iType) {
    case UT_IDEAL_CONVEX: case UT_IDEAL_CONCAVE: case UT_PLANE_MIRROR:
    case UT_RAY: case UT_LIGHT_OBJECT:
        if (s != QString::number(m_pUtensil->getAngle()))
            m_bAngleChanged = true;
        else
            m_bAngleChanged = false;
        break;
    case UT_CONVEX_MIRROR: case UT_CONCAVE_MIRROR:
        if (s != QString::number(m_pUtensil->m_dRadius * 0.5))
            m_bAngleChanged = true;
        else
            m_bAngleChanged = false;
        break;
    case UT_LINE_SEGMENT:
        if (s != QString::number(m_pUtensil->getAngle()))
            m_bAngleChanged = true;
        else
            m_bAngleChanged = false;
        break;
    }
}

void vloPropDialog::judgePDChange(const QString& s)
{
    if (s != QString::number(m_pUtensil->getLineLen()))
        m_bLenChanged = true;
    else
        m_bLenChanged = false;
}

void vloPropDialog::loadDHProperty()
{
    QString text = ((VLOAnimationButton*)m_pUtensil)->getLineText();
    m_editLineText->setText(text);
    QString move = ((VLOAnimationButton*)m_pUtensil)->getMoveQiJian();
    m_editMoveQiJian->setText(move);
    QString part = ((VLOAnimationButton*)m_pUtensil)->getPartMoveQiJian();
    m_editPartMoveQiJian->setText(part);
    QString along = ((VLOAnimationButton*)m_pUtensil)->getAlongQiJian();
    m_editAlongQiJian->setText(along);
    int moveWay = ((VLOAnimationButton*)m_pUtensil)->getMoveWaytoMove();
    m_cbMoveWay->setCurrentItem(moveWay);
    int moveSpeed = ((VLOAnimationButton*)m_pUtensil)->getSpeedtoMove();
    m_sliderMove->setValue(moveSpeed);
    QString rotate = ((VLOAnimationButton*)m_pUtensil)->getRotateQiJian();
    m_editRotateQiJian->setText(rotate);
    int rotateWay = ((VLOAnimationButton*)m_pUtensil)->getRotateWaytoMove();
    m_cbRotateWay->setCurrentItem(rotateWay);
    QString start = QString::number((int)((VLOAnimationButton*)m_pUtensil)->getRotateStartAngle());
    m_editStartAngle->setText(start);
    QString end = QString::number((int)((VLOAnimationButton*)m_pUtensil)->getRotateEndAngle());
    m_editEndAngle->setText(end);
    int rotateSpeed = ((VLOAnimationButton*)m_pUtensil)->getSpeedtoRotate();
    m_sliderRotate->setValue(rotateSpeed);
    QString ts = ((VLOAnimationButton*)m_pUtensil)->getTSButton();
    m_editTSButton->setText(ts);
}

void vloPropDialog::loadData()
{
    VLOUtensil* u = m_pUtensil;
    QPoint p1 = u->m_point1;
    QPoint p2 = u->m_point2;
    QPoint p3 = u->m_point3;
    int cx = g_iCentreX;
    int cy = g_iCentreY;
    if (m_editX[0])
        m_editX[0]->setText(QString::number(p1.x() - cx));
    if (m_editY[0])
        m_editY[0]->setText(QString::number(cy - p1.y()));
    if (m_editX[1])
        m_editX[1]->setText(QString::number(p2.x() - cx));
    if (m_editY[1])
        m_editY[1]->setText(QString::number(cy - p2.y()));
    if (m_editX[2])
        m_editX[2]->setText(QString::number(p3.x() - cx));
    if (m_editY[2])
        m_editY[2]->setText(QString::number(cy - p3.y()));
    if (m_editZheSheLv)
        m_editZheSheLv->setText(QString::number(m_pUtensil->m_dRefRatio));
    if (m_colorLabel)
        m_colorLabel->setColor(m_pUtensil->m_lineColor);
    if (m_editR)
        m_editR->setText(QString::number(m_pUtensil->m_dRadius));
    if (m_editFrom)
        m_editFrom->setText(QString::number(m_pUtensil->m_dAngle1));
    if (m_editTo)
        m_editTo->setText(QString::number(m_pUtensil->m_dAngle2));
    if (m_editHouDu)
        m_editHouDu->setText(QString::number(((VLORealConcave*)m_pUtensil)->m_iThick));
    if (m_editJiaoJu)
        m_editJiaoJu->setText(QString::number(m_pUtensil->m_dFoci));
    if (m_editBeiShu)
        m_editBeiShu->setText(QString::number(m_pUtensil->m_dRefRatioMul));
    if (m_editBeamGap && m_iType == UT_LIGHT_BEAM)
        m_editBeamGap->setText(QString::number(((VLOLightBeam*)m_pUtensil)->lightSpace()));
    if (m_chk[0] && m_iType == UT_LIGHT_OBJECT)
        m_chk[0]->setChecked(((VLOLightObject*)m_pUtensil)->m_bShowLength);

    /* The getAngle case is written twice in the vendor (its jump table sends 5/6/9 and
     * 11/13 to separate copies); the getters below are read into locals before the
     * editor pointer is loaded, as in the vendor. */
    switch (m_iType) {
    case UT_IDEAL_CONVEX: case UT_IDEAL_CONCAVE: case UT_PLANE_MIRROR:
        if (m_editJiaoDuB)
            m_editJiaoDuB->setText(QString::number(m_pUtensil->getAngle()));
        break;

    case UT_LIGHT_BEAM:
        if (m_editLightNum) {
            int n = ((VLOLightBeam*)m_pUtensil)->lightNum();
            m_editLightNum->setText(QString::number(n));
        }
        break;

    case UT_DOT_LAMP_HOUSE:
        if (m_editBiaoQian) {
            QString s = ((VLODotLampHouse*)m_pUtensil)->getMarkText();
            m_editBiaoQian->setText(s);
        }
        if (m_editLightNum) {
            int n = ((VLODotLampHouse*)m_pUtensil)->getLightNum();
            m_editLightNum->setText(QString::number(n));
        }
        if (m_mleAngle) {
            /* clear() on the fresh list is the vendor's (its inline count==1 test and
             * second allocation are in the binary) */
            QStringList list;
            list.clear();
            list = ((VLODotLampHouse*)m_pUtensil)->getLightAngle();
            int n = list.count();
            int i;
            for (i = 0; i < n; i++)
                m_mleAngle->insertLine(list[i], i);
            /* the editor's initial empty line, now last */
            m_mleAngle->removeLine(i);
        }
        if (m_chk[0]) {
            bool b = ((VLODotLampHouse*)m_pUtensil)->getRelatingX();
            m_chk[0]->setChecked(b);
        }
        if (m_chk[1]) {
            bool b = ((VLODotLampHouse*)m_pUtensil)->getRelatingRealObject();
            m_chk[1]->setChecked(b);
        }
        if (m_chk[2]) {
            bool b = ((VLODotLampHouse*)m_pUtensil)->getShowRelatinHeight();
            m_chk[2]->setChecked(b);
        }
        if (m_chk[3]) {
            bool b = ((VLODotLampHouse*)m_pUtensil)->getShowImagingTrack();
            m_chk[3]->setChecked(b);
        }
        if (m_editPianCha) {
            double d = ((VLODotLampHouse*)m_pUtensil)->getAllowableOffset();
            m_editPianCha->setText(QString::number(d));
        }
        break;

    case UT_RAY: case UT_LIGHT_OBJECT:
        if (m_editJiaoDuB)
            m_editJiaoDuB->setText(QString::number(m_pUtensil->getAngle()));
        break;

    case UT_LINE_SEGMENT:
        if (m_editJiaoDuB)
            m_editJiaoDuB->setText(QString::number(m_pUtensil->getAngle()));
        if (m_editLength)
            m_editLength->setText(QString::number(m_pUtensil->getLineLen()));
        if (m_cbXianXing)
            m_cbXianXing->setCurrentItem(((VLOLineSegment*)m_pUtensil)->getRealXuLineFlag());
        break;

    case UT_CONVEX_MIRROR: case UT_CONCAVE_MIRROR:
        if (m_editJiaoJu)
            m_editJiaoJu->setText(QString::number(m_pUtensil->m_dRadius * 0.5));
        break;
    }
}

/* Validates and stores every row; false (after a message) on bad input.
 * Rows before the failing one are already stored (vendor code). */
bool vloPropDialog::saveData()
{
    if (m_iType == UT_BUTTON) {
        if (m_editLineText->text().stripWhiteSpace().isEmpty()) {
            NK2MessageBox::warning(this, "", tr(s_strNullInput.latin1()),
                                   QString::null, QString::null, QString::null);
            return false;
        }
    }

    bool ok = false;
    if (m_editX[0] && m_editY[0]) {
        int x = m_editX[0]->text().toInt(&ok);
        if (!ok || x > 500 || x < -500) {
            NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                   QString::null, QString::null, QString::null);
            return false;
        }
        int y = -m_editY[0]->text().toInt(&ok);
        if (!ok || y > 500 || y < -500) {
            NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                   QString::null, QString::null, QString::null);
            return false;
        }
        m_pUtensil->setPoint1(QPoint(x + g_iCentreX, y + g_iCentreY));
    }
    if (m_editX[1] && m_editY[1]) {
        int x = m_editX[1]->text().toInt(&ok);
        if (!ok || x > 500 || x < -500) {
            NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                   QString::null, QString::null, QString::null);
            return false;
        }
        int y = -m_editY[1]->text().toInt(&ok);
        if (!ok || y > 500 || y < -500) {
            NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                   QString::null, QString::null, QString::null);
            return false;
        }
        m_pUtensil->setPoint2(QPoint(x + g_iCentreX, y + g_iCentreY));
    }
    if (m_editX[2] && m_editY[2]) {
        int x = m_editX[2]->text().toInt(&ok);
        if (!ok || x > 500 || x < -500) {
            NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                   QString::null, QString::null, QString::null);
            return false;
        }
        int y = -m_editY[2]->text().toInt(&ok);
        if (!ok || y > 500 || y < -500) {
            NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                   QString::null, QString::null, QString::null);
            return false;
        }
        m_pUtensil->setPoint3(QPoint(x + g_iCentreX, y + g_iCentreY));
    }
    if (m_editZheSheLv) {
        double d = m_editZheSheLv->text().toDouble(&ok);
        if (!ok || d > 1000 || d < -1000) {
            NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                   QString::null, QString::null, QString::null);
            return false;
        }
        m_pUtensil->setRefRatio(d);
    }
    if (m_colorLabel)
        m_pUtensil->setLineColor(m_colorLabel->getColor());
    if (m_editR) {
        double d = m_editR->text().toDouble(&ok);
        if (!ok || d > 1000 || d < -1000) {
            NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                   QString::null, QString::null, QString::null);
            return false;
        }
        m_pUtensil->setRadius(d);
    }
    if (m_editFrom) {
        double d = m_editFrom->text().toDouble(&ok);
        if (!ok || d > 1000 || d < -1000) {
            NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                   QString::null, QString::null, QString::null);
            return false;
        }
        m_pUtensil->setAngle1(d);
    }
    if (m_editTo) {
        double d = m_editTo->text().toDouble(&ok);
        if (!ok || d > 1000 || d < -1000) {
            NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                   QString::null, QString::null, QString::null);
            return false;
        }
        m_pUtensil->setAngle2(d);
    }
    if (m_editFrom && m_editTo) {
        if (m_editFrom->text().toDouble() >= m_editTo->text().toDouble()
            || m_editTo->text().toDouble() >= m_editFrom->text().toDouble() + 180) {
                NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                       QString::null, QString::null, QString::null);
                return false;
        }
    }
    if (m_editHouDu) {
        int t = m_editHouDu->text().toInt(&ok);
        if (!ok) {
            NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                   QString::null, QString::null, QString::null);
            return false;
        }
        ((VLORealConcave*)m_pUtensil)->m_iThick = t;
    }
    if (m_editJiaoJu) {
        double d = m_editJiaoJu->text().toDouble(&ok);
        if (!ok || d > 200 || d < -1000) {
            NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                   QString::null, QString::null, QString::null);
            return false;
        }
        m_pUtensil->setFoci(d);
    }
    if (m_editBeiShu) {
        double d = m_editBeiShu->text().toDouble(&ok);
        if (!ok || d > 1000 || d < -1000) {
            NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                   QString::null, QString::null, QString::null);
            return false;
        }
        m_pUtensil->setRefRatioMul(d);
    }
    if (m_editBeamGap && m_iType == UT_LIGHT_BEAM) {
        int n = m_editBeamGap->text().toInt(&ok);
        if (!ok || n > 500 || n < -500) {
            NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                   QString::null, QString::null, QString::null);
            return false;
        }
        ((VLOLightBeam*)m_pUtensil)->setLightSpace(n);
    }
    if (m_chk[0] && m_iType == UT_LIGHT_OBJECT)
        ((VLOLightObject*)m_pUtensil)->m_bShowLength = m_chk[0]->isChecked();

    switch (m_iType) {
    case UT_DOT_LAMP_HOUSE: {
        if (m_editBiaoQian) {
            QString s = m_editBiaoQian->text().stripWhiteSpace();
            ((VLODotLampHouse*)m_pUtensil)->setMarkText(s);
        }
        if (m_editLightNum) {
            QString s = m_editLightNum->text().stripWhiteSpace();
            /* the vendor compares signed here (blez); no difference below 2^30 characters */
            for (uint i = 0; i < s.length(); i++) {
                if (s.at(i) < '0' || s.at(i) > '9') {
                    NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                           QString::null, QString::null, QString::null);
                    return false;
                }
            }
            int n = s.toInt(&ok);
            if (!ok || n < 2 || n > 50) {
                NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                       QString::null, QString::null, QString::null);
                return false;
            }
            ((VLODotLampHouse*)m_pUtensil)->setLightNum(n);
        }
        if (m_mleAngle) {
            QStringList list;
            list.clear();
            int k = 0;
            int n = m_mleAngle->numLines();
            for (int i = 0; i < n; i++) {
                QString s = m_mleAngle->textLine(i).stripWhiteSpace();
                if (s.isEmpty())
                    continue;
                if (!IsNumeric(s)) {
                    NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                           QString::null, QString::null, QString::null);
                    return false;
                }
                list.append(s);
                k++;
            }
            /* at least as many angles as rays */
            if (k < m_editLightNum->text().stripWhiteSpace().toInt()) {
                NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                       QString::null, QString::null, QString::null);
                return false;
            }
            ((VLODotLampHouse*)m_pUtensil)->setLightAngle(list);
        }
        if (m_chk[0]) {
            if (m_chk[0]->isChecked())
                ((VLODotLampHouse*)m_pUtensil)->setRelatingX(true);
            else
                ((VLODotLampHouse*)m_pUtensil)->setRelatingX(false);
        }
        if (m_chk[1]) {
            if (m_chk[1]->isChecked()) {
                if (gnCheckNum != 1) {
                    NK2MessageBox::warning(this, "", tr(s_strOneRelate.latin1()),
                                           QString::null, QString::null, QString::null);
                    return false;
                }
                ((VLODotLampHouse*)m_pUtensil)->setRelatingRealObject(true);
                gDotPos = m_pUtensil->m_point1;
                emit showRealPic();
            } else {
                bool was = ((VLODotLampHouse*)m_pUtensil)->getRelatingRealObject();
                ((VLODotLampHouse*)m_pUtensil)->setRelatingRealObject(false);
                if (was)
                    emit hideRealPic();
            }
        }
        if (m_chk[2]) {
            if (m_chk[2]->isChecked())
                ((VLODotLampHouse*)m_pUtensil)->setShowRelatinHeight(true);
            else
                ((VLODotLampHouse*)m_pUtensil)->setShowRelatinHeight(false);
        }
        if (m_chk[3]) {
            if (m_chk[3]->isChecked())
                ((VLODotLampHouse*)m_pUtensil)->setShowImagingTrack(true);
            else
                ((VLODotLampHouse*)m_pUtensil)->setShowImagingTrack(false);
        }
        if (m_editPianCha) {
            QString s = m_editPianCha->text().stripWhiteSpace();
            double d = s.toDouble(&ok);
            if (!ok || d < 0 || d > 1000) {
                NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                       QString::null, QString::null, QString::null);
                return false;
            }
            ((VLODotLampHouse*)m_pUtensil)->setAllowableOffset(d);
        }
        break;
    }

    case UT_BUTTON:
        if (m_editLineText) {
            QString s = m_editLineText->text();
            ((VLOAnimationButton*)m_pUtensil)->setShowLineEditText(s);
        }
        if (m_editMoveQiJian) {
            QString s = m_editMoveQiJian->text();
            ((VLOAnimationButton*)m_pUtensil)->setMoveQiJian(s);
        }
        if (m_editPartMoveQiJian) {
            QString s = m_editPartMoveQiJian->text();
            ((VLOAnimationButton*)m_pUtensil)->setPartMoveQiJian(s);
        }
        if (m_editAlongQiJian) {
            QString s = m_editAlongQiJian->text();
            ((VLOAnimationButton*)m_pUtensil)->setAlongQiJian(s);
        }
        if (m_cbMoveWay)
            ((VLOAnimationButton*)m_pUtensil)->setMoveWaytoMove(m_cbMoveWay->currentItem());
        if (m_sliderMove)
            ((VLOAnimationButton*)m_pUtensil)->setSpeedtoMove(m_sliderMove->value());
        if (m_editRotateQiJian) {
            QString s = m_editRotateQiJian->text();
            ((VLOAnimationButton*)m_pUtensil)->setRotateQiJian(s);
        }
        if (m_cbRotateWay)
            ((VLOAnimationButton*)m_pUtensil)->setRotateWaytoMove(m_cbRotateWay->currentItem());
        /* the angles are read as ints (vendor code) */
        if (m_editStartAngle)
            ((VLOAnimationButton*)m_pUtensil)->setRotateStartAngle(m_editStartAngle->text().toInt());
        if (m_editEndAngle)
            ((VLOAnimationButton*)m_pUtensil)->setRotateEndAngle(m_editEndAngle->text().toInt());
        if (m_sliderRotate)
            ((VLOAnimationButton*)m_pUtensil)->setSpeedtoRotate(m_sliderRotate->value());
        if (m_editTSButton) {
            QString s = m_editTSButton->text();
            ((VLOAnimationButton*)m_pUtensil)->setTSButton(s);
        }
        break;

    case UT_IDEAL_CONVEX: case UT_IDEAL_CONCAVE: case UT_PLANE_MIRROR:
    case UT_RAY: case UT_LIGHT_OBJECT:
        if (m_bAngleChanged) {
            double d = m_editJiaoDuB->text().toDouble(&ok);
            if (!ok || d > 1000 || d < -1000) {
                NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                       QString::null, QString::null, QString::null);
                return false;
            }
            if (m_editJiaoDuB)
                m_pUtensil->setAngle(d);
        }
        break;

    case UT_LINE_SEGMENT:
        if (m_bAngleChanged) {
            double d = m_editJiaoDuB->text().toDouble(&ok);
            if (!ok || d > 1000 || d < -1000) {
                NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                       QString::null, QString::null, QString::null);
                return false;
            }
            if (m_editJiaoDuB)
                m_pUtensil->setAngle(d);
        }
        if (m_bLenChanged) {
            double d = m_editLength->text().toDouble(&ok);
            if (!ok || d > 1000 || d < -1000) {
                NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                       QString::null, QString::null, QString::null);
                return false;
            }
            if (m_editLength)
                m_pUtensil->setLineLen(d);
        }
        if (m_cbXianXing)
            ((VLOLineSegment*)m_pUtensil)->setRealXuLineFlag(m_cbXianXing->currentItem());
        break;

    case UT_CONVEX_MIRROR: case UT_CONCAVE_MIRROR:
        if (m_bAngleChanged) {
            double d = m_editJiaoJu->text().toDouble(&ok);
            if (!ok || d > 200 || d < -1000) {
                NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                       QString::null, QString::null, QString::null);
                return false;
            }
            if (m_editJiaoJu)
                m_pUtensil->setRadius(d * 2);
        }
        break;

    case UT_LIGHT_BEAM:
        if (m_editLightNum) {
            QString s = m_editLightNum->text().stripWhiteSpace();
            int n = s.toInt(&ok);
            if (!ok || n < 2 || n > 10) {
                NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                       QString::null, QString::null, QString::null);
                return false;
            }
            ((VLOLightBeam*)m_pUtensil)->setLightNum(n);
        }
        break;
    }
    return true;
}

void vloPropDialog::btnClickOk()
{
    if (!saveData())
        return;
    accept();
}

/* The 按钮属性 tab: the button's two corners and its text. */
void vloPropDialog::createAnNiuShuXing(QWidget* parent)
{
    int x2 = width() / 2 + 10;
    for (int i = 0; i < 2; i++) {
        int x = x2;
        if (i % 2 == 0)
            x = 10;
        m_lblPt[i] = new QLabel("X" + QString::number(i + 1) + ":", parent);
        m_lblPt[i]->setGeometry(x, m_iFontH + s_iRowGap + y_b, m_iFontW, m_iFontH);
        m_editX[i] = new VLLineEdit(0, parent);
        m_editX[i]->setGeometry(m_lblPt[i]->x() + m_lblPt[i]->width(), m_lblPt[i]->y(),
                                m_iFontW * 5, m_iFontH);
        m_lblPt[i + 2] = new QLabel("Y" + QString::number(i + 1) + ":", parent);
        m_lblPt[i + 2]->setGeometry(x, m_editX[i]->y() + m_iFontH + 6, m_iFontW, m_iFontH);
        m_editY[i] = new VLLineEdit(0, parent);
        m_editY[i]->setGeometry(m_lblPt[i + 2]->x() + m_lblPt[i + 2]->width(), m_lblPt[i + 2]->y(),
                                m_iFontW * 5, m_iFontH);
    }
    m_lblPt[4] = new QLabel(tr("\xce\xc4\xd7\xd6" /* GBK "文字" */), parent);
    m_lblPt[4]->setGeometry(10, m_iFontH * 4 + y_b + 9, m_iFontW * 2, m_iFontH);
    m_editLineText = new QLineEdit(parent);
    m_editLineText->setGeometry(m_lblPt[4]->x() + m_lblPt[4]->width(), m_lblPt[4]->y(),
                                m_iFontW * 11, m_iFontH);

    VLOUtensil* u = m_pUtensil;
    QPoint p1 = u->m_point1;
    QPoint p2 = u->m_point2;
    int cx = g_iCentreX;
    int cy = g_iCentreY;
    if (m_editX[0])
        m_editX[0]->setText(QString::number(p1.x() - cx));
    if (m_editY[0])
        m_editY[0]->setText(QString::number(cy - p1.y()));
    if (m_editX[1])
        m_editX[1]->setText(QString::number(p2.x() - cx));
    if (m_editY[1])
        m_editY[1]->setText(QString::number(cy - p2.y()));
}

/* The animation button's dialog: four tabs. */
void vloPropDialog::createDongHua()
{
    if (m_iType != UT_BUTTON)
        return;
    m_tabWidget = new QTabWidget(this);
    m_tabWidget->setFixedSize(width() - 4, height() - 28);
    for (int i = 0; i < 4; i++) {
        m_vbox[i] = new QVBox(m_tabWidget, 0, 0, true);
        m_frame[i] = new QFrame(m_vbox[i], 0, 0, true);
        m_tabWidget->addTab(m_vbox[i], tr(tabItem_DongHua[i]));
    }
    createAnNiuShuXing(m_frame[0]);
    createYiDongDongHua(m_frame[1]);
    createZhuanDongDongHua(m_frame[2]);
    createTongShiDongHua(m_frame[3]);
    m_btnOk = new QPushButton(tr("\xc8\xb7\xb6\xa8" /* GBK "确定" */), this);
    m_btnOk->setGeometry(width() / 8, m_tabWidget->height() + 2, m_iFontW * 2, m_iFontH);
    m_btnCancel = new QPushButton(tr("\xc8\xa1\xcf\xfb" /* GBK "取消" */), this);
    m_btnCancel->setGeometry(width() - width() / 3, m_btnOk->y(), m_iFontW * 2, m_iFontH);
    connect(m_btnOk, SIGNAL(clicked ()), this, SLOT(btnClickOk()));
    connect(m_btnCancel, SIGNAL(clicked ()), this, SLOT(reject()));
    loadDHProperty();
}

vloPropDialog::vloPropDialog(VLOUtensil* utensil, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0), m_pUtensil(utensil)
{
    for (int i = 0; i < 4; i++) {
        m_editX[i] = 0;
        m_editY[i] = 0;
        m_chk[i] = 0;
    }
    m_colorLabel = 0;
    m_editZheSheLv = 0;
    m_editR = 0;
    m_editFrom = 0;
    m_editTo = 0;
    m_editHouDu = 0;
    m_editJiaoJu = 0;
    m_editBeiShu = 0;
    m_editLightNum = 0;
    m_editBeamGap = 0;
    m_bAngleChanged = false;
    m_bLenChanged = false;
    if (utensil == 0)
        return;

    m_iType = utensil->m_type;
    if (m_iType == UT_DOT_LAMP_HOUSE || m_iType == UT_BUTTON)
        setFixedSize(320, 214);
    else
        setFixedSize(256, 162);
    QPainter p(this);       /* unused */
    m_iFontH = YI_FONT_HEIGHT + 3;
    m_iFontW = YI_FONT_WIDTH;
    vloSetCaption();
    if (m_iType == UT_BUTTON) {
        createDongHua();
    } else {
        drawOpintA();
        drawOpintB();
        drawOpintC();
        drawRadii();
        drawColor();
        drawZheSheLv();
        drawJiaoDuA();
        drawJiaoDuB();
        drawJiaoJu();
        drawZheSheLvBeiShu();
        drawOther();
        m_btnOk = new QPushButton(tr("\xc8\xb7\xb6\xa8" /* GBK "确定" */), this);
        m_btnOk->setGeometry(width() / 6, (int)(height() - m_iFontH * 1.5 - 5),
                             m_iFontW * 3, (int)(m_iFontH * 1.5));
        m_btnCancel = new QPushButton(tr("\xc8\xa1\xcf\xfb" /* GBK "取消" */), this);
        m_btnCancel->setGeometry((int)(width() - width() / 2.5), m_btnOk->y(),
                                 m_iFontW * 3, (int)(m_iFontH * 1.5));
        connect(m_btnOk, SIGNAL(clicked ()), this, SLOT(btnClickOk()));
        connect(m_btnCancel, SIGNAL(clicked ()), this, SLOT(closeDialog()));
        loadData();
    }
}
