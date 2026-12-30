/* vlmobjectpara.cpp: VLMObjectPara: the settings of an instrument that shows one quantity of a moving
 * object (vendor 0x4fb720..0x4ff220). */

#include "vlmobjectpara.h"
#include "nk2messagebox.h"
#include "vlcolorlabel.h"
#include <qcombobox.h>
#include <qfontmetrics.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include "vlmkernel.h"
#include "vlmdraw.h"

/* The quantities a moving object has, in the order of the kernel's codes
 * (du_liang[].i44 = 100 + index). */
const QString VLMObjectPara::PARA_LIST[16] = {
    "\xce\xbb\xd2\xc6x\xb7\xd6\xc1\xbf",   /* 位移x分量 */
    "\xce\xbb\xd2\xc6y\xb7\xd6\xc1\xbf",   /* 位移y分量 */
    "\xce\xbb\xd2\xc6\xbe\xf8\xb6\xd4\xd6\xb5r",   /* 位移绝对值r */
    "\xce\xbb\xd2\xc6\xbd\xc7""deg",   /* 位移角deg */
    "\xcb\xd9\xb6\xc8Vx\xb7\xd6\xc1\xbf",   /* 速度Vx分量 */
    "\xcb\xd9\xb6\xc8Vy\xb7\xd6\xc1\xbf",   /* 速度Vy分量 */
    "\xcb\xd9\xb6\xc8\xbe\xf8\xb6\xd4\xd6\xb5|V|",   /* 速度绝对值|V| */
    "\xcb\xd9\xb6\xc8\xbd\xc7v_deg",   /* 速度角v_deg */
    "\xbc\xd3\xcb\xd9\xb6\xc8""ax\xb7\xd6\xc1\xbf",   /* 加速度ax分量 */
    "\xbc\xd3\xcb\xd9\xb6\xc8""ay\xb7\xd6\xc1\xbf",   /* 加速度ay分量 */
    "\xbc\xd3\xcb\xd9\xb6\xc8\xbe\xf8\xb6\xd4\xd6\xb5|a|",   /* 加速度绝对值|a| */
    "\xbc\xd3\xcb\xd9\xb6\xc8\xbd\xc7""a_deg",   /* 加速度角a_deg */
    "\xcd\xe2\xc1\xa6""fx",   /* 外力fx */
    "\xcd\xe2\xc1\xa6""fy",   /* 外力fy */
    "\xcd\xe2\xc1\xa6|f|",   /* 外力|f| */
    "\xcd\xe2\xc1\xa6""f_deg"   /* 外力f_deg */
};

VLMObjectPara::~VLMObjectPara()
{
    if (m_label236) {
        delete m_label236;
        m_label236 = 0;
    }
    if (m_label240) {
        delete m_label240;
        m_label240 = 0;
    }
    if (m_label244) {
        delete m_label244;
        m_label244 = 0;
    }
    if (m_label248) {
        delete m_label248;
        m_label248 = 0;
    }
    if (m_label252) {
        delete m_label252;
        m_label252 = 0;
    }
    if (m_combo256) {
        delete m_combo256;
        m_combo256 = 0;
    }
    if (m_combo260) {
        delete m_combo260;
        m_combo260 = 0;
    }
    if (m_edit264) {
        delete m_edit264;
        m_edit264 = 0;
    }
    if (m_edit268) {
        delete m_edit268;
        m_edit268 = 0;
    }
    if (m_color272) {
        delete m_color272;
        m_color272 = 0;
    }
    if (m_button276) {
        delete m_button276;
        m_button276 = 0;
    }
    if (m_button280) {
        delete m_button280;
        m_button280 = 0;
    }
}

void VLMObjectPara::saveData()
{
    if (myallbl.num == 298) {
        NK2MessageBox::warning(this, "", tr("\xb1\xe4\xc1\xbf\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb!"));   /* 变量已经用完了! */
        return;
    }
    int para = m_combo260->currentItem();
    if (para < 0) {
        NK2MessageBox::warning(this, "", tr("\xc7\xeb\xd1\xa1\xd4\xf1\xb6\xc8\xc1\xbf\xb5\xc4\xb2\xce\xca\xfd!"));   /* 请选择度量的参数! */
        return;
    }
    QString name = m_edit264->text();
    int n = myallbl.nametoindex(name);
    if (!name.isEmpty() && n != -1 && (du_liang[PHY_NO].i0 == 0 || name != du_liang[PHY_NO].s64)) {
        NK2MessageBox::warning(this, "", tr("\xb4\xcb\xb1\xe4\xc1\xbf\xc3\xfb\xd2\xd1\xb4\xe6\xd4\xda\xa3\xac\xc7\xeb\xd6\xd8\xd0\xc2\xb6\xa8\xd2\xe5\xb1\xe4\xc1\xbf\xc3\xfb!"));   /* 此变量名已存在，请重新定义变量名! */
        m_edit264->setFocus();
        m_edit264->selectAll();
        return;
    }
    if (du_liang[PHY_NO].i0 == 0) {
        if (PHY_NO < 18) {
            du_liang[PHY_NO].i8 = 32;
            du_liang[PHY_NO].i12 = PHY_NO * 20 + 10;
        }
        du_liang[PHY_NO].i0 = 1;
        du_liang[PHY_NO].i4 = 1;
        du_liang[PHY_NO].i40 = 1;
    }
    du_liang[PHY_NO].i44 = para + 100;
    du_liang[PHY_NO].s76 = s_obj[temp_NO].s480;
    du_liang[PHY_NO].s68 = m_edit268->text();
    du_liang[PHY_NO].i16 = m_color272->getColor().rgb() & 0xffffff;
    du_liang[PHY_NO].s64 = name;
    if (du_liang[PHY_NO].s64 != "") {
        if (n != -1)
            myallbl.b[n].text = m_edit268->text();
        else {
            myallbl.b[myallbl.num].name = du_liang[PHY_NO].s64;
            myallbl.b[myallbl.num].text = m_edit268->text();
            myallbl.b[myallbl.num].i4 = 1;
            myallbl.b[myallbl.num].i12 = 0;
            myallbl.b[myallbl.num].value = "0";
            myallbl.b[myallbl.num].i8 = 0;
            myallbl.num++;
        }
    }
    accept();
}

void VLMObjectPara::procNameChanged()
{
    temp_NO = m_combo256->currentItem();
    m_edit268->clear();
    int para = m_combo260->currentItem();
    m_edit264->setReadOnly(false);
    m_edit264->clear();
    for (int i = 0; i < 100; i++) {
        if (du_liang[i].i0 == 0)
            break;
        if ((du_liang[i].i0 == 1 || du_liang[i].i0 == -1) && du_liang[i].i40 == 1 && du_liang[i].s76 == s_obj[temp_NO].s480) {
            int t = du_liang[i].i44;
            if (para >= 0 && para < 16) {
                if (t - para == 100) {
                    m_edit268->setText(du_liang[i].s68);
                    if (du_liang[i].s64 != "") {
                        m_edit264->setText(du_liang[i].s64);
                        m_edit264->setReadOnly(true);
                    }
                    break;
                }
            }
        }
    }
    if (m_edit268->text() == "")
        m_edit268->setText(m_combo256->currentText() + tr("\xb5\xc4") + m_combo260->currentText() + ":");   /* 的 */
}

void VLMObjectPara::initUI()
{
    setCaption(tr("\xb6\xc8\xc1\xbf\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xb5\xc4\xd6\xb5"));   /* 度量运动对象的值 */
    setFixedSize(320, 214);
    move(0, 0);
    m_label236 = new QLabel(tr("\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xc3\xfb:"), this);   /* 运动对象名: */
    m_label240 = new QLabel(tr("\xb6\xc8\xc1\xbf\xb5\xc4\xb2\xce\xca\xfd:"), this);   /* 度量的参数: */
    m_label244 = new QLabel(tr("\xb6\xa8\xd2\xe5\xb1\xe4\xc1\xbf\xc3\xfb:"), this);   /* 定义变量名: */
    m_label248 = new QLabel(QString("  ") + tr("\xb1\xea\xbc\xc7\xcb\xb5\xc3\xf7:"), this);   /* 标记说明: */
    m_label252 = new QLabel(QString("      ") + tr("\xd1\xd5\xc9\xab:"), this);   /* 颜色: */
    m_combo256 = new QComboBox(this);
    m_combo260 = new QComboBox(this);
    m_edit264 = new QLineEdit(this);
    m_edit268 = new QLineEdit(this);
    m_edit264->setDefInputMethods(31, 8);
    m_edit268->setDefInputMethods(31, 8);
    if (du_liang[PHY_NO].i0 == 0)
        m_color272 = new vlColorLabel(white, this);
    else
        m_color272 = new vlColorLabel(QColor(du_liang[PHY_NO].i16), this);
    m_button276 = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);   /* 确定 */
    m_button280 = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this);   /* 取消 */
    QFontMetrics fm(font());
    int dy = 2 * fm.height();
    int w = fm.width(m_label236->text());
    int y = 13;
    m_label236->move(50, y);
    m_combo256->setGeometry(w + 52, y + 6, 150, 22);
    y += dy;
    m_label240->move(50, y);
    m_combo260->setGeometry(w + 52, y + 6, 150, 22);
    y += dy;
    m_label244->move(50, y);
    m_edit264->setGeometry(w + 52, y + 6, 150, 22);
    y += dy;
    m_label248->move(50, y);
    m_edit268->setGeometry(w + 52, y + 6, 150, 22);
    y += dy;
    m_label252->move(50, y);
    m_color272->setGeometry(w + 52, y + 6, 75, 22);
    y += dy;
    m_button276->setGeometry(w + 50, y, 60, 24);
    m_button280->setGeometry(w + 112, y, 60, 24);
    m_combo256->clear();
    for (int i = 0; i < 50; i++) {
        if (s_obj[i].d264 == 0)
            break;
        m_combo256->insertItem(s_obj[i].s480);
    }
    m_combo256->setCurrentItem(temp_NO);
    m_combo260->clear();
    for (int i = 0; i < 16; i++)
        m_combo260->insertItem(tr(PARA_LIST[i].latin1()));
    connect(m_combo256, SIGNAL(activated(int)), this, SLOT(procNameChanged()));
    connect(m_combo260, SIGNAL(activated(int)), this, SLOT(procNameChanged()));
    connect(m_button276, SIGNAL(clicked ()), this, SLOT(saveData()));
    connect(m_button280, SIGNAL(clicked ()), this, SLOT(reject ()));
    if (du_liang[PHY_NO].i0 != 0) {
        m_combo260->setCurrentItem(du_liang[PHY_NO].i44 - 100);
        m_edit268->setText(du_liang[PHY_NO].s68);
        m_edit264->setText(du_liang[PHY_NO].s64);
        if (du_liang[PHY_NO].s64 != "")
            m_edit264->setReadOnly(true);
    } else
        procNameChanged();
}

VLMObjectPara::VLMObjectPara(QWidget* parent)
    : NK2Dialog(parent, "VLMObjectPara", false, true)
{
    initUI();
}
