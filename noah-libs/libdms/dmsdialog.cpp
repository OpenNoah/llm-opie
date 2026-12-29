// The general input dialog: a value or an expression with a pad of buttons, and what its callers show of it.

#include "dmscolortable.h"
#include "dmsnames.h"
#include <iostream>     // vendor: not used

#include <qapplication.h>
#include <qcombobox.h>
#include <qgroupbox.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qregexp.h>
#include <qtextcodec.h>

#include "dmsbaseattribute.h"
#include "dmsdialog.h"
#include "dmsformulaimage.h"
#include "dmsglobals.h"
#include "dmshostinit.h"
#include "dmsobjectlist.h"
#include "dmsvariables.h"
#include "nmqdialog.h"

static const QString s_functions[15] = {
    "sin()", "cos()", "tan()", "asin()", "acos()", "atan()", "abs()", "sqrt()", "ln()", "lg()", "sgn()", "exp()", "floor()", "ceil()", "exp()"
};
static const QString s_forms[2] = {
    "y=f(x)", QTextCodec::codecForName("GBK")->toUnicode("ρ=f(θ)")
};
static const QString s_prefixes[2] = {
    "y=", "ρ="
};
static const QString s_argument[2] = {
    "x", QTextCodec::codecForName("GBK")->toUnicode("θ")
};

void DMSDialog::setLabelText(QString str)
{
    m_228->setText(str);
}

void DMSDialog::setLabelName(QString str)
{
    m_224->setText(str);
}

void DMSDialog::SetSegment(bool left, bool right)
{
    if (m_404 != 2)
        return;
    if (left)
        m_264->setCurrentItem(1);
    else
        m_264->setCurrentItem(0);
    if (right)
        m_276->setCurrentItem(1);
    else
        m_276->setCurrentItem(0);
}

void DMSDialog::setLeftSegment(bool closed)
{
    if (closed)
        m_264->setCurrentItem(1);
    else
        m_264->setCurrentItem(0);
}

void DMSDialog::setRightSegment(bool closed)
{
    if (closed)
        m_276->setCurrentItem(1);
    else
        m_276->setCurrentItem(0);
}

bool DMSDialog::eventFilter(QObject *obj, QEvent *e)
{
    int n;
    if (e->type() == QEvent::MouseButtonRelease) {
        n = m_404;
        if ((n == 1 || n == 3) && m_220 && m_216) {
            if (!m_220->hasFocus()) {
                if (m_216->hasFocus())
                    m_408 = 2;
            } else {
                m_408 = 1;
            }
        } else if (n == 2 || n == 4) {
            if (!m_216->hasFocus()) {
                if (!m_268->hasFocus()) {
                    if (m_280->hasFocus())
                        m_408 = 0;
                } else {
                    m_408 = 1;
                }
            } else {
                m_408 = 2;
            }
            if (m_404 == 4) {
                if (!m_220->hasFocus()) {
                    if (m_288->hasFocus())
                        m_408 = 4;
                } else {
                    m_408 = 3;
                }
            }
        }
    }
    return QObject::eventFilter(obj, e);
}

bool DMSDialog::getRightSegment()
{
    if (m_404 == 2)
        return m_276->currentItem() == 1;
    return false;
}

bool DMSDialog::getLeftSegment()
{
    if (m_404 == 2)
        return m_264->currentItem() == 1;
    return false;
}

void DMSDialog::enterFuhaodelClicked()
{
    if (m_404 == 1 || m_404 == 3) {
        if (m_408 == 1)
            m_220->backspace();
        else if (m_408 == 2)
            m_216->backspace();
    } else if (m_404 == 2 || m_404 == 4) {
        if (m_408 == 0)
            m_280->backspace();
        else if (m_408 == 1)
            m_268->backspace();
        else if (m_408 == 2)
            m_216->backspace();
        else if (m_408 == 3)
            m_220->backspace();
        else if (m_408 == 4)
            m_288->backspace();
    } else {
        m_216->backspace();
    }
}

void DMSDialog::SetVarNameEdit(bool readOnly)
{
    m_220->setReadOnly(readOnly);
    m_220->setEnabled(!readOnly);
    if (readOnly)
        m_220->setFocus();
}

QString DMSDialog::getCoordFunc()
{
    QString str = m_216->text();
    str.replace(QRegExp(s_argument[1]), s_argument[0]);
    str = QTextCodec::codecForName("GBK")->fromUnicode(str);
    return str;
}

void DMSDialog::RedirectXBtn(QString str)
{
    m_344->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    m_428 = str;
    m_344->setEnabled(true);
}

void DMSDialog::VarinitUI()
{
    setCaption(tr("新建参数"));
    m_408 = 1;
    m_400 = 0;
    m_224 = new QLabel(tr("请输入变量名:"), this);
    m_224->setGeometry(4, 2, 117, 21);
    m_220 = new QLineEdit("", this);
    m_220->setMaxLength(499);
    m_220->setGeometry(121, 2, 195, 21);
    m_220->setDefInputMethods(15, 1);
    m_228 = new QLabel(tr("请输入变量值:"), this);
    m_228->setGeometry(4, 28, 117, 21);
    m_216 = new QLineEdit("", this);
    m_216->setMaxLength(245);
    m_216->setGeometry(121, 28, 195, 21);
    m_216->clear();
    m_216->setDefInputMethods(7, 2);
    m_212->setGeometry(10, 55, 290, 31);
    m_240->setGeometry(20, 60, 40, 21);
    m_244->setGeometry(60, 60, 80, 21);
    m_248->setGeometry(170, 60, 40, 21);
    m_252->setGeometry(210, 60, 80, 21);
    m_292->setGeometry(90, 90, 40, 21);
    m_296->setGeometry(190, 90, 40, 21);
}

void DMSDialog::ShowFuncEdit(int n2)
{
    int n = m_216->cursorPosition();
    QString str(m_216->text());
    str.replace(QRegExp(s_argument[n2]), s_argument[m_400]);
    m_216->setText(str);
    m_216->setCursorPosition(n);
}

void DMSDialog::ChangeShowFuncEdit()
{
    if (m_404 == 2) {
        m_220->clear();
        QString str = QTextCodec::codecForName("GBK")->toUnicode(s_prefixes[m_400].latin1());
        m_220->insert(str);
    }
}

void DMSDialog::InputProgram(int n2)
{
    int n = m_400;
    m_400 = n2;
    m_344->setText(s_argument[n2]);
    ShowFuncEdit(n);
    ChangeShowFuncEdit();
    m_216->setFocus();
}

void DMSDialog::SetCoordFunc(bool ok)
{
    m_400 = ok;
    m_236->setCurrentItem(ok);
    m_344->setText(s_argument[m_400]);
    ChangeShowFuncEdit();
    m_216->setFocus();
}

int DMSDialog::getNumValue()
{
    bool ok;
    double value HOST_ZERO;    // the vendor returns it unset in the other modes
    QString str;
    if (m_404 == 4) {
        str = m_288->text();
        value = str.toDouble(&ok);
    }
    return dmsInt(value);
}

double DMSDialog::getRightValue()
{
    bool ok;
    double value HOST_ZERO;    // the vendor returns it unset in the other modes
    QString str;
    if (m_404 == 2 || m_404 == 4) {
        str = m_280->text();
        value = str.toDouble(&ok);
    }
    return value;
}

void DMSDialog::setRightValue(double d)
{
    m_280->setText(QString::number(d, 'g'));
}

double DMSDialog::getLeftValue()
{
    bool ok;
    double value HOST_ZERO;    // the vendor returns it unset in the other modes
    QString str;
    if (m_404 == 2 || m_404 == 4) {
        str = m_268->text();
        value = str.toDouble(&ok);
    }
    return value;
}

void DMSDialog::setLeftValue(double d)
{
    m_268->setText(QString::number(d, 'g'));
}

void DMSDialog::SetNumValue(int n)
{
    QString str;
    if (m_404 == 4) {
        str.setNum((double)n, 'g');
        m_288->setText(str);
    }
}

void DMSDialog::SetValue(double d, double d2)
{
    QString str;
    if (m_404 == 2 || m_404 == 4) {
        str.setNum(d, 'g');
        m_268->setText(str);
        str.setNum(d2, 'g');
        m_280->setText(str);
    }
}

void DMSDialog::InsertString(QString str, bool number)
{
    if (m_404 == 1 || m_404 == 3) {
        if (m_408 == 1) {
            m_220->insert(str);
            m_220->setFocus();
        } else if (m_408 == 2) {
            m_216->insert(str);
            m_216->setFocus();
        }
    } else if (m_404 == 2 || m_404 == 4) {
        if (m_408 == 0) {
            if (number) {
                if (m_424 == 1) {
                    m_280->insert(str);
                } else if (m_424 == 0) {
                    QString text = m_280->text();
                    if (!text.contains('.'))
                        m_280->insert(str);
                } else if (m_424 == 3) {
                    QString text = m_280->text();
                    int pos = m_280->cursorPosition();
                    m_280->setCursorPosition(0);
                    if (text.find(QString("-")) == 0) {
                        m_280->del();
                        pos--;
                    } else {
                        m_280->insert(QString("-"));
                        pos++;
                    }
                    m_280->setCursorPosition(pos);
                }
                m_280->setFocus();
            }
        } else if (m_408 == 1) {
            if (number) {
                if (m_424 == 1) {
                    m_268->insert(str);
                } else if (m_424 == 0) {
                    QString text = m_268->text();
                    if (!text.contains('.'))
                        m_268->insert(str);
                } else if (m_424 == 3) {
                    QString text = m_268->text();
                    int pos = m_268->cursorPosition();
                    m_268->setCursorPosition(0);
                    if (text.find(QString("-")) == 0) {
                        m_268->del();
                        pos--;
                    } else {
                        m_268->insert(QString("-"));
                        pos++;
                    }
                    m_268->setCursorPosition(pos);
                }
                m_268->setFocus();
            }
        } else if (m_408 == 4) {
            if (number) {
                if (m_424 == 1)
                    m_288->insert(str);
                m_288->setFocus();
            }
        } else if (m_408 == 2) {
            m_216->insert(str);
            m_216->setFocus();
        } else if (m_408 == 3) {
            m_220->insert(str);
            m_220->setFocus();
        }
    } else {
        m_216->insert(str);
        m_216->setFocus();
    }
}

void DMSDialog::InputShuzhi(int n)
{
    InsertString(m_252->text(m_252->currentItem()), false);
}

void DMSDialog::InputFunction(int n)
{
    QLineEdit *edit;
    InsertString(QString(s_functions[n]), false);
    if (m_404 == 1 || m_404 == 3) {
        if (m_408 == 1) {
            edit = m_220;
            goto LAB_002925c8;
        }
        if (m_408 != 2)
            return;
    }
    edit = m_216;
LAB_002925c8:
    edit->cursorLeft(false);
}

void DMSDialog::enterFuhaorkClicked()
{
    m_424 = 2;
    InsertString(")", false);
}

void DMSDialog::enterFuhaolkClicked()
{
    m_424 = 2;
    InsertString("(", false);
}

void DMSDialog::enterFuhaocfClicked()
{
    m_424 = 2;
    InsertString("^", false);
}

void DMSDialog::enterFuhaodivClicked()
{
    m_424 = 2;
    InsertString("/", false);
}

void DMSDialog::enterFuhaomulClicked()
{
    m_424 = 2;
    InsertString("*", false);
}

void DMSDialog::enterFuhaodecClicked()
{
    m_424 = 3;
    InsertString("-", true);
}

void DMSDialog::enterFuhaoaddClicked()
{
    m_424 = 2;
    InsertString("+", false);
}

void DMSDialog::enterFuhaoyClicked()
{
    m_424 = 2;
    InsertString("y", false);
}

void DMSDialog::enterFuhaoxClicked()
{
    m_424 = 2;
    const QString &str = m_428 == "" ? s_argument[m_400] : m_428;
    InsertString(str, false);
}

void DMSDialog::enterFuhaodotClicked()
{
    m_424 = 0;
    InsertString(".", true);
}

void DMSDialog::enterFuhao9Clicked()
{
    m_424 = 1;
    InsertString("9", true);
}

void DMSDialog::enterFuhao8Clicked()
{
    m_424 = 1;
    InsertString("8", true);
}

void DMSDialog::enterFuhao7Clicked()
{
    m_424 = 1;
    InsertString("7", true);
}

void DMSDialog::enterFuhao6Clicked()
{
    m_424 = 1;
    InsertString("6", true);
}

void DMSDialog::enterFuhao5Clicked()
{
    m_424 = 1;
    InsertString("5", true);
}

void DMSDialog::enterFuhao4Clicked()
{
    m_424 = 1;
    InsertString("4", true);
}

void DMSDialog::enterFuhao3Clicked()
{
    m_424 = 1;
    InsertString("3", true);
}

void DMSDialog::enterFuhao2Clicked()
{
    m_424 = 1;
    InsertString("2", true);
}

void DMSDialog::enterFuhao1Clicked()
{
    m_424 = 1;
    InsertString("1", true);
}

void DMSDialog::enterFuhao0Clicked()
{
    m_424 = 1;
    InsertString("0", true);
}

void DMSDialog::enterBtnClicked()
{
    QString str = m_216->text();
    QString error("");
    str.replace(QRegExp(s_argument[1]), s_argument[0]);
    str = QTextCodec::codecForName("GBK")->fromUnicode(str);
    str = fillMultiplicationSymbol(str);
    if (ReplaceVariables(m_392, str, error)) {
        if (m_404 == 1) {
            const char *p = m_392.latin1();
            for (int i = 0; p[i]; i++) {
                if (p[i] == 'x' || p[i] == 'X') {
                    QMessageBox::warning(0, tr("警告"), tr("表达式输入不合法。"));
                    return;
                }
            }
        }
        m_412 = TestFunction(m_392.latin1());
        if (m_412 == 0) {
            QMessageBox::warning(0, tr("警告"), tr("表达式输入不合法。"));
            return;
        }
        if (m_412 == 3) {
            QMessageBox::warning(0, tr("警告"), tr("表达式为空。"));
            return;
        }
        if (m_412 == 4) {
            QMessageBox::warning(0, tr("警告"), tr("输入的数字不能超过100000!"));
            return;
        }
        if (m_404 == 1) {
            for (int i = 0; i < (int)variablelist.count(); i++) {
                if (m_220->text() == variablelist.at(i)->variableName()) {
                    if (variablelist.at(i)->CheckDeadCircle(m_216->text())) {
                        QMessageBox::warning(0, tr("警告"), tr("输入构成了循环赋值!"));
                        return;
                    }
                    break;
                }
            }
        }
    }
    if (m_404 == 1 || m_404 == 3) {
        QString name = QTextCodec::codecForName("GBK")->fromUnicode(m_220->text());
        if (m_420) {
            if (name.stripWhiteSpace() == "") {
                QMessageBox::warning(0, tr("警告"), tr("变量名为空。"));
                return;
            }
            if (name.at(0).unicode() < 128 && !name.at(0).isLetter()) {
                QMessageBox::warning(0, tr("警告"), tr("变量名必须以字母或中文开始。"));
                return;
            }
            if (nameCollionCheck(name)) {
                QMessageBox::warning(0, tr("警告"), tr("变量重名!"));
                return;
            }
            bool found = false;
            int count = variablelist.count();
            for (int i = 0; i < count; i++) {
                if (name == variablelist.at(i)->variableName()) {
                    found = true;
                    break;
                }
            }
            if (found || (m_pDMSObjectList && m_pDMSObjectList->find(name))) {
                QMessageBox::warning(0, tr("警告"), tr("变量重名!"));
                return;
            }
        } else if (ReplaceVariables(m_392, QTextCodec::codecForName("GBK")->fromUnicode(m_220->text()), error)) {
            m_416 = TestFunction(m_392.latin1());
            if (m_416 == 0) {
                QMessageBox::warning(0, tr("警告"), tr("x坐标的表达式输入不合法。"));
                return;
            }
            if (m_416 == 3) {
                QMessageBox::warning(0, tr("警告"), tr("x坐标的表达式为空。"));
                return;
            }
        }
    }
    accept();
}

void DMSDialog::keyPressEvent(QKeyEvent *e)
{
    ushort ushort2 = e->key();
    if (ushort2 == Qt::Key_Enter) {
        enterBtnClicked();
        ushort2 = e->key();
    }
    if (ushort2 == Qt::Key_Escape)
        close(false);
}

QString DMSDialog::getValueVal()
{
    m_388 = QTextCodec::codecForName("GBK")->fromUnicode(m_216->text());
    return m_388;
}

QString DMSDialog::getValueName()
{
    QString str;
    if (m_404 == 1 || m_404 == 3) {
        m_388 = QTextCodec::codecForName("GBK")->fromUnicode(m_220->text());
        return m_388;
    }
    return str;
}

DMSDialog::~DMSDialog()
{
    qApp->removeEventFilter(this);
}

void DMSDialog::AddVar()
{
    m_252->insertItem("PI", 0);
    m_252->insertItem("e", 1);
    int count = variablelist.count();
    for (int i = 2; i < count + 2; i++) {
        DMSVariables *var = variablelist.at(i - 2);
        m_252->insertItem(QTextCodec::codecForName("GBK")->toUnicode(var->variableName().latin1()), i);
    }
}

void DMSDialog::InitFuhao(int n2, int n3)
{
    m_328 = new QPushButton("7", this, "Fuhao7");
    int n = n2 + 60;
    m_328->setGeometry(20, n, 21, 21);
    m_332 = new QPushButton("8", this, "Fuhao8");
    m_332->setGeometry(45, n, 21, 21);
    m_336 = new QPushButton("9", this, "Fuhao9");
    m_336->setGeometry(70, n, 21, 21);
    m_348 = new QPushButton("+", this, "Fuhaoadd");
    m_348->setGeometry(95, n, 21, 21);
    m_364 = new QPushButton("^", this, "Fuhaocf");
    m_364->setGeometry(120, n, 21, 21);
    m_316 = new QPushButton("4", this, "Fuhao4");
    n = n2 + 85;
    m_316->setGeometry(20, n, 21, 21);
    m_320 = new QPushButton("5", this, "Fuhao5");
    m_320->setGeometry(45, n, 21, 21);
    m_324 = new QPushButton("6", this, "Fuhao6");
    m_324->setGeometry(70, n, 21, 21);
    m_352 = new QPushButton("-", this, "Fuhaodec");
    m_352->setGeometry(95, n, 21, 21);
    m_368 = new QPushButton("(", this, "Fuhaolk");
    m_368->setGeometry(120, n, 21, 21);
    m_304 = new QPushButton("1", this, "Fuhao1");
    n = n2 + 110;
    m_304->setGeometry(20, n, 21, 21);
    m_308 = new QPushButton("2", this, "Fuhao2");
    m_308->setGeometry(45, n, 21, 21);
    m_312 = new QPushButton("3", this, "Fuhao3");
    m_312->setGeometry(70, n, 21, 21);
    m_356 = new QPushButton("*", this, "Fuhaomul");
    m_356->setGeometry(95, n, 21, 21);
    m_372 = new QPushButton(")", this, "Fuhaork");
    m_372->setGeometry(120, n, 21, 21);
    m_300 = new QPushButton("0", this, "Fuhao0");
    n = n2 + 135;
    m_300->setGeometry(20, n, 21, 21);
    m_340 = new QPushButton(".", this, "Fuhaodot");
    m_340->setGeometry(45, n, 21, 21);
    m_344 = new QPushButton(s_argument[m_400], this, "Fuhaox");
    m_344->setGeometry(70, n, 21, 21);
    m_344->setFont(QFont("times", 16, 75, true));
    m_360 = new QPushButton("/", this, "Fuhaodiv");
    m_360->setGeometry(95, n, 21, 21);
    if (n3) {
        m_380 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("y"), this, "Fuhaodel");
        m_380->setGeometry(120, n, 21, 21);
        m_380->setFont(QFont("times", 16, 75, true));
        connect(m_380, SIGNAL(clicked()), this, SLOT(enterFuhaoyClicked()));
    } else {
        m_376 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("←"), this, "Fuhaodel");
        m_376->setGeometry(120, n, 21, 21);
    }
    connect(m_300, SIGNAL(clicked()), this, SLOT(enterFuhao0Clicked()));
    connect(m_304, SIGNAL(clicked()), this, SLOT(enterFuhao1Clicked()));
    connect(m_308, SIGNAL(clicked()), this, SLOT(enterFuhao2Clicked()));
    connect(m_312, SIGNAL(clicked()), this, SLOT(enterFuhao3Clicked()));
    connect(m_316, SIGNAL(clicked()), this, SLOT(enterFuhao4Clicked()));
    connect(m_320, SIGNAL(clicked()), this, SLOT(enterFuhao5Clicked()));
    connect(m_324, SIGNAL(clicked()), this, SLOT(enterFuhao6Clicked()));
    connect(m_328, SIGNAL(clicked()), this, SLOT(enterFuhao7Clicked()));
    connect(m_332, SIGNAL(clicked()), this, SLOT(enterFuhao8Clicked()));
    connect(m_336, SIGNAL(clicked()), this, SLOT(enterFuhao9Clicked()));
    connect(m_340, SIGNAL(clicked()), this, SLOT(enterFuhaodotClicked()));
    connect(m_344, SIGNAL(clicked()), this, SLOT(enterFuhaoxClicked()));
    connect(m_348, SIGNAL(clicked()), this, SLOT(enterFuhaoaddClicked()));
    connect(m_352, SIGNAL(clicked()), this, SLOT(enterFuhaodecClicked()));
    connect(m_356, SIGNAL(clicked()), this, SLOT(enterFuhaomulClicked()));
    connect(m_360, SIGNAL(clicked()), this, SLOT(enterFuhaodivClicked()));
    connect(m_364, SIGNAL(clicked()), this, SLOT(enterFuhaocfClicked()));
    connect(m_368, SIGNAL(clicked()), this, SLOT(enterFuhaolkClicked()));
    connect(m_372, SIGNAL(clicked()), this, SLOT(enterFuhaorkClicked()));
    connect(m_376, SIGNAL(clicked()), this, SLOT(enterFuhaodelClicked()));
}

void DMSDialog::initUI()
{
    setCaption(tr("输入函数表达式"));
    setFixedSize(320, 240);
    m_408 = 1;
    m_400 = 0;
    m_212->setGeometry(16, 56, 280, 110);
    m_228 = new QLabel(tr("请输入角度:"), this);
    m_228->setGeometry(4, 2, 312, 21);
    m_216 = new QLineEdit("", this);
    m_216->setMaxLength(245);
    m_216->setGeometry(4, 30, 312, 21);
    m_216->clear();
    m_216->setInputMethodEnable(false);
    m_240->setGeometry(160, 80, 40, 21);
    m_244->setGeometry(200, 80, 80, 21);
    m_248->setGeometry(160, 114, 40, 21);
    m_252->setGeometry(200, 114, 80, 21);
    m_292->setGeometry(90, 180, 40, 21);
    m_296->setGeometry(190, 180, 40, 21);
    InitFuhao(0, 0);
    m_344->setEnabled(false);
}

void DMSDialog::DiedaiInitUI()
{
    setCaption(tr("迭代函数表达式"));
    setFixedSize(320, 240);
    m_408 = 3;
    m_400 = 0;
    m_256 = new QGroupBox("", this);
    m_256->setGeometry(1, 1, 318, 70);
    m_224 = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("x->"), this);
    m_224->setGeometry(8, 2, 24, 21);
    m_220 = new QLineEdit("", this);
    m_220->setMaxLength(245);
    m_220->setGeometry(32, 2, 272, 21);
    m_220->clear();
    m_220->setInputMethodEnable(false);
    m_228 = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("y->"), this);
    m_228->setGeometry(8, 25, 24, 21);
    m_216 = new QLineEdit("", this);
    m_216->setMaxLength(245);
    m_216->setGeometry(32, 25, 272, 21);
    m_216->clear();
    m_216->setInputMethodEnable(false);
    m_260 = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("x0="), this);
    m_260->setGeometry(8, 48, 24, 21);
    m_268 = new QLineEdit("", this);
    m_268->setGeometry(32, 48, 50, 21);
    m_268->setMaxLength(6);
    m_268->setText("0");
    m_268->setInputMethodEnable(false);
    m_272 = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("y0="), this);
    m_272->setGeometry(106, 48, 24, 21);
    m_280 = new QLineEdit("", this);
    m_280->setGeometry(130, 48, 50, 21);
    m_280->setMaxLength(6);
    m_280->setText("0");
    m_280->setInputMethodEnable(false);
    m_284 = new QLabel(tr("迭代次数:"), this);
    m_284->setGeometry(190, 48, 66, 21);
    m_288 = new QLineEdit("", this);
    m_288->setGeometry(256, 48, 50, 21);
    m_288->setMaxLength(6);
    m_288->setText("50");
    m_288->setInputMethodEnable(false);
    m_212->setGeometry(16, 76, 280, 110);
    m_240->setGeometry(160, 85, 40, 21);
    m_244->setGeometry(200, 85, 80, 21);
    m_248->setGeometry(160, 119, 40, 21);
    m_252->setGeometry(200, 119, 80, 21);
    m_292->setGeometry(90, 190, 40, 21);
    m_296->setGeometry(190, 190, 40, 21);
    m_376 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("←"), this, "Fuhaodel");
    m_376->setGeometry(200, 153, 40, 28);
    InitFuhao(20, 1);
    InputProgram(m_400);
}

void DMSDialog::FuncInitUI()
{
    setCaption(tr("函数表达式"));
    setFixedSize(320, 240);
    m_408 = 2;
    m_400 = 0;
    m_220 = new QLineEdit("", this);
    m_220->setMaxLength(4);
    m_220->setGeometry(8, 2, 304, 21);
    m_220->setReadOnly(true);
    m_220->setInputMethodEnable(false);
    m_216 = new QLineEdit("", this);
    m_216->setMaxLength(245);
    m_216->setGeometry(32, 2, 280, 21);
    m_216->clear();
    m_216->setInputMethodEnable(false);
    m_256 = new QGroupBox("", this);
    m_256->setGeometry(8, 24, 304, 48);
    m_260 = new QLabel(tr("左端:"), this);
    m_260->setGeometry(12, 40, 40, 21);
    m_264 = new QComboBox(this);
    m_264->insertItem(tr("＞"), 0);
    m_264->insertItem(tr("≥"), 1);
    m_264->setGeometry(58, 40, 40, 21);
    m_268 = new QLineEdit("", this);
    m_268->setGeometry(108, 40, 40, 21);
    m_268->setMaxLength(4);
    m_268->setText("-4");
    m_268->setInputMethodEnable(false);
    m_272 = new QLabel(tr("右端:"), this);
    m_272->setGeometry(168, 40, 40, 21);
    m_276 = new QComboBox(this);
    m_276->insertItem(tr("＜"), 0);
    m_276->insertItem(tr("≤"), 1);
    m_276->setGeometry(218, 40, 40, 21);
    m_280 = new QLineEdit("", this);
    m_280->setGeometry(268, 40, 40, 21);
    m_280->setMaxLength(4);
    m_280->setText("4");
    m_280->setInputMethodEnable(false);
    m_212->setGeometry(16, 76, 280, 110);
    m_232 = new QLabel(tr("方程:"), this);
    m_236 = new QComboBox(false, this);
    for (int n = 0; n != 2; ++n)
        m_236->insertItem(s_forms[n], n);
    m_236->setMaxCount(1);
    m_400 = 0;
    m_236->setCurrentItem(0);
    m_232->setGeometry(160, 85, 40, 21);
    m_236->setGeometry(200, 85, 80, 21);
    m_240->setGeometry(160, 119, 40, 21);
    m_244->setGeometry(200, 119, 80, 21);
    m_248->setGeometry(160, 153, 40, 21);
    m_252->setGeometry(200, 153, 80, 21);
    m_292->setGeometry(90, 190, 40, 21);
    m_296->setGeometry(190, 190, 40, 21);
    InitFuhao(20, 0);
    InputProgram(m_400);
    connect(m_236, SIGNAL(activated(int)), this, SLOT(InputProgram(int)));
}

void DMSDialog::PointInitUI()
{
    setCaption(tr("输入函数表达式"));
    setFixedSize(320, 240);
    m_408 = 1;
    m_400 = 0;
    m_212->setGeometry(16, 56, 280, 110);
    m_224 = new QLabel(QTextCodec::codecForName("GBK")->toUnicode(""), this);
    m_224->setGeometry(4, 2, 78, 21);
    m_220 = new QLineEdit("", this);
    m_220->setMaxLength(499);
    m_220->setGeometry(82, 2, 234, 21);
    m_220->setInputMethodEnable(false);
    m_228 = new QLabel(QTextCodec::codecForName("GBK")->toUnicode(""), this);
    m_228->setGeometry(4, 30, 78, 21);
    m_216 = new QLineEdit("", this);
    m_216->setMaxLength(245);
    m_216->setGeometry(82, 30, 234, 21);
    m_216->clear();
    m_216->setInputMethodEnable(false);
    m_240->setGeometry(160, 80, 40, 21);
    m_244->setGeometry(200, 80, 80, 21);
    m_248->setGeometry(160, 114, 40, 21);
    m_252->setGeometry(200, 114, 80, 21);
    m_292->setGeometry(90, 180, 40, 21);
    m_296->setGeometry(190, 180, 40, 21);
    InitFuhao(0, 0);
    m_344->setEnabled(false);
    m_296->show();
    m_292->show();
    qDebug("pos=%d,%d", 90, 180);
}

void DMSDialog::InitWidget(int n2)
{
    clearWFlags(WStyle_ContextHelp);
    setFont(QFont("times", 16, 50));
    qApp->installEventFilter(this);
    m_428 = "";
    m_412 = 0;
    m_416 = 0;
    m_420 = false;
    m_400 = 0;
    m_212 = new QGroupBox("", this);
    m_240 = new QLabel(tr("函数:"), this);
    m_244 = new QComboBox(false, this);
    for (int n = 0; n != 13; ++n)
        m_244->insertItem(s_functions[n], n);
    m_244->setMaxCount(12);
    m_244->setCurrentItem(0);
    m_248 = new QLabel(tr("常量:"), this);
    m_252 = new QComboBox(false, this);
    m_252->setEditable(false);
    m_292 = new QPushButton(tr("确定"), this, "EnterBtn");
    m_292->setFont(QFont("times", 16, 50));
    m_296 = new QPushButton(tr("取消"), this, "CancelBtn");
    m_296->setFont(QFont("times", 16, 50));
    if (n2 == 1) {
        VarinitUI();
    } else if (n2 == 2) {
        FuncInitUI();
    } else if (n2 == 3) {
        PointInitUI();
    } else if (n2 == 4) {
        DiedaiInitUI();
    } else {
        initUI();
    }
    connect(m_292, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_296, SIGNAL(clicked()), this, SLOT(close()));
    connect(m_244, SIGNAL(activated(int)), this, SLOT(InputFunction(int)));
    connect(m_252, SIGNAL(activated(int)), this, SLOT(InputShuzhi(int)));
    AddVar();
    ChangeShowFuncEdit();
    InsertString("", true);
    if (gScreenWidth == 320) {
        showMaximized();
    } else {
        setFixedSize(320, 220);
        move((gScreenWidth - 320) / 2, (gScreenHeight - 240) / 2);
    }
}

DMSDialog::DMSDialog(int n, QWidget *parent, const char *name, unsigned int n2, bool ok)
    : NMQDialog(parent, name, true, 0, ok), m_404(n)
{
    InitWidget(n);
}

DMSDialog::DMSDialog(int n, QWidget *parent, const char *name)
    : NMQDialog(parent, name, true), m_404(n)
{
    InitWidget(n);
}
