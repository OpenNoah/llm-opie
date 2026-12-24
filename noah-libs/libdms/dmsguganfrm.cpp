// Dialogs for sliders: straight ones, round ones, the degree of a root and the settings of a slider.

#include "dmspublic.h"

#include <math.h>

#include <qcombobox.h>
#include <qframe.h>
#include <qgroupbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qtextcodec.h>
#include <qwidgetstack.h>

#include "dmsguganfrm.h"
#include "dmsinput.h"
#include "dmssetrootndlg.h"
#include "nmqdialog.h"
#include "dmshostinit.h"

static QString s_smallSteps[20] = {
    "0.01", "0.02", "0.03", "0.04", "0.05", "0.06", "0.08", "0.1", "0.2", "0.3", "0.4", "0.5", "0.6", "0.8", "1.0", "1.2", "1.5", "1.6", "1.8", "2.0"
};
static QString s_doubleSteps[20] = {
    "0.02", "0.04", "0.06", "0.08", "0.10", "0.12", "0.16", "0.2", "0.4", "0.6", "0.8", "1.0", "1.2", "1.6", "2.0",
    "2.4", "3.0", "3.2", "3.6", "4.0"
};
static QString s_numbers[81] = {
    "0.0", "0.1", "0.2", "0.3", "0.4", "0.5", "0.6", "0.7", "0.8", "0.9", "1.0", "1.1", "1.2", "1.3", "1.4", "1.5",
    "1.6", "1.7", "1.8", "1.9", "2.0", "2.1", "2.2", "2.3", "2.4", "2.5", "2.6", "2.7", "2.8", "2.9", "3.0", "3.1",
    "3.2", "3.3", "3.4", "3.5", "3.6", "3.7", "3.8", "3.9", "4.0", "4.1", "4.2", "4.3", "4.4", "4.5", "4.6", "4.7",
    "4.8", "4.9", "5.0", "5.1", "5.2", "5.3", "5.4", "5.5", "5.6", "5.7", "5.8", "5.9", "6.0", "6.1", "6.2", "6.3",
    "6.4", "6.5", "6.6", "6.7", "6.8", "6.9", "7.0", "7.1", "7.2", "7.3", "7.4", "7.5", "7.6", "7.7", "7.8", "7.9",
    "8.0"
};
static QString s_smallDegrees[10] = {
    QTextCodec::codecForName("GBK")->toUnicode("0°"), QTextCodec::codecForName("GBK")->toUnicode("1°"),
    QTextCodec::codecForName("GBK")->toUnicode("2°"), QTextCodec::codecForName("GBK")->toUnicode("3°"),
    QTextCodec::codecForName("GBK")->toUnicode("4°"), QTextCodec::codecForName("GBK")->toUnicode("5°"),
    QTextCodec::codecForName("GBK")->toUnicode("6°"), QTextCodec::codecForName("GBK")->toUnicode("7°"),
    QTextCodec::codecForName("GBK")->toUnicode("8°"), QTextCodec::codecForName("GBK")->toUnicode("9°")
};

static QString s_degrees[100] = {
    QTextCodec::codecForName("GBK")->toUnicode("00°"), QTextCodec::codecForName("GBK")->toUnicode("01°"),
    QTextCodec::codecForName("GBK")->toUnicode("02°"), QTextCodec::codecForName("GBK")->toUnicode("03°"),
    QTextCodec::codecForName("GBK")->toUnicode("04°"), QTextCodec::codecForName("GBK")->toUnicode("05°"),
    QTextCodec::codecForName("GBK")->toUnicode("06°"), QTextCodec::codecForName("GBK")->toUnicode("07°"),
    QTextCodec::codecForName("GBK")->toUnicode("08°"), QTextCodec::codecForName("GBK")->toUnicode("09°"),
    QTextCodec::codecForName("GBK")->toUnicode("10°"), QTextCodec::codecForName("GBK")->toUnicode("11°"),
    QTextCodec::codecForName("GBK")->toUnicode("12°"), QTextCodec::codecForName("GBK")->toUnicode("13°"),
    QTextCodec::codecForName("GBK")->toUnicode("14°"), QTextCodec::codecForName("GBK")->toUnicode("15°"),
    QTextCodec::codecForName("GBK")->toUnicode("16°"), QTextCodec::codecForName("GBK")->toUnicode("17°"),
    QTextCodec::codecForName("GBK")->toUnicode("18°"), QTextCodec::codecForName("GBK")->toUnicode("19°"),
    QTextCodec::codecForName("GBK")->toUnicode("20°"), QTextCodec::codecForName("GBK")->toUnicode("21°"),
    QTextCodec::codecForName("GBK")->toUnicode("22°"), QTextCodec::codecForName("GBK")->toUnicode("23°"),
    QTextCodec::codecForName("GBK")->toUnicode("24°"), QTextCodec::codecForName("GBK")->toUnicode("25°"),
    QTextCodec::codecForName("GBK")->toUnicode("26°"), QTextCodec::codecForName("GBK")->toUnicode("27°"),
    QTextCodec::codecForName("GBK")->toUnicode("28°"), QTextCodec::codecForName("GBK")->toUnicode("29°"),
    QTextCodec::codecForName("GBK")->toUnicode("30°"), QTextCodec::codecForName("GBK")->toUnicode("31°"),
    QTextCodec::codecForName("GBK")->toUnicode("32°"), QTextCodec::codecForName("GBK")->toUnicode("33°"),
    QTextCodec::codecForName("GBK")->toUnicode("34°"), QTextCodec::codecForName("GBK")->toUnicode("35°"),
    QTextCodec::codecForName("GBK")->toUnicode("36°"), QTextCodec::codecForName("GBK")->toUnicode("37°"),
    QTextCodec::codecForName("GBK")->toUnicode("38°"), QTextCodec::codecForName("GBK")->toUnicode("39°"),
    QTextCodec::codecForName("GBK")->toUnicode("40°"), QTextCodec::codecForName("GBK")->toUnicode("41°"),
    QTextCodec::codecForName("GBK")->toUnicode("42°"), QTextCodec::codecForName("GBK")->toUnicode("43°"),
    QTextCodec::codecForName("GBK")->toUnicode("44°"), QTextCodec::codecForName("GBK")->toUnicode("45°"),
    QTextCodec::codecForName("GBK")->toUnicode("46°"), QTextCodec::codecForName("GBK")->toUnicode("47°"),
    QTextCodec::codecForName("GBK")->toUnicode("48°"), QTextCodec::codecForName("GBK")->toUnicode("49°"),
    QTextCodec::codecForName("GBK")->toUnicode("50°"), QTextCodec::codecForName("GBK")->toUnicode("51°"),
    QTextCodec::codecForName("GBK")->toUnicode("52°"), QTextCodec::codecForName("GBK")->toUnicode("53°"),
    QTextCodec::codecForName("GBK")->toUnicode("54°"), QTextCodec::codecForName("GBK")->toUnicode("55°"),
    QTextCodec::codecForName("GBK")->toUnicode("56°"), QTextCodec::codecForName("GBK")->toUnicode("57°"),
    QTextCodec::codecForName("GBK")->toUnicode("58°"), QTextCodec::codecForName("GBK")->toUnicode("59°"),
    QTextCodec::codecForName("GBK")->toUnicode("60°"), QTextCodec::codecForName("GBK")->toUnicode("61°"),
    QTextCodec::codecForName("GBK")->toUnicode("62°"), QTextCodec::codecForName("GBK")->toUnicode("63°"),
    QTextCodec::codecForName("GBK")->toUnicode("64°"), QTextCodec::codecForName("GBK")->toUnicode("65°"),
    QTextCodec::codecForName("GBK")->toUnicode("66°"), QTextCodec::codecForName("GBK")->toUnicode("67°"),
    QTextCodec::codecForName("GBK")->toUnicode("68°"), QTextCodec::codecForName("GBK")->toUnicode("69°"),
    QTextCodec::codecForName("GBK")->toUnicode("70°"), QTextCodec::codecForName("GBK")->toUnicode("71°"),
    QTextCodec::codecForName("GBK")->toUnicode("72°"), QTextCodec::codecForName("GBK")->toUnicode("73°"),
    QTextCodec::codecForName("GBK")->toUnicode("74°"), QTextCodec::codecForName("GBK")->toUnicode("75°"),
    QTextCodec::codecForName("GBK")->toUnicode("76°"), QTextCodec::codecForName("GBK")->toUnicode("77°"),
    QTextCodec::codecForName("GBK")->toUnicode("78°"), QTextCodec::codecForName("GBK")->toUnicode("79°"),
    QTextCodec::codecForName("GBK")->toUnicode("80°"), QTextCodec::codecForName("GBK")->toUnicode("81°"),
    QTextCodec::codecForName("GBK")->toUnicode("82°"), QTextCodec::codecForName("GBK")->toUnicode("83°"),
    QTextCodec::codecForName("GBK")->toUnicode("84°"), QTextCodec::codecForName("GBK")->toUnicode("85°"),
    QTextCodec::codecForName("GBK")->toUnicode("86°"), QTextCodec::codecForName("GBK")->toUnicode("87°"),
    QTextCodec::codecForName("GBK")->toUnicode("88°"), QTextCodec::codecForName("GBK")->toUnicode("89°"),
    QTextCodec::codecForName("GBK")->toUnicode("90°"), QTextCodec::codecForName("GBK")->toUnicode("91°"),
    QTextCodec::codecForName("GBK")->toUnicode("92°"), QTextCodec::codecForName("GBK")->toUnicode("93°"),
    QTextCodec::codecForName("GBK")->toUnicode("94°"), QTextCodec::codecForName("GBK")->toUnicode("95°"),
    QTextCodec::codecForName("GBK")->toUnicode("96°"), QTextCodec::codecForName("GBK")->toUnicode("97°"),
    QTextCodec::codecForName("GBK")->toUnicode("98°"), QTextCodec::codecForName("GBK")->toUnicode("99°")
};
static const double s_steps[20] = {
    0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.8, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 8.0, 10.0, 12.0, 15.0, 16.0, 18.0, 20.0
};
// vendor: two entries; SetRoom also reads the third (range above 2 * m_256), which there are the
// characters "----load" of the string behind the table
static const double s_units[3] = { 1.0, 2.0, 3.4498127961934045e+175 };

void DMSSetRootNDlg::enterFuhaodelClicked()
{
    m_224->backspace();
}

void DMSSetRootNDlg::setRootN()
{
    bool ok;
    int n = m_224->text().toInt(&ok);
    if (!ok || n < 1) {
        QMessageBox::warning(this, tr("警告"), tr("输入不正确,请输入正整数"));
    } else if (n >= 10) {
        QMessageBox::warning(this, tr("警告"), tr("开方次数太大"));
    } else {
        m_272 = n;
        accept();
    }
}

void DMSSetRootNDlg::enterFuhao9Clicked()
{
    m_224->insert("9");
}

void DMSSetRootNDlg::enterFuhao8Clicked()
{
    m_224->insert("8");
}

void DMSSetRootNDlg::enterFuhao7Clicked()
{
    m_224->insert("7");
}

void DMSSetRootNDlg::enterFuhao6Clicked()
{
    m_224->insert("6");
}

void DMSSetRootNDlg::enterFuhao5Clicked()
{
    m_224->insert("5");
}

void DMSSetRootNDlg::enterFuhao4Clicked()
{
    m_224->insert("4");
}

void DMSSetRootNDlg::enterFuhao3Clicked()
{
    m_224->insert("3");
}

void DMSSetRootNDlg::enterFuhao2Clicked()
{
    m_224->insert("2");
}

void DMSSetRootNDlg::enterFuhao1Clicked()
{
    m_224->insert("1");
}

void DMSSetRootNDlg::enterFuhao0Clicked()
{
    m_224->insert("0");
}

void DMSSetRootNDlg::iniUI()
{
    m_272 = 5;
    m_220 = new QLabel(tr("次数:"), this);
    m_224 = new QLineEdit(this);
    m_224->setText(QString::number(m_272));
    m_224->setMaxLength(6);
    m_212 = new QPushButton(tr("确定"), this, "EnterBtn");
    m_212->setFixedSize(50, 21);
    m_212->setFont(QFont("times", 14, 50));
    m_216 = new QPushButton(tr("取消"), this, "CancelBtn");
    m_216->setFixedSize(50, 21);
    m_216->setFont(QFont("times", 14, 50));
    m_228 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("0"), this, "Fuhao0");
    m_228->setFixedSize(21, 21);
    m_232 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("1"), this, "Fuhao1");
    m_232->setFixedSize(21, 21);
    m_236 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("2"), this, "Fuhao2");
    m_236->setFixedSize(21, 21);
    m_240 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("3"), this, "Fuhao3");
    m_240->setFixedSize(21, 21);
    m_244 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("4"), this, "Fuhao4");
    m_244->setFixedSize(21, 21);
    m_248 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("5"), this, "Fuhao5");
    m_248->setFixedSize(21, 21);
    m_252 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("6"), this, "Fuhao6");
    m_252->setFixedSize(21, 21);
    m_256 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("7"), this, "Fuhao7");
    m_256->setFixedSize(21, 21);
    m_260 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("8"), this, "Fuhao8");
    m_260->setFixedSize(21, 21);
    m_264 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("9"), this, "Fuhaod");
    m_264->setFixedSize(21, 21);
    m_268 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("←"), this, "Fuhaodel");
    m_268->setFixedSize(21, 21);
    QBoxLayout *layout = new QHBoxLayout();
    layout->addSpacing(10);
    layout->addWidget(m_220);
    layout->addWidget(m_224);
    layout->addStretch();
    QBoxLayout *layout2 = new QHBoxLayout();
    layout2->addSpacing(25);
    layout2->addWidget(m_228);
    layout2->addWidget(m_232);
    layout2->addWidget(m_236);
    layout2->addWidget(m_240);
    layout2->addWidget(m_244);
    layout2->addStretch();
    QBoxLayout *layout3 = new QHBoxLayout();
    layout3->addSpacing(25);
    layout3->addWidget(m_248);
    layout3->addWidget(m_252);
    layout3->addWidget(m_256);
    layout3->addWidget(m_260);
    layout3->addWidget(m_264);
    layout3->addWidget(m_268);
    layout3->addStretch();
    QBoxLayout *layout4 = new QHBoxLayout();
    layout4->addStretch();
    layout4->addWidget(m_212);
    layout4->addStretch();
    layout4->addWidget(m_216);
    layout4->addStretch();
    QBoxLayout *layout5 = new QVBoxLayout(this);
    layout5->addSpacing(10);
    layout5->addLayout(layout);
    layout5->addSpacing(5);
    layout5->addLayout(layout2);
    layout5->addSpacing(5);
    layout5->addLayout(layout3);
    layout5->addSpacing(5);
    layout5->addLayout(layout4);
    layout5->addStretch();
    connect(m_228, SIGNAL(clicked()), this, SLOT(enterFuhao0Clicked()));
    connect(m_232, SIGNAL(clicked()), this, SLOT(enterFuhao1Clicked()));
    connect(m_236, SIGNAL(clicked()), this, SLOT(enterFuhao2Clicked()));
    connect(m_240, SIGNAL(clicked()), this, SLOT(enterFuhao3Clicked()));
    connect(m_244, SIGNAL(clicked()), this, SLOT(enterFuhao4Clicked()));
    connect(m_248, SIGNAL(clicked()), this, SLOT(enterFuhao5Clicked()));
    connect(m_252, SIGNAL(clicked()), this, SLOT(enterFuhao6Clicked()));
    connect(m_256, SIGNAL(clicked()), this, SLOT(enterFuhao7Clicked()));
    connect(m_260, SIGNAL(clicked()), this, SLOT(enterFuhao8Clicked()));
    connect(m_264, SIGNAL(clicked()), this, SLOT(enterFuhao9Clicked()));
    connect(m_268, SIGNAL(clicked()), this, SLOT(enterFuhaodelClicked()));
    connect(m_212, SIGNAL(clicked()), this, SLOT(setRootN()));
    connect(m_216, SIGNAL(clicked()), this, SLOT(reject()));
}

DMSSetRootNDlg::DMSSetRootNDlg(QWidget *parent, const char *name, bool ok, WFlags wFlags)
    : NMQDialog(parent, name, true)
{
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("复数开N次方根:"));
    setFont(QFont("times", 16, 50));
    setFixedSize(180, 90);
    iniUI();
}

void DMSGuganFrm::SetMoveMode(int n)
{
    m_236->setCurrentItem(n);
}

void DMSCircleGuganFrm::SetMoveMode(int n)
{
    m_228->setCurrentItem(n);
}

void DMSCircleGuganFrm::SetShowMode(int n)
{
    m_236->setCurrentItem(n);
}

void DMSCircleGuganFrm::SetStepCurrentItem(double d)
{
    int step = dmsInt(d);
    if (step > (m_248 - m_244) / 2)
        step = (m_248 - m_244) / 2;
    m_296 = step;
    m_212->setCurrentItem(step);
}

void DMSCircleGuganFrm::SetStep(double d)
{
    SetStepCurrentItem(d - 1.0);
}

void DMSGuganSetDlg::SetMoveMode(int n)
{
    if (m_236 == 0) {
        m_216->SetMoveMode(n);
        return;
    }
    m_220->SetMoveMode(n);
}

void DMSGuganSetDlg::SetShowMode(int n)
{
    if (m_236 == 0)
        return;
    m_220->SetMoveMode(n);
}

void DMSGuganSetDlg::enterBtnClicked()
{
    accept();
}

void DMSGuganSetDlg::setMoveIndex(int n)
{
    if (m_236 == 0) {
        m_216->m_236->setCurrentItem(n);
        return;
    }
    m_220->m_228->setCurrentItem(n);
}

void DMSGuganSetDlg::setSizeIndex(int n)
{
    DMSGuganFrm *guganFrm;
    if (m_236 == 0) {
        guganFrm = m_216;
        guganFrm->m_192->setCurrentItem(n);
        guganFrm->m_240 = n;
        return;
    }
    m_220->m_236->setCurrentItem(n);
}

int DMSCircleGuganFrm::getShowMode()
{
    return m_236->currentItem();
}

int DMSGuganSetDlg::getShowMode()
{
    if (m_236 != 0)
        return m_220->getShowMode();
    return 0;
}

int DMSCircleGuganFrm::getMoveMode()
{
    return m_228->currentItem();
}

int DMSGuganFrm::getMoveMode()
{
    return m_236->currentItem();
}

int DMSGuganSetDlg::getMoveMode()
{
    if (m_236 == 0)
        return m_216->getMoveMode();
    return m_220->getMoveMode();
}

int DMSGuganSetDlg::getMoveIndex()
{
    if (m_236 == 0)
        return m_216->m_236->currentItem();
    return m_220->m_228->currentItem();
}

DMSGuganSetDlg::~DMSGuganSetDlg()
{
}

void DMSCircleGuganFrm::SetMoveClicked(int)
{
    m_264 = m_244;
    m_272 = m_248;
    m_280 = m_296 + 1;
    m_288 = m_252;
    m_304 = m_228->currentItem();
    m_308 = m_236->currentItem();
    roomclicked(m_264, m_272, m_280, m_288, m_304, m_308);
}

void DMSCircleGuganFrm::SendGuganClicked()
{
    int max = (m_248 - m_244) / 2;
    if (m_296 > max) {
        m_296 = max;
        m_212->setCurrentItem((int)m_296);
    }
    m_264 = m_244;
    m_272 = m_248;
    m_280 = m_296 + 1;
    m_288 = m_252;
    m_304 = m_228->currentItem();
    m_308 = m_236->currentItem();
    roomclicked(m_264, m_272, m_280, m_288, m_304, m_308);
}

void DMSCircleGuganFrm::SetStepClicked(int n)
{
    m_296 = (double)n;
    SendGuganClicked();
}

void DMSCircleGuganFrm::SetCurValClicked(int index)
{
    m_252 = index;
    if (m_252 > m_248)
        m_252 = m_248;
    if (m_252 < m_244)
        m_252 = m_244;
    m_220->setCurrentItem(m_252);
    SendGuganClicked();
}

void DMSCircleGuganFrm::SetRoom2Clicked(int index)
{
    m_248 = index;
    if (m_248 < 2)
        m_248 = 2;
    if (m_248 - m_244 < 2)
        m_244 = m_248 - 2;
    if (m_252 > m_248)
        m_252 = m_248;
    if (m_252 < m_244)
        m_252 = m_244;
    m_220->setCurrentItem(m_252);
    m_196->setCurrentItem(m_244);
    m_204->setCurrentItem(m_248);
    SendGuganClicked();
}

void DMSCircleGuganFrm::SetRoomClicked(int index)
{
    m_244 = index;
    if (m_244 > 359)
        m_244 = 359;
    if (m_248 - m_244 < 2)
        m_248 = m_244 + 2;
    if (m_252 > m_248)
        m_252 = m_248;
    if (m_252 < m_244)
        m_252 = m_244;
    m_220->setCurrentItem(m_252);
    m_196->setCurrentItem(m_244);
    m_204->setCurrentItem(m_248);
    SendGuganClicked();
}

int DMSGuganSetDlg::getSizeIndex()
{
    if (m_236 == 0)
        return m_216->m_192->currentItem();
    return m_220->m_236->currentItem();
}

DMSGuganFrm::~DMSGuganFrm()
{
}

DMSCircleGuganFrm::~DMSCircleGuganFrm()
{
}

double DMSGuganFrm::getCurValue()
{
    bool ok;
    return m_228->currentText().toDouble(&ok);
}

double DMSGuganFrm::getStep()
{
    bool ok;
    return m_220->currentText().toDouble(&ok);
}

double DMSGuganFrm::getMax()
{
    bool ok;
    return m_212->currentText().toDouble(&ok);
}

double DMSGuganFrm::getMin()
{
    bool ok;
    return m_204->currentText().toDouble(&ok);
}

void DMSGuganFrm::SetStepCurrentItem(double step)
{
    int index = 0;
    if (m_240 < 2) {
        for (int i = 0; i < 20; i++) {
            if (step * 10 == s_steps[i]) {
                index = i;
                break;
            }
            if (step * 10 < s_steps[i])
                break;
            index = i;
        }
    } else {
        m_220->clear();
        m_220->insertItem(QString::number(step));
    }
    m_220->setCurrentItem(index);
}

void DMSGuganFrm::SetStep(double step)
{
    if (m_240 < 2)
        m_296 = step / s_units[m_240];
    else
        m_296 = step;
    qDebug("now step:%f,%f", m_296, step);
    SetStepCurrentItem(m_296);
}

void DMSGuganSetDlg::SetStep(double d)
{
    if (m_236 == 0) {
        m_216->SetStep(d);
        return;
    }
    m_220->SetStep(d);
}

void DMSGuganFrm::InitRoom(bool ok)
{
    QString str;
    if (ok) {
        m_204->clear();
        m_212->clear();
        m_228->clear();
        int step = (int)s_units[m_240];
        for (int i = 0; i < 40; i++) {
            str = "-" + s_numbers[(40 - i) * step];
            m_204->insertItem(str);
            m_212->insertItem(str);
            m_228->insertItem(str);
        }
        m_204->insertItem("0.0");
        m_212->insertItem("0.0");
        m_228->insertItem("0.0");
        for (int i = 1; i <= 40; i++) {
            str = s_numbers[i * step];
            m_204->insertItem(str);
            m_212->insertItem(str);
            m_228->insertItem(str);
        }
    }
    qDebug("room:%d,%d,%d", m_244, m_248, m_252);
    m_204->setCurrentItem(m_244);
    m_212->setCurrentItem(m_248);
    m_228->setCurrentItem(m_252);
    if (ok) {
        m_220->clear();
        if (s_units[m_240] == 1.0) {
            for (int i = 0; i < 20; i++)
                m_220->insertItem(s_smallSteps[i]);
        } else {
            for (int i = 0; i < 20; i++)
                m_220->insertItem(s_doubleSteps[i]);
        }
        SetStepCurrentItem(m_296);
        m_236->clear();
        m_236->insertItem(tr("重复模式"), 0);
        m_236->insertItem(tr("来回模式"), 1);
        m_236->setCurrentItem(0);
    } else {
        SetStepCurrentItem(m_296);
    }
}

void DMSGuganFrm::SetRoom(double min, double max, double value)
{
    double a = fabs(min);
    double b = fabs(max);
    double size;
    if (a < b)
        size = b;
    else
        size = a;
    if (value < min || value > max)
        value = (min + max) * 0.5;
    m_240 = size <= m_256 ? 0 : size <= m_256 * 2 ? 1 : 2;
    if (a > m_256 * 2 || b > m_256 * 2) {
        m_240 = 2;
        qDebug("MaxSize");
    }
    m_244 = dmsInt((min + s_units[m_240] * m_256 + 0.00001) * 10 / s_units[m_240]);
    m_248 = dmsInt((max + s_units[m_240] * m_256 + 0.00001) * 10 / s_units[m_240]);
    m_252 = dmsInt((value + s_units[m_240] * m_256 + 0.00001) * 10 / s_units[m_240]);
    if (m_240 < 2) {
        InitRoom(m_240 != 0);
    } else {
        m_204->clear();
        m_212->clear();
        m_220->clear();
        m_228->clear();
        m_204->insertItem(QString::number(min));
        m_212->insertItem(QString::number(max));
        m_220->insertItem(QString::number(m_296));
        m_228->insertItem(QString::number(value));
    }
    m_192->setCurrentItem(m_240);
}

void DMSGuganFrm::InitUI()
{
    m_188->setGeometry(10, 2, 64, 21);
    m_192->setGeometry(74, 2, 100, 21);
    m_200->setGeometry(20, 14, 32, 21);
    m_204->setGeometry(52, 14, 90, 21);
    m_208->setGeometry(20, 39, 32, 21);
    m_212->setGeometry(52, 39, 90, 21);
    m_224->setGeometry(20, 89, 50, 21);
    m_228->setGeometry(70, 89, 72, 21);
    m_196->setGeometry(10, 23, 160, 116);
    m_216->setGeometry(20, 64, 42, 21);
    m_220->setGeometry(62, 64, 80, 21);
    m_232->setGeometry(10, 140, 64, 21);
    m_236->setGeometry(74, 140, 90, 22);
    m_192->clear();
    m_192->insertItem("-4 -> 4");
    m_192->insertItem("-8 -> 8");
    m_192->insertItem(tr("自定义"));
    m_192->setCurrentItem(m_240);
    InitRoom(true);
}

DMSGuganFrm::DMSGuganFrm(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    m_256 = 4.0;
    m_248 = 20;
    m_252 = 10;
    m_240 = 0;
    m_296 = 0.0;
    m_244 = 0;
    m_188 = new QLabel(tr("区间大小"), this);
    m_192 = new QComboBox(false, this);
    m_196 = new QGroupBox(tr("滑杆区间"), this);
    m_196->setFont(QFont("times", 12, 50));
    m_200 = new QLabel(tr("从:"), m_196);
    m_204 = new QComboBox(false, m_196);
    m_208 = new QLabel(tr("到:"), m_196);
    m_212 = new QComboBox(false, m_196);
    m_216 = new QLabel(tr("步长:"), m_196);
    m_220 = new QComboBox(false, m_196);
    m_224 = new QLabel(tr("当前值:"), m_196);
    m_228 = new QComboBox(false, m_196);
    m_232 = new QLabel(tr("运动模式:"), this);
    m_236 = new QComboBox(false, this);
    InitUI();
    connect(m_192, SIGNAL(activated( int)), this, SLOT(SetZoomClicked( int)));
    connect(m_204, SIGNAL(activated( int)), this, SLOT(SetRoomClicked( int)));
    connect(m_212, SIGNAL(activated( int)), this, SLOT(SetRoom2Clicked( int)));
    connect(m_220, SIGNAL(activated( int)), this, SLOT(SetStepClicked( int)));
    connect(m_228, SIGNAL(activated( int)), this, SLOT(SetCurValClicked( int)));
    connect(m_236, SIGNAL(activated( int)), this, SLOT(SetMoveClicked( int)));
}

double DMSCircleGuganFrm::getCurValue()
{
    return m_220->currentText().toDouble();
}

double DMSGuganSetDlg::getCurValue()
{
    if (m_236 == 0)
        return m_216->getCurValue();
    return m_220->getCurValue();
}

double DMSCircleGuganFrm::getStep()
{
    return m_212->currentText().toDouble();
}

double DMSGuganSetDlg::getStep()
{
    if (m_236 == 0)
        return m_216->getStep();
    return m_220->getStep();
}

double DMSCircleGuganFrm::getMax()
{
    return m_204->currentText().toDouble();
}

double DMSGuganSetDlg::getIntervalMaxX()
{
    if (m_236 == 0)
        return m_216->getMax();
    return m_220->getMax();
}

double DMSCircleGuganFrm::getMin()
{
    return m_196->currentText().toDouble();
}

double DMSGuganSetDlg::getIntervalMinX()
{
    if (m_236 == 0)
        return m_216->getMin();
    return m_220->getMin();
}

void DMSCircleGuganFrm::InitRoom(bool ok)
{
    QString str;
    int i;
    if (ok) {
        m_196->clear();
        m_204->clear();
        m_212->clear();
        m_220->clear();
        str = s_smallDegrees[0];
        m_196->insertItem(str);
        m_204->insertItem(str);
        m_220->insertItem(str);
        for (i = 1; i < 10; i++) {
            str = s_smallDegrees[i];
            m_196->insertItem(str, i);
            m_204->insertItem(str, i);
            m_220->insertItem(str, i);
            m_212->insertItem(str);
        }
        for (i = 10; i < 100; i++) {
            str = s_degrees[i];
            m_196->insertItem(str, i);
            m_204->insertItem(str, i);
            m_220->insertItem(str, i);
            m_212->insertItem(str);
        }
        for (i = 100; i < 181; i++) {
            str = "1" + s_degrees[i - 100];
            m_196->insertItem(str, i);
            m_204->insertItem(str, i);
            m_220->insertItem(str, i);
            m_212->insertItem(str);
        }
        for (i = 181; i < 200; i++) {
            str = "1" + s_degrees[i - 100];
            m_196->insertItem(str, i);
            m_204->insertItem(str, i);
            m_220->insertItem(str, i);
        }
        for (i = 200; i < 300; i++) {
            str = "2" + s_degrees[i - 200];
            m_196->insertItem(str, i);
            m_204->insertItem(str, i);
            m_220->insertItem(str, i);
        }
        for (i = 300; i < 361; i++) {
            str = "3" + s_degrees[i - 300];
            m_196->insertItem(str, i);
            m_204->insertItem(str, i);
            m_220->insertItem(str, i);
        }
    }
    m_196->setCurrentItem(m_244);
    m_204->setCurrentItem(m_248);
    SetStepCurrentItem(m_296);
    m_220->setCurrentItem(m_252);
    if (ok) {
        m_228->clear();
        m_228->insertItem(tr("重复模式"), 0);
        m_228->insertItem(tr("来回模式"), 1);
        m_228->setFont(QFont("times", 12));
        m_228->setCurrentItem(0);
        m_236->clear();
        m_236->insertItem(tr("显示角度"), 0);
        m_236->insertItem(tr("显示弧度"), 1);
        m_236->setFont(QFont("times", 12));
        m_236->setCurrentItem(0);
    }
}

void DMSCircleGuganFrm::SetRoom(double min, double max, double value)
{
    m_248 = dmsInt(max);
    m_244 = dmsInt(min);
    m_252 = dmsInt(value);
    if (m_248 < m_244) {
        int t = m_248;
        m_248 = m_244;
        m_244 = t;
    }
    if (m_244 > 360)
        m_244 = 360;
    if (m_248 > 360)
        m_248 = 360;
    if (m_248 - m_244 < 2)
        m_248 = m_244 + 2;
    if (m_248 > 360) {
        m_248 -= 2;
        m_244 -= 2;
    }
    if (m_252 < m_244 || m_252 > m_248)
        m_252 = (m_244 + m_248) / 2;
    InitRoom(false);
}

void DMSGuganSetDlg::SetRoom(double d, double d2, double d3)
{
    if (m_236 == 0) {
        m_216->SetRoom(d, d2, d3);
        return;
    }
    m_220->SetRoom(d, d2, d3);
}

void DMSCircleGuganFrm::InitUI()
{
    m_188->setGeometry(10, 2, 160, 116);
    m_192->setGeometry(20, 14, 32, 20);
    m_196->setGeometry(52, 14, 90, 20);
    m_200->setGeometry(20, 39, 32, 20);
    m_204->setGeometry(52, 39, 90, 20);
    m_208->setGeometry(20, 64, 40, 21);
    m_212->setGeometry(60, 64, 82, 20);
    m_216->setGeometry(20, 89, 50, 20);
    m_220->setGeometry(70, 89, 72, 20);
    m_224->setGeometry(10, 119, 64, 20);
    m_228->setGeometry(74, 119, 90, 20);
    m_232->setGeometry(10, 143, 64, 20);
    m_236->setGeometry(74, 143, 90, 20);
    InitRoom(true);
}

DMSCircleGuganFrm::DMSCircleGuganFrm(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    m_244 = 20;
    m_248 = 240;
    m_252 = 130;
    m_296 = 0.0;
    m_188 = new QGroupBox(tr("滑杆区间"), this);
    m_188->setFont(QFont("times", 12, 50));
    m_192 = new QLabel(tr("从:"), m_188);
    m_196 = new QComboBox(false, m_188);
    m_200 = new QLabel(tr("到:"), m_188);
    m_204 = new QComboBox(false, m_188);
    m_208 = new QLabel(tr("步长:"), m_188);
    m_212 = new QComboBox(false, m_188);
    m_216 = new QLabel(tr("当前值:"), m_188);
    m_220 = new QComboBox(false, m_188);
    m_224 = new QLabel(tr("运动模式:"), this);
    m_224->setFont(QFont("times", 12, 50));
    m_228 = new QComboBox(false, this);
    m_232 = new QLabel(tr("显示模式:"), this);
    m_232->setFont(QFont("times", 12, 50));
    m_236 = new QComboBox(false, this);
    InitUI();
    connect(m_196, SIGNAL(activated( int)), this, SLOT(SetRoomClicked( int)));
    connect(m_204, SIGNAL(activated( int)), this, SLOT(SetRoom2Clicked( int)));
    connect(m_212, SIGNAL(activated( int)), this, SLOT(SetStepClicked( int)));
    connect(m_220, SIGNAL(activated( int)), this, SLOT(SetCurValClicked( int)));
    connect(m_228, SIGNAL(activated( int)), this, SLOT(SetMoveClicked( int)));
    connect(m_236, SIGNAL(activated( int)), this, SLOT(SetMoveClicked( int)));
}

DMSGuganSetDlg::DMSGuganSetDlg(int n, QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    setCaption(tr("滑杆设置"));
    clearWFlags(WStyle_ContextHelp);
    setFont(QFont("times", 12, 50));
    setFixedSize(200, 200);
    m_236 = n;
    m_212 = new QGroupBox(QTextCodec::codecForName("GBK")->toUnicode(""), this);
    m_212->setGeometry(0, 0, 200, 170);
    m_232 = new QWidgetStack(this);
    m_232->setGeometry(0, 0, 200, 170);
    if (m_236 == 0) {
        m_216 = new DMSGuganFrm(this);
        m_232->addWidget(m_216, 0);
        m_232->raiseWidget(0);
    } else {
        m_220 = new DMSCircleGuganFrm(this);
        m_232->addWidget(m_220, 1);
        m_232->raiseWidget(1);
    }
    m_224 = new QPushButton(tr("确定"), this, "EnterBtn");
    m_224->setGeometry(40, 172, 50, 21);
    m_224->setFont(QFont("times", 14, 50));
    m_228 = new QPushButton(tr("取消"), this, "CancelBtn");
    m_228->setGeometry(110, 172, 50, 21);
    m_228->setFont(QFont("times", 14, 50));
    connect(m_224, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_228, SIGNAL(clicked()), this, SLOT(reject()));
}

double DMSGuganFrm::getCurValIndex()
{
    if (m_192->currentItem() < 2)
        return m_228->currentItem();
    return m_228->currentText().toDouble();
}

double DMSGuganSetDlg::getCurValIndex()
{
    if (m_236 == 0)
        return m_216->getCurValIndex();
    return m_220->m_220->currentItem();
}

double DMSGuganFrm::getStepIndex()
{
    if (m_192->currentItem() < 2)
        return m_220->currentItem();
    return m_220->currentText().toDouble();
}

double DMSGuganSetDlg::getStepIndex()
{
    if (m_236 == 0)
        return m_216->getStepIndex();
    return m_220->m_212->currentItem();
}

double DMSGuganFrm::getMaxIndex()
{
    if (m_192->currentItem() < 2)
        return m_212->currentItem();
    return m_212->currentText().toDouble();
}

double DMSGuganSetDlg::getMaxIndex()
{
    if (m_236 == 0)
        return m_216->getMaxIndex();
    return m_220->m_204->currentItem();
}

double DMSGuganFrm::getMinIndex()
{
    if (m_192->currentItem() < 2)
        return m_204->currentItem();
    return m_204->currentText().toDouble();
}

double DMSGuganSetDlg::getMinIndex()
{
    if (m_236 == 0)
        return m_216->getMinIndex();
    return m_220->m_196->currentItem();
}

void DMSGuganFrm::SetMoveClicked(int)
{
    bool ok;
    QString str = m_204->currentText();
    m_264 = str.toDouble(&ok);
    str = m_212->currentText();
    m_272 = str.toDouble(&ok);
    str = m_220->currentText();
    m_280 = str.toDouble(&ok);
    str = m_228->currentText();
    m_288 = str.toDouble(&ok);
    m_304 = m_236->currentItem();
    roomclicked(m_264, m_272, m_280, m_288, m_304, 0);
}

void DMSGuganFrm::SetStepClicked(int)
{
    bool ok;
    QString str = m_204->currentText();
    m_264 = str.toDouble(&ok);
    str = m_212->currentText();
    m_272 = str.toDouble(&ok);
    str = m_220->currentText();
    m_280 = str.toDouble(&ok);
    str = m_228->currentText();
    m_288 = str.toDouble(&ok);
    double step = (m_272 - m_264) * 0.5;
    if (m_280 > step) {
        m_296 = step;
        SetStepCurrentItem(m_296);
        str = m_220->currentText();
        m_280 = str.toDouble(&ok);
    } else {
        m_296 = m_280;
    }
    m_304 = m_236->currentItem();
    roomclicked(m_264, m_272, m_280, m_288, m_304, 0);
}

void DMSGuganFrm::setStepIndex(double d2)
{
    double d;
    if (m_192->currentItem() < 2) {
        d = d2;
        m_220->setCurrentItem(dmsInt(d));
        SetStepClicked(dmsInt(d));
        return;
    }
    m_220->clear();
    m_220->insertItem(QString::number(d2, 'g'));
}

void DMSGuganSetDlg::setStepIndex(double d)
{
    if (m_236 == 0) {
        m_216->setStepIndex(d);
        return;
    }
    m_220->m_212->setCurrentItem(dmsInt(d));
}

void DMSGuganFrm::SetCurValClicked(int index)
{
    m_252 = index;
    if (m_252 < m_244)
        m_252 = m_244;
    if (m_252 > m_248)
        m_252 = m_248;
    m_204->setCurrentItem(m_244);
    m_212->setCurrentItem(m_248);
    m_228->setCurrentItem(m_252);
    bool ok;
    QString str = m_204->currentText();
    m_264 = str.toDouble(&ok);
    str = m_212->currentText();
    m_272 = str.toDouble(&ok);
    str = m_220->currentText();
    m_280 = str.toDouble(&ok);
    str = m_228->currentText();
    m_288 = str.toDouble(&ok);
    m_304 = m_236->currentItem();
    roomclicked(m_264, m_272, m_280, m_288, m_304, 0);
}

void DMSGuganFrm::setCurValIndex(double d2)
{
    double d;
    if (m_192->currentItem() < 2) {
        d = d2;
        m_228->setCurrentItem(dmsInt(d));
        SetCurValClicked(dmsInt(d));
        return;
    }
    m_228->clear();
    m_228->insertItem(QString::number(d2, 'g'));
}

void DMSGuganSetDlg::setCurValIndex(double d)
{
    if (m_236 == 0) {
        m_216->setCurValIndex(d);
        return;
    }
    m_220->m_220->setCurrentItem(dmsInt(d));
}

void DMSGuganFrm::SetRoom2Clicked(int index)
{
    m_248 = index;
    if (m_248 < 2)
        m_248 = 2;
    if (m_248 - m_244 < 2)
        m_244 = m_248 - 2;
    if (m_252 < m_244)
        m_252 = m_244;
    if (m_252 > m_248)
        m_252 = m_248;
    m_204->setCurrentItem(m_244);
    m_212->setCurrentItem(m_248);
    m_228->setCurrentItem(m_252);
    bool ok;
    QString str = m_204->currentText();
    m_264 = str.toDouble(&ok);
    str = m_212->currentText();
    m_272 = str.toDouble(&ok);
    str = m_220->currentText();
    m_280 = str.toDouble(&ok);
    str = m_228->currentText();
    m_288 = str.toDouble(&ok);
    double step = (m_272 - m_264) * 0.5;
    if (m_280 > step) {
        m_296 = step;
        SetStepCurrentItem(m_296);
        str = m_220->currentText();
        m_280 = str.toDouble(&ok);
    }
    m_304 = m_236->currentItem();
    roomclicked(m_264, m_272, m_280, m_288, m_304, 0);
}

void DMSGuganFrm::setMaxIndex(double d2)
{
    double d;
    if (m_192->currentItem() < 2) {
        d = d2;
        m_212->setCurrentItem(dmsInt(d));
        SetRoom2Clicked(dmsInt(d));
        return;
    }
    m_212->clear();
    m_212->insertItem(QString::number(d2, 'g'));
}

void DMSGuganSetDlg::setMaxIndex(double d)
{
    if (m_236 == 0) {
        m_216->setMaxIndex(d);
        return;
    }
    m_220->m_204->setCurrentItem(dmsInt(d));
}

void DMSGuganFrm::SetRoomClicked(int index)
{
    m_244 = index;
    if (m_244 > 78)
        m_244 = 78;
    if (m_248 - m_244 < 2)
        m_248 = m_244 + 2;
    if (m_252 < m_244)
        m_252 = m_244;
    if (m_252 > m_248)
        m_252 = m_248;
    m_204->setCurrentItem(m_244);
    m_212->setCurrentItem(m_248);
    m_228->setCurrentItem(m_252);
    bool ok;
    QString str = m_204->currentText();
    m_264 = str.toDouble(&ok);
    str = m_212->currentText();
    m_272 = str.toDouble(&ok);
    str = m_220->currentText();
    m_280 = str.toDouble(&ok);
    str = m_228->currentText();
    m_288 = str.toDouble(&ok);
    double step = (m_272 - m_264) * 0.5;
    if (m_280 > step) {
        m_296 = step;
        SetStepCurrentItem(m_296);
        str = m_220->currentText();
        m_280 = str.toDouble(&ok);
    }
    m_304 = m_236->currentItem();
    roomclicked(m_264, m_272, m_280, m_288, m_304, 0);
}

void DMSGuganFrm::setMinIndex(double d2)
{
    double d;
    if (m_192->currentItem() < 2) {
        d = d2;
        m_204->setCurrentItem(dmsInt(d));
        SetRoomClicked(dmsInt(d));
        return;
    }
    m_204->clear();
    m_204->insertItem(QString::number(d2, 'g'));
}

void DMSGuganSetDlg::setMinIndex(double d)
{
    if (m_236 == 0) {
        m_216->setMinIndex(d);
        return;
    }
    m_220->m_196->setCurrentItem(dmsInt(d));
}

void DMSGuganFrm::SetZoomClicked(int index)
{
    if (m_240 > 1) {
        m_244 = 0;
        m_248 = 20;
        m_252 = 10;
    }
    m_240 = index;
    qDebug("index=%d", index);
    if (index < 2) {
        InitRoom(true);
        SetMoveClicked(0);
        return;
    }
    m_204->clear();
    m_212->clear();
    m_220->clear();
    m_228->clear();
    DMSInput *input = new DMSInput("", "", this);
    QLabel *label = new QLabel("", input);
    label->setFixedSize(100, 100);
    label->move(20, 50);
    label->show();
    QString names[4] = { tr("从"), tr("到"), tr("步长"), tr("当前值") };
    double values[4];
    values[0] = values[1] = values[2] = values[3] = 100000.0;
    input->m_212->setMaxLength(5);
    bool cancelled = false;
    for (int i = 0; i < 4 && !cancelled; i++) {
        input->setCaption(tr("设置区间滑杆值 ") + names[i] + ":");
        QString str("");
        for (int j = 0; j < 4; j++) {
            QString name = names[j] + ":";
            QString value = values[j] == 100000.0 ? QString(" ") : QString::number(values[j]);
            str += name + value + "\n";
        }
        label->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
        while (true) {
            {
                QString text(i == 2 ? "" : "-");
                input->m_212->setText(text);
                DMSInput::result = text;
            }
            if (input->exec(true) != 1) {
                cancelled = true;
                break;
            }
            switch (i) {
            case 0:
                if (DMSInput::result.toDouble() < 99999.0)
                    break;
                QMessageBox::warning(0, tr("错误"), tr("输入值过大!"));
                continue;
            case 1:
                if (DMSInput::result.toDouble() > values[0])
                    break;
                QMessageBox::warning(0, tr("错误"), tr("输入值应大于") + QString::number(values[0]));
                continue;
            case 2:
                if (DMSInput::result.toDouble() > 0 && DMSInput::result.toDouble() <= values[1] - values[0])
                    break;
                QMessageBox::warning(0, tr("错误"), tr("输入值应在0～") + QString::number(values[1] - values[0]) + tr("之间。"));
                continue;
            default:
                if (DMSInput::result.toDouble() >= values[0] && DMSInput::result.toDouble() <= values[1])
                    break;
                QMessageBox::warning(0, tr("错误"), tr("输入值应在") + QString::number(values[0]) + tr("～") + QString::number(values[1]) + tr("之间。"));
                continue;
            }
            cancelled = false;
            break;
        }
        values[i] = DMSInput::result.toDouble();
    }
    delete input;
    if (cancelled) {
        values[0] = -20;
        values[1] = 20;
        values[2] = 1;
        values[3] = 0;
    }
    m_204->insertItem(QString::number(values[0]));
    m_212->insertItem(QString::number(values[1]));
    m_220->insertItem(QString::number(values[2]));
    m_228->insertItem(QString::number(values[3]));
    m_244 = 0;
    m_248 = 0;
    m_252 = 0;
    SetMoveClicked(0);
}
