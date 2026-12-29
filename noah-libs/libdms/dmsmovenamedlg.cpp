// Dialog: move the name of an object by some pixels.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include <stdio.h>

#include <qcombobox.h>
#include <qimage.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpainter.h>
#include <qpushbutton.h>
#include <qtextcodec.h>

#include "dmsmovenamedlg.h"
#include "nmqdialog.h"

static const QString s_distances[41] = {
    "-20", "-19", "-18", "-17", "-16", "-15", "-14", "-13", "-12", "-11", "-10", "-9", "-8", "-7", "-6", "-5", "-4", "-3", "-2", "-1", "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20"
};

DMSMoveNameDlg::DMSMoveNameDlg(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    setCaption(tr("提示文本框平移"));
    setFont(QFont("times", 16, 50));
    setFixedSize(180, 140);
    setBackgroundColor(Qt::white);
    initUI();
}

void DMSMoveNameDlg::initUI()
{
    m_212 = new QLabel(tr("X方向平移:"), this);
    m_220 = new QComboBox(false, this);
    m_220->setEnabled(true);
    for (int n = 0; n != 41; ++n)
        m_220->insertItem(QTextCodec::codecForName("GBK")->toUnicode(s_distances[n].latin1()), n);
    m_220->setCurrentItem(20);
    m_220->setMaxCount(40);
    m_216 = new QLabel(tr("Y方向平移:"), this);
    m_224 = new QComboBox(true, this);
    m_224->setAutoCompletion(true);
    for (int n = 0; n != 41; ++n)
        m_224->insertItem(QTextCodec::codecForName("GBK")->toUnicode(s_distances[n].latin1()), n);
    m_224->setMaxCount(40);
    m_224->setCurrentItem(20);
    m_228 = new QPushButton(tr("确定"), this, "EnterBtn");
    m_228->setFont(QFont("times", 16, 50));
    m_232 = new QPushButton(tr("取消"), this, "CancelBtn");
    m_232->setFont(QFont("times", 16, 50));
    QBoxLayout *layout = new QHBoxLayout();
    layout->addStretch();
    layout->addWidget(m_212);
    layout->addWidget(m_220);
    layout->addStretch();
    QBoxLayout *layout2 = new QHBoxLayout();
    layout2->addStretch();
    layout2->addWidget(m_216);
    layout2->addWidget(m_224);
    layout2->addStretch();
    QBoxLayout *layout3 = new QHBoxLayout();
    layout3->addStretch();
    layout3->addWidget(m_228);
    layout3->addStretch();
    layout3->addWidget(m_232);
    layout3->addStretch();
    QBoxLayout *layout4 = new QVBoxLayout(this);
    layout4->addStretch();
    layout4->addLayout(layout);
    layout4->addStretch();
    layout4->addLayout(layout2);
    layout4->addStretch();
    layout4->addLayout(layout3);
    layout4->addStretch();
    connect(m_228, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_232, SIGNAL(clicked()), this, SLOT(reject()));
}

DMSMoveNameDlg::~DMSMoveNameDlg()
{
}

void DMSMoveNameDlg::GetXcoord()
{
    m_220->currentItem();
}

void DMSMoveNameDlg::GetYcoord()
{
    m_224->currentItem();
}

void DMSMoveNameDlg::enterBtnClicked()
{
    accept();
}
