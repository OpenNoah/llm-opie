/* vlmlabsetclass.cpp: vlmLabSetClass: the 实验设置 dialog, see vlmlabsetclass.h. */

#include "vlmlabsetclass.h"
#include "nk2dialog.h"
#include "nk2messagebox.h"
#include "nk2skinbutton.h"
#include "vlcolorlabel.h"
#include "vlmcheckbox.h"
#include "vlmnumlineedit.h"
#include "vlmvectorshowset.h"
#include "vldeps.h"
#include <stdlib.h>
#include <qaccel.h>
#include <qbuttongroup.h>
#include <qcolor.h>
#include <qfont.h>
#include <qframe.h>
#include <qlabel.h>
#include <qmessagebox.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qtabwidget.h>
#include <qvbox.h>
#include "vlmkernel.h"
#include "vlmdraw.h"
#include "vlmguifun.h"
#include "mytoolbar.h"   /* YI_FONT_WIDTH, YI_FONT_HEIGHT */

/* @0x47adb0 */
void vlmLabSetClass::vectorShowSet()
{
    vlmVectorShowSet set(this, 0, 1, 1, 1);
    set.exec(false);
}

/* @0x47af28 */
vlmLabSetClass::~vlmLabSetClass()
{
}

/* @0x47b068 */
void vlmLabSetClass::saveData()
{
    bool ok = true;
    double f1 = m_edit336->text().toDouble(&ok);
    if (!ok) {
        NK2MessageBox::warning(this, "", tr("\xd6\xd8\xc1\xa6\xbc\xd3\xcb\xd9\xb6\xc8\xb1\xd8\xd0\xeb\xce\xaa\xd3\xd0\xd0\xa7\xca\xb5\xca\xfd!"));   /* 重力加速度必须为有效实数! */
        m_tabs236->setCurrentPage(1);
        m_edit336->setFocus();
        return;
    }
    double f2 = m_edit340->text().toDouble(&ok);
    if (!ok) {
        NK2MessageBox::warning(this, "", tr("\xcd\xf2\xd3\xd0\xd2\xfd\xc1\xa6\xb1\xd8\xd0\xeb\xce\xaa\xd3\xd0\xd0\xa7\xca\xb5\xca\xfd!"));   /* 万有引力必须为有效实数! */
        m_tabs236->setCurrentPage(1);
        m_edit340->setFocus();
        return;
    }
    double f3 = m_edit344->text().toDouble(&ok);
    if (!ok) {
        NK2MessageBox::warning(this, "", tr("\xbe\xb2\xb5\xe7\xc1\xa6\xba\xe3\xc1\xbf\xb1\xd8\xd0\xeb\xce\xaa\xd3\xd0\xd0\xa7\xca\xb5\xca\xfd!"));   /* 静电力恒量必须为有效实数! */
        m_tabs236->setCurrentPage(1);
        m_edit344->setFocus();
        return;
    }
    double f4 = m_edit348->text().toDouble(&ok);
    if (!ok) {
        NK2MessageBox::warning(this, "", tr("\xd5\xe6\xbf\xd5\xb9\xe2\xcb\xd9\xb1\xd8\xd0\xeb\xce\xaa\xd3\xd0\xd0\xa7\xca\xb5\xca\xfd!"));   /* 真空光速必须为有效实数! */
        m_tabs236->setCurrentPage(1);
        m_edit348->setFocus();
        return;
    }
    int r5 = m_edit352->text().toInt(&ok, 10);
    if (!ok) {
        NK2MessageBox::warning(this, "", tr("\xca\xfd\xbe\xdd\xca\xe4\xb3\xf6\xd3\xd0\xd0\xa7\xce\xbb\xca\xfd\xb1\xd8\xd0\xeb\xce\xaa\xd3\xd0\xd0\xa7\xd5\xfb\xca\xfd!"));   /* 数据输出有效位数必须为有效整数! */
        m_tabs236->setCurrentPage(1);
        m_edit352->setFocus();
        return;
    }
    if (r5 < 1 || r5 >= 11) {
        NK2MessageBox::warning(this, "", tr("\xca\xfd\xbe\xdd\xca\xe4\xb3\xf6\xd3\xd0\xd0\xa7\xce\xbb\xca\xfd\xb1\xd8\xd0\xeb\xce\xaa\xb2\xbb\xb4\xf3\xd3\xda""10\xb5\xc4\xd5\xfd\xd5\xfb\xca\xfd!"));   /* 数据输出有效位数必须为不大于10的正整数! */
        m_tabs236->setCurrentPage(1);
        m_edit352->setFocus();
        return;
    }
    double f6 = m_edit368->text().toDouble(&ok);
    if (!ok) {
        NK2MessageBox::warning(this, "", tr("\xd7\xee\xd0\xa1\xc9\xa8\xc3\xe8\xca\xb1\xbc\xe4\xb1\xd8\xd0\xeb\xce\xaa\xd3\xd0\xd0\xa7\xca\xb5\xca\xfd!"));   /* 最小扫描时间必须为有效实数! */
        m_tabs236->setCurrentPage(2);
        m_edit368->setFocus();
        return;
    }
    if (f6 <= 0.0) {
        NK2MessageBox::warning(this, "", tr("\xd7\xee\xd0\xa1\xc9\xa8\xc3\xe8\xca\xb1\xbc\xe4\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda""0!"));   /* 最小扫描时间必须大于0! */
        m_tabs236->setCurrentPage(2);
        m_edit368->setFocus();
        return;
    }
    int r7 = m_edit372->text().toInt(&ok, 10);
    if (!ok) {
        NK2MessageBox::warning(this, "", tr("\xc3\xbf\xc2\xf6\xc9\xa8\xc3\xe8\xb4\xce\xca\xfd\xb1\xd8\xd0\xeb\xce\xaa\xd3\xd0\xd0\xa7\xd5\xfb\xca\xfd!"));   /* 每脉扫描次数必须为有效整数! */
        m_tabs236->setCurrentPage(2);
        m_edit372->setFocus();
        return;
    }
    if (r7 <= 0) {
        NK2MessageBox::warning(this, "", tr("\xc3\xbf\xc2\xf6\xc9\xa8\xc3\xe8\xb4\xce\xca\xfd\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda""0!"));   /* 每脉扫描次数必须大于0! */
        m_tabs236->setCurrentPage(2);
        m_edit372->setFocus();
        return;
    }
    int r8 = m_edit376->text().toInt(&ok, 10);
    if (!ok) {
        NK2MessageBox::warning(this, "", tr("\xd4\xdd\xcd\xa3\xca\xb1\xbf\xcc\xb1\xd8\xd0\xeb\xce\xaa\xd3\xd0\xd0\xa7\xd5\xfb\xca\xfd!"));   /* 暂停时刻必须为有效整数! */
        m_tabs236->setCurrentPage(2);
        m_edit376->setFocus();
        return;
    }
    if (r8 < 0) {
        NK2MessageBox::warning(this, "", tr("\xd4\xdd\xcd\xa3\xca\xb1\xbf\xcc\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda\xbb\xf2\xb5\xc8\xd3\xda\xc1\xe3\xa3\xac\xb5\xc8\xd3\xda\xc1\xe3\xca\xb1\xb2\xbb\xbf\xbc\xc2\xc7\xd4\xdd\xcd\xa3!"));   /* 暂停时刻必须大于或等于零，等于零时不考虑暂停! */
        m_tabs236->setCurrentPage(2);
        m_edit376->setFocus();
        return;
    }
    PHY_GG = f1;
    G_N = f2;
    E_K = f3;
    PHY_C = f4;
    text_out_bit = r5;
    PHY_S = f6;
    pass_p = r7;
    STOP_T = r8;
    EARTH_G = m_check260->isChecked();
    draw_line = m_check264->isChecked();
    EACH_E = m_check268->isChecked();
    draw_sub_line = m_check272->isChecked();
    EACH_NEWTON = m_check276->isChecked();
    draw_xi_sub_line = m_check280->isChecked();
    BUMP = m_check284->isChecked();
    draw_width = m_check288->isChecked()+1;
    RELATIVITY = m_check292->isChecked();
    draw_line_color = qcolorToInt(m_color256->getColor());
    accept();
}

/* @0x47cbe4 */
void vlmLabSetClass::setupMainTab()
{
    QFont f;
    setCaption(tr("\xca\xb5\xd1\xe9\xc9\xe8\xd6\xc3"));   /* 实验设置 */
    setFixedSize(320, 214);
    move(0, 0);
    m_tabs236 = new QTabWidget(this);
    m_tabs236->setGeometry(0, 0, 320, 174);
    f = font();
    f.setPointSize(12);
    setFont(f);
    QPainter p(this);
    m_i248 = YI_FONT_HEIGHT;
    m_i252 = YI_FONT_WIDTH;
    m_button240 = new QPushButton(this);
    m_button240->setText(tr("\xc8\xb7\xb6\xa8"));   /* 确定 */
    m_button240->setGeometry(160, m_tabs236->y() + m_tabs236->height() + 6, 60, 24);
    m_button244 = new QPushButton(this);
    m_button244->setText(tr("\xc8\xa1\xcf\xfb"));   /* 取消 */
    m_button244->setGeometry(240, m_tabs236->y() + m_tabs236->height() + 6, 60, 24);
    connect(m_button240, SIGNAL(clicked ()), this, SLOT(saveData()));
    connect(m_button244, SIGNAL(clicked ()), this, SLOT(reject()));
    QAccel* accel1 = new QAccel(this);
    accel1->connectItem(accel1->insertItem(0x1005), this, SLOT(saveData()));
    accel1->connectItem(accel1->insertItem(0x1000), this, SLOT(reject()));
}

/* @0x47d2b0 */
void vlmLabSetClass::clickBut(int a1)
{
    QMessageBox box(this, 0);
    box.setTextFormat(RichText);
    box.setButtonText(1, tr("\xc8\xb7\xb6\xa8"));   /* 确定 */
    QFont f(box.font());
    f.setPointSize(12);
    box.setFont(f);
    switch (a1) {
    case 0:
        box.setCaption(tr("\xca\xb5\xd1\xe9\xd7\xee\xd0\xa1\xc9\xa8\xc3\xe8\xca\xb1\xbc\xe4"));   /* 实验最小扫描时间 */
        box.setText(tr("\xcb\xfc\xb5\xc4\xc9\xe8\xb6\xa8\xd6\xb1\xbd\xd3\xb9\xd8\xcf\xb5\xb5\xbd\xca\xb5\xd1\xe9\xb5\xc4\xbe\xab\xb6\xc8\xba\xcd\xb6\xaf\xbb\xad\xd1\xdd\xca\xbe\xb5\xc4\xcb\xd9\xb6\xc8\xa1\xa3\xb4\xd3\xc0\xed\xc2\xdb\xc9\xcf\xbd\xb2\xa3\xac\xca\xb5\xd1\xe9\xd7\xee\xd0\xa1\xc9\xa8\xc3\xe8\xca\xb1\xbc\xe4\xd4\xbd\xd0\xa1\xa3\xac\xca\xb5\xd1\xe9\xb5\xc4\xbe\xab\xb6\xc8\xbf\xc9\xc4\xdc\xd4\xbd\xb8\xdf\xa3\xbb\xb5\xab\xcd\xac\xca\xb1\xbb\xe1\xba\xc4\xb7\xd1\xb4\xf3\xc1\xbf\xb5\xc4\xbc\xc6\xcb\xe3\xca\xb1\xbc\xe4\xa3\xac\xd1\xdd\xca\xbe\xb5\xc4\xcb\xd9\xb6\xc8\xd2\xb2\xbb\xe1\xb1\xe4\xc2\xfd\xa1\xa3\xd4\xda\xd1\xd0\xbe\xbf\xba\xea\xb9\xdb\xca\xc0\xbd\xe7\xd6\xd0\xa3\xac\xca\xb5\xd1\xe9\xd7\xee\xd0\xa1\xc9\xa8\xc3\xe8\xca\xb1\xbc\xe4\xbf\xc9\xd2\xd4\xc9\xe8\xb6\xa8\xb5\xc4\xb4\xf3\xd2\xbb\xd0\xa9\xa3\xac\xb6\xf8\xd1\xd0\xbe\xbf\xce\xa2\xb9\xdb\xca\xc0\xbd\xe7\xca\xb1\xa3\xac\xd3\xa6\xc9\xe8\xb6\xa8\xb5\xc4\xb7\xc7\xb3\xa3\xd0\xa1\xa1\xa3"));   /* 它的设定直接关系到实验的精度和动画演示的速度。从理论上讲，实验最小扫描时间越小，实验的精度可能越高；但同时会耗费大量的计算时间，演示的速度也会变慢。在研究宏观世界中，实验最小扫描时间可以设定的大一些，而研究微观世界时，应设定的非常小。 */
        box.exec();
        break;
    case 1:
        box.setCaption(tr("\xc3\xbf\xc2\xf6\xc9\xa8\xc3\xe8\xb4\xce\xca\xfd"));   /* 每脉扫描次数 */
        box.setText(tr("\xc3\xbf\xc2\xf6\xc9\xa8\xc3\xe8\xb4\xce\xca\xfd\xca\xc7\xd6\xb8\xd4\xda\xd2\xbb\xb4\xce\xb7\xe2\xb1\xd5\xb5\xc4\xbc\xc6\xcb\xe3\xd6\xd0\xa3\xac\xc1\xac\xd0\xf8\xbc\xc6\xcb\xe3\xca\xb5\xd1\xe9\xd7\xee\xd0\xa1\xc9\xa8\xc3\xe8\xca\xb1\xbc\xe4\xb5\xc4\xb4\xce\xca\xfd\xa1\xa3\xc0\xfd\xc8\xe7\xa3\xba\xca\xb5\xd1\xe9\xd7\xee\xd0\xa1\xc9\xa8\xc3\xe8\xca\xb1\xbc\xe4 \xca\xc7""0.001\xc3\xeb\xa3\xac\xc3\xbf\xc2\xf6\xc9\xa8\xc3\xe8\xca\xb1\xbc\xe4\xca\xc7""100\xa3\xac\xd4\xf2\xd4\xda\xd1\xdd\xca\xbe\xd6\xd0\xd2\xd4""0.1\xc3\xeb\xca\xb5\xd1\xe9\xca\xb1\xbc\xe4\xce\xaa\xb5\xa5\xce\xbb\xbd\xf8\xd0\xd0\xcb\xa2\xd0\xc2\xa3\xbb\xd2\xbb\xb0\xe3\xc9\xe8\xb6\xa8\xce\xaa""100\xb1\xc8\xbd\xcf\xba\xcf\xca\xca\xa1\xa3"));   /* 每脉扫描次数是指在一次封闭的计算中，连续计算实验最小扫描时间的次数。例如：实验最小扫描时间 是0.001秒，每脉扫描时间是100，则在演示中以0.1秒实验时间为单位进行刷新；一般设定为100比较合适。 */
        box.exec();
        break;
    case 2:
        box.setCaption(tr("\xd4\xdd\xcd\xa3\xca\xb1\xbf\xcc"));   /* 暂停时刻 */
        box.setText(tr("\xc8\xe7\xb9\xfb\xb0\xd1\xcb\xfc\xc9\xe8\xd6\xc3\xb3\xc9\xd2\xbb\xb8\xf6\xb7\xc7\xc1\xe3\xb5\xc4\xd6\xb5\xa3\xac\xc8\xed\xbc\xfe\xbd\xab\xc3\xbf\xb8\xf4\xb5\xc8\xd3\xda\xb4\xcb\xd6\xb5\xb5\xc4\xca\xb1\xbc\xe4\xd4\xdd\xcd\xa3\xd2\xbb\xb4\xce\xa3\xac\xd2\xd4\xb1\xe3\xd3\xda\xb7\xd6\xce\xf6\xba\xcd\xd1\xd0\xbe\xbf\xca\xb5\xd1\xe9\xcf\xd6\xcf\xf3\xa1\xa3"));   /* 如果把它设置成一个非零的值，软件将每隔等于此值的时间暂停一次，以便于分析和研究实验现象。 */
        box.exec();
        break;
    case 3:
        vectorShowSet();
        break;
    }
}

/* @0x47d8b4 */
void vlmLabSetClass::setupTab3()
{
    QPixmap pm;
    QPixmap pm2;
    pm = vlmLoadPixmap("help");
    pm2 = vlmLoadPixmap("help_clk");
    m_box360 = new QVBox(m_tabs236, 0, 0, 1);
    m_frame364 = new QFrame(m_box360, 0, 0, 1);
    QLabel* label1 = new QLabel(tr("\xca\xb5\xd1\xe9\xd7\xee\xd0\xa1\xc9\xa8\xc3\xe8\xca\xb1\xbc\xe4"), m_frame364);   /* 实验最小扫描时间 */
    int y = 10;
    int dy = 10;
    label1->setGeometry(20, y, 8*m_i252, m_i248);
    QLabel* label2 = new QLabel(tr("T:"), m_frame364);
    label2->setGeometry(130, y, m_i252, m_i248);
    m_edit368 = new VLMNumLineEdit(PHY_S, m_frame364);
    m_edit368->setGeometry(label2->width() + 130, y, 100, m_i248);
    QLabel* label3 = new QLabel(tr("(\xc3\xeb)"), m_frame364);   /* (秒) */
    label3->setGeometry(m_edit368->x() + m_edit368->width(), y, m_i252, m_i248);
    NK2SkinButton* w4 = new NK2SkinButton(m_frame364, pm, pm2, QPixmap(), "");
    w4->setGeometry(label3->x() + label3->width() + 2, y, pm.width(), pm.height());
    m_group384.insert(w4);
    y += m_i248 + dy;
    QLabel* label5 = new QLabel(tr("\xc3\xbf\xc2\xf6\xc9\xa8\xc3\xe8\xb4\xce\xca\xfd"), m_frame364);   /* 每脉扫描次数 */
    label5->setGeometry(20, y, 6*m_i252, m_i248);
    m_edit372 = new VLMNumLineEdit(pass_p, m_frame364);
    m_edit372->setGeometry(label2->width() + 130, y, 100, m_i248);
    QLabel* label6 = new QLabel(tr("(\xb4\xce)"), m_frame364);   /* (次) */
    label6->setGeometry(m_edit372->x() + m_edit372->width(), y, m_i252, m_i248);
    NK2SkinButton* w7 = new NK2SkinButton(m_frame364, pm, pm2, QPixmap(), "");
    w7->setGeometry(label6->x() + label6->width() + 2, y, pm.width(), pm.height());
    m_group384.insert(w7);
    y += m_i248 + dy;
    QLabel* label8 = new QLabel(tr("\xd4\xdd\xcd\xa3\xca\xb1\xbf\xcc"), m_frame364);   /* 暂停时刻 */
    label8->setGeometry(20, y, 4*m_i252, m_i248);
    m_edit376 = new VLMNumLineEdit(STOP_T, m_frame364);
    m_edit376->setGeometry(label2->width() + 130, y, 100, m_i248);
    QLabel* label9 = new QLabel(tr("(\xc3\xeb)"), m_frame364);   /* (秒) */
    label9->setGeometry(m_edit376->x() + m_edit376->width(), y, m_i252, m_i248);
    NK2SkinButton* w10 = new NK2SkinButton(m_frame364, pm, pm2, QPixmap(), "");
    w10->setGeometry(label9->x() + label9->width() + 2, y, pm.width(), pm.height());
    m_group384.insert(w10);
    y += m_i248 + dy * 2;
    m_button380 = new QPushButton(tr("\xca\xb8\xc1\xbf\xcf\xd4\xca\xbe\xc9\xe8\xd6\xc3"), m_frame364);   /* 矢量显示设置 */
    m_button380->move(40, y);
    m_group384.insert(m_button380);
    connect(&m_group384, SIGNAL(clicked (int)), this, SLOT(clickBut(int)));
    m_tabs236->addTab(m_box360, tr("\xc9\xa8\xc3\xe8\xb2\xce\xca\xfd\xc9\xe8\xd6\xc3"));   /* 扫描参数设置 */
}

/* @0x47edbc */
void vlmLabSetClass::resetBut()
{
    m_edit336->setText("9.8");
    m_edit340->setText("6.672e-11");
    m_edit344->setText("9e+09");
    m_edit348->setText("3e+08");
    m_edit352->setText("3");
}

/* @0x47f13c */
void vlmLabSetClass::setupTab2()
{
    int w = m_i252 / 2;
    QFont f;
    char buf[50];
    m_box328 = new QVBox(m_tabs236, 0, 0, 1);
    m_frame332 = new QFrame(m_box328, 0, 0, 1);
    QLabel* label1 = new QLabel(tr("\xd6\xd8\xc1\xa6\xbc\xd3\xcb\xd9\xb6\xc8:"), m_frame332);   /* 重力加速度: */
    int y = 5;
    int dy = 4;
    label1->setGeometry(20, y, 12 * w, m_i248);
    m_edit336 = new VLMNumLineEdit(m_frame332);
    m_edit336->setGeometry(110, y, 100, m_i248);
    gcvt(PHY_GG, 4, buf);
    m_edit336->setText(buf);
    QLabel* label2 = new QLabel(tr("\xc3\xd7/\xc3\xeb"), m_frame332);   /* 米/秒 */
    label2->setGeometry(220, y, 3 * w, m_i248);
    QLabel* label3 = new QLabel(tr("2"), m_frame332);
    f = label3->font();
    f.setPointSize(6);
    QPainter p(label3);
    int smallH = YI_FONT_HEIGHT;   /* the superscripts */
    int smallW = YI_FONT_WIDTH / 2;
    label3->setGeometry(3 * w + 220, y - smallH / 2, smallW, smallH);
    y += m_i248 + dy;
    QLabel* label4 = new QLabel(tr("\xcd\xf2\xd3\xd0\xd2\xfd\xc1\xa6\xba\xe3\xc1\xbf:"), m_frame332);   /* 万有引力恒量: */
    label4->setGeometry(20, y, 13 * w, m_i248);
    m_edit340 = new VLMNumLineEdit(m_frame332);
    m_edit340->setGeometry(110, y, 100, m_i248);
    gcvt(G_N, 4, buf);
    m_edit340->setText(buf);
    QLabel* label5 = new QLabel(tr("\xc5\xa3*\xc3\xd7"), m_frame332);   /* 牛*米 */
    label5->setGeometry(220, y, 3 * w, m_i248);
    QLabel* label6 = new QLabel(tr("2"), m_frame332);
    f = label6->font();
    f.setPointSize(6);
    label6->setGeometry(3 * w + 220, y - smallH / 2, smallW, smallH);
    QLabel* label7 = new QLabel(tr("/\xc7\xa7\xbf\xcb"), m_frame332);   /* /千克 */
    label7->setGeometry(smallW + 3 * w + 220, y, 3 * w, m_i248);
    QLabel* label8 = new QLabel(tr("2"), m_frame332);
    f = label8->font();
    f.setPointSize(6);
    label8->setGeometry(smallW + 6 * w + 220, y - smallH / 2, smallW, smallH);
    y += m_i248 + dy;
    QLabel* label9 = new QLabel(tr("\xbe\xb2\xb5\xe7\xc1\xa6\xba\xe3\xc1\xbf:"), m_frame332);   /* 静电力恒量: */
    label9->setGeometry(20, y, 11 * w, m_i248);
    m_edit344 = new VLMNumLineEdit(m_frame332);
    m_edit344->setGeometry(110, y, 100, m_i248);
    gcvt(E_K, 4, buf);
    m_edit344->setText(buf);
    QLabel* label10 = new QLabel(tr("\xc5\xa3*\xc3\xd7"), m_frame332);   /* 牛*米 */
    label10->setGeometry(220, y, 3 * w, m_i248);
    QLabel* label11 = new QLabel(tr("2"), m_frame332);
    f = label11->font();
    f.setPointSize(6);
    label11->setGeometry(3 * w + 220, y - smallH / 2, smallW, smallH);
    QLabel* label12 = new QLabel(tr("/\xbf\xe2\xc2\xd8"), m_frame332);   /* /库仑 */
    label12->setGeometry(smallW + 3 * w + 220, y, 3 * w, m_i248);
    QLabel* label13 = new QLabel(tr("2"), m_frame332);
    f = label13->font();
    f.setPointSize(6);
    label13->setGeometry(smallW + 6 * w + 220, y - smallH / 2, smallW, smallH);
    y += m_i248 + dy;
    QLabel* label14 = new QLabel(tr("\xd5\xe6\xbf\xd5\xb9\xe2\xcb\xd9:"), m_frame332);   /* 真空光速: */
    label14->setGeometry(20, y, 9 * w, m_i248);
    m_edit348 = new VLMNumLineEdit(m_frame332);
    m_edit348->setGeometry(110, y, 100, m_i248);
    gcvt(PHY_C, 4, buf);
    m_edit348->setText(buf);
    QLabel* label15 = new QLabel(tr("\xc3\xd7/\xc3\xeb"), m_frame332);   /* 米/秒 */
    label15->setGeometry(220, y, 3 * w, m_i248);
    y += m_i248 + dy;
    QLabel* label16 = new QLabel(tr("\xca\xfd\xbe\xdd\xca\xe4\xb3\xf6\xd3\xd0\xd0\xa7\xce\xbb\xca\xfd:"), m_frame332);   /* 数据输出有效位数: */
    label16->setGeometry(20, y, 10 * w, m_i248);
    if (text_out_bit == 0)
        text_out_bit = 3;
    m_edit352 = new VLMNumLineEdit(text_out_bit, m_frame332);
    m_edit352->setGeometry(10 * w+20, y, 50, m_i248);
    y += m_i248 + dy * 2;
    m_button356 = new QPushButton(tr("\xbb\xb9\xd4\xad\xce\xaa\xc4\xac\xc8\xcf\xd6\xb5"), m_frame332);   /* 还原为默认值 */
    m_button356->move((320 - m_button356->width()) / 2, y);
    connect(m_button356, SIGNAL(released ()), this, SLOT(resetBut()));
    m_tabs236->addTab(m_box328, tr("\xce\xef\xc0\xed\xb3\xa3\xc1\xbf\xc9\xe8\xd6\xc3"));   /* 物理常量设置 */
}

/* @0x480f98 */
void vlmLabSetClass::setupTab1()
{
    QVBox* box1 = new QVBox(m_tabs236, 0, 0, 1);
    QFrame* frame2 = new QFrame(box1, 0, 0, 1);
    m_check260 = new vlmCheckBox(12, tr("\xbf\xbc\xc2\xc7\xd6\xd8\xc1\xa6\xd7\xf7\xd3\xc3"), frame2);   /* 考虑重力作用 */
    m_check260->setGeometry(5, 10, 120, 20);
    m_check260->setChecked(EARTH_G);
    m_check264 = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xd7\xf8\xb1\xea\xcf\xb5"), frame2);   /* 显示坐标系 */
    m_check264->setGeometry(170, 10, 100, 20);
    m_check264->setChecked(draw_line);
    m_color256 = new vlColorLabel(QColor(draw_line_color), frame2);
    m_color256->setGeometry(270, 10, 40, 20);
    m_check268 = new vlmCheckBox(12, tr("\xbf\xbc\xc2\xc7\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xbc\xe4\xb5\xe7\xba\xc9\xce\xfc\xd2\xfd"), frame2);   /* 考虑运动对象间电荷吸引 */
    m_check268->setGeometry(5, 33, 160, 20);
    m_check268->setChecked(EACH_E);
    m_check272 = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xd7\xf8\xb1\xea\xb8\xf1"), frame2);   /* 显示坐标格 */
    m_check272->setGeometry(170, 33, 100, 20);
    m_check272->setChecked(draw_sub_line);
    m_check276 = new vlmCheckBox(12, tr("\xbf\xbc\xc2\xc7\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xbc\xe4\xcd\xf2\xd3\xd0\xd2\xfd\xc1\xa6"), frame2);   /* 考虑运动对象间万有引力 */
    m_check276->setGeometry(5, 56, 160, 20);
    m_check276->setChecked(EACH_NEWTON);
    m_check280 = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xcf\xb8\xcd\xf8\xb8\xf1"), frame2);   /* 显示细网格 */
    m_check280->setGeometry(170, 56, 100, 20);
    m_check280->setChecked(draw_xi_sub_line);
    m_check284 = new vlmCheckBox(12, tr("\xbf\xbc\xc2\xc7\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xbc\xe4\xb5\xc4\xc5\xf6\xd7\xb2"), frame2);   /* 考虑运动对象间的碰撞 */
    m_check284->setGeometry(5, 79, 140, 20);
    m_check284->setChecked(BUMP);
    m_check288 = new vlmCheckBox(12, tr("\xbc\xd3\xb4\xd6\xcf\xdf\xcc\xf5"), frame2);   /* 加粗线条 */
    m_check288->setGeometry(170, 79, 100, 20);
    m_check288->setChecked(draw_width-1);
    m_check292 = new vlmCheckBox(12, tr("\xbf\xbc\xc2\xc7\xcf\xe0\xb6\xd4\xc2\xdb"), frame2);   /* 考虑相对论 */
    m_check292->setGeometry(5, 102, 100, 20);
    m_check292->setChecked(RELATIVITY);
    m_tabs236->addTab(box1, tr("\xb9\xa6\xc4\xdc\xc9\xe8\xd6\xc3"));   /* 功能设置 */
}

/* @0x481d08 */
vlmLabSetClass::vlmLabSetClass(QWidget* parent, const char* name, bool modal, WFlags fl, bool hasTaskBar)
    : NK2Dialog(parent, name, modal, fl, hasTaskBar)
{
    setupMainTab();
    setupTab1();
    setupTab2();
    setupTab3();
}
