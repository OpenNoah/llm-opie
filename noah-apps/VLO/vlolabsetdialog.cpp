/* vlolabsetdialog.cpp -- vloLabSetDialog, the experiment settings dialog
 * (vendor TU 0x5089D0..0x50D180, static initialiser 0x508A98). See
 * vlolabsetdialog.h. Functions are in the vendor's address order.
 *
 * Verification: checked against the disassembly only (first pass). */

#include "vlolabsetdialog.h"
#include "vlodefs.h"
#include "vllineedit.h"
#include "vlcolorlabel.h"
#include "nk2messagebox.h"
#include "mytoolbar.h"
#include <qlabel.h>
#include <qlineedit.h>
#include <qcheckbox.h>
#include <qslider.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qaccel.h>
#include <stdlib.h>

static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";
/* The check boxes, in m_chk order. */
static QString s_strCheck[6] = {
    "\xb7\xa8\xcf\xdf" /* GBK "法线" */, "\xb7\xb4\xc9\xe4\xcf\xdf\xb7\xb4\xcf\xf2\xd1\xd3\xb3\xa4\xcf\xdf" /* GBK "反射线反向延长线" */, "\xd5\xdb\xc9\xe4\xca\xb1\xb5\xc4\xb7\xb4\xc9\xe4" /* GBK "折射时的反射" */,
    "\xd5\xdb\xc9\xe4\xcf\xdf\xb7\xb4\xcf\xf2\xd1\xd3\xb3\xa4\xcf\xdf" /* GBK "折射线反向延长线" */, "\xd4\xad\xcf\xdf\xd1\xd3\xb3\xa4\xcf\xdf" /* GBK "原线延长线" */, "\xd4\xad\xcf\xdf\xb7\xb4\xcf\xf2\xd1\xd3\xb3\xa4\xcf\xdf" /* GBK "原线反向延长线" */
};
static QString s_strBadInput = "\xca\xe4\xc8\xeb\xca\xfd\xbe\xdd\xd3\xd0\xce\xf3!" /* GBK "输入数据有误!" */;

void vloLabSetDialog::createSuDu(int v)
{
    m_iSuDu = v;
}

vloLabSetDialog::~vloLabSetDialog()
{
}

/* The globals are assigned before they are checked, so a rejected
 * origin or line width stays in effect (vendor code). */
void vloLabSetDialog::btnClickOk()
{
    bool ok = false;
    g_strExpIntro = m_editIntro->text();
    g_iCentreX = m_editX->text().toInt(&ok);
    if (!ok || g_iCentreX > 500 || g_iCentreX < -500) {
        NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                               QString::null, QString::null, QString::null);
        return;
    }
    g_iCentreY = m_editY->text().toInt(&ok);
    if (!ok || g_iCentreY > 500 || g_iCentreY < -500) {
        NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                               QString::null, QString::null, QString::null);
        return;
    }
    g_iLineWidth = m_editLineWidth->text().toInt(&ok);
    if (!ok || g_iLineWidth > 500 || g_iLineWidth < -500) {
        NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                               QString::null, QString::null, QString::null);
        return;
    }
    if (g_iLineWidth < 1)
        g_iLineWidth = 1;
    else if (g_iLineWidth > 3)
        g_iLineWidth = 3;
    g_iExpSpeed = m_slider->value();
    g_iUtensilColor = m_colorAxis->getColor().rgb() & RGB_MASK;
    g_iBgColor = m_colorBg->getColor().rgb() & RGB_MASK;
    g_iNormalColor = m_colorNormal->getColor().rgb() & RGB_MASK;
    g_bDrawNormal = m_chk[0]->isChecked();
    g_bDrawReflection = m_chk[2]->isChecked();
    g_bDrawOrigProlong = m_chk[4]->isChecked();
    g_bDrawOrigRevProlong = m_chk[5]->isChecked();
    g_bDrawReflectRevProlong = m_chk[1]->isChecked();
    g_bDrawRefractRevProlong = m_chk[3]->isChecked();
    accept();
}

vloLabSetDialog::vloLabSetDialog(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    QPainter p(this);       /* unused */
    int h = YI_FONT_HEIGHT;
    int w = YI_FONT_WIDTH;
    int gap = 5;
    int margin = 10;
    setCaption(tr("\xca\xb5\xd1\xe9\xca\xf4\xd0\xd4" /* GBK "实验属性" */));
    setFixedSize(320, 240);

    QLabel* lbl = new QLabel(tr("\xbc\xf2\xbd\xe9:" /* GBK "简介:" */), this);
    lbl->setGeometry(10, 8, w * 2, h);
    m_editIntro = new QLineEdit(this);
    m_editIntro->setGeometry(lbl->width() + (lbl->x() + gap), 8,
                             width() - lbl->x() - lbl->width() - 20, h + 4);

    int y = 8 + h + margin;
    lbl = new QLabel(tr("X:"), this);
    lbl->setGeometry(10, y, w, h);
    m_editX = new VLLineEdit(0, this);
    m_editX->setGeometry(lbl->x() + lbl->width(), lbl->y(), w * 3, h + 4);
    lbl = new QLabel(tr("Y:"), this);
    lbl->setGeometry(m_editX->x() + m_editX->width() + 10, y, w, h);
    m_editY = new VLLineEdit(0, this);
    m_editY->setGeometry(lbl->x() + lbl->width(), lbl->y(), m_editX->width(), h + 4);
    lbl = new QLabel(tr("\xcf\xdf\xbf\xed:" /* GBK "线宽:" */), this);
    lbl->setGeometry(m_editY->x() + m_editY->width() + 10, y, w * 2, h);
    m_editLineWidth = new VLLineEdit(0, this);
    m_editLineWidth->setGeometry(lbl->x() + lbl->width(), lbl->y(), m_editX->width(), h + 4);

    y += h + margin;
    lbl = new QLabel(tr("\xcb\xd9\xb6\xc8:  \xc2\xfd" /* GBK "速度:  慢" */), this);
    lbl->setGeometry(10, y, w * 3, h);
    /* starts at the uninitialised m_iSuDu; setValue below (vendor code) */
    m_slider = new QSlider(0, 10, 1, m_iSuDu, QSlider::Horizontal, this);
    m_slider->setGeometry(lbl->x() + lbl->width(), y, w * 10, h + 4);
    connect(m_slider, SIGNAL(valueChanged(int)), this, SLOT(createSuDu(int)));
    lbl = new QLabel(tr("\xbf\xec" /* GBK "快" */), this);
    lbl->setGeometry(m_slider->x() + m_slider->width() + 5, y, w, h);

    y += m_slider->height() + gap;
    QLabel* lblAxis = new QLabel(tr("\xd7\xf8\xb1\xea\xd6\xe1\xd1\xd5\xc9\xab:" /* GBK "坐标轴颜色:" */), this);
    lblAxis->setGeometry(10, y, w * 3, h);
    m_colorAxis = new vlColorLabel(Qt::red, this);
    m_colorAxis->setGeometry(lblAxis->x() + lblAxis->width() + 2, lblAxis->y(), w + w / 2, h);
    lbl = new QLabel(tr("\xb1\xb3\xbe\xb0\xd1\xd5\xc9\xab:" /* GBK "背景颜色:" */), this);
    lbl->setGeometry(m_colorAxis->x() + m_colorAxis->width() + 10, y, lblAxis->width(), h);
    m_colorBg = new vlColorLabel(Qt::black, this);
    m_colorBg->setGeometry(lbl->x() + lbl->width(), lbl->y(), m_colorAxis->width(), h);
    lbl = new QLabel(tr("\xb7\xa8\xcf\xdf\xd1\xd5\xc9\xab:" /* GBK "法线颜色:" */), this);
    lbl->setGeometry(m_colorBg->x() + m_colorBg->width() + 10, y, lblAxis->width(), h);
    m_colorNormal = new vlColorLabel(Qt::black, this);
    m_colorNormal->setGeometry(lbl->x() + lbl->width(), lbl->y(), m_colorAxis->width(), h);

    for (int i = 0; i < 6; i++) {
        if (i % 2 == 0)
            y = y + h + 5;
        int x;
        if (i % 2 == 1)
            x = width() / 2;
        else
            x = 10;
        m_chk[i] = new QCheckBox(tr(s_strCheck[i].latin1()), this);
        m_chk[i]->setGeometry(x, y, w * QString(s_strCheck[i]).length() / 2, h);
    }

    y = y + h + 5;
    m_btnOk = new QPushButton(tr("\xc8\xb7\xb6\xa8" /* GBK "确定" */), this);
    m_btnOk->setGeometry(width() / 6, y, width() / 6, m_btnOk->height());
    m_btnCancel = new QPushButton(tr("\xc8\xa1\xcf\xfb" /* GBK "取消" */), this);
    m_btnCancel->setGeometry(width() / 3 * 2, y, width() / 6, m_btnCancel->height());
    connect(m_btnOk, SIGNAL(clicked ()), this, SLOT(btnClickOk()));
    connect(m_btnCancel, SIGNAL(clicked ()), this, SLOT(reject ()));
    QAccel* accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Enter), this, SLOT(btnClickOk()));
    accel->connectItem(accel->insertItem(Key_Escape), this, SLOT(reject()));

    m_editIntro->setText(g_strExpIntro);
    m_editX->setText(QString::number(g_iCentreX));
    m_editY->setText(QString::number(g_iCentreY));
    m_editLineWidth->setText(QString::number(g_iLineWidth));
    m_slider->setValue(g_iExpSpeed);
    m_colorAxis->setColor(QColor((QRgb)g_iUtensilColor));
    m_colorBg->setColor(QColor((QRgb)g_iBgColor));
    m_colorNormal->setColor(QColor((QRgb)g_iNormalColor));
    m_chk[0]->setChecked(g_bDrawNormal);
    m_chk[2]->setChecked(g_bDrawReflection);
    m_chk[4]->setChecked(g_bDrawOrigProlong);
    m_chk[5]->setChecked(g_bDrawOrigRevProlong);
    m_chk[1]->setChecked(g_bDrawReflectRevProlong);
    m_chk[3]->setChecked(g_bDrawRefractRevProlong);
}

#include "vlolabsetdialog.moc"
