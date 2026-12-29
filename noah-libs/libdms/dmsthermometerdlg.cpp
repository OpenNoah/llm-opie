// Dialog: range and value of a thermometer.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <qcombobox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qtextcodec.h>

#include "dmsglobals.h"
#include "dmsthermometerdlg.h"
#include "nmqdialog.h"

static const QString s_range[10] = {
    "-10 -> 10", "-20 -> 20", "-30 -> 30", "-40 -> 40", "-50 -> 50",
    "-60 -> 60", "-70 -> 70", "-80 -> 80", "-90 -> 90", "-100 -> 100"
};
static const QString s_unit[5] = { "10", "20", "30", "40", "50" };

void DMSThermometerDlg::cancelButtonClicked()
{
    reject();
}

void DMSThermometerDlg::getTheRange(int *min, int *max)
{
    int i = m_224->currentItem();
    *min = -(i + 1) * 10;
    *max = (i + 1) * 10;
}

DMSThermometerDlg::~DMSThermometerDlg()
{
}

float DMSThermometerDlg::getTheValue()
{
    bool ok;
    return m_232->text().toFloat(&ok);
}

int DMSThermometerDlg::getTheUnit()
{
    bool ok;
    return m_228->currentText().toInt(&ok);
}

void DMSThermometerDlg::OKButtonClicked()
{
    bool ok;
    float value = m_232->text().toFloat(&ok);
    if (!ok) {
        QMessageBox::information(this, QTextCodec::codecForName("GBK")->toUnicode("当前温度必须为数值"), QTextCodec::codecForName("GBK")->toUnicode("确定"), QString::null, QString::null, QString::null);
        return;
    }
    int i = m_224->currentItem();
    if (value < -(i + 1) * 10 || value > (i + 1) * 10)
        QMessageBox::information(this, QTextCodec::codecForName("GBK")->toUnicode("当前温度必须在温度范围"), QTextCodec::codecForName("GBK")->toUnicode("确定"), QString::null, QString::null, QString::null);
    else
        accept();
}

void DMSThermometerDlg::InitUI()
{
    m_212 = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("温度范围"), this);
    m_216 = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("刻度单位"), this);
    m_220 = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("当前温度"), this);
    m_224 = new QComboBox(this);
    m_228 = new QComboBox(this);
    m_232 = new QLineEdit(this);
    m_232->setDefInputMethods(6, 2);
    m_224->setFixedSize(120, 30);
    m_228->setFixedSize(120, 30);
    m_232->setFixedSize(120, 30);
    m_236 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("确定"), this);
    m_240 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("取消"), this);
    for (int i = 0; i < 10; i++)
        m_224->insertItem(s_range[i], i);
    for (int i = 0; i < 5; i++)
        m_228->insertItem(s_unit[i], i);
    connect(m_236, SIGNAL(clicked()), this, SLOT(OKButtonClicked()));
    connect(m_240, SIGNAL(clicked()), this, SLOT(cancelButtonClicked()));
    QHBoxLayout *layout = new QHBoxLayout();
    layout->addSpacing(60);
    layout->addWidget(m_212);
    layout->addSpacing(10);
    layout->addWidget(m_224);
    layout->addStretch();
    QHBoxLayout *layout2 = new QHBoxLayout();
    layout2->addSpacing(60);
    layout2->addWidget(m_216);
    layout2->addSpacing(10);
    layout2->addWidget(m_228);
    layout2->addStretch();
    QHBoxLayout *layout3 = new QHBoxLayout();
    layout3->addSpacing(60);
    layout3->addWidget(m_220);
    layout3->addSpacing(10);
    layout3->addWidget(m_232);
    layout3->addStretch();
    QHBoxLayout *layout4 = new QHBoxLayout();
    layout4->addSpacing(80);
    layout4->addWidget(m_236);
    layout4->addSpacing(50);
    layout4->addWidget(m_240);
    layout4->addStretch();
    QVBoxLayout *layout5 = new QVBoxLayout(this);
    layout5->addLayout(layout);
    layout5->addLayout(layout2);
    layout5->addLayout(layout3);
    layout5->addLayout(layout4);
    layout4->addSpacing(40);
    qDebug("33333333333333");
}

DMSThermometerDlg::DMSThermometerDlg(QWidget *parent, const char *name, bool ok, WFlags wFlags)
    : NMQDialog(parent, name, true)
{
    setCaption(QTextCodec::codecForName("GBK")->toUnicode("数轴设置"));
    setFixedSize(gScreenWidth, gScreenHeight);
    InitUI();
}
