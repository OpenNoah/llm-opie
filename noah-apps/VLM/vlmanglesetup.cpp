/* vlmanglesetup.cpp: VLMAngleSetup: the settings of an angle instrument between three objects
 * (vendor 0x4f7cc0..0x4fb720). */

#include "vlmanglesetup.h"
#include "nk2messagebox.h"
#include "vlcolorlabel.h"
#include <qcheckbox.h>
#include <qfontmetrics.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qtextcodec.h>
#include "vlmkernel.h"
#include "vlmdraw.h"

VLMAngleSetup::~VLMAngleSetup()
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
    if (m_label256) {
        delete m_label256;
        m_label256 = 0;
    }
    if (m_label260) {
        delete m_label260;
        m_label260 = 0;
    }
    if (m_check276) {
        delete m_check276;
        m_check276 = 0;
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
    if (m_button280) {
        delete m_button280;
        m_button280 = 0;
    }
    if (m_button284) {
        delete m_button284;
        m_button284 = 0;
    }
}

void VLMAngleSetup::saveData()
{
    if (myallbl.num == 298) {
        NK2MessageBox::warning(this, "", tr("\xb1\xe4\xc1\xbf\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb!"));   /* 变量已经用完了! */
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
        du_liang[PHY_NO].i0 = 3;
        du_liang[PHY_NO].i4 = 1;
    }
    du_liang[PHY_NO].s68 = m_edit268->text();
    du_liang[PHY_NO].i16 = m_color272->getColor().rgb() & 0xffffff;
    du_liang[PHY_NO].s64 = name;
    du_liang[PHY_NO].i4 = m_check276->isChecked();
    if (du_liang[PHY_NO].s64 != "") {
        if (n != -1)
            myallbl.b[n].text = m_edit268->text();
        else {
            myallbl.b[myallbl.num].name = du_liang[PHY_NO].s64;
            myallbl.b[myallbl.num].text = m_edit268->text();
            myallbl.b[myallbl.num].i4 = 2;
            myallbl.b[myallbl.num].i12 = 1;
            myallbl.b[myallbl.num].value = "0";
            myallbl.b[myallbl.num].i8 = 0;
            myallbl.num++;
        }
    }
    accept();
}

void VLMAngleSetup::initUI()
{
    setCaption(tr("\xb6\xc8\xc1\xbf\xbd\xc7\xb6\xc8\xc9\xe8\xd6\xc3"));   /* 度量角度设置 */
    setFixedSize(320, 214);
    move(0, 0);
    m_label236 = new QLabel(QString("    ") + tr("\xb6\xc8\xc1\xbf\xbd\xc7:"), this);   /* 度量角: */
    m_label240 = new QLabel(tr("\xb6\xa8\xd2\xe5\xb1\xe4\xc1\xbf\xc3\xfb:"), this);   /* 定义变量名: */
    m_label244 = new QLabel(QString("  ") + tr("\xb1\xea\xbc\xc7\xcb\xb5\xc3\xf7:"), this);   /* 标记说明: */
    m_label248 = new QLabel(QString("      ") + tr("\xd1\xd5\xc9\xab:"), this);   /* 颜色: */
    m_label252 = new QLabel(QString("  ") + tr("\xcf\xd4\xca\xbe\xc1\xac\xcf\xdf:"), this);   /* 显示连线: */
    m_label256 = new QLabel(du_liang[PHY_NO].s76, this);
    QString name = du_liang[PHY_NO].s80 + QTextCodec::codecForName("GBK")->toUnicode("\xa1\xa2") + du_liang[PHY_NO].s84;   /* 、 */
    m_label260 = new QLabel(name, this);
    m_edit264 = new QLineEdit("", this);
    QString s = "";
    m_check276 = new QCheckBox(this);
    if (du_liang[PHY_NO].i0 == 0) {
        m_color272 = new vlColorLabel(white, this);
        s = m_label256->text() + QTextCodec::codecForName("GBK")->toUnicode("\xa1\xa2") + m_label260->text() + tr("\xb5\xc4\xbd\xc7\xb6\xc8:");   /* 、 / 的角度: */
        m_check276->setChecked(true);
    } else {
        m_color272 = new vlColorLabel(QColor(du_liang[PHY_NO].i16), this);
        s = du_liang[PHY_NO].s68;
        m_check276->setChecked(du_liang[PHY_NO].i4);
        if (du_liang[PHY_NO].s64 != "") {
            m_edit264->setText(du_liang[PHY_NO].s64);
            m_edit264->setReadOnly(true);
        }
    }
    m_edit268 = new QLineEdit(s, this);
    m_button280 = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);   /* 确定 */
    m_button284 = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this);   /* 取消 */
    m_edit264->setDefInputMethods(31, 8);
    m_edit268->setDefInputMethods(31, 8);
    QFontMetrics fm(font());
    int dy = fm.height();
    dy = dy + dy / 2;
    int w = fm.width(m_label236->text());
    int y = 10;
    m_label236->move(50, y);
    m_label256->move(w + 52, y);
    y += dy;
    m_label260->setGeometry(w + 52, y, m_label260->width() * 2, m_label260->height());
    y += dy;
    m_label240->move(50, y);
    m_edit264->setGeometry(w + 52, y + 6, 130, 20);
    y += dy;
    m_label244->move(50, y);
    m_edit268->setGeometry(w + 52, y + 6, 130, 20);
    y += dy;
    m_label248->move(50, y);
    m_color272->setGeometry(w + 52, y + 8, 43, 18);
    y += dy;
    m_label252->move(50, y + 6);
    m_check276->move(w + 52, y + 6);
    y += dy;
    y += dy;
    m_button280->setGeometry(w + 50, y, 60, 24);
    m_button284->setGeometry(w + 112, y, 60, 24);
    connect(m_button280, SIGNAL(clicked ()), this, SLOT(saveData()));
    connect(m_button284, SIGNAL(clicked ()), this, SLOT(reject ()));
}

VLMAngleSetup::VLMAngleSetup(QWidget* parent)
    : NK2Dialog(parent, "VLMAngleSetup", false, true)
{
    initUI();
}
