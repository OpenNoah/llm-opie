// Dialog: root of a function by bisection.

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

#include "dmsbinarysolvefunctiondlg.h"
#include "dmsglobals.h"
#include "dmsvariables.h"
#include "nmqdialog.h"

QString sFunction[15] = {
    "sin()", "cos()", "tan()", "asin()", "acos()", "atan()", "abs()", "sqrt()", "ln()", "lg()", "sgn()", "exp()", "floor()", "ceil()", "exp()"
};
double precisionIArray[12] = {
    0.1, 0.01, 0.001, 0.0001, 1e-05, 1e-06, 1e-07, 1e-08, 1e-09, 1e-10, 1e-11, 1e-12
};
QString precisionSArray[12] = {
    "1e-1", "1e-2", "1e-3", "1e-4", "1e-5", "1e-6", "1e-7", "1e-8", "1e-9", "1e-10", "1e-11", "1e-12"
};

void DMSBinarySolveFunctionDlg::enterFuhaodivClicked()
{
    m_312->insert("/");
}

void DMSBinarySolveFunctionDlg::enterFuhaocfClicked()
{
    m_312->insert("^");
}

void DMSBinarySolveFunctionDlg::enterFuhaolkClicked()
{
    m_312->insert("(");
}

void DMSBinarySolveFunctionDlg::enterFuhaorkClicked()
{
    m_312->insert(")");
}

void DMSBinarySolveFunctionDlg::InputShuzhi(int n2)
{
    int n = m_352->currentItem();
    if (n == 0 || (n = m_352->currentItem(), n == 1)) {
        m_312->insert(m_352->text(m_352->currentItem()));
        m_312->setFocus();
    } else if (isInputSuitable() != 0) {
        m_224->insert(m_352->text(m_352->currentItem()));
        m_224->setFocus();
    }
}

void DMSBinarySolveFunctionDlg::enterBtnClicked()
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
    m_316 = QTextCodec::codecForName("GBK")->fromUnicode(m_360->text());
    n = TestFunction(m_316.latin1());
    if (n == 0) {
        QMessageBox::warning(0, tr("警告"), tr("左区间表达式输入不合法。"));
    } else if (n == 3) {
        QMessageBox::warning(0, tr("警告"), tr("左区间表达式为空。"));
    } else if (n == 4) {
        QMessageBox::warning(0, tr("警告"), tr("左区间输入的数字不能超过100000!"));
    } else {
        m_320 = QTextCodec::codecForName("GBK")->fromUnicode(m_368->text());
        n = TestFunction(m_320.latin1());
        if (n == 0) {
            QMessageBox::warning(0, tr("警告"), tr("右区间表达式输入不合法。"));
        } else if (n == 3) {
            QMessageBox::warning(0, tr("警告"), tr("右区间表达式为空。"));
        } else if (n == 4) {
            QMessageBox::warning(0, tr("警告"), tr("右区间输入的数字不能超过100000!"));
        } else {
            m_308 = QTextCodec::codecForName("GBK")->fromUnicode(m_224->text());
            accept();
        }
    }
}

DMSBinarySolveFunctionDlg::DMSBinarySolveFunctionDlg(QWidget *parent, const char *name, bool ok, WFlags wFlags)
    : NMQDialog(parent, name, true)
{
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("函数要在区间内连续,在区间端点异号"));
    setFont(QFont("times", 16, 50));
    setFixedSize(gScreenWidth, gScreenHeight - 10);
    m_308 = "";
    qApp->installEventFilter(this);
    iniUI();
    m_376 = precisionIArray[0];
    m_312 = m_224;
    if (gScreenWidth == 320) {
        showMaximized();
    } else {
        setFixedSize(320, 220);
        move((gScreenWidth - 320) / 2, (gScreenHeight - 240) / 2);
    }
}

void DMSBinarySolveFunctionDlg::iniUI()
{
    InitFuhao();
    QBoxLayout *layout = new QHBoxLayout();
    layout->addSpacing(5);
    layout->addWidget(m_348);
    layout->addWidget(m_336);
    layout->addWidget(m_224);
    layout->addSpacing(5);
    QBoxLayout *layout2 = new QHBoxLayout();
    layout2->addSpacing(10);
    layout2->addWidget(m_356);
    layout2->addSpacing(5);
    layout2->addWidget(m_360);
    layout2->addSpacing(30);
    layout2->addWidget(m_364);
    layout2->addSpacing(5);
    layout2->addWidget(m_368);
    layout2->addStretch();
    layout2->addSpacing(10);
    QBoxLayout *layout3 = new QHBoxLayout();
    layout3->addWidget(m_256);
    layout3->addWidget(m_260);
    layout3->addWidget(m_264);
    layout3->addWidget(m_292);
    layout3->addWidget(m_296);
    QBoxLayout *layout4 = new QHBoxLayout();
    layout4->addWidget(m_244);
    layout4->addWidget(m_248);
    layout4->addWidget(m_252);
    layout4->addWidget(m_288);
    layout4->addWidget(m_300);
    QBoxLayout *layout5 = new QHBoxLayout();
    layout5->addWidget(m_232);
    layout5->addWidget(m_236);
    layout5->addWidget(m_240);
    layout5->addWidget(m_284);
    layout5->addWidget(m_304);
    QBoxLayout *layout6 = new QHBoxLayout();
    layout6->addWidget(m_228);
    layout6->addWidget(m_276);
    layout6->addWidget(m_272);
    layout6->addWidget(m_280);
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
    layout3->addWidget(m_332);
    layout3->addSpacing(5);
    layout3->addWidget(m_352);
    layout3->addStretch();
    layout4 = new QHBoxLayout();
    layout4->addWidget(m_324);
    layout4->addSpacing(5);
    layout4->addWidget(m_328);
    layout4->addStretch();
    layout5 = new QHBoxLayout();
    layout5->addWidget(m_340);
    layout5->addSpacing(5);
    layout5->addWidget(m_344);
    layout5->addStretch();
    layout6 = new QVBoxLayout();
    layout6->addLayout(layout3);
    layout6->addSpacing(5);
    layout6->addLayout(layout5);
    layout6->addSpacing(5);
    layout6->addLayout(layout4);
    layout6->addStretch();
    layout3 = new QHBoxLayout();
    layout3->addSpacing(20);
    layout3->addLayout(layout7);
    layout3->addSpacing(60);
    layout3->addLayout(layout6);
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

void DMSBinarySolveFunctionDlg::InitFuhao()
{
    m_224 = new QLineEdit(this);
    m_224->setText("");
    m_224->setMinimumWidth(200);
    m_224->setMaxLength(100);
    m_224->setInputMethodEnable(false);
    m_336 = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("="), this);
    m_348 = new QLineEdit(this);
    m_348->setText("f(x)");
    m_348->setReadOnly(true);
    m_348->setMaximumWidth(40);
    m_348->setInputMethodEnable(false);
    m_356 = new QLabel(tr("左区间"), this);
    m_360 = new QLineEdit(this);
    m_360->setText("-4");
    m_360->setInputMethodEnable(false);
    m_364 = new QLabel(tr("右区间"), this);
    m_368 = new QLineEdit(this);
    m_368->setText("4");
    m_368->setInputMethodEnable(false);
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
    m_340 = new QLabel(tr("精度:"), this);
    m_344 = new QComboBox(false, this);
    m_344->setEditable(false);
    for (int n = 0; n != 12; ++n)
        m_344->insertItem(QTextCodec::codecForName("GBK")->toUnicode(precisionSArray[n].latin1()), n);
    m_344->setCurrentItem(1);
    m_324 = new QLabel(tr("函数:"), this);
    m_328 = new QComboBox(false, this);
    for (int n = 0; n != 13; ++n)
        m_328->insertItem(sFunction[n], n);
    m_328->setMaxCount(12);
    m_328->setCurrentItem(0);
    m_332 = new QLabel(tr("常量:"), this);
    m_352 = new QComboBox(false, this);
    m_352->setEditable(false);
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
    connect(m_344, SIGNAL(activated(int)), this, SLOT(InputPrecision(int)));
    connect(m_328, SIGNAL(activated(int)), this, SLOT(InputFunction(int)));
    connect(m_352, SIGNAL(activated(int)), this, SLOT(InputShuzhi(int)));
    connect(m_212, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_216, SIGNAL(clicked()), this, SLOT(reject()));
}

DMSBinarySolveFunctionDlg::~DMSBinarySolveFunctionDlg()
{
    qApp->removeEventFilter(this);
}

void DMSBinarySolveFunctionDlg::enterFuhao0Clicked()
{
    m_312->insert("0");
}

void DMSBinarySolveFunctionDlg::enterFuhao1Clicked()
{
    m_312->insert("1");
}

void DMSBinarySolveFunctionDlg::enterFuhao2Clicked()
{
    m_312->insert("2");
}

void DMSBinarySolveFunctionDlg::enterFuhao3Clicked()
{
    m_312->insert("3");
}

void DMSBinarySolveFunctionDlg::enterFuhao4Clicked()
{
    m_312->insert("4");
}

void DMSBinarySolveFunctionDlg::enterFuhao5Clicked()
{
    m_312->insert("5");
}

void DMSBinarySolveFunctionDlg::enterFuhao6Clicked()
{
    m_312->insert("6");
}

void DMSBinarySolveFunctionDlg::enterFuhao7Clicked()
{
    m_312->insert("7");
}

void DMSBinarySolveFunctionDlg::enterFuhao8Clicked()
{
    m_312->insert("8");
}

void DMSBinarySolveFunctionDlg::enterFuhao9Clicked()
{
    m_312->insert("9");
}

void DMSBinarySolveFunctionDlg::enterFuhaodotClicked()
{
    m_312->insert(".");
}

void DMSBinarySolveFunctionDlg::enterFuhaoxClicked()
{
    m_224->insert("x");
}

void DMSBinarySolveFunctionDlg::enterFuhaoaddClicked()
{
    m_312->insert("+");
}

void DMSBinarySolveFunctionDlg::enterFuhaodecClicked()
{
    m_312->insert("-");
}

void DMSBinarySolveFunctionDlg::AddVar()
{
    m_352->insertItem("PI", 0);
    m_352->insertItem("e", 1);
    int n = variablelist.count();
    for (int i = 2; i < n + 2; i++) {
        DMSVariables *v = variablelist.at(i - 2);
        m_352->insertItem(QTextCodec::codecForName("GBK")->toUnicode(QString(v->m_376).latin1()), i);
    }
}

void DMSBinarySolveFunctionDlg::InputFunction(int n)
{
    if (isInputSuitable() == 0)
        return;
    m_224->insert(sFunction[n]);
    m_224->cursorLeft(false);
    m_224->setFocus();
}

int DMSBinarySolveFunctionDlg::isInputSuitable()
{
    if (m_312 == m_224)
        return 1;
    QMessageBox::warning(this, tr("警告"), tr("输入不合法。"));
    return 0;
}

void DMSBinarySolveFunctionDlg::enterFuhaodelClicked()
{
    m_312->backspace();
}

void DMSBinarySolveFunctionDlg::enterFuhaomulClicked()
{
    m_312->insert("*");
}

void DMSBinarySolveFunctionDlg::InputPrecision(int)
{
    m_376 = precisionIArray[m_344->currentItem()];
}

bool DMSBinarySolveFunctionDlg::eventFilter(QObject *obj, QEvent *e)
{
    if (e->type() == QEvent::MouseButtonRelease) {
        if (!m_224->hasFocus()) {
            if (!m_360->hasFocus()) {
                if (m_368->hasFocus())
                    m_312 = m_368;
            } else {
                m_312 = m_360;
            }
        } else {
            m_312 = m_224;
        }
    }
    return QObject::eventFilter(obj, e);
}

void DMSBinarySolveFunctionDlg::ShowParaValue(QString str, QString str2, double d2)
{
    double d;
    int n;
    m_360->setText(str);
    m_368->setText(str2);
    for (n = 0; n != 12; ++n) {
        d = precisionIArray[n];
        if (d == d2)
            goto LAB_0030932c;
    }
    n = 0;
LAB_0030932c:
    m_344->setCurrentItem(n);
}
