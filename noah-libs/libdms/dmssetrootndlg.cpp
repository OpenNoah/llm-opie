// The dialog for the degree of a root.

#include "dmscolortable.h"
#include "dmsnames.h"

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
#include "dmsinput.h"
#include "dmssetrootndlg.h"
#include "nmqdialog.h"
#include "dmshostinit.h"

DMSSetRootNDlg::DMSSetRootNDlg(QWidget *parent, const char *name, bool ok, WFlags wFlags)
    : NMQDialog(parent, name, true)
{
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("复数开N次方根:"));
    setFont(QFont("times", 16, 50));
    setFixedSize(180, 90);
    iniUI();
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

void DMSSetRootNDlg::enterFuhao0Clicked()
{
    m_224->insert("0");
}

void DMSSetRootNDlg::enterFuhao1Clicked()
{
    m_224->insert("1");
}

void DMSSetRootNDlg::enterFuhao2Clicked()
{
    m_224->insert("2");
}

void DMSSetRootNDlg::enterFuhao3Clicked()
{
    m_224->insert("3");
}

void DMSSetRootNDlg::enterFuhao4Clicked()
{
    m_224->insert("4");
}

void DMSSetRootNDlg::enterFuhao5Clicked()
{
    m_224->insert("5");
}

void DMSSetRootNDlg::enterFuhao6Clicked()
{
    m_224->insert("6");
}

void DMSSetRootNDlg::enterFuhao7Clicked()
{
    m_224->insert("7");
}

void DMSSetRootNDlg::enterFuhao8Clicked()
{
    m_224->insert("8");
}

void DMSSetRootNDlg::enterFuhao9Clicked()
{
    m_224->insert("9");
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

void DMSSetRootNDlg::enterFuhaodelClicked()
{
    m_224->backspace();
}
