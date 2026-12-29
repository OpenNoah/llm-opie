// Dialog: one line of text.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <qcombobox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qmultilineedit.h>
#include <qpushbutton.h>
#include <qtextcodec.h>

#include "cdinputdialog.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "global.h"
#include "nmqdialog.h"
#include "qpeapplication.h"

// The two lists under the input line.
static const QString s_photo1[] = {
    QObject::tr("数学符号"), "=", "°", "π", "^", "!", "+", "-", "*", "/", "∥", "⊥"
};

static const QString s_photo2[] = {
    QObject::tr("特殊字符"), "α", "β", "γ", "δ", "ε", "ζ", "η", "θ", "ι", "κ", "λ", "μ", "ν",
    "ξ", "ο", "π", "ρ", "σ", "τ", "υ", "φ", "χ", "ψ", "ω", "Γ", "Δ", "Θ", "Λ", "Ξ", "Π",
    "Σ", "Φ", "Ψ", "Ω", "∠", "△"
};

CDInputDialog::CDInputDialog(QString str2, int n2, QWidget *parent, const char *name, bool ok2, WFlags wFlags)
    : NMQDialog(parent, name, true, 0, true)
{
    char *p;
    int n;
    m_256 = n2;
    QFont font2(font());
    font2.setPointSize(9);
    setFont(font2);
    bool ok = gScreenWidth == 320;
    clearWFlags(WStyle_ContextHelp);
    if (ok) {
        setFixedSize(320, gScreenHeight);
    } else {
        setFixedSize(320, 220);
        move((gScreenWidth - 320) / 2, (gScreenHeight - 240) / 2);
    }
    setFont(QFont("times", 16, 50));
    setCaption("");
    Global::setInputMethods(31);
    m_216 = new QLabel(QTextCodec::codecForName("GBK")->toUnicode(""), this);
    m_216->setFixedSize(60, 24);
    m_220 = new QMultiLineEdit(this);
    m_220->insertLine(str2, 0);
    m_220->setMaxLength(100);
    if (m_256 == 0 || (m_220->setMaxLines(m_256), m_256 != 1))
        n = 42;
    else
        n = 24;
    m_220->setFixedSize(256, n);
    m_220->setCursorPosition(0, 0);
    m_220->setFocus();
    m_224 = new QComboBox(false, this);
    m_224->setFixedSize(90, 23);
    for (int i = 0; i < 12; i++)
        m_224->insertItem(tr(s_photo1[i].latin1()), i);
    m_224->setMaxCount(11);
    m_224->setCurrentItem(0);
    m_228 = new QComboBox(false, this);
    m_228->setFixedSize(90, 23);
    for (int i = 0; i < 37; i++)
        m_228->insertItem(tr(s_photo2[i].latin1()), i);
    m_228->setMaxCount(36);
    m_228->setCurrentItem(0);
    m_232 = new QPushButton(tr("确定"), this, "EnterBtn");
    m_232->setFixedSize(50, 24);
    m_236 = new QPushButton(tr("取消"), this, "CancelBtn");
    m_236->setFixedSize(50, 24);
    m_252 = new QHBoxLayout();
    m_252->addStretch();
    m_252->addWidget(m_216);
    m_252->addWidget(m_220);
    m_252->addStretch();
    m_248 = new QHBoxLayout();
    m_248->addStretch();
    m_248->addWidget(m_224);
    m_248->addStretch();
    m_248->addWidget(m_228);
    m_248->addStretch();
    m_244 = new QHBoxLayout();
    m_244->addStretch();
    m_244->addWidget(m_232);
    m_244->addStretch();
    m_244->addWidget(m_236);
    m_244->addStretch();
    m_240 = new QVBoxLayout(this);
    m_240->addSpacing(10);
    m_240->addLayout(m_252);
    m_240->addSpacing(5);
    m_240->addLayout(m_248);
    m_240->addSpacing(5);
    m_240->addLayout(m_244);
    m_240->addStretch();
    connect(m_224, SIGNAL(activated (int)), this, SLOT(SetPhoto1Clicked(int)));
    connect(m_228, SIGNAL(activated (int)), this, SLOT(SetPhoto2Clicked(int)));
    connect(m_232, SIGNAL(clicked()), this, SLOT(EnterBtnClicked()));
    connect(m_236, SIGNAL(clicked()), this, SLOT(reject()));
}

void CDInputDialog::SetPhoto1Clicked(int n)
{
    if (n == 0)
        return;
    m_220->insert(tr(s_photo1[n].latin1()));
    m_220->setFocus();
    m_224->setCurrentItem(0);
}

void CDInputDialog::SetPhoto2Clicked(int n)
{
    if (n == 0)
        return;
    m_220->insert(tr(s_photo2[n].latin1()));
    m_220->setFocus();
    m_228->setCurrentItem(0);
}

CDInputDialog::~CDInputDialog()
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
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
    if (m_232) {
        delete m_232;
        m_232 = 0;
    }
    if (m_236) {
        delete m_236;
        m_236 = 0;
    }
    if (m_244) {
        delete m_244;
        m_244 = 0;
    }
    if (m_248) {
        delete m_248;
        m_248 = 0;
    }
    if (m_252) {
        delete m_252;
        m_252 = 0;
    }
    if (m_240) {
        delete m_240;
        m_240 = 0;
    }
}

void CDInputDialog::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Qt::Key_Enter)
        EnterBtnClicked();
}

void CDInputDialog::EnterBtnClicked()
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    accept();
}

void CDInputDialog::SetLabel(const QString &str)
{
    m_216->setText(str);
    int w = str.length() * 16;
    m_216->setFixedSize(w, 24);
    int h;
    if (m_256 == 1)
        h = 24;
    else
        h = 46;
    if (w <= 0)
        h = 140;
    m_220->setFixedSize(316 - w, h);
}

void CDInputDialog::setIm(unsigned short im, unsigned short defIm)
{
    m_220->setDefInputMethods(im, defIm);
}

void CDInputDialog::SetCaption(const QString &str)
{
    setCaption(str);
}
