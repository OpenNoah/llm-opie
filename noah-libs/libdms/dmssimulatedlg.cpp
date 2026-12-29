// Dialog: Buffon's needle and the other simulations.

#include "dmscolortable.h"
#include "dmsnames.h"
#include <iostream>     // vendor: not used

#include <qcanvas.h>
#include <qcombobox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlistbox.h>
#include <qpushbutton.h>
#include <qtextcodec.h>

#include "dmspoint.h"
#include "dmssimulatedlg.h"
#include "nmqdialog.h"

void DMSSimulateDlg::MoveLeft()
{
    int n = m_216->currentItem();
    if (n < 0)
        return;
    m_244.append(m_276.at(n));
    m_212->insertItem(QTextCodec::codecForName("GBK")->toUnicode(("点" + QString(m_276.at(n)->m_124)).latin1()));
    m_276.remove(n);
    m_216->removeItem(n);
    m_212->setCurrentItem(m_244.count() - 1);
}

void DMSSimulateDlg::FillData(QCanvas *canvas)
{
    QCanvasItemList items = canvas->allItems();
    for (uint i = 0; (int)i < (int)items.count(); i++) {
        if ((items[i]->rtti() & 0xff00) != 0x300)
            continue;
        if (QString(((DMSPoint *)items[i])->m_124) != "" && ((DMSPoint *)items[i])->m_117)
            m_244.append((DMSPoint *)items[i]);
    }
    for (int i = 0; i < (int)m_244.count(); i++)
        m_212->insertItem(QTextCodec::codecForName("GBK")->toUnicode(("点" + QString(m_244.at(i)->m_124)).latin1()));
    m_212->setCurrentItem(0);
    m_216->setCurrentItem(0);
}

void DMSSimulateDlg::MoveRight()
{
    int n = m_212->currentItem();
    if (n < 0)
        return;
    m_276.append(m_244.at(n));
    m_216->insertItem(QTextCodec::codecForName("GBK")->toUnicode(("点" + QString(m_244.at(n)->m_124)).latin1()));
    m_244.remove(n);
    m_212->removeItem(n);
    m_216->setCurrentItem(m_276.count() - 1);
}

DMSSimulateDlg::DMSSimulateDlg(QWidget *parent, const char *name, bool ok, WFlags wFlags)
    : NMQDialog(parent, name, ok, wFlags)
{
    setCaption(tr("选择参与拟合的点："));
    clearWFlags(WStyle_ContextHelp);
    m_212 = new QListBox(this);
    m_212->setFixedSize(70, 110);
    m_216 = new QListBox(this);
    m_216->setFixedSize(70, 110);
    m_224 = new QPushButton(tr("确定"), this);
    m_220 = new QPushButton(tr("取消"), this);
    m_224->setFixedSize(45, 25);
    m_220->setFixedSize(45, 25);
    m_228 = new QPushButton(tr("添加 >>"), this);
    m_228->setFixedSize(60, 28);
    m_232 = new QPushButton(tr("删除 <<"), this);
    m_232->setFixedSize(60, 28);
    m_236 = new QLabel(tr("拟合类型："), this);
    m_236->setAlignment(1);
    m_236->setFixedSize(80, 30);
    m_240 = new QComboBox(this);
    m_240->insertItem(tr("线性回归"));
    m_240->insertItem(tr("对数拟合"));
    m_240->insertItem(tr("指数拟合"));
    m_240->insertItem(tr("多项式拟合"));
    m_240->setFixedSize(120, 22);
    connect(m_220, SIGNAL(clicked()), this, SLOT(close()));
    connect(m_224, SIGNAL(clicked()), this, SLOT(accept()));
    connect(m_228, SIGNAL(clicked()), this, SLOT(MoveRight()));
    connect(m_232, SIGNAL(clicked()), this, SLOT(MoveLeft()));
    QBoxLayout *layout = new QVBoxLayout();
    layout->addStretch();
    layout->addWidget(m_228);
    layout->addSpacing(10);
    layout->addWidget(m_232);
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
    layout->addWidget(m_236, 0, 1);
    layout->addWidget(m_240);
    QBoxLayout *layout3 = new QVBoxLayout();
    layout3->addWidget(m_224);
    layout3->addWidget(m_220);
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

DMSSimulateDlg::~DMSSimulateDlg()
{
}
