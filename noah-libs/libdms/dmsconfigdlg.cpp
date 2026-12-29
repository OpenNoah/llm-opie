// Dialog: grid, axes, polar or rectangular coordinates.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include <qcheckbox.h>
#include <qcombobox.h>
#include <qframe.h>
#include <qhbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include <qradiobutton.h>
#include <qtextcodec.h>
#include <qvbuttongroup.h>
#include <qvgroupbox.h>

#include "dmsconfigdlg.h"
#include "dmsline.h"
#include "nmqdialog.h"

DMSConfigDlg::DMSConfigDlg(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("设置"));
    m_296 = 4;
    m_284 = true;
    m_285 = true;
    m_286 = true;
    m_300 = 4;
    m_288 = 0;
    m_287 = true;
    m_292 = 2;
    initUI();
}

void DMSConfigDlg::initUI()
{
    QFont f = font();
    f.setPointSize(16);
    setFont(f);
    QVBoxLayout *layout = new QVBoxLayout(this, 0, 0, "mainLayout");
    layout->setMargin(3);
    QHBoxLayout *layout2 = new QHBoxLayout(layout);
    QVButtonGroup *widget = new QVButtonGroup("", this, 0);
    m_248 = new QRadioButton(tr("极坐标"), widget, "");
    m_244 = new QRadioButton(tr("直角坐标"), widget, "");
    widget->setFixedHeight(widget->sizeHint().height());
    layout2->addWidget(widget);
    layout2->addSpacing(6);
    QVGroupBox *box = new QVGroupBox(this, "tmpgroup");
    m_228 = new QCheckBox(tr("显示网格"), box, "");
    m_228->setChecked(m_285);
    m_232 = new QCheckBox(tr("显示坐标系"), box, "");
    m_232->setChecked(m_286);
    m_236 = new QCheckBox(QTextCodec::codecForName("GBK")->toUnicode("π") + tr("为单位"), box, "");
    m_236->setChecked(m_288 != 0);
    SetCoordEnable((uint)m_287);
    layout2->addWidget(box);
    layout->addStretch(2);
    layout2 = new QHBoxLayout(layout);
    m_252 = new QLabel(tr("小数位数:"), this);
    m_252->setFixedSize(m_252->sizeHint());
    layout2->addWidget(m_252, 0, 1);
    m_256 = new QComboBox(false, this);
    m_256->setEditable(false);
    for (int n = 0; n < 5; n++) {
        QString str;
        str.setNum(n);
        m_256->insertItem(str, n);
    }
    m_256->setCurrentItem(m_292);
    m_256->setMaxCount(4);
    m_256->setFixedSize(m_256->sizeHint());
    layout2->addWidget(m_256, 0, 1);
    layout2->addStretch(2);
    m_224 = new QCheckBox(tr("取整数"), this, "EnterBtn");
    m_224->setChecked(m_284);
    m_224->setFixedSize(m_224->sizeHint());
    layout2->addWidget(m_224, 0, 1);
    layout2->addStretch(2);
    m_240 = new QCheckBox(tr("线条消锯齿"), this, "EnterBtn");
    m_240->setChecked(DMSLine::AntiSawTooth);
    m_240->setFixedSize(m_240->sizeHint());
    layout2->addWidget(m_240, 0, 1);
    layout2->addStretch(2);
    layout->addStretch(2);
    QFrame *frame = new QFrame(this);
    frame->setFrameStyle(52);
    layout->addWidget(frame);
    layout->addStretch(2);
    layout2 = new QHBoxLayout(layout);
    layout2->addSpacing(6);
    m_260 = new QLabel(tr("图象精度:"), this);
    m_260->setFixedSize(m_260->sizeHint());
    layout2->addWidget(m_260, 0, 1);
    m_264 = new QComboBox(false, this);
    m_264->setEditable(false);
    m_264->insertItem(tr("低精度"), 0);
    m_264->insertItem(tr("中精度"), 1);
    m_264->insertItem(tr("高精度"), 2);
    m_264->setMaxCount(2);
    m_264->setCurrentItem(0);
    m_264->setFixedSize(m_264->sizeHint());
    layout2->addWidget(m_264, 0, 1);
    layout2->addSpacing(12);
    QLabel *label = new QLabel(tr("功能级别:"), this);
    label->setFixedSize(label->sizeHint());
    layout2->addWidget(label, 0, 2);
    m_268 = new QComboBox(false, this);
    m_268->setEditable(false);
    m_268->insertItem(tr("小学"), 0);
    m_268->insertItem(tr("初中"), 1);
    m_268->insertItem(tr("高中"), 2);
    m_268->setMaxCount(2);
    m_268->setCurrentItem(1);
    m_268->setFixedSize(m_268->sizeHint());
    layout2->addWidget(m_268, 0, 2);
    layout2->addStretch(1);
    layout->addStretch(2);
    frame = new QFrame(this);
    frame->setFrameStyle(52);
    layout->addWidget(frame);
    QHBox *hBox = new QHBox(this);
    layout->addWidget(hBox);
    m_272 = new QPushButton(tr("确定"), hBox, "EnterBtn");
    m_272->setFixedSize(m_272->sizeHint());
    m_276 = new QPushButton(tr("取消"), hBox, "CancelBtn");
    m_276->setFixedSize(m_276->sizeHint());
    connect(m_248, SIGNAL(clicked()), this, SLOT(CoordClicked()));
    connect(m_244, SIGNAL(clicked()), this, SLOT(CoordClicked()));
    connect(m_236, SIGNAL(clicked()), this, SLOT(PIClicked()));
    connect(m_272, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_276, SIGNAL(clicked()), this, SLOT(reject()));
}

void DMSConfigDlg::setXUnit(int n)
{
    m_288 = n;
    if (n == 1) {
        m_236->setChecked(true);
        return;
    }
    m_236->setChecked(false);
}

void DMSConfigDlg::CoordClicked()
{
    m_287 = m_244->isChecked();
    SetCoordEnable(m_287);
}

void DMSConfigDlg::SetCoord(bool ok)
{
    m_287 = ok;
    m_244->setChecked(ok);
    m_248->setChecked(!ok);
    SetCoordEnable(ok);
}

void DMSConfigDlg::SetCoordEnable(bool ok)
{
    if (ok) {
        m_228->setEnabled(true);
        m_232->setEnabled(true);
        m_236->setEnabled(true);
    } else {
        m_228->setChecked(true);
        m_232->setChecked(true);
        m_236->setChecked(false);
        m_228->setEnabled(false);
        m_232->setEnabled(false);
        m_236->setEnabled(false);
    }
}

void DMSConfigDlg::SetRadian(bool ok)
{
    m_224->setChecked(ok);
}

void DMSConfigDlg::SetGrid(bool ok)
{
    m_228->setChecked(ok);
}

void DMSConfigDlg::SetShowCoord(bool ok)
{
    m_232->setChecked(ok);
}

bool DMSConfigDlg::GetRadian()
{
    return m_224->isChecked();
}

bool DMSConfigDlg::GetGrid()
{
    return m_228->isChecked();
}

bool DMSConfigDlg::GetTooth()
{
    return m_232->isChecked();
}

bool DMSConfigDlg::GetShowCoord()
{
    return m_232->isChecked();
}

DMSConfigDlg::~DMSConfigDlg()
{
}

int DMSConfigDlg::GetDotNum()
{
    return m_256->currentItem();
}

int DMSConfigDlg::GetOBJPresion()
{
    return m_264->currentItem();
}

void DMSConfigDlg::enterBtnClicked()
{
    DMSLine::AntiSawTooth = m_240->isChecked();
    accept();
}

void DMSConfigDlg::SetTooth(bool ok)
{
}

void DMSConfigDlg::SetDotNum(int n)
{
    m_256->setCurrentItem(n);
}

void DMSConfigDlg::SetOBJPresion(int n)
{
    m_264->setCurrentItem(n);
}

int DMSConfigDlg::getXUnit()
{
    return m_288;
}

void DMSConfigDlg::PIClicked()
{
    if (m_236->isChecked())
        m_288 = 1;
    else
        m_288 = 0;
}

bool DMSConfigDlg::GetCoord()
{
    return m_244->isChecked();
}
