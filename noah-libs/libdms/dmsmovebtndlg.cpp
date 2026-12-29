// Dialog: a button that moves points to others.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include <stdio.h>

#include <qcombobox.h>
#include <qglist.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlistbox.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qtextcodec.h>

#include "dmsbaseattribute.h"
#include "dmsexpressiontext.h"
#include "dmsformulaimage.h"
#include "dmsmovebtndlg.h"
#include "nmqdialog.h"

DMSMoveBtnDlg::~DMSMoveBtnDlg()
{
}

DMSMoveBtnDlg::DMSMoveBtnDlg(QWidget *parent, const char *name, bool ok, WFlags wFlags)
    : NMQDialog(parent, name, ok, wFlags)
{
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("选择运动点"));
    initUI();
}

void DMSMoveBtnDlg::initUI()
{
    DMSBaseAttribute *attr;
    QListBox *listBox = new QListBox(this);
    m_212 = listBox;
    listBox->setFixedSize(70, 110);
    QList<DMSBaseAttribute> *list = &DMSBaseAttribute::m_ItemIdList;
    int n = list->count();
    for (int i = 0; i < n; i++) {
        attr = list->at(i);
        if ((attr->getRTTI() == 775 || attr->getRTTI() == 773) && QString(attr->m_124) != "") {
            m_212->insertItem(tr("点") + QString(attr->m_124));
            m_256.append(attr);
        }
    }
    listBox = new QListBox(this);
    m_216 = listBox;
    listBox->setFixedSize(70, 110);
    m_216->setCurrentItem(0);
    m_212->setCurrentItem(0);
    QPushButton *btn = new QPushButton(tr("确定"), this);
    connect(btn, SIGNAL(clicked()), this, SLOT(clickEnterBtn()));
    QPushButton *btn2 = new QPushButton(tr("取消"), this);
    connect(btn2, SIGNAL(clicked()), this, SLOT(reject()));
    QPushButton *btn3 = new QPushButton(tr("添加 >>"), this);
    QPushButton *btn4 = new QPushButton(tr("删除 <<"), this);
    connect(btn3, SIGNAL(clicked()), this, SLOT(MoveRight()));
    connect(btn4, SIGNAL(clicked()), this, SLOT(MoveLeft()));
    QLabel *label = new QLabel(tr("速度："), this);
    label->setAlignment(1);
    label->setFixedSize(80, 30);
    m_220 = new QComboBox(this);
    m_220->insertItem(tr("慢速"));
    m_220->insertItem(tr("中速"));
    m_220->insertItem(tr("快速"));
    m_220->setFixedSize(100, 22);
    m_220->setCurrentItem(1);
    QBoxLayout *layout = new QVBoxLayout();
    layout->addStretch();
    layout->addWidget(btn3);
    layout->addSpacing(10);
    layout->addWidget(btn4);
    layout->addStretch();
    QBoxLayout *layout2 = new QHBoxLayout();
    layout2->addSpacing(10);
    layout2->addWidget(m_212);
    layout2->addSpacing(5);
    layout2->addLayout(layout);
    layout2->addSpacing(5);
    layout2->addWidget(m_216);
    layout2->addSpacing(10);
    layout = new QVBoxLayout();
    layout->addWidget(label, 0, 1);
    layout->addWidget(m_220);
    QBoxLayout *layout3 = new QVBoxLayout();
    layout3->addWidget(btn);
    layout3->addWidget(btn2);
    QBoxLayout *layout4 = new QHBoxLayout();
    layout4->addSpacing(5);
    layout4->addLayout(layout);
    layout4->addSpacing(10);
    layout4->addLayout(layout3);
    layout4->addSpacing(5);
    layout = new QVBoxLayout(this);
    layout->addSpacing(10);
    layout->addLayout(layout2);
    layout->addSpacing(10);
    layout->addLayout(layout4);
    layout->addSpacing(10);
}

void DMSMoveBtnDlg::clickEnterBtn()
{
    if (m_224.count() == 0)
        QMessageBox::warning(0, QObject::tr("提示"), QObject::tr("没有选择运动对象!"));
    else
        accept();
}

void DMSMoveBtnDlg::addSelect(int id)
{
    DMSBaseAttribute *attr = 0;
    int i;
    for (i = 0; (uint)i < m_256.count(); i++) {
        attr = m_256.at(i);
        if (m_256.at(i)->m_76 == id) {
            attr = m_256.at(i);
            break;
        }
    }
    if (attr) {
        m_224.append(attr);
        m_216->insertItem(QTextCodec::codecForName("GBK")->toUnicode(("点" + QString(attr->m_124)).latin1()));
        m_256.remove(attr);
        m_212->removeItem(i);
        m_216->setCurrentItem(m_224.count() - 1);
    }
}

void DMSMoveBtnDlg::MoveRight()
{
    int n = m_212->currentItem();
    if (n < 0)
        return;
    m_224.append(m_256.at(n));
    m_216->insertItem(QTextCodec::codecForName("GBK")->toUnicode(("点" + QString(m_256.at(n)->m_124)).latin1()));
    m_256.remove(n);
    m_212->removeItem(n);
    m_216->setCurrentItem(m_224.count() - 1);
}

void DMSMoveBtnDlg::MoveLeft()
{
    int n = m_216->currentItem();
    if (n < 0)
        return;
    m_256.append(m_224.at(n));
    m_212->insertItem(QTextCodec::codecForName("GBK")->toUnicode(("点" + QString(m_224.at(n)->m_124)).latin1()));
    m_224.remove(n);
    m_216->removeItem(n);
    m_212->setCurrentItem(m_256.count() - 1);
}

unsigned int DMSMoveBtnDlg::getMoveSpeed()
{
    int n = m_220->currentItem();
    if (n < 0 || n > 2)
        n = 1;
    return n;
}

void DMSMoveBtnDlg::setMoveSpeed(int n)
{
    if ((uint)n > 2)
        n = 1;
    m_220->setCurrentItem(n);
}
