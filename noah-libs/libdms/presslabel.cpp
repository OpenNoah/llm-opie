// A label that reports press and release.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include <qframe.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qtextcodec.h>

#include "presslabel.h"

ImeDigit::ImeDigit(int n, int n2, QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    initUI(n, n2);
}

void ImeDigit::initUI(int n, int n2)
{
    setBackgroundColor(Qt::white);
    m_188 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("0"), this, "Fuhao0");
    m_188->setFixedSize(n, n2);
    m_192 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("1"), this, "Fuhao1");
    m_192->setFixedSize(n, n2);
    m_196 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("2"), this, "Fuhao2");
    m_196->setFixedSize(n, n2);
    m_200 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("3"), this, "Fuhao3");
    m_200->setFixedSize(n, n2);
    m_204 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("4"), this, "Fuhao4");
    m_204->setFixedSize(n, n2);
    m_208 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("5"), this, "Fuhao5");
    m_208->setFixedSize(n, n2);
    m_212 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("6"), this, "Fuhao6");
    m_212->setFixedSize(n, n2);
    m_216 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("7"), this, "Fuhao7");
    m_216->setFixedSize(n, n2);
    m_220 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("8"), this, "Fuhao8");
    m_220->setFixedSize(n, n2);
    m_224 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("9"), this, "Fuhao9");
    m_224->setFixedSize(n, n2);
    m_236 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("-"), this, "Fuhaodot");
    m_236->setFixedSize(n, n2);
    m_240 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode(" "), this, "Fuhaodel");
    m_240->setFixedSize(n, n2);
    m_228 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("."), this, "Fuhaodot");
    m_228->setFixedSize(n, n2);
    m_232 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("←"), this, "Fuhaodel");
    m_232->setFixedSize(n, n2);
    QHBoxLayout *layout = new QHBoxLayout();
    layout->addWidget(m_192);
    layout->addWidget(m_196);
    layout->addWidget(m_200);
    layout->addWidget(m_204);
    layout->addWidget(m_208);
    layout->addWidget(m_228);
    layout->addWidget(m_236);
    QHBoxLayout *layout2 = new QHBoxLayout();
    layout2->addWidget(m_212);
    layout2->addWidget(m_216);
    layout2->addWidget(m_220);
    layout2->addWidget(m_224);
    layout2->addWidget(m_188);
    layout2->addWidget(m_240);
    layout2->addWidget(m_232);
    QVBoxLayout *layout3 = new QVBoxLayout(this);
    layout3->addLayout(layout);
    layout3->addLayout(layout2);
    connect(m_188, SIGNAL(clicked()), this, SLOT(enterFuhao0Clicked()));
    connect(m_192, SIGNAL(clicked()), this, SLOT(enterFuhao1Clicked()));
    connect(m_196, SIGNAL(clicked()), this, SLOT(enterFuhao2Clicked()));
    connect(m_200, SIGNAL(clicked()), this, SLOT(enterFuhao3Clicked()));
    connect(m_204, SIGNAL(clicked()), this, SLOT(enterFuhao4Clicked()));
    connect(m_208, SIGNAL(clicked()), this, SLOT(enterFuhao5Clicked()));
    connect(m_212, SIGNAL(clicked()), this, SLOT(enterFuhao6Clicked()));
    connect(m_216, SIGNAL(clicked()), this, SLOT(enterFuhao7Clicked()));
    connect(m_220, SIGNAL(clicked()), this, SLOT(enterFuhao8Clicked()));
    connect(m_224, SIGNAL(clicked()), this, SLOT(enterFuhao9Clicked()));
    connect(m_228, SIGNAL(clicked()), this, SLOT(enterFuhaoDotClicked()));
    connect(m_232, SIGNAL(clicked()), this, SLOT(enterFuhaoDelClicked()));
    connect(m_236, SIGNAL(clicked()), this, SLOT(enterFuhaoDecClicked()));
    connect(m_240, SIGNAL(clicked()), this, SLOT(enterFuhaoSpaceClicked()));
}

PressLabel::PressLabel(QWidget *parent, const char *name, WFlags wFlags)
    : QLabel(parent, name, wFlags)
{
}

PressLabel::PressLabel(const QString &str, QWidget *parent, const char *name, WFlags wFlags)
    : QLabel(str, parent, name, wFlags)
{
}

PressLabel::PressLabel(QWidget *parent, const QString &str, QWidget *parent2, const char *name, WFlags wFlags)
    : QLabel(parent, str, parent2, name, wFlags)
{
}

void PressLabel::mousePressEvent(QMouseEvent *e)
{
    QWidget::mousePressEvent(e);
    clicked(this);
}

PressLineEdit::PressLineEdit(QWidget *parent, const char *name)
    : QLineEdit(parent, name)
{
    m_204 = true;
}

PressLineEdit::PressLineEdit(const QString &str, QWidget *parent, const char *name)
    : QLineEdit(str, parent, name)
{
}

void PressLineEdit::mousePressEvent(QMouseEvent *e)
{
    QLineEdit::mousePressEvent(e);
    if (!m_204)
        return;
    clicked();
}

ImeDigit::~ImeDigit()
{
}

void ImeDigit::enterFuhao0Clicked()
{
    EntercharClicked("0");
}

void ImeDigit::enterFuhao1Clicked()
{
    EntercharClicked("1");
}

void ImeDigit::enterFuhao2Clicked()
{
    EntercharClicked("2");
}

void ImeDigit::enterFuhao3Clicked()
{
    EntercharClicked("3");
}

void ImeDigit::enterFuhao4Clicked()
{
    EntercharClicked("4");
}

void ImeDigit::enterFuhao5Clicked()
{
    EntercharClicked("5");
}

void ImeDigit::enterFuhao6Clicked()
{
    EntercharClicked("6");
}

void ImeDigit::enterFuhao7Clicked()
{
    EntercharClicked("7");
}

void ImeDigit::enterFuhao8Clicked()
{
    EntercharClicked("8");
}

void ImeDigit::enterFuhao9Clicked()
{
    EntercharClicked("9");
}

void ImeDigit::enterFuhaoDotClicked()
{
    EntercharClicked(".");
}

void ImeDigit::enterFuhaoDecClicked()
{
    EntercharClicked("-");
}

void ImeDigit::enterFuhaoSpaceClicked()
{
    EntercharClicked(" ");
}

void ImeDigit::enterFuhaoDelClicked()
{
    EntercharClicked("del");
}

void ImeDigit::EntercharClicked(char *name)
{
    ClickInputChar(name);
}
