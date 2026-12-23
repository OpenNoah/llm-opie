/* vlmvectorshowset.cpp: vlmVectorShowSet: the 矢量显示设置 dialog, see vlmvectorshowset.h. */

#include "vlmvectorshowset.h"
#include "nk2messagebox.h"
#include "vlcolorlabel.h"
#include "vlmnumlineedit.h"
#include <qaccel.h>
#include <qcolor.h>
#include <qfont.h>
#include <qlabel.h>
#include <qpainter.h>
#include <qpushbutton.h>
#include "vlmkernel.h"
#include "vlmdraw.h"
#include "vlmguifun.h"
#include "mytoolbar.h"   /* YI_FONT_WIDTH, YI_FONT_HEIGHT */

/* @0x482390 */
vlmVectorShowSet::~vlmVectorShowSet()
{
}

/* @0x4823f0 */
void vlmVectorShowSet::clickOk()
{
    bool ok = true;
    vector_v_bili = m_edit344->text().toDouble(&ok);
    if (!ok) {
        NK2MessageBox::warning(this, "", tr("\xb2\xbb\xca\xc7\xd2\xbb\xb8\xf6\xd3\xd0\xd0\xa7\xca\xb5\xca\xfd!"));   /* 不是一个有效实数! */
        m_edit344->setFocus();
        return;
    }
    vector_a_bili = m_edit340->text().toDouble(&ok);
    if (!ok) {
        NK2MessageBox::warning(this, "", tr("\xb2\xbb\xca\xc7\xd2\xbb\xb8\xf6\xd3\xd0\xd0\xa7\xca\xb5\xca\xfd!"));   /* 不是一个有效实数! */
        m_edit340->setFocus();
        return;
    }
    vector_f_bili = m_edit348->text().toDouble(&ok);
    if (!ok) {
        NK2MessageBox::warning(this, "", tr("\xb2\xbb\xca\xc7\xd2\xbb\xb8\xf6\xd3\xd0\xd0\xa7\xca\xb5\xca\xfd!"));   /* 不是一个有效实数! */
        m_edit348->setFocus();
        return;
    }
    if (vector_v_bili <= 0.0 || vector_a_bili <= 0.0 || vector_f_bili <= 0.0) {
        NK2MessageBox::warning(this, "", tr("\xcb\xf9\xd3\xd0\xcf\xd4\xca\xbe\xb1\xc8\xc0\xfd\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda""0!"));   /* 所有显示比例必须大于0! */
        return;
    }
    vector_v_color = qcolorToInt(m_color212->getColor());
    vector_a_color = qcolorToInt(m_color216->getColor());
    vectot_tanli_color = qcolorToInt(m_color220->getColor());
    vectot_kulun_color = qcolorToInt(m_color224->getColor());
    vectot_layali_color = qcolorToInt(m_color228->getColor());
    vectot_luolunzi_color = qcolorToInt(m_color232->getColor());
    vectot_zhichili_color = qcolorToInt(m_color236->getColor());
    vectot_g_color = qcolorToInt(m_color240->getColor());
    vectot_mocali_color = qcolorToInt(m_color244->getColor());
    vectot_f0_color = qcolorToInt(m_color248->getColor());
    vectot_fh_color = qcolorToInt(m_color252->getColor());
    accept();
}

/* @0x483020 */
vlmVectorShowSet::vlmVectorShowSet(QWidget* parent, const char* name, bool modal, WFlags fl, bool hasTaskBar)
    : NMQDialog(parent, name, modal, fl, hasTaskBar)
{
    QFont f;
    QFont f2;
    setCaption(tr("\xca\xb8\xc1\xbf\xcf\xd4\xca\xbe\xc9\xe8\xd6\xc3"));   /* 矢量显示设置 */
    setFixedSize(320, 214);
    move(0, 0);
    f = font();
    f.setPointSize(12);
    setFont(f);
    QPainter p(this);
    int fontH = YI_FONT_HEIGHT;
    int fontW = YI_FONT_WIDTH;
    int y = 10;
    int dy = 5;
    QLabel* label1 = new QLabel(tr("\xcb\xd9\xb6\xc8:"), this);   /* 速度: */
    label1->setGeometry(10, y, 2 * fontW, fontH);
    QLabel* label2 = new QLabel("", this);
    f2 = label2->font();
    f2.setPointSize(6);
    label2->setFont(f2);
    QPainter p2(label2);
    label2->setGeometry(2 * fontW + 10, y, fontW / 2, fontH);
    m_edit344 = new VLMNumLineEdit(vector_v_bili, this);
    m_edit344->setGeometry(2 * fontW + fontW / 2 + 10, y, 2 * fontW, fontH + 4);
    QLabel* label3 = new QLabel(tr("(\xd6\xb5)"), this);   /* (值) */
    label3->setGeometry(4 * fontW + 25, y, 2 * fontW, fontH);
    m_color212 = new vlColorLabel(QColor(vector_v_color), this);
    m_color212->setGeometry(140, y, 30, fontH);
    y += fontH + dy;
    QLabel* label4 = new QLabel(tr("\xbc\xd3\xcb\xd9\xb6\xc8:"), this);   /* 加速度: */
    label4->setGeometry(10, y, 2 * fontW, fontH);
    QLabel* label5 = new QLabel("", this);
    label5->setGeometry(2 * fontW + 10, y, fontW / 2, fontH);
    m_edit340 = new VLMNumLineEdit(vector_a_bili, this);
    m_edit340->setGeometry(2 * fontW + fontW / 2 + 10, y, 2 * fontW, fontH + 4);
    QLabel* label6 = new QLabel(tr("(\xd6\xb5)"), this);   /* (值) */
    label6->setGeometry(4 * fontW + 25, y, 2 * fontW, fontH);
    m_color216 = new vlColorLabel(QColor(vector_a_color), this);
    m_color216->setGeometry(140, y, 30, fontH);
    QLabel* label7 = new QLabel(tr("\xc1\xa6:"), this);   /* 力: */
    label7->setGeometry(180, y, 2 * fontW, fontH);
    m_edit348 = new VLMNumLineEdit(vector_f_bili, this);
    m_edit348->setGeometry(2 * fontW + 180, y, 3 * fontW, fontH + 4);
    QLabel* label8 = new QLabel(tr("(\xd6\xb5)"), this);   /* (值) */
    label8->setGeometry(5 * fontW + 185, y, 2 * fontW, fontH);
    y += fontH + 15;
    QLabel* label9 = new QLabel(tr("\xb1\xbb\xb6\xaf\xc1\xa6\xca\xb8\xc1\xbf"), this);   /* 被动力矢量 */
    label9->setGeometry(10, y, 4 * fontW, fontH);
    QLabel* label10 = new QLabel(tr("\xc6\xe4\xcb\xfc\xc1\xa6\xca\xb8\xc1\xbf"), this);   /* 其它力矢量 */
    label10->setGeometry(180, y, 6 * fontW, fontH);
    y += fontH + dy;
    QLabel* label11 = new QLabel(tr("  1.\xb5\xaf\xbb\xc9\xb5\xaf\xc1\xa6:"), this);   /*   1.弹簧弹力: */
    label11->setGeometry(10, y, 6 * fontW, fontH);
    m_color220 = new vlColorLabel(QColor(vectot_tanli_color), this);
    m_color220->setGeometry(125, y, 30, fontH);
    QLabel* label12 = new QLabel(tr("  1.\xb5\xe7\xb3\xa1\xc1\xa6:"), this);   /*   1.电场力: */
    label12->setGeometry(180, y, 4 * fontW, fontH);
    m_color224 = new vlColorLabel(QColor(vectot_kulun_color), this);
    m_color224->setGeometry(260, y, 30, fontH);
    y += fontH + dy;
    QLabel* label13 = new QLabel(tr("  2.\xc9\xfe\xd7\xd3\xba\xcd\xb8\xd5\xb8\xcb\xb5\xc4\xc1\xa6:"), this);   /*   2.绳子和刚杆的力: */
    label13->setGeometry(10, y, 8 * fontW, fontH);
    m_color228 = new vlColorLabel(QColor(vectot_layali_color), this);
    m_color228->setGeometry(125, y, 30, fontH);
    QLabel* label14 = new QLabel(tr("  2.\xc2\xe5\xc2\xd8\xd7\xc8\xc1\xa6:"), this);   /*   2.洛仑兹力: */
    label14->setGeometry(180, y, 5 * fontW, fontH);
    m_color232 = new vlColorLabel(QColor(vectot_luolunzi_color), this);
    m_color232->setGeometry(260, y, 30, fontH);
    y += fontH + dy;
    QLabel* label15 = new QLabel(tr("  3.\xd6\xa7\xb3\xd6\xc1\xa6:"), this);   /*   3.支持力: */
    label15->setGeometry(10, y, 4 * fontW, fontH);
    m_color236 = new vlColorLabel(QColor(vectot_zhichili_color), this);
    m_color236->setGeometry(125, y, 30, fontH);
    QLabel* label16 = new QLabel(tr("  3.\xd6\xd8\xc1\xa6:"), this);   /*   3.重力: */
    label16->setGeometry(180, y, 3 * fontW, fontH);
    m_color240 = new vlColorLabel(QColor(vectot_g_color), this);
    m_color240->setGeometry(260, y, 30, fontH);
    y += fontH + dy;
    QLabel* label17 = new QLabel(tr("  4.\xc4\xa6\xb2\xc1\xc1\xa6:"), this);   /*   4.摩擦力: */
    label17->setGeometry(10, y, 4 * fontW, fontH);
    m_color244 = new vlColorLabel(QColor(vectot_mocali_color), this);
    m_color244->setGeometry(125, y, 30, fontH);
    QLabel* label18 = new QLabel(tr("  4.\xc8\xcb\xce\xaa\xcd\xe2\xc1\xa6:"), this);   /*   4.人为外力: */
    label18->setGeometry(180, y, 5 * fontW, fontH);
    m_color248 = new vlColorLabel(QColor(vectot_f0_color), this);
    m_color248->setGeometry(260, y, 30, fontH);
    y += fontH + dy;
    QLabel* label19 = new QLabel(tr("  5.\xba\xcf\xc1\xa6:"), this);   /*   5.合力: */
    label19->setGeometry(180, y, 3 * fontW, fontH);
    m_color252 = new vlColorLabel(QColor(vectot_fh_color), this);
    m_color252->setGeometry(260, y, 30, fontH);
    y += fontH + dy;
    m_button352 = new QPushButton(this);
    m_button352->setText(tr("\xc8\xb7\xb6\xa8"));   /* 确定 */
    m_button352->setGeometry(160, y, 60, 24);
    connect(m_button352, SIGNAL(clicked ()), this, SLOT(clickOk()));
    m_button356 = new QPushButton(this);
    m_button356->setText(tr("\xc8\xa1\xcf\xfb"));   /* 取消 */
    m_button356->setGeometry(240, y, 60, 24);
    connect(m_button356, SIGNAL(clicked ()), this, SLOT(reject()));
    QAccel* accel20 = new QAccel(this);
    accel20->connectItem(accel20->insertItem(0x1005), this, SLOT(saveData()));
    accel20->connectItem(accel20->insertItem(0x1000), this, SLOT(reject()));
}
