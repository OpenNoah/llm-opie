// Dialog: a conic by its equation.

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
#include <qregexp.h>
#include <qtextcodec.h>

#include "dmsfunctionconicdlg.h"
#include "dmsgiacfunction.h"
#include "dmsglobals.h"
#include "dmsvariables.h"
#include "nmqdialog.h"
#include <qdatetime.h>  // not needed; with it the compiler makes the same code as the vendor's

bool DMSFunctionConicDlg::eventFilter(QObject *obj, QEvent *e)
{
    if (e->type() == QEvent::MouseButtonRelease)
        m_228->setFocus();
    return QObject::eventFilter(obj, e);
}

void DMSFunctionConicDlg::enterFuhaodelClicked()
{
    m_228->backspace();
}

DMSFunctionConicDlg::~DMSFunctionConicDlg()
{
    qApp->removeEventFilter(this);
}

void DMSFunctionConicDlg::AddVar()
{
    m_328->insertItem("PI", 0);
    m_328->insertItem("e", 1);
    int n = variablelist.count();
    for (int i = 2; i < n + 2; i++) {
        DMSVariables *variable = variablelist.at(i - 2);
        DMSVariables *v = variable;
        m_328->insertItem(QTextCodec::codecForName("GBK")->toUnicode(QString(v->m_376).latin1()), i);
    }
}

void DMSFunctionConicDlg::enterBtnClicked()
{
    m_212 = QTextCodec::codecForName("GBK")->fromUnicode(m_228->text());
    int n = variablelist.count();
    QString str(m_212);
    for (int i = 0; i < n; i++)
        str = str.replace(QRegExp(QString(variablelist.at(i)->m_376)), "noahnoahnoah");
    str = str.replace(QRegExp("e"), "noahnoahnoah");
    if (DMSGiacFunction::TestFunctionConicStr((char *)str.latin1()))
        accept();
    else
        QMessageBox::warning(this, tr("警告"), tr("输入不是二次曲线方程"));
}

void DMSFunctionConicDlg::InputShuzhi(int n)
{
    m_228->insert(m_328->text(m_328->currentItem()));
    m_228->setFocus();
}

void DMSFunctionConicDlg::enterFuhaorkClicked()
{
    m_228->insert(")");
}

void DMSFunctionConicDlg::enterFuhaolkClicked()
{
    m_228->insert("(");
}

void DMSFunctionConicDlg::enterFuhaocfClicked()
{
    m_228->insert("^");
}

void DMSFunctionConicDlg::enterFuhaodivClicked()
{
    m_228->insert("/");
}

void DMSFunctionConicDlg::enterFuhaomulClicked()
{
    m_228->insert("*");
}

void DMSFunctionConicDlg::enterFuhaodecClicked()
{
    m_228->insert("-");
}

void DMSFunctionConicDlg::enterFuhaoaddClicked()
{
    m_228->insert("+");
}

void DMSFunctionConicDlg::enterFuhaoyClicked()
{
    m_228->insert("y");
}

void DMSFunctionConicDlg::enterFuhaoxClicked()
{
    m_228->insert("x");
}

void DMSFunctionConicDlg::enterFuhaodotClicked()
{
    m_228->insert(".");
}

void DMSFunctionConicDlg::enterFuhao9Clicked()
{
    m_228->insert("9");
}

void DMSFunctionConicDlg::enterFuhao8Clicked()
{
    m_228->insert("8");
}

void DMSFunctionConicDlg::enterFuhao7Clicked()
{
    m_228->insert("7");
}

void DMSFunctionConicDlg::enterFuhao6Clicked()
{
    m_228->insert("6");
}

void DMSFunctionConicDlg::enterFuhao5Clicked()
{
    m_228->insert("5");
}

void DMSFunctionConicDlg::enterFuhao4Clicked()
{
    m_228->insert("4");
}

void DMSFunctionConicDlg::enterFuhao3Clicked()
{
    m_228->insert("3");
}

void DMSFunctionConicDlg::enterFuhao2Clicked()
{
    m_228->insert("2");
}

void DMSFunctionConicDlg::enterFuhao1Clicked()
{
    m_228->insert("1");
}

void DMSFunctionConicDlg::enterFuhao0Clicked()
{
    m_228->insert("0");
}

void DMSFunctionConicDlg::InitFuhao()
{
    m_224 = new QLabel(tr("方程:"), this);
    m_228 = new QLineEdit(this);
    m_228->setText("");
    m_228->setMinimumWidth(200);
    m_228->setMaxLength(100);
    m_228->setInputMethodEnable(false);
    m_320 = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("="), this);
    m_324 = new QLineEdit(this);
    m_324->setText("0");
    m_324->setReadOnly(true);
    m_324->setMaximumWidth(40);
    m_216 = new QPushButton(tr("确定"), this, "EnterBtn");
    m_216->setFixedSize(50, 21);
    m_216->setFont(QFont("times", 14, 50));
    m_220 = new QPushButton(tr("取消"), this, "CancelBtn");
    m_220->setFixedSize(50, 21);
    m_220->setFont(QFont("times", 14, 50));
    m_232 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("0"), this, "Fuhao0");
    m_232->setFixedSize(21, 21);
    m_236 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("1"), this, "Fuhao1");
    m_236->setFixedSize(21, 21);
    m_240 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("2"), this, "Fuhao2");
    m_240->setFixedSize(21, 21);
    m_244 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("3"), this, "Fuhao3");
    m_244->setFixedSize(21, 21);
    m_248 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("4"), this, "Fuhao4");
    m_248->setFixedSize(21, 21);
    m_252 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("5"), this, "Fuhao5");
    m_252->setFixedSize(21, 21);
    m_256 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("6"), this, "Fuhao6");
    m_256->setFixedSize(21, 21);
    m_260 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("7"), this, "Fuhao7");
    m_260->setFixedSize(21, 21);
    m_264 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("8"), this, "Fuhao8");
    m_264->setFixedSize(21, 21);
    m_268 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("9"), this, "Fuhaod");
    m_268->setFixedSize(21, 21);
    m_272 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("←"), this, "Fuhaodel");
    m_272->setFixedSize(92, 21);
    m_288 = new QPushButton("+", this, "Fuhaoadd");
    m_288->setFixedSize(21, 21);
    m_304 = new QPushButton("^", this, "Fuhaocf");
    m_304->setFixedSize(21, 21);
    m_292 = new QPushButton("-", this, "Fuhaodec");
    m_292->setFixedSize(21, 21);
    m_308 = new QPushButton("(", this, "Fuhaolk");
    m_308->setFixedSize(21, 21);
    m_296 = new QPushButton("*", this, "Fuhaomul");
    m_296->setFixedSize(21, 21);
    m_312 = new QPushButton(")", this, "Fuhaork");
    m_312->setFixedSize(21, 21);
    m_276 = new QPushButton(".", this, "Fuhaodot");
    m_276->setFixedSize(21, 21);
    m_280 = new QPushButton("x", this, "Fuhaox");
    m_280->setFixedSize(21, 21);
    m_284 = new QPushButton("y", this, "Fuhaoy");
    m_284->setFixedSize(21, 21);
    m_300 = new QPushButton("/", this, "Fuhaodiv");
    m_300->setFixedSize(21, 21);
    m_316 = new QLabel(tr("常量:"), this);
    m_328 = new QComboBox(false, this);
    m_328->setEditable(false);
    AddVar();
    connect(m_232, SIGNAL(clicked()), this, SLOT(enterFuhao0Clicked()));
    connect(m_236, SIGNAL(clicked()), this, SLOT(enterFuhao1Clicked()));
    connect(m_240, SIGNAL(clicked()), this, SLOT(enterFuhao2Clicked()));
    connect(m_244, SIGNAL(clicked()), this, SLOT(enterFuhao3Clicked()));
    connect(m_248, SIGNAL(clicked()), this, SLOT(enterFuhao4Clicked()));
    connect(m_252, SIGNAL(clicked()), this, SLOT(enterFuhao5Clicked()));
    connect(m_256, SIGNAL(clicked()), this, SLOT(enterFuhao6Clicked()));
    connect(m_260, SIGNAL(clicked()), this, SLOT(enterFuhao7Clicked()));
    connect(m_264, SIGNAL(clicked()), this, SLOT(enterFuhao8Clicked()));
    connect(m_268, SIGNAL(clicked()), this, SLOT(enterFuhao9Clicked()));
    connect(m_276, SIGNAL(clicked()), this, SLOT(enterFuhaodotClicked()));
    connect(m_280, SIGNAL(clicked()), this, SLOT(enterFuhaoxClicked()));
    connect(m_284, SIGNAL(clicked()), this, SLOT(enterFuhaoyClicked()));
    connect(m_288, SIGNAL(clicked()), this, SLOT(enterFuhaoaddClicked()));
    connect(m_292, SIGNAL(clicked()), this, SLOT(enterFuhaodecClicked()));
    connect(m_296, SIGNAL(clicked()), this, SLOT(enterFuhaomulClicked()));
    connect(m_300, SIGNAL(clicked()), this, SLOT(enterFuhaodivClicked()));
    connect(m_304, SIGNAL(clicked()), this, SLOT(enterFuhaocfClicked()));
    connect(m_308, SIGNAL(clicked()), this, SLOT(enterFuhaolkClicked()));
    connect(m_312, SIGNAL(clicked()), this, SLOT(enterFuhaorkClicked()));
    connect(m_272, SIGNAL(clicked()), this, SLOT(enterFuhaodelClicked()));
    connect(m_328, SIGNAL(activated(int)), this, SLOT(InputShuzhi(int)));
    connect(m_216, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_220, SIGNAL(clicked()), this, SLOT(reject()));
}

void DMSFunctionConicDlg::iniUI()
{
    InitFuhao();
    QBoxLayout *layout = new QHBoxLayout();
    layout->addSpacing(10);
    layout->addWidget(m_224);
    layout->addWidget(m_228);
    layout->addWidget(m_320);
    layout->addWidget(m_324);
    layout->addStretch();
    QBoxLayout *layout2 = new QHBoxLayout();
    layout2->addSpacing(5);
    layout2->addWidget(m_260);
    layout2->addWidget(m_264);
    layout2->addWidget(m_268);
    layout2->addWidget(m_288);
    layout2->addWidget(m_304);
    layout2->addStretch();
    QBoxLayout *layout3 = new QHBoxLayout();
    layout3->addSpacing(5);
    layout3->addWidget(m_248);
    layout3->addWidget(m_252);
    layout3->addWidget(m_256);
    layout3->addWidget(m_292);
    layout3->addWidget(m_308);
    layout3->addStretch();
    QBoxLayout *layout4 = new QHBoxLayout();
    layout4->addSpacing(5);
    layout4->addWidget(m_236);
    layout4->addWidget(m_240);
    layout4->addWidget(m_244);
    layout4->addWidget(m_296);
    layout4->addWidget(m_312);
    layout4->addStretch();
    QBoxLayout *layout5 = new QHBoxLayout();
    layout5->addSpacing(5);
    layout5->addWidget(m_232);
    layout5->addWidget(m_276);
    layout5->addWidget(m_280);
    layout5->addWidget(m_300);
    layout5->addWidget(m_284);
    layout5->addStretch();
    QBoxLayout *layout6 = new QHBoxLayout();
    layout6->addStretch();
    layout6->addWidget(m_272);
    layout6->addStretch();
    QBoxLayout *layout7 = new QVBoxLayout();
    layout7->addSpacing(5);
    layout7->addLayout(layout2);
    layout7->addSpacing(5);
    layout7->addLayout(layout3);
    layout7->addSpacing(5);
    layout7->addLayout(layout4);
    layout7->addSpacing(5);
    layout7->addLayout(layout5);
    layout7->addSpacing(5);
    layout7->addLayout(layout6);
    layout7->addStretch();
    QHBoxLayout *hbox = new QHBoxLayout();
    layout2 = new QHBoxLayout();
    layout2->addWidget(m_316);
    layout2->addSpacing(10);
    layout2->addWidget(m_328);
    layout2->addStretch();
    layout3 = new QVBoxLayout();
    layout3->addStretch();
    layout3->addLayout(hbox);
    layout3->addSpacing(10);
    layout3->addLayout(layout2);
    layout3->addSpacing(20);
    layout2 = new QHBoxLayout();
    layout2->addSpacing(10);
    layout2->addLayout(layout7);
    layout2->addStretch();
    layout2->addLayout(layout3);
    layout2->addSpacing(10);
    layout2->addStretch();
    layout3 = new QHBoxLayout();
    layout3->addStretch();
    layout3->addWidget(m_216);
    layout3->addStretch();
    layout3->addWidget(m_220);
    layout3->addStretch();
    layout4 = new QVBoxLayout(this);
    layout4->addSpacing(10);
    layout4->addLayout(layout);
    layout4->addSpacing(5);
    layout4->addLayout(layout2);
    layout4->addSpacing(5);
    layout4->addLayout(layout3);
    layout4->addSpacing(5);
    layout4->addStretch();
}

DMSFunctionConicDlg::DMSFunctionConicDlg(QWidget *parent, const char *name, bool ok, WFlags wFlags)
    : NMQDialog(parent, name, true)
{
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("方程二次曲线"));
    setFont(QFont("times", 16, 50));
    setFixedSize(gScreenWidth, gScreenHeight - 10);
    m_212 = "";
    qApp->installEventFilter(this);
    iniUI();
    if (gScreenWidth == 320) {
        showMaximized();
        return;
    }
    setFixedSize(320, 220);
    move((gScreenWidth - 320) / 2, (gScreenHeight - 240) / 2);
}
