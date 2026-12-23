// Dialog: a function y=f(x), x=f(y), ρ=f(θ) or θ=f(ρ), with buttons for the signs.

#include "dmspublic.h"

#include <string.h>

#include <qcombobox.h>
#include <qdialog.h>
#include <qgroupbox.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qtextcodec.h>

#include "dmsfunctiondlg.h"
#include "dmsglobals.h"
#include "dmsvariables.h"
#include "dmshostinit.h"

static QString s_forms[4] = {
    "y=f(x)", "x=f(y)", "ρ=f(θ)", "θ=f(ρ)"
};
static QString s_functions[13] = {
    "sin()", "cos()", "tan()", "asin()", "acos()", "atan()", "abs()", "sqrt()", "ln()", "lg()", "sgn()", "round()", "trunc()"
};
static QString s_constants[1] = {
    "e"
};
static QString s_argument[4] = {
    "x", "y", "θ", "ρ"
};
// not used in the vendor's source either
static QString s_pi("π");
static QString s_x("x");
static QString s_y("y");
static QString s_z("z");

bool DMSFunctionDlg::IsCharAlpha(char c)
{
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
        return true;
    return false;
}

void DMSFunctionDlg::enterFuhaodelClicked()
{
    m_172->backspace();
}

DMSFunctionDlg::~DMSFunctionDlg()
{
}

void DMSFunctionDlg::setParameter()
{
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *var = variablelist.at(i);
        m_188->insertItem(QTextCodec::codecForName("GBK")->toUnicode(var->variableName().latin1()), i);
    }
    m_188->setCurrentItem(0);
    m_188->setMaxCount(20);
}

void DMSFunctionDlg::InputShuzhi(int)
{
    QString str = m_188->text(m_188->currentItem());
    m_172->insert(str);
    m_172->setFocus();
}

void DMSFunctionDlg::InputFunction(int n)
{
    m_172->insert(QTextCodec::codecForName("GBK")->toUnicode(s_functions[n].latin1()));
    m_172->cursorLeft(false);
    m_172->setFocus();
}

void DMSFunctionDlg::ShowFuncEdit()
{
    char buf[200];
    static const char prefix[4][4] = { "y=", "x=", "ρ=", "θ=" };
    memset(m_280, 0, 200);
    strcpy(m_280, prefix[m_480]);
    HOST_COPY(buf, m_172->text().ascii(), 200);
    int len = strlen(m_280);
    for (int i = 0; i < 200; i++) {
#ifndef __mips__
        if (i + len + 1 >= 200) {      // vendor: writes behind m_280
            m_280[199] = 0;
            break;
        }
#endif
        if (buf[i] == 'x') {
            m_280[i + len] = QChar(s_argument[m_480].at(0));
            m_280[i + len + 1] = QChar(s_argument[m_480].at(1));
            if (m_480 > 1)
                len++;
        } else {
            m_280[i + len] = buf[i];
        }
        if (buf[i] == 0)
            break;
    }
    m_176->setText(QTextCodec::codecForName("GBK")->toUnicode(m_280));
}

void DMSFunctionDlg::InputProgram(int n)
{
    m_480 = n;
    ShowFuncEdit();
    m_172->setFocus();
}

void DMSFunctionDlg::enterFuhaorkClicked()
{
    m_172->insert(")");
}

void DMSFunctionDlg::enterFuhaolkClicked()
{
    m_172->insert("(");
}

void DMSFunctionDlg::enterFuhaocfClicked()
{
    m_172->insert("^");
}

void DMSFunctionDlg::enterFuhaodivClicked()
{
    m_172->insert("/");
}

void DMSFunctionDlg::enterFuhaomulClicked()
{
    m_172->insert("*");
}

void DMSFunctionDlg::enterFuhaodecClicked()
{
    m_172->insert("-");
}

void DMSFunctionDlg::enterFuhaoaddClicked()
{
    m_172->insert("+");
}

void DMSFunctionDlg::enterFuhaoxClicked()
{
    m_172->insert(QTextCodec::codecForName("GBK")->toUnicode(s_argument[0].latin1()));
}

void DMSFunctionDlg::enterFuhaodotClicked()
{
    m_172->insert(".");
}

void DMSFunctionDlg::enterFuhao9Clicked()
{
    m_172->insert("9");
}

void DMSFunctionDlg::enterFuhao8Clicked()
{
    m_172->insert("8");
}

void DMSFunctionDlg::enterFuhao7Clicked()
{
    m_172->insert("7");
}

void DMSFunctionDlg::enterFuhao6Clicked()
{
    m_172->insert("6");
}

void DMSFunctionDlg::enterFuhao5Clicked()
{
    m_172->insert("5");
}

void DMSFunctionDlg::enterFuhao4Clicked()
{
    m_172->insert("4");
}

void DMSFunctionDlg::enterFuhao3Clicked()
{
    m_172->insert("3");
}

void DMSFunctionDlg::enterFuhao2Clicked()
{
    m_172->insert("2");
}

void DMSFunctionDlg::enterFuhao1Clicked()
{
    m_172->insert("1");
}

void DMSFunctionDlg::enterFuhao0Clicked()
{
    m_172->insert("0");
}

void DMSFunctionDlg::enterBtnClicked()
{
    HOST_COPY((char *)&m_280, QTextCodec::codecForName("GBK")->fromUnicode(m_172->text()).data(), 200);
    accept();
}

void DMSFunctionDlg::initUI()
{
    setBackgroundColor(Qt::white);
    m_480 = 0;
    m_168 = new QGroupBox(QTextCodec::codecForName("GBK")->toUnicode(""), this);
    m_168->setGeometry(16, 56, 260, 110);
    m_168->setFont(QFont("times", 14, 50));
    m_172 = new QLineEdit("", this);
    m_172->setMaxLength(190);
    m_172->setGeometry(4, 30, 272, 21);
    m_172->clear();
    m_176 = new QLineEdit("", this);
    int n = 0;
    m_176->setMaxLength(199);
    m_176->setGeometry(4, 2, 272, 21);
    m_176->setEdited(false);
    ShowFuncEdit();
    m_180 = new QComboBox(false, this);
    m_180->setGeometry(160, 60, 90, 21);
    m_180->setEnabled(true);
    do {
        m_180->insertItem(QTextCodec::codecForName("GBK")->toUnicode(s_forms[n].latin1()), n);
        ++n;
    } while (n != 4);
    n = 0;
    m_180->setCurrentItem(0);
    m_180->setMaxCount(3);
    m_184 = new QComboBox(true, this);
    m_184->setGeometry(160, 94, 90, 21);
    m_184->setAutoCompletion(true);
    do {
        m_184->insertItem(QTextCodec::codecForName("GBK")->toUnicode(s_functions[n].latin1()), n);
        ++n;
    } while (n != 13);
    n = 0;
    m_184->setMaxCount(12);
    m_184->setCurrentItem(0);
    m_188 = new QComboBox(false, this);
    m_188->setGeometry(160, 128, 90, 21);
    m_188->setEditable(false);
    do {
        m_188->insertItem(QTextCodec::codecForName("GBK")->toUnicode(s_constants[n].latin1()), n);
        ++n;
    } while (n != 3);
    m_192 = new QPushButton(tr("确定"), this, "EnterBtn");
    m_192->setGeometry(50, 170, 40, 21);
    m_192->setFont(QFont("times", 14, 50));
    m_196 = new QPushButton(tr("取消"), this, "CancelBtn");
    m_196->setGeometry(130, 170, 40, 21);
    m_196->setFont(QFont("times", 14, 50));
    m_228 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("7"), this, "Fuhao7");
    m_228->setGeometry(20, 60, 21, 21);
    m_232 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("8"), this, "Fuhao8");
    m_232->setGeometry(45, 60, 21, 21);
    m_236 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("9"), this, "Fuhao9");
    m_236->setGeometry(70, 60, 21, 21);
    m_248 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("+"), this, "Fuhaoadd");
    m_248->setGeometry(95, 60, 21, 21);
    m_264 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("^"), this, "Fuhaocf");
    m_264->setGeometry(120, 60, 21, 21);
    m_216 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("4"), this, "Fuhao4");
    m_216->setGeometry(20, 85, 21, 21);
    m_220 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("5"), this, "Fuhao5");
    m_220->setGeometry(45, 85, 21, 21);
    m_224 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("6"), this, "Fuhao6");
    m_224->setGeometry(70, 85, 21, 21);
    m_252 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("-"), this, "Fuhaodec");
    m_252->setGeometry(95, 85, 21, 21);
    m_268 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("("), this, "Fuhaolk");
    m_268->setGeometry(120, 85, 21, 21);
    m_204 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("1"), this, "Fuhao1");
    m_204->setGeometry(20, 110, 21, 21);
    m_208 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("2"), this, "Fuhao2");
    m_208->setGeometry(45, 110, 21, 21);
    m_212 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("3"), this, "Fuhao3");
    m_212->setGeometry(70, 110, 21, 21);
    m_256 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("*"), this, "Fuhaomul");
    m_256->setGeometry(95, 110, 21, 21);
    m_272 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode(")"), this, "Fuhaork");
    m_272->setGeometry(120, 110, 21, 21);
    m_200 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("0"), this, "Fuhao0");
    m_200->setGeometry(20, 135, 21, 21);
    m_240 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("."), this, "Fuhaodot");
    m_240->setGeometry(45, 135, 21, 21);
    m_244 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("x"), this, "Fuhaox");
    m_244->setGeometry(70, 135, 21, 21);
    m_260 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("/"), this, "Fuhaodiv");
    m_260->setGeometry(95, 135, 21, 21);
    m_276 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("←"), this, "Fuhaodel");
    m_276->setGeometry(120, 135, 21, 21);
    connect(m_192, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_196, SIGNAL(clicked()), this, SLOT(reject()));
    connect(m_180, SIGNAL(activated(int)), this, SLOT(InputProgram(int)));
    connect(m_184, SIGNAL(activated(int)), this, SLOT(InputFunction(int)));
    connect(m_188, SIGNAL(activated(int)), this, SLOT(InputShuzhi(int)));
    connect(m_200, SIGNAL(clicked()), this, SLOT(enterFuhao0Clicked()));
    connect(m_204, SIGNAL(clicked()), this, SLOT(enterFuhao1Clicked()));
    connect(m_208, SIGNAL(clicked()), this, SLOT(enterFuhao2Clicked()));
    connect(m_212, SIGNAL(clicked()), this, SLOT(enterFuhao3Clicked()));
    connect(m_216, SIGNAL(clicked()), this, SLOT(enterFuhao4Clicked()));
    connect(m_220, SIGNAL(clicked()), this, SLOT(enterFuhao5Clicked()));
    connect(m_224, SIGNAL(clicked()), this, SLOT(enterFuhao6Clicked()));
    connect(m_228, SIGNAL(clicked()), this, SLOT(enterFuhao7Clicked()));
    connect(m_232, SIGNAL(clicked()), this, SLOT(enterFuhao8Clicked()));
    connect(m_236, SIGNAL(clicked()), this, SLOT(enterFuhao9Clicked()));
    connect(m_240, SIGNAL(clicked()), this, SLOT(enterFuhaodotClicked()));
    connect(m_244, SIGNAL(clicked()), this, SLOT(enterFuhaoxClicked()));
    connect(m_248, SIGNAL(clicked()), this, SLOT(enterFuhaoaddClicked()));
    connect(m_252, SIGNAL(clicked()), this, SLOT(enterFuhaodecClicked()));
    connect(m_256, SIGNAL(clicked()), this, SLOT(enterFuhaomulClicked()));
    connect(m_260, SIGNAL(clicked()), this, SLOT(enterFuhaodivClicked()));
    connect(m_264, SIGNAL(clicked()), this, SLOT(enterFuhaocfClicked()));
    connect(m_268, SIGNAL(clicked()), this, SLOT(enterFuhaolkClicked()));
    connect(m_272, SIGNAL(clicked()), this, SLOT(enterFuhaorkClicked()));
    connect(m_276, SIGNAL(clicked()), this, SLOT(enterFuhaodelClicked()));
    connect(m_172, SIGNAL(textChanged(const QString &)), this, SLOT(ShowFuncEdit()));
}

DMSFunctionDlg::DMSFunctionDlg(QWidget *parent, const char *name)
    : QDialog(parent, name, true)
{
    setCaption(tr("输入函数表达式"));
    setFont(QFont("times", 16, 50));
    setFixedSize(280, 200);
    initUI();
}
