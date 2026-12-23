/* vlmdengshimian.cpp: vlmDengShiMian: the 等势面绘制设置 dialog, see vlmdengshimian.h. */

#include "vlmdengshimian.h"
#include "vlcolorlabel.h"
#include "vlmcheckbox.h"
#include <qcolor.h>
#include <qcombobox.h>
#include <qfont.h>
#include <qlabel.h>
#include <qpainter.h>
#include <qpushbutton.h>
#include <qslider.h>
#include "vlmkernel.h"
#include "vlmdraw.h"
#include "vlmguifun.h"
#include "mytoolbar.h"   /* YI_FONT_WIDTH, YI_FONT_HEIGHT */

/* @0x48d880 */
void vlmDengShiMian::clearData()
{
    deng_shi_mian[0] = 0;
    accept();
}

/* @0x48d8a4 */
void vlmDengShiMian::setPosenA(int a1)
{
    m_i244 = a1;
}

/* @0x48d8ac */
void vlmDengShiMian::setPosenB(int a1)
{
    m_i248 = a1;
}

/* @0x48d8b4 */
void vlmDengShiMian::saveData()
{
    deng_shi_mian[0] = 1;
    deng_shi_mian[1] = qcolorToInt(m_color212->getColor());
    deng_shi_mian[2] = m_i244;
    deng_shi_mian[3] = m_i248;
    deng_shi_mian[4] = m_combo224->currentItem();
    deng_shi_mian[5] = m_check228->isChecked();
    accept();
}

/* @0x48d9e4 */
vlmDengShiMian::~vlmDengShiMian()
{
}

/* @0x48dd38 */
vlmDengShiMian::vlmDengShiMian(QWidget* parent, const char* name, bool modal, WFlags fl, bool hasTaskBar)
    : NMQDialog(parent, name, modal, fl, hasTaskBar)
{
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    QPainter p(this);
    int fontW = YI_FONT_WIDTH / 2;
    int fontH = YI_FONT_HEIGHT;
    setFixedSize(320, 214);
    move(0, 0);
    setCaption(tr("\xb5\xc8\xca\xc6\xc3\xe6\xbb\xe6\xd6\xc6\xc9\xe8\xd6\xc3"));   /* 等势面绘制设置 */
    int y = 15;
    int dy = 10;
    QLabel* label1 = new QLabel(tr("\xb5\xc8\xca\xc6\xc3\xe6\xd1\xd5\xc9\xab:"), this);   /* 等势面颜色: */
    label1->setGeometry(30, y, 8 * fontW, fontH);
    if (deng_shi_mian[0] == 0)
        deng_shi_mian[1] = qcolorToInt(QColor(white));
    m_color212 = new vlColorLabel(QColor(deng_shi_mian[1]), this);
    m_color212->setGeometry(label1->x() + label1->width(), y, 60, fontH);
    y += label1->height() + dy;
    QLabel* label2 = new QLabel(tr("\xb5\xc8\xca\xc6\xc3\xe6\xbf\xed\xb6\xc8: "), this);   /* 等势面宽度:  */
    label2->setGeometry(30, y, 10 * fontW, fontH);
    int x = label2->x() + label2->width();
    if (deng_shi_mian[0] == 0)
        m_i244 = 16;
    else
        m_i244 = deng_shi_mian[2];
    m_slider216 = new QSlider(0, 20, 1, m_i244, QSlider::Horizontal, this);
    m_slider216->setGeometry(x, y, 310 - x, fontH + fontH / 2 + 2);
    m_slider216->setTickmarks(QSlider::Below);
    y += label2->height() + dy;
    QLabel* label3 = new QLabel(tr("\xb1\xa1"), this);   /* 薄 */
    label3->setGeometry(m_slider216->x(), y, 2 * fontW, fontH);
    label3->setMinimumHeight(fontH);
    QLabel* label4 = new QLabel(tr("\xba\xf1"), this);   /* 厚 */
    label4->setGeometry(m_slider216->x() + m_slider216->width() - 2 * fontW, y, 2 * fontW, fontH);
    label4->setMinimumHeight(fontH);
    connect(m_slider216, SIGNAL(valueChanged(int)), this, SLOT(setPosenA(int)));
    y += label4->height() + dy;
    QLabel* label5 = new QLabel(tr("\xcd\xb8\xc3\xf7\xb3\xcc\xb6\xc8: "), this);   /* 透明程度:  */
    label5->setGeometry(30, y, 10 * fontW, fontH);
    x = label5->x() + label5->width();
    if (deng_shi_mian[0] == 0)
        m_i248 = 16;
    else
        m_i248 = deng_shi_mian[3];
    m_slider220 = new QSlider(0, 20, 1, m_i248, QSlider::Horizontal, this);
    m_slider220->setGeometry(x, y, 310 - x, fontH + fontH / 2 + 2);
    m_slider220->setTickmarks(QSlider::Below);
    y += label5->height() + dy;
    QLabel* label6 = new QLabel(tr("\xcd\xb8\xc3\xf7"), this);   /* 透明 */
    label6->setGeometry(m_slider220->x(), y, 3 * fontW, fontH);
    label6->setMinimumHeight(fontH);
    QLabel* label7 = new QLabel(tr("\xb2\xbb\xcd\xb8\xc3\xf7"), this);   /* 不透明 */
    label7->setGeometry(m_slider220->x() + m_slider220->width() - 4 * fontW, y, 4 * fontW, fontH);
    label7->setMinimumHeight(fontH);
    connect(m_slider220, SIGNAL(valueChanged(int)), this, SLOT(setPosenB(int)));
    y += label7->height() + dy;
    QLabel* label8 = new QLabel(tr("\xb8\xfc\xd0\xc2\xb7\xbd\xca\xbd:"), this);   /* 更新方式: */
    label8->setGeometry(30, y, 8 * fontW, fontH);
    label8->setMinimumHeight(fontH);
    m_combo224 = new QComboBox(this);
    m_combo224->setGeometry(label8->x() + label8->width(), y, 100, fontH + 4);
    m_combo224->insertItem(tr("\xd6\xbb\xbb\xe6\xd6\xc6\xd2\xbb\xb4\xce"));   /* 只绘制一次 */
    m_combo224->insertItem(tr("\xb1\xe4\xbb\xaf\xca\xb1\xb8\xfc\xd0\xc2"));   /* 变化时更新 */
    if (deng_shi_mian[0] == 0)
        m_combo224->setCurrentItem(0);
    else
        m_combo224->setCurrentItem(deng_shi_mian[4]);
    m_check228 = new vlmCheckBox(12, tr("\xd4\xcb\xd0\xd0\xca\xb1\xbf\xc9\xbc\xfb"), this);   /* 运行时可见 */
    m_check228->setGeometry(m_combo224->x() + m_combo224->width() + 10, y, 8 * fontW, fontH);
    if (deng_shi_mian[0] == 0)
        m_check228->setChecked(false);
    else
        m_check228->setChecked(deng_shi_mian[5]);
    y += label8->height() + dy;
    m_button240 = new QPushButton(tr("\xc7\xe5\xb3\xfd"), this);   /* 清除 */
    m_button240->setGeometry(30, y, 5 * fontW, m_button240->height());
    m_button232 = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);   /* 确定 */
    m_button232->setGeometry(160, y, 5 * fontW, m_button232->height());
    m_button236 = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this);   /* 取消 */
    m_button236->setGeometry(240, y, 5 * fontW, m_button236->height());
    connect(m_button240, SIGNAL(clicked ()), this, SLOT(clearData()));
    connect(m_button232, SIGNAL(clicked ()), this, SLOT(saveData()));
    connect(m_button236, SIGNAL(clicked ()), this, SLOT(close()));
}
