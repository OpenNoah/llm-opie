/* vlmsetitemvector.cpp: vlmSetItemVector: the 矢量设置 page of vlmSportObjectSet, see vlmsetitemvector.h. */

#include "vlmsetitemvector.h"
#include "vlmcheckbox.h"
#include "vlmnumlineedit.h"
#include <qbuttongroup.h>
#include <qcolor.h>
#include <qcombobox.h>
#include <qfont.h>
#include <qlabel.h>
#include <qmessagebox.h>
#include <qradiobutton.h>
#include "vlmkernel.h"
#include "vlmdraw.h"
#include "vlmguifun.h"
#include "mytoolbar.h"   /* YI_FONT_WIDTH, YI_FONT_HEIGHT */

/* @0x4e62b0 */
void vlmSetItemVector::bianLiangFangShi(int a1)
{
    if (a1 == 0) {
        m_combo440->show();
        m_combo444->show();
        m_combo448->hide();
        m_combo452->hide();
        m_label156->show();
        m_label160->show();
        m_label164->hide();
        m_label168->hide();
        return;
    }
    m_combo448->show();
    m_combo452->show();
    m_combo440->hide();
    m_combo444->hide();
    m_label156->hide();
    m_label160->hide();
    m_label164->show();
    m_label168->show();
}

/* @0x4e65b4 */
vlmSetItemVector::~vlmSetItemVector()
{
}

/* @0x4e6a50 */
int vlmSetItemVector::saveData()
{
    bool ok = true;
    QMessageBox box(0, 0);
    box.setCaption(tr("\xb8\xa8\xd6\xfa\xb5\xe3\xc9\xe8\xd6\xc3"));   /* 辅助点设置 */
    box.setIcon(QMessageBox::Warning);
    box.setTextFormat(RichText);
    double v = m_edit188->text().toDouble(&ok);
    if (!ok) {
        box.setText(tr("\xc7\xeb\xca\xe4\xc8\xeb\xd2\xbb\xb8\xf6\xca\xb5\xca\xfd\xa1\xa3"));   /* 请输入一个实数。 */
        box.exec();
        setFocusProxy(m_edit188);
        return 0;
    }
    if (v == 0.0) {
        box.setText(tr("\xca\xb8\xc1\xbf\xb1\xc8\xc0\xfd\xb2\xbb\xc4\xdc\xce\xaa\xc1\xe3\xa1\xa3"));   /* 矢量比例不能为零。 */
        box.exec();
        setFocusProxy(m_edit188);
        return 0;
    }
    gu_ding_dian[PHY_NO].d32 = v;
    if (m_group196.id(m_group196.selected()) == 0) {
        gu_ding_dian[PHY_NO].i44 = 0;
        int i = m_combo440->currentItem();
        if (i == 0)
            gu_ding_dian[PHY_NO].s92 = "0";
        else
            gu_ding_dian[PHY_NO].s92 = m_combo440->text(i);
        i = m_combo444->currentItem();
        if (i == 0)
            gu_ding_dian[PHY_NO].s96 = "0";
        else
            gu_ding_dian[PHY_NO].s96 = m_combo444->text(i);
    } else {
        gu_ding_dian[PHY_NO].i44 = 1;
        int i = m_combo448->currentItem();
        if (i == 0)
            gu_ding_dian[PHY_NO].s92 = "0";
        else
            gu_ding_dian[PHY_NO].s92 = m_combo448->text(i);
        i = m_combo452->currentItem();
        if (i == 0)
            gu_ding_dian[PHY_NO].s96 = "0";
        else
            gu_ding_dian[PHY_NO].s96 = m_combo452->text(i);
    }
    if (m_check180->isChecked())
        gu_ding_dian[PHY_NO].i48 = 1;
    else
        gu_ding_dian[PHY_NO].i48 = 0;
    return 1;
}

/* @0x4e7288 */
void vlmSetItemVector::setJianTouColor(QColor a1)
{
    QColorGroup cg(m_label184->colorGroup());
    cg.setColor(QColorGroup::Foreground, a1);
    m_label184->setText("--->");
}

/* @0x4e743c */
void vlmSetItemVector::createData_fuzhudian()
{
    if (gu_ding_dian[PHY_NO].i48 != 1)
        m_check180->setChecked(0L);
    else
        m_check180->setChecked(1L);
    m_edit188->setText(QString::number(gu_ding_dian[PHY_NO].d32));
    m_combo440->clear();
    m_combo444->clear();
    m_combo448->clear();
    m_combo452->clear();
    m_combo440->insertItem(tr("\xca\xfd\xd6\xb5""0"));   /* 数值0 */
    m_combo444->insertItem(tr("\xca\xfd\xd6\xb5""0"));   /* 数值0 */
    m_combo448->insertItem(tr("\xca\xfd\xd6\xb5""0"));   /* 数值0 */
    m_combo452->insertItem(tr("\xca\xfd\xd6\xb5""0"));   /* 数值0 */
    for (int i = 0; i < myallbl.num; i++) {
        m_combo440->insertItem(myallbl.b[i].name);
        m_combo444->insertItem(myallbl.b[i].name);
        m_combo448->insertItem(myallbl.b[i].name);
        m_combo452->insertItem(myallbl.b[i].name);
    }
    m_combo440->setCurrentItem(0);
    m_combo444->setCurrentItem(0);
    m_combo448->setCurrentItem(0);
    m_combo452->setCurrentItem(0);
    m_combo440->setCurrentItem(myallbl.nametoindex(gu_ding_dian[PHY_NO].s92) + 1);
    m_combo444->setCurrentItem(myallbl.nametoindex(gu_ding_dian[PHY_NO].s96) + 1);
    if (m_combo440->currentItem() == -1)
        m_combo440->setCurrentItem(0);
    if (m_combo444->currentItem() == -1)
        m_combo444->setCurrentItem(0);
    m_combo448->setCurrentItem(myallbl.nametoindex(gu_ding_dian[PHY_NO].s92) + 1);
    m_combo452->setCurrentItem(myallbl.nametoindex(gu_ding_dian[PHY_NO].s96) + 1);
    if (m_combo448->currentItem() == -1)
        m_combo448->setCurrentItem(0);
    if (m_combo452->currentItem() == -1)
        m_combo452->setCurrentItem(0);
    setJianTouColor(QColor(gu_ding_dian[PHY_NO].i40));
}

/* @0x4e8024 */
vlmSetItemVector::vlmSetItemVector(int w, int h, THINGTYPE type, QWidget* parent, const char* name)
    : QWidget(parent, name), m_i172(h), m_i176(w)
{
    m_i456 = type;
    QFont f;
    f = font();
    f.setPointSize(12);
    setFont(f);
    m_check180 = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xca\xb8\xc1\xbf"), this);   /* 显示矢量 */
    int y = 10;
    int dy = 7;
    m_check180->setGeometry(10, y, 8 * m_i176, m_i172);
    y += m_i172 + dy;
    QLabel* label1 = new QLabel(tr("\xca\xb8\xc1\xbf\xb1\xc8\xc0\xfd"), this);   /* 矢量比例 */
    label1->setGeometry(10, y, 5 * m_i176, m_i172);
    m_label184 = new QLabel(this);
    m_label184->setGeometry(label1->x() + label1->width(), y, 3 * m_i176, m_i172);
    m_edit188 = new VLMNumLineEdit(this);
    m_edit188->setGeometry(m_label184->x() + m_label184->width(), y, 100, m_i172 + 1);
    QLabel* label2 = new QLabel(tr("(\xd6\xb5)"), this);   /* (值) */
    label2->setAlignment(AlignRight);
    label2->setGeometry(m_edit188->x() + m_edit188->width(), y, 3 * m_i176, m_i172);
    y += m_i172 + dy;
    QRadioButton* radio3 = new QRadioButton(tr("X Y \xb1\xe4\xc1\xbf"), this);   /* X Y 变量 */
    radio3->setGeometry(10, y, 8 * m_i176, m_i172);
    m_group196.insert(radio3);
    y += m_i172 + dy;
    m_label156 = new QLabel(tr("X \xb1\xe4\xc1\xbf:"), this);   /* X 变量: */
    m_label156->setGeometry(10, y, 5 * m_i176, m_i172);
    m_combo440 = new QComboBox(this);
    m_combo440->setGeometry(m_label156->x() + m_label156->width(), y, 100, m_i172 + 3);
    y += m_i172 + dy;
    m_label160 = new QLabel(tr("Y \xb1\xe4\xc1\xbf:"), this);   /* Y 变量: */
    m_label160->setGeometry(10, y, 5 * m_i176, m_i172);
    m_combo444 = new QComboBox(this);
    m_combo444->setGeometry(m_label160->x() + m_label160->width(), y, 100, m_i172 + 3);
    y = 2 * m_i172 + 24;
    QRadioButton* radio4 = new QRadioButton(tr("R \xa6\xc8 \xb1\xe4\xc1\xbf"), this);   /* R θ 变量 */
    radio4->setGeometry(165, y, 8 * m_i176, m_i172);
    m_group196.insert(radio4);
    y += m_i172 + dy;
    m_label164 = new QLabel(tr("R \xb1\xe4\xc1\xbf:"), this);   /* R 变量: */
    m_label164->setGeometry(165, y, 5 * m_i176, m_i172);
    m_combo448 = new QComboBox(this);
    m_combo448->setGeometry(m_label164->x() + m_label164->width(), y, 100, m_i172 + 3);
    y += m_i172 + dy;
    m_label168 = new QLabel(tr("\xa6\xc8 \xb1\xe4\xc1\xbf:"), this);   /* θ 变量: */
    m_label168->setGeometry(165, y, 5 * m_i176, m_i172);
    m_combo452 = new QComboBox(this);
    m_combo452->setGeometry(m_label168->x() + m_label168->width(), y, 100, m_i172 + 3);
    connect(&m_group196, SIGNAL(released (int)), this, SLOT(bianLiangFangShi(int)));
    bianLiangFangShi(0);
    m_group196.setButton(0);
    createData_fuzhudian();
}
