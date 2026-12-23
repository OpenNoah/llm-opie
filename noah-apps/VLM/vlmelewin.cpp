/* vlmelewin.cpp: vlmEleWin: the 电场线绘制设置 dialog, see vlmelewin.h. */

#include "vlmelewin.h"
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

/* @0x48a5b0 */
void vlmEleWin::clearData()
{
    dian_li_xian[0] = 0;
    accept();
}

/* @0x48a5d4 */
void vlmEleWin::setPosen(int a1)
{
    m_i244 = a1;
}

/* @0x48a5dc */
void vlmEleWin::saveData()
{
    dian_li_xian[0] = 1;
    dian_li_xian[1] = qcolorToInt(m_color212->getColor());
    dian_li_xian[2] = m_i244;
    dian_li_xian[3] = m_combo220->currentItem();
    dian_li_xian[4] = m_combo224->currentItem();
    dian_li_xian[5] = m_check228->isChecked();
    accept();
}

/* @0x48a71c */
vlmEleWin::~vlmEleWin()
{
}

/* @0x48aa70 */
vlmEleWin::vlmEleWin(QWidget* parent, const char* name, bool modal, WFlags fl, bool hasTaskBar)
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
    setCaption(tr("\xb5\xe7\xb3\xa1\xcf\xdf\xbb\xe6\xd6\xc6\xc9\xe8\xd6\xc3"));   /* 电场线绘制设置 */
    int y = 15;
    int dy = 10;
    QLabel* label1 = new QLabel(tr("\xb5\xe7\xb3\xa1\xcf\xdf\xd1\xd5\xc9\xab:"), this);   /* 电场线颜色: */
    label1->setGeometry(30, y, 8 * fontW, fontH);
    if (dian_li_xian[0] == 0)
        dian_li_xian[1] = 0x80ffff;
    m_color212 = new vlColorLabel(QColor(dian_li_xian[1]), this);
    m_color212->setGeometry(label1->x() + label1->width(), y, 60, fontH);
    y += label1->height() + dy;
    QLabel* label2 = new QLabel(tr("\xca\xe8\xc3\xdc\xb3\xcc\xb6\xc8: "), this);   /* 疏密程度:  */
    label2->setGeometry(30, y, 8 * fontW, fontH);
    int x = label2->x() + label2->width();
    if (dian_li_xian[0] == 0)
        m_i244 = 10;
    else
        m_i244 = dian_li_xian[2];
    m_slider216 = new QSlider(0, 20, 1, m_i244, QSlider::Horizontal, this);
    m_slider216->setGeometry(x, y, 310 - x, fontH + fontH / 2 + 2);
    m_slider216->setTickmarks(QSlider::Below);
    y += label2->height() + dy;
    QLabel* label3 = new QLabel(tr("\xca\xe8"), this);   /* 疏 */
    label3->setGeometry(m_slider216->x(), y, 2 * fontW, fontH);
    label3->setMinimumHeight(fontH);
    QLabel* label4 = new QLabel(tr("\xc3\xdc"), this);   /* 密 */
    label4->setGeometry(m_slider216->x() + m_slider216->width() - 20, y, 2 * fontW, fontH);
    label4->setMinimumHeight(fontH);
    connect(m_slider216, SIGNAL(valueChanged(int)), this, SLOT(setPosen(int)));
    y += label4->height() + dy;
    QLabel* label5 = new QLabel(tr("\xb5\xe7\xb3\xa1\xcf\xdf\xbf\xed\xb6\xc8:"), this);   /* 电场线宽度: */
    label5->setGeometry(30, y, 8 * fontW, fontH);
    label5->setMinimumHeight(fontH);
    m_combo220 = new QComboBox(this);
    m_combo220->setGeometry(label5->x() + label5->width(), y, 120, fontH + 4);
    m_combo220->insertItem(tr("\xcf\xb8\xcf\xdf"));   /* 细线 */
    m_combo220->insertItem(tr("\xb4\xd6\xcf\xdf""2"));   /* 粗线2 */
    m_combo220->insertItem(tr("\xb4\xd6\xcf\xdf""3"));   /* 粗线3 */
    if (dian_li_xian[0] == 0)
        m_combo220->setCurrentItem(1);
    else
        m_combo220->setCurrentItem(dian_li_xian[3]);
    y += label5->height() + dy;
    QLabel* label6 = new QLabel(tr("\xb8\xfc\xd0\xc2\xb7\xbd\xca\xbd:"), this);   /* 更新方式: */
    label6->setGeometry(30, y, 8 * fontW, fontH);
    label6->setMinimumHeight(fontH);
    m_combo224 = new QComboBox(this);
    m_combo224->setGeometry(label6->x() + label6->width(), y, 120, fontH + 4);
    m_combo224->insertItem(tr("\xd6\xbb\xbb\xe6\xd6\xc6\xd2\xbb\xb4\xce"));   /* 只绘制一次 */
    m_combo224->insertItem(tr("\xb1\xe4\xbb\xaf\xca\xb1\xb8\xfc\xd0\xc2"));   /* 变化时更新 */
    if (dian_li_xian[0] == 0)
        m_combo224->setCurrentItem(0);
    else
        m_combo224->setCurrentItem(dian_li_xian[4]);
    y += label6->height() + dy;
    m_check228 = new vlmCheckBox(12, tr("\xd4\xcb\xd0\xd0\xca\xb1\xbf\xc9\xbc\xfb"), this);   /* 运行时可见 */
    m_check228->setGeometry(30, y, 8 * fontW, fontH);
    if (dian_li_xian[0] == 0)
        m_check228->setChecked(false);
    else
        m_check228->setChecked(dian_li_xian[5]);
    y += label6->height() + dy;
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
