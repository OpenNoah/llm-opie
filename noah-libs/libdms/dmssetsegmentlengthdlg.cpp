// Dialog: the length of a segment.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qpushbutton.h>

#include "dmsglobals.h"
#include "dmssetsegmentlengthdlg.h"
#include "global.h"
#include "nmqdialog.h"

void DMSSetSegmentLengthDlg::setDispInfoLabel(QString &str)
{
    m_212->setText(str);
}

DMSSetSegmentLengthDlg::~DMSSetSegmentLengthDlg()
{
    Global::hideInputMethod();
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

void DMSSetSegmentLengthDlg::setLineEditDefault(double d)
{
    m_216->setText(QString::number(d, 'g', 8));
}

void DMSSetSegmentLengthDlg::enterBtnClicked()
{
    m_232 = m_216->text().toDouble();
    m_240 = m_216->text().toInt();
    accept();
}

void DMSSetSegmentLengthDlg::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Qt::Key_Enter)
        enterBtnClicked();
}

void DMSSetSegmentLengthDlg::initUI()
{
    m_212 = new QLabel(tr("请输入线段长度:"), this);
    m_216 = new QLineEdit("1.0", this);
    m_216->setMaxLength(4);
    m_216->setDefInputMethods(2, 2);
    m_220 = new QPushButton(tr("确定"), this, "EnterBtn");
    m_220->setFixedSize(50, 21);
    m_220->setFont(QFont("times", 14, 50));
    m_224 = new QPushButton(tr("取消"), this, "CancelBtn");
    m_224->setFixedSize(50, 21);
    m_224->setFont(QFont("times", 14, 50));
    QHBoxLayout *layout = new QHBoxLayout();
    layout->addSpacing(10);
    layout->addWidget(m_212);
    layout->addWidget(m_216);
    layout->addStretch();
    QHBoxLayout *layout2 = new QHBoxLayout();
    layout2->addStretch();
    layout2->addWidget(m_220);
    layout2->addStretch();
    layout2->addWidget(m_224);
    layout2->addStretch();
    QVBoxLayout *layout3 = new QVBoxLayout(this);
    layout3->addSpacing(10);
    layout3->addLayout(layout);
    layout3->addSpacing(5);
    layout3->addLayout(layout2);
    layout3->addStretch();
    connect(m_220, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_224, SIGNAL(clicked()), this, SLOT(reject()));
    m_232 = 0;
    m_240 = 0;
}

DMSSetSegmentLengthDlg::DMSSetSegmentLengthDlg(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true, 0, true)
{
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("设置定长线段"));
    setFont(QFont("times", 16, 50));
    setFixedSize(gScreenWidth, gScreenHeight);
    SetCustomButtons(0);
    initUI();
    if (gScreenWidth == 320) {
        showMaximized();
        return;
    }
    setFixedSize(320, 220);
    move((gScreenWidth - 320) / 2, (gScreenHeight - 240) / 2);
}
