// Dialog: move an object along another one.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include <qcheckbox.h>
#include <qgroupbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qtextcodec.h>

#include "dmsdialog.h"
#include "dmsmovedlg.h"
#include "dmssetratiodlg.h"
#include "nmqdialog.h"

DMSMoveDlg::~DMSMoveDlg()
{
}

void DMSMoveDlg::SetMoveArg()
{
    DMSDialog *dialog = new DMSDialog(3);
    dialog->setCaption(tr("设置平移量："));
    dialog->setLabelName(tr("水平平移："));
    dialog->setLabelText(tr("垂直平移："));
    dialog->setName(m_216->text());
    dialog->setValue(m_224->text());
    if (dialog->exec(false) == 1) {
        m_244 = dialog->getValueName();
        m_248 = dialog->getValueVal();
        m_216->setText(QTextCodec::codecForName("GBK")->toUnicode(m_244.latin1()));
        m_224->setText(QTextCodec::codecForName("GBK")->toUnicode(m_248.latin1()));
    }
    delete dialog;
}

void DMSMoveDlg::enterBtnClicked()
{
    m_256 = m_216->text().toDouble();
    m_264 = m_224->text().toDouble();
    m_244 = m_244 == "" ? m_216->text() : m_244;
    m_248 = m_248 == "" ? m_224->text() : m_248;
    if (m_244 != "" && m_248 != "")
        accept();
    else
        QMessageBox::warning(0, tr("警告"), tr("请输入参数。"));
}

DMSMoveDlg::DMSMoveDlg(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("设置平移"));
    setFont(QFont("times", 16, 50));
    setFixedSize(200, 90);
    initUI();
}

void DMSMoveDlg::initUI()
{
    m_212 = new QLabel(tr("水平方向: "), this);
    m_216 = new DMSLineEdit("2.0", this);
    m_216->setFixedWidth(80);
    m_220 = new QLabel(tr("垂直方向: "), this);
    m_224 = new DMSLineEdit("2.0", this);
    m_224->setFixedWidth(80);
    m_228 = new QCheckBox(tr(" 新建 "), this);
    m_228->setChecked(true);
    m_232 = new QPushButton(tr("确定"), this, "EnterBtn");
    m_232->setFixedSize(50, 21);
    m_232->setFont(QFont("times", 14, 50));
    m_240 = new QPushButton(tr("参数"), this);
    m_240->setFixedSize(40, 21);
    m_236 = new QPushButton(tr("取消"), this, "CancelBtn");
    m_236->setFixedSize(50, 21);
    m_236->setFont(QFont("times", 14, 50));
    QHBoxLayout *layout = new QHBoxLayout();
    layout->addSpacing(5);
    layout->addWidget(m_212);
    layout->addWidget(m_216);
    layout->addWidget(m_240);
    QHBoxLayout *layout2 = new QHBoxLayout();
    layout2->addSpacing(5);
    layout2->addWidget(m_220);
    layout2->addWidget(m_224);
    layout2->addWidget(m_240);
    QHBoxLayout *layout3 = new QHBoxLayout();
    layout3->addStretch();
    layout3->addWidget(m_228);
    layout3->addStretch();
    layout3->addWidget(m_232);
    layout3->addStretch();
    layout3->addWidget(m_236);
    layout3->addStretch();
    QVBoxLayout *layout4 = new QVBoxLayout(this);
    layout4->addSpacing(10);
    layout4->addLayout(layout);
    layout4->addSpacing(5);
    layout4->addLayout(layout2);
    layout4->addSpacing(5);
    layout4->addLayout(layout3);
    layout4->addStretch();
    connect(m_232, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_236, SIGNAL(clicked()), this, SLOT(reject()));
    connect(m_240, SIGNAL(clicked()), this, SLOT(SetMoveArg()));
    m_256 = 0.0;
    m_264 = 0.0;
}
