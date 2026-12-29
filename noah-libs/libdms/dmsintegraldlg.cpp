// Dialog: integral of a function, by one of four methods.

#include "dmscolortable.h"
#include "dmsnames.h"
#include <iostream>     // vendor: not used

#include <qapplication.h>
#include <qcombobox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qtextcodec.h>

#include "dmsglobals.h"
#include "dmsintegraldlg.h"
#include "dmsvariables.h"
#include "nmqdialog.h"

double precisionIArray111[12] = {
    0.1, 0.01, 0.001, 0.0001, 1e-05, 1e-06, 1e-07, 1e-08, 1e-09, 1e-10, 1e-11, 1e-12
};
QString precisionSArray111[3] = {
    QObject::tr("定积分"), QObject::tr("达布上和"), QObject::tr("达布下和")
};

void DMSIntegralDlg::InputMethord(int n)
{
    m_384 = n;
}

bool DMSIntegralDlg::eventFilter(QObject *obj, QEvent *e)
{
    if (e->type() == QEvent::MouseButtonRelease) {
        if (!m_224->hasFocus()) {
            if (!m_364->hasFocus()) {
                if (!m_372->hasFocus()) {
                    if (m_380->hasFocus())
                        m_312 = m_380;
                } else {
                    m_312 = m_372;
                }
            } else {
                m_312 = m_364;
            }
        } else {
            m_312 = m_224;
        }
    }
    return QObject::eventFilter(obj, e);
}

void DMSIntegralDlg::enterFuhaodelClicked()
{
    m_312->backspace();
}

void DMSIntegralDlg::enterBtnClicked()
{
    QString str(m_224->text());
    QString str2("");
    str = QTextCodec::codecForName("GBK")->fromUnicode(str);
    int n = ReplaceVariables(m_308, QString(str), str2);
    if (n != 0) {
        n = TestFunction(m_308.latin1());
        if (n == 0) {
            QMessageBox::warning(0, tr("警告"), tr("表达式输入不合法。"));
            return;
        } else if (n == 3) {
            QMessageBox::warning(0, tr("警告"), tr("表达式为空。"));
            return;
        } else if (n == 4) {
            QMessageBox::warning(0, tr("警告"), tr("输入的数字不能超过100000!"));
            return;
        }
    }
    m_316 = QTextCodec::codecForName("GBK")->fromUnicode(m_364->text());
    n = TestFunction(m_316.latin1());
    if (n == 0) {
        QMessageBox::warning(0, tr("警告"), tr("下限表达式输入不合法。"));
        return;
    } else if (n == 3) {
        QMessageBox::warning(0, tr("警告"), tr("下限表达式为空。"));
        return;
    } else if (n == 4) {
        QMessageBox::warning(0, tr("警告"), tr("下限输入的数字不能超过100000!"));
        return;
    }
    m_320 = QTextCodec::codecForName("GBK")->fromUnicode(m_372->text());
    n = TestFunction(m_320.latin1());
    if (n == 0) {
        QMessageBox::warning(0, tr("警告"), tr("上限表达式输入不合法。"));
        return;
    } else if (n == 3) {
        QMessageBox::warning(0, tr("警告"), tr("上限表达式为空。"));
        return;
    } else if (n == 4) {
        QMessageBox::warning(0, tr("警告"), tr("上限输入的数字不能超过100000!"));
        return;
    }
    m_324 = QTextCodec::codecForName("GBK")->fromUnicode(m_380->text());
    QString str3;
    n = ReplaceVariables(str3, QString(m_324), str2);
    if (n != 0) {
        n = TestFunction(str3.latin1());
        if (n == 0) {
            QMessageBox::warning(0, tr("警告"), tr("段数输入不合法。"));
            return;
        } else if (n == 3) {
            QMessageBox::warning(0, tr("警告"), tr("段数表达式为空。"));
            return;
        } else if (n == 4) {
            QMessageBox::warning(0, tr("警告"), tr("段数输入的数字不能超过100000!"));
            return;
        }
    }
    m_308 = QTextCodec::codecForName("GBK")->fromUnicode(m_224->text());
    accept();
}

void DMSIntegralDlg::enterFuhaorkClicked()
{
    m_312->insert(")");
}

void DMSIntegralDlg::enterFuhaolkClicked()
{
    m_312->insert("(");
}

void DMSIntegralDlg::enterFuhaocfClicked()
{
    m_312->insert("^");
}

void DMSIntegralDlg::enterFuhaodivClicked()
{
    m_312->insert("/");
}

void DMSIntegralDlg::enterFuhaomulClicked()
{
    m_312->insert("*");
}

void DMSIntegralDlg::enterFuhaodecClicked()
{
    m_312->insert("-");
}

void DMSIntegralDlg::enterFuhaoaddClicked()
{
    m_312->insert("+");
}

void DMSIntegralDlg::enterFuhaoxClicked()
{
    m_224->insert("x");
}

void DMSIntegralDlg::enterFuhaodotClicked()
{
    m_312->insert(".");
}

void DMSIntegralDlg::enterFuhao9Clicked()
{
    m_312->insert("9");
}

int DMSIntegralDlg::isInputSuitable()
{
    if (m_312 == m_224)
        return 1;
    QMessageBox::warning(this, tr("警告"), tr("输入不合法"));
    return 0;
}

void DMSIntegralDlg::InputShuzhi(int)
{
    if (m_356->currentItem() == 0 || m_356->currentItem() == 1 || m_312 == m_380) {
        m_312->insert(m_356->text(m_356->currentItem()));
        m_312->setFocus();
    } else {
        if (!isInputSuitable())
            return;
        m_224->insert(m_356->text(m_356->currentItem()));
        m_224->setFocus();
    }
}

void DMSIntegralDlg::InputFunction(int n)
{
    if (isInputSuitable() == 0)
        return;
    m_224->insert(sFunction[n]);
    m_224->cursorLeft(false);
    m_224->setFocus();
}

void DMSIntegralDlg::AddVar()
{
    m_356->insertItem("PI", 0);
    m_356->insertItem("e", 1);
    int n = variablelist.count();
    for (int i = 2; i < n + 2; i++) {
        DMSVariables *v = variablelist.at(i - 2);
        m_356->insertItem(QTextCodec::codecForName("GBK")->toUnicode(QString(v->m_376).latin1()), i);
    }
}

DMSIntegralDlg::~DMSIntegralDlg()
{
    qApp->removeEventFilter(this);
}

void DMSIntegralDlg::enterFuhao8Clicked()
{
    m_312->insert("8");
}

void DMSIntegralDlg::enterFuhao7Clicked()
{
    m_312->insert("7");
}

void DMSIntegralDlg::enterFuhao6Clicked()
{
    m_312->insert("6");
}

void DMSIntegralDlg::enterFuhao5Clicked()
{
    m_312->insert("5");
}

void DMSIntegralDlg::enterFuhao4Clicked()
{
    m_312->insert("4");
}

void DMSIntegralDlg::enterFuhao3Clicked()
{
    m_312->insert("3");
}

void DMSIntegralDlg::enterFuhao2Clicked()
{
    m_312->insert("2");
}

void DMSIntegralDlg::enterFuhao1Clicked()
{
    m_312->insert("1");
}

void DMSIntegralDlg::enterFuhao0Clicked()
{
    m_312->insert("0");
}

void DMSIntegralDlg::InitFuhao()
{
    m_224 = new QLineEdit(this);
    m_224->setText("");
    m_224->setMinimumWidth(200);
    m_224->setMaxLength(100);
    m_224->setInputMethodEnable(false);
    m_340 = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("="), this);
    m_352 = new QLineEdit(this);
    m_352->setText("  y");
    m_352->setReadOnly(true);
    m_352->setMaximumWidth(40);
    m_360 = new QLabel(tr("下限"), this);
    m_364 = new QLineEdit(this);
    m_364->setText("-4");
    m_364->setInputMethodEnable(false);
    m_368 = new QLabel(tr("上限"), this);
    m_372 = new QLineEdit(this);
    m_372->setText("4");
    m_372->setInputMethodEnable(false);
    m_376 = new QLabel(tr("段数"), this);
    m_380 = new QLineEdit(this);
    m_380->setText("50");
    m_380->setInputMethodEnable(false);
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
    m_280 = new QPushButton("+", this, "Fuhaoadd");
    m_280->setFixedSize(21, 21);
    m_296 = new QPushButton("^", this, "Fuhaocf");
    m_296->setFixedSize(21, 21);
    m_284 = new QPushButton("-", this, "Fuhaodec");
    m_284->setFixedSize(21, 21);
    m_300 = new QPushButton("(", this, "Fuhaolk");
    m_300->setFixedSize(21, 21);
    m_288 = new QPushButton("*", this, "Fuhaomul");
    m_288->setFixedSize(21, 21);
    m_304 = new QPushButton(")", this, "Fuhaork");
    m_304->setFixedSize(21, 21);
    m_272 = new QPushButton(".", this, "Fuhaodot");
    m_272->setFixedSize(21, 21);
    m_276 = new QPushButton("x", this, "Fuhaox");
    m_276->setFixedSize(21, 21);
    m_292 = new QPushButton("/", this, "Fuhaodiv");
    m_292->setFixedSize(21, 21);
    m_344 = new QLabel(tr("方法:"), this);
    m_348 = new QComboBox(false, this);
    m_348->setEditable(false);
    for (int n = 0; n != 3; ++n)
        m_348->insertItem(tr(precisionSArray111[n].latin1()), n);
    m_328 = new QLabel(tr("函数:"), this);
    m_332 = new QComboBox(false, this);
    for (int n = 0; n != 13; ++n)
        m_332->insertItem(sFunction[n], n);
    m_332->setMaxCount(12);
    m_332->setCurrentItem(0);
    m_336 = new QLabel(tr("常量:"), this);
    m_356 = new QComboBox(false, this);
    m_356->setEditable(false);
    AddVar();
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
    connect(m_272, SIGNAL(clicked()), this, SLOT(enterFuhaodotClicked()));
    connect(m_276, SIGNAL(clicked()), this, SLOT(enterFuhaoxClicked()));
    connect(m_280, SIGNAL(clicked()), this, SLOT(enterFuhaoaddClicked()));
    connect(m_284, SIGNAL(clicked()), this, SLOT(enterFuhaodecClicked()));
    connect(m_288, SIGNAL(clicked()), this, SLOT(enterFuhaomulClicked()));
    connect(m_292, SIGNAL(clicked()), this, SLOT(enterFuhaodivClicked()));
    connect(m_296, SIGNAL(clicked()), this, SLOT(enterFuhaocfClicked()));
    connect(m_300, SIGNAL(clicked()), this, SLOT(enterFuhaolkClicked()));
    connect(m_304, SIGNAL(clicked()), this, SLOT(enterFuhaorkClicked()));
    connect(m_268, SIGNAL(clicked()), this, SLOT(enterFuhaodelClicked()));
    connect(m_348, SIGNAL(activated(int)), this, SLOT(InputMethord(int)));
    connect(m_332, SIGNAL(activated(int)), this, SLOT(InputFunction(int)));
    connect(m_356, SIGNAL(activated(int)), this, SLOT(InputShuzhi(int)));
    connect(m_212, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_216, SIGNAL(clicked()), this, SLOT(reject()));
}

void DMSIntegralDlg::iniUI()
{
    InitFuhao();
    QBoxLayout *layout = new QHBoxLayout();
    layout->addSpacing(5);
    layout->addWidget(m_352);
    layout->addWidget(m_340);
    layout->addWidget(m_224);
    layout->addSpacing(5);
    QBoxLayout *layout2 = new QHBoxLayout();
    layout2->addSpacing(10);
    layout2->addWidget(m_360);
    layout2->addSpacing(5);
    layout2->addWidget(m_364);
    layout2->addSpacing(10);
    layout2->addWidget(m_368);
    layout2->addSpacing(5);
    layout2->addWidget(m_372);
    layout2->addSpacing(10);
    layout2->addWidget(m_376);
    layout2->addSpacing(5);
    layout2->addWidget(m_380);
    layout2->addStretch();
    layout2->addSpacing(10);
    QBoxLayout *layout3 = new QHBoxLayout();
    layout3->addWidget(m_256);
    layout3->addWidget(m_260);
    layout3->addWidget(m_264);
    layout3->addWidget(m_280);
    layout3->addWidget(m_296);
    QBoxLayout *layout4 = new QHBoxLayout();
    layout4->addWidget(m_244);
    layout4->addWidget(m_248);
    layout4->addWidget(m_252);
    layout4->addWidget(m_284);
    layout4->addWidget(m_300);
    QBoxLayout *layout5 = new QHBoxLayout();
    layout5->addWidget(m_232);
    layout5->addWidget(m_236);
    layout5->addWidget(m_240);
    layout5->addWidget(m_288);
    layout5->addWidget(m_304);
    QBoxLayout *layout6 = new QHBoxLayout();
    layout6->addWidget(m_228);
    layout6->addWidget(m_272);
    layout6->addWidget(m_276);
    layout6->addWidget(m_292);
    layout6->addWidget(m_268);
    QBoxLayout *layout7 = new QVBoxLayout();
    layout7->addLayout(layout3);
    layout7->addSpacing(5);
    layout7->addLayout(layout4);
    layout7->addSpacing(5);
    layout7->addLayout(layout5);
    layout7->addSpacing(5);
    layout7->addLayout(layout6);
    layout7->addStretch();
    layout3 = new QHBoxLayout();
    layout3->addWidget(m_336);
    layout3->addSpacing(5);
    layout3->addWidget(m_356);
    layout3->addStretch();
    layout4 = new QHBoxLayout();
    layout4->addWidget(m_328);
    layout4->addSpacing(5);
    layout4->addWidget(m_332);
    layout4->addStretch();
    layout5 = new QHBoxLayout();
    layout5->addWidget(m_344);
    layout5->addSpacing(5);
    layout5->addWidget(m_348);
    layout5->addSpacing(5);
    layout5->addStretch();
    layout6 = new QVBoxLayout();
    layout6->addLayout(layout3);
    layout6->addSpacing(5);
    layout6->addLayout(layout4);
    layout6->addSpacing(5);
    layout6->addLayout(layout5);
    layout6->addStretch();
    layout3 = new QHBoxLayout();
    layout3->addSpacing(20);
    layout3->addLayout(layout7);
    layout3->addSpacing(50);
    layout3->addLayout(layout6);
    layout3->addSpacing(10);
    layout4 = new QHBoxLayout();
    layout4->addStretch();
    layout4->addWidget(m_212);
    layout4->addStretch();
    layout4->addWidget(m_216);
    layout4->addStretch();
    layout5 = new QVBoxLayout(this);
    layout5->addSpacing(5);
    layout5->addLayout(layout);
    layout5->addSpacing(5);
    layout5->addLayout(layout2);
    layout5->addSpacing(5);
    layout5->addLayout(layout3);
    layout5->addSpacing(5);
    layout5->addLayout(layout4);
    layout5->addSpacing(5);
    layout5->addStretch();
}

DMSIntegralDlg::DMSIntegralDlg(QWidget *parent, const char *name, bool ok, WFlags wFlags)
    : NMQDialog(parent, name, true)
{
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("函数需在区间内连续可积"));
    setFont(QFont("times", 16, 50));
    setFixedSize(gScreenWidth, gScreenHeight - 10);
    m_308 = "";
    qApp->installEventFilter(this);
    iniUI();
    m_384 = (int)precisionIArray111[0];
    m_312 = m_224;
    if (gScreenWidth == 320) {
        showMaximized();
    } else {
        setFixedSize(320, 220);
        move((gScreenWidth - 320) / 2, (gScreenHeight - 240) / 2);
    }
}
