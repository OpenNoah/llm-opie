// Dialog: a ratio, as number, by two lines or by an expression.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qtextcodec.h>

#include "dmsgeometry.h"
#include "dmssetratiodlg.h"
#include "nmqdialog.h"
#include "presslabel.h"

DMSSetRatioDlg::~DMSSetRatioDlg()
{
    if (m_212) {
        delete m_212;
        m_212 = 0;
    }
    if (m_216) {
        delete m_216;
        m_216 = 0;
    }
    if (m_220) {
        delete m_220;
        m_220 = 0;
    }
    if (m_224) {
        delete m_224;
        m_224 = 0;
    }
}

DMSSetPiontDlg::~DMSSetPiontDlg()
{
    if (m_216) {
        delete m_216;
        m_216 = 0;
    }
    if (m_220) {
        delete m_220;
        m_220 = 0;
    }
    if (m_224) {
        delete m_224;
        m_224 = 0;
    }
    if (m_228) {
        delete m_228;
        m_228 = 0;
    }
    if (m_236) {
        delete m_236;
        m_236 = 0;
    }
    if (m_240) {
        delete m_240;
        m_240 = 0;
    }
}

DMSLineEdit::~DMSLineEdit()
{
}

DMSLineEdit::DMSLineEdit(QString str, QWidget *parent, const char *name)
    : QLineEdit(str, parent, name)
{
    setReadOnly(true);
}

// May the character be typed at the cursor (1) or not (0)?
int DMSSetRatioDlg::isSuitable(char c)
{
    QString str = m_216->text();
    int pos = m_216->cursorPosition();
    if (c >= '1' && c <= '9') {
        if (str.find('0') == 0 && pos != 0) {
            if (pos <= str.find('.'))
                return 0;
        }
        return 1;
    } else if (c == '0') {
        if (pos == 0) {
            if (str.length() == 0)
                return 1;
            return 0;
        }
        if (str.find(c) == 0 && pos == 1)
            return 0;
        return 1;
    } else if (c == '.') {
        if (pos == 0)
            return 0;
        if (str.find(c) > 0)
            return 0;
        return 1;
    } else {
        if (pos != 0)
            return 0;
        if (str.find('-') > 0)
            return 0;
        return 1;
    }
}

void DMSSetRatioDlg::enterFuhaodecClicked()
{
    if (isSuitable('-') != 0)
        m_216->insert("-");
}

void DMSSetRatioDlg::enterFuhaodotClicked()
{
    if (isSuitable('.') != 0)
        m_216->insert(".");
}

void DMSSetRatioDlg::enterFuhao9Clicked()
{
    if (isSuitable('9') != 0)
        m_216->insert("9");
}

void DMSSetRatioDlg::enterFuhao8Clicked()
{
    if (isSuitable('8') != 0)
        m_216->insert("8");
}

void DMSSetRatioDlg::enterFuhao7Clicked()
{
    if (isSuitable('7') != 0)
        m_216->insert("7");
}

void DMSSetRatioDlg::enterFuhao6Clicked()
{
    if (isSuitable('6') != 0)
        m_216->insert("6");
}

void DMSSetRatioDlg::enterFuhao5Clicked()
{
    if (isSuitable('5') != 0)
        m_216->insert("5");
}

void DMSSetRatioDlg::enterFuhao4Clicked()
{
    if (isSuitable('4') != 0)
        m_216->insert("4");
}

void DMSSetRatioDlg::enterFuhao3Clicked()
{
    if (isSuitable('3') != 0)
        m_216->insert("3");
}

void DMSSetRatioDlg::enterFuhao2Clicked()
{
    if (isSuitable('2') != 0)
        m_216->insert("2");
}

void DMSSetRatioDlg::enterFuhao1Clicked()
{
    if (isSuitable('1') != 0)
        m_216->insert("1");
}

void DMSSetRatioDlg::enterFuhao0Clicked()
{
    if (isSuitable('0') != 0)
        m_216->insert("0");
}

void DMSSetRatioDlg::enterBtnClicked()
{
    m_280 = m_216->text().toDouble();
    accept();
}

void DMSSetRatioDlg::initUI()
{
    m_212 = new QLabel(tr("请输入比率:"), this);
    m_216 = new DMSLineEdit("1.0", this);
    m_216->setMaxLength(6);
    m_220 = new QPushButton(tr("确定"), this, "EnterBtn");
    m_220->setFixedSize(50, 21);
    m_220->setFont(QFont("times", 14, 50));
    m_224 = new QPushButton(tr("取消"), this, "CancelBtn");
    m_224->setFixedSize(50, 21);
    m_224->setFont(QFont("times", 14, 50));
    m_228 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("0"), this, "Fuhao0");
    m_228->setFixedSize(21, 21);
    m_232 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("1"), this, "Fuhao0");
    m_232->setFixedSize(21, 21);
    m_236 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("2"), this, "Fuhao0");
    m_236->setFixedSize(21, 21);
    m_240 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("3"), this, "Fuhao0");
    m_240->setFixedSize(21, 21);
    m_244 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("4"), this, "Fuhao0");
    m_244->setFixedSize(21, 21);
    m_248 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("5"), this, "Fuhao0");
    m_248->setFixedSize(21, 21);
    m_252 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("6"), this, "Fuhao0");
    m_252->setFixedSize(21, 21);
    m_256 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("7"), this, "Fuhao0");
    m_256->setFixedSize(21, 21);
    m_260 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("8"), this, "Fuhao0");
    m_260->setFixedSize(21, 21);
    m_264 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("9"), this, "Fuhao0");
    m_264->setFixedSize(21, 21);
    m_268 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("."), this, "Fuhaodot");
    m_268->setFixedSize(21, 21);
    m_272 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("-"), this, "Fuhaodec");
    m_272->setFixedSize(21, 21);
    QHBoxLayout *layout = new QHBoxLayout();
    layout->addSpacing(10);
    layout->addWidget(m_212);
    layout->addStretch();
    QHBoxLayout *layout2 = new QHBoxLayout();
    layout2->addSpacing(10);
    layout2->addWidget(m_216);
    layout2->addStretch();
    QHBoxLayout *layout3 = new QHBoxLayout();
    layout3->addSpacing(25);
    layout3->addWidget(m_228);
    layout3->addWidget(m_232);
    layout3->addWidget(m_236);
    layout3->addWidget(m_240);
    layout3->addWidget(m_244);
    layout3->addWidget(m_248);
    layout3->addStretch();
    QHBoxLayout *layout4 = new QHBoxLayout();
    layout4->addSpacing(25);
    layout4->addWidget(m_252);
    layout4->addWidget(m_256);
    layout4->addWidget(m_260);
    layout4->addWidget(m_264);
    layout4->addWidget(m_268);
    layout4->addWidget(m_272);
    layout4->addStretch();
    QHBoxLayout *layout5 = new QHBoxLayout();
    layout5->addStretch();
    layout5->addWidget(m_220);
    layout5->addStretch();
    layout5->addWidget(m_224);
    layout5->addStretch();
    QVBoxLayout *layout6 = new QVBoxLayout(this);
    layout6->addSpacing(10);
    layout6->addLayout(layout);
    layout6->addSpacing(5);
    layout6->addLayout(layout2);
    layout6->addSpacing(5);
    layout6->addLayout(layout3);
    layout6->addSpacing(5);
    layout6->addLayout(layout4);
    layout6->addSpacing(5);
    layout6->addLayout(layout5);
    layout6->addStretch();
    connect(m_220, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_224, SIGNAL(clicked()), this, SLOT(reject()));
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
    connect(m_268, SIGNAL(clicked()), this, SLOT(enterFuhaodotClicked()));
    connect(m_272, SIGNAL(clicked()), this, SLOT(enterFuhaodecClicked()));
    m_280 = 0.0;
}

DMSSetRatioDlg::DMSSetRatioDlg(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    setCaption(tr("设置比率"));
    setFont(QFont("times", 16, 50));
    setFixedSize(180, 90);
    initUI();
}

void DMSLineEdit::keyPressEvent(QKeyEvent *e)
{
    QString str = text();
    if (e->key() == Qt::Key_0 || e->key() == Qt::Key_1 || e->key() == Qt::Key_2
        || e->key() == Qt::Key_3 || e->key() == Qt::Key_4 || e->key() == Qt::Key_5
        || e->key() == Qt::Key_6 || e->key() == Qt::Key_7 || e->key() == Qt::Key_8
        || e->key() == Qt::Key_9) {
        if (str.compare("0") == 0)
            backspace();
        QLineEdit::keyPressEvent(e);
        setText(QString::number(text().toDouble(), 'g', 14));
    } else if (e->key() == Qt::Key_Up || e->key() == Qt::Key_Down
               || e->key() == Qt::Key_Left || e->key() == Qt::Key_Right) {
        QLineEdit::keyPressEvent(e);
    } else if (e->key() == Qt::Key_BackSpace) {
        if ((int)str.length() > 1)
            QLineEdit::keyPressEvent(e);
        else
            setText("");
    } else if (e->key() == Qt::Key_Period) {
        if (str.find(".") == -1)
            QLineEdit::keyPressEvent(e);
    } else if (e->key() == Qt::Key_Minus) {
        double d = str.toDouble();
        setText(QString::number(-d, 'g', 14));
    } else {
        QWidget::keyPressEvent(e);
    }
}

void DMSSetPiontDlg::InputDigit(char *name)
{
    int n = strcmp(name, "del");
    if (m_220->hasFocus()) {
        if (n != 0)
            m_220->insert(QTextCodec::codecForName("GBK")->toUnicode(name));
        else
            m_220->backspace();
    } else if (m_228->hasFocus()) {
        if (n != 0)
            m_228->insert(QTextCodec::codecForName("GBK")->toUnicode(name));
        else
            m_228->backspace();
    }
}

void DMSSetPiontDlg::enterBtnClicked()
{
    m_248 = m_220->text().toDouble();
    m_256 = m_228->text().toDouble();
    accept();
}

void DMSSetPiontDlg::initUI(double d, double d2)
{
    m_216 = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("X:"), this);
    m_216->setFixedSize(30, 21);
    m_220 = new DMSLineEdit(QString("%1").arg(d, 0, 'g'), this);
    m_220->setMaxLength(6);
    m_220->setFixedSize(80, 21);
    m_220->end(true);
    m_224 = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("Y:"), this);
    m_224->setFixedSize(30, 21);
    m_228 = new DMSLineEdit(QString("%1").arg(d2, 0, 'g'), this);
    m_228->setMaxLength(6);
    m_228->setFixedSize(80, 21);
    m_228->end(true);
    m_232 = new ImeDigit(22, 21, this);
    m_236 = new QPushButton(tr("确定"), this, "EnterBtn");
    m_236->setFixedSize(50, 21);
    m_236->setFont(QFont("times", 16, 50));
    m_240 = new QPushButton(tr("取消"), this, "CancelBtn");
    m_240->setFixedSize(50, 21);
    m_240->setFont(QFont("times", 16, 50));
    QHBoxLayout *layout = new QHBoxLayout();
    layout->addStretch();
    layout->addWidget(m_216);
    layout->addWidget(m_220);
    layout->addStretch();
    QHBoxLayout *layout2 = new QHBoxLayout();
    layout2->addStretch();
    layout2->addWidget(m_224);
    layout2->addWidget(m_228);
    layout2->addStretch();
    QHBoxLayout *layout3 = new QHBoxLayout();
    layout3->addSpacing(20);
    layout3->addWidget(m_232);
    layout3->addSpacing(20);
    QHBoxLayout *layout4 = new QHBoxLayout();
    layout4->addStretch();
    layout4->addWidget(m_236);
    layout4->addStretch();
    layout4->addWidget(m_240);
    layout4->addStretch();
    QVBoxLayout *layout5 = new QVBoxLayout(this);
    layout5->addSpacing(10);
    layout5->addLayout(layout);
    layout5->addSpacing(5);
    layout5->addLayout(layout2);
    layout5->addSpacing(10);
    layout5->addLayout(layout3);
    layout5->addSpacing(10);
    layout5->addLayout(layout4);
    layout5->addStretch();
    connect(m_236, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_240, SIGNAL(clicked()), this, SLOT(reject()));
    connect(m_232, SIGNAL(ClickInputChar(char *)), this, SLOT(InputDigit(char *)));
}

DMSSetPiontDlg::DMSSetPiontDlg(double d, double d2, QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    setCaption(tr("设置坐标值"));
    setFont(QFont("times", 16, 50));
    setFixedSize(180, 90);
    clearWFlags(WStyle_ContextHelp);
    initUI(d, d2);
}
