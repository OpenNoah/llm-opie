// Dialog: the constraints and the target of a linear program.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>
#include <qevent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <qabstractlayout.h>
#include <qapplication.h>
#include <qbutton.h>
#include <qcombobox.h>
#include <qglist.h>
#include <qhbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qlistbox.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qtextcodec.h>
#include <string>

#include "dmsgeometry.h"
#include "dmsgiacfunction.h"
#include "dmsglobals.h"
#include "dmslineardialog.h"
#include "nmqdialog.h"

static const QString s_relations[3] = {
    "≤", "＝", "≥"
};

#define T(text) QTextCodec::codecForName("GBK")->toUnicode(text)
extern const InputButton bttext[19] = {
    { T("0"), 0, 48 },
    { T("1"), 0, 49 },
    { T("2"), 0, 50 },
    { T("3"), 0, 51 },
    { T("4"), 0, 52 },
    { T("5"), 0, 53 },
    { T("6"), 0, 54 },
    { T("7"), 0, 55 },
    { T("8"), 0, 56 },
    { T("9"), 0, 57 },
    { T("."), 0, 46 },
    { T("^"), 0, 94 },
    { T("*"), 0, 42 },
    { T("/"), 0, 47 },
    { T("+"), 0, 43 },
    { T("-"), 0, 45 },
    { T("("), 0, 40 },
    { T(")"), 0, 41 },
    { T("←"), 4099, 0 },
};
#undef T

void DMSLinearDialog::clickedAddBt()
{
    QString sa(m_216->text());
    QString sb(m_220->text());
    QString sc(m_224->text());
    if (!(sa == "") && !(sb == "") && !(sc == "")) {
        QString str = getExpression();
        if (str != "") {
            m_212->insertItem(str);
            clearConff();
            m_216->setFocus();
        }
    } else {
        QMessageBox::information(this, tr("提示"), tr("函数的系数没有填写完整"), 1);
    }
}

QString DMSLinearDialog::getExpression()
{
    QString sa(m_216->text());
    QString sb(m_220->text());
    QString sc(m_224->text());
    double a = 0;
    double b = 0;
    double c = 0;
    std::string s(sa.latin1());
    if (!DMSGiacFunction::JudgeFormula(s, &a)) {
        QMessageBox::information(this, tr("提示"), tr("X的系数表达式有错!"), 1);
        m_216->setFocus();
        return "";
    }
    if (fabs(a) > 5000) {
        QMessageBox::information(this, tr("提示"), tr("X的系数太大,大于5000了!"), 1);
        m_216->setFocus();
        return "";
    }
    s = sb.latin1();
    if (!DMSGiacFunction::JudgeFormula(s, &b)) {
        QMessageBox::information(this, tr("提示"), tr("Y的系数表达式有错!"), 1);
        m_216->setFocus();
        return "";
    }
    if (fabs(b) > 5000) {
        QMessageBox::information(this, tr("提示"), tr("Y的系数太大,大于5000了!"), 1);
        m_220->setFocus();
        return "";
    }
    s = sc.latin1();
    if (!DMSGiacFunction::JudgeFormula(s, &c)) {
        QMessageBox::information(this, tr("提示"), tr("常数的表达式有错!"), 1);
        m_216->setFocus();
        return "";
    }
    if (fabs(c) > 5000) {
        QMessageBox::information(this, tr("提示"), tr("常数项太大,大于5000了!"), 1);
        m_224->setFocus();
        return "";
    }
    int type = m_228->currentItem() - 1;
    DMSCoffList *coff = new DMSCoffList;
    coff->m_0 = a;
    coff->m_8 = sa;
    coff->m_16 = b;
    coff->m_24 = sb;
    coff->m_32 = c;
    coff->m_40 = sc;
    coff->m_44 = type;
    m_248.append(coff);
    QString str = "(" + sa + ")" + "*x";
    if (sb.at(0) != '-' || str.length() != 0)
        str.append("+");
    str += "(" + sb + ")" + "*y";
    str += m_228->currentText();
    str += sc;
    return str;
}

DMSLinearDialog::DMSLinearDialog(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    clearWFlags(WStyle_ContextHelp);
    m_280 = 0;
    setCaption(tr("线性规划系数填写"));
    initUI();
}

void DMSLinearDialog::initUI()
{
    QBoxLayout *layout2 = new QVBoxLayout(this);
    m_212 = new QListBox(this);
    m_212->setMinimumHeight(50);
    layout2->addWidget(m_212);
    QBoxLayout *layout = new QHBoxLayout(layout2);
    m_216 = new QLineEdit(this);
    m_216->setMinimumWidth(20);
    layout->addWidget(m_216);
    QLabel *label = new QLabel(m_216, "*X", this);
    layout->addWidget(label);
    label = new QLabel(m_216, "+", this);
    layout->addWidget(label);
    m_220 = new QLineEdit(this);
    m_220->setMinimumWidth(20);
    layout->addWidget(m_220);
    label = new QLabel(m_220, "*Y", this);
    layout->addWidget(label);
    m_228 = new QComboBox(false, this);
    for (int i = 0; i < 3; i++)
        m_228->insertItem(QTextCodec::codecForName("GBK")->toUnicode(s_relations[i].latin1()));

    m_228->setCurrentItem(0);
    layout->addWidget(m_228);
    m_224 = new QLineEdit(this);
    m_224->setMinimumWidth(20);
    layout->addWidget(m_224);
    QHBox *hBox = new QHBox(this);
    layout2->addWidget(hBox);
    QPushButton *btn = new QPushButton(hBox);
    btn->setText(tr("增加"));
    connect(btn, SIGNAL(clicked()), this, SLOT(clickedAddBt()));
    btn->setFixedSize(btn->sizeHint());
    btn = new QPushButton(hBox);
    btn->setText(tr("删除"));
    connect(btn, SIGNAL(clicked()), this, SLOT(clickedDelBt()));
    btn->setFixedSize(btn->sizeHint());
    btn = new QPushButton(hBox);
    btn->setText(tr("确定"));
    connect(btn, SIGNAL(clicked()), this, SLOT(clickedOKBt()));
    btn->setFixedSize(btn->sizeHint());
    btn = new QPushButton(hBox);
    btn->setText(tr("取消"));
    connect(btn, SIGNAL(clicked()), this, SLOT(reject ()));
    btn->setFixedSize(btn->sizeHint());
    label = new QLabel(tr("目标函数:"), this);
    layout2->addWidget(label);
    layout = new QHBoxLayout(layout2);
    m_232 = new QLineEdit(this);
    m_232->setMinimumWidth(20);
    layout->addWidget(m_232);
    label = new QLabel(m_232, "*X", this);
    layout->addWidget(label);
    label = new QLabel(m_232, "+", this);
    layout->addWidget(label);
    m_236 = new QLineEdit(this);
    m_236->setMinimumWidth(20);
    layout->addWidget(m_236);
    label = new QLabel(m_236, "*Y", this);
    layout->addWidget(label);
    label = new QLabel(m_232, "+", this);
    layout->addWidget(label);
    m_240 = new QLineEdit(this);
    m_240->setMinimumWidth(20);
    layout->addWidget(m_240);
    hBox = new QHBox(this);
    layout2->addWidget(hBox);
    for (int i = 0; i < 19; i++) {
        btn = new QPushButton(bttext[i].text, hBox);
        btn->setFixedSize(17, 20);
        connect(btn, SIGNAL(clicked()), this, SLOT(clickedsignal()));
    }
    m_216->setFocus();
}

void DMSLinearDialog::clickedDelBt()
{
    int n = m_212->currentItem();
    if (n != -1) {
        m_212->removeItem(n);
        DMSCoffList *coff = m_248.at(n);
        m_248.remove(coff);
        delete coff;
    }
}

void DMSLinearDialog::clickedOKBt()
{
    if (m_248.count() == 0 || m_232->text() == "" || m_236->text() == "" || m_240->text() == "") {
        displayMessageBox();
        return;
    }
    QString sa(m_232->text());
    QString sb(m_236->text());
    QString sc(m_240->text());
    double a = 0;
    double b = 0;
    double c = 0;
    std::string s(sa.latin1());
    if (!DMSGiacFunction::JudgeFormula(s, &a)) {
        QMessageBox::information(this, tr("提示"), tr("目标方程的X的系数表达式有错!"), 1);
        m_232->setFocus();
        return;
    }
    if (fabs(a) > 5000) {
        QMessageBox::information(this, tr("提示"), tr("目标方程的X的系数太大,大于5000了!"), 1);
        m_224->setFocus();
        return;
    }
    s = sb.latin1();
    if (!DMSGiacFunction::JudgeFormula(s, &b)) {
        QMessageBox::information(this, tr("提示"), tr("目标方程的Y的系数表达式有错!"), 1);
        m_232->setFocus();
        return;
    }
    if (fabs(b) > 5000) {
        QMessageBox::information(this, tr("提示"), tr("目标方程的Y的系数太大,大于5000了!"), 1);
        m_224->setFocus();
        return;
    }
    s = sc.latin1();
    if (!DMSGiacFunction::JudgeFormula(s, &c)) {
        QMessageBox::information(this, tr("提示"), tr("目标方程的常数的表达式有错!"), 1);
        m_232->setFocus();
        return;
    }
    if (fabs(c) > 5000) {
        QMessageBox::information(this, tr("提示"), tr("目标方程的常数太大,大于5000了!"), 1);
        m_224->setFocus();
        return;
    }
    if (!m_280)
        m_280 = new DMSCoffList;
    m_280->m_0 = a;
    m_280->m_8 = sa;
    m_280->m_16 = b;
    m_280->m_24 = sb;
    m_280->m_32 = c;
    m_280->m_40 = sc;
    m_280->m_44 = 0;
    accept();
}

void DMSLinearDialog::clearConff()
{
    m_216->setText("");
    m_220->setText("");
    m_224->setText("");
}

void DMSLinearDialog::displayMessageBox()
{
    QMessageBox::information(this, tr("提示"), tr("函数的系数没有填写完整"), 1);
}

void DMSLinearDialog::clickedsignal()
{
    QPushButton *btn = (QPushButton *)sender();
    for (int i = 0; i < 19; i++) {
        if (btn->text() == bttext[i].text) {
            postKeyEvent(bttext[i].key, bttext[i].ascii, bttext[i].text);
            break;
        }
    }
}

DMSLinearDialog::~DMSLinearDialog()
{
}

void DMSLinearDialog::postKeyEvent(int key, int ascii, const QString &str)
{
    QWidget *widget = focusWidget();
    if (strcmp(widget->className(), "QLineEdit") == 0)
        QApplication::postEvent(widget, new QKeyEvent(QEvent::KeyPress, key, ascii, 0, str));
}
