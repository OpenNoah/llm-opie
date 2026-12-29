// Dialog: the controls of one moving object.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qlistbox.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qtextcodec.h>

#include "dmsbaseattribute.h"
#include "dmsexpressiontext.h"
#include "dmsformulaimage.h"
#include "dmsglobals.h"
#include "dmsline.h"
#include "dmsmovecontroldlg.h"
#include "nmqdialog.h"

DMSMoveControlDlg::DMSMoveControlDlg(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    QFont font2(font());
    font2.setPixelSize(14);
    setFont(font2);
    setCaption(tr("轨迹跟踪"));
    setFixedSize(gScreenWidth, gScreenHeight);
    move(0, 0);
    initUI();
    clearWFlags(WStyle_ContextHelp);
}

void DMSMoveControlDlg::initUI()
{
    m_212 = new QListBox(this);
    m_216 = new QListBox(this);
    QBoxLayout *layout = new QHBoxLayout();
    m_264 = new QPushButton(this);
    m_264->setText(tr("确定"));
    connect(m_264, SIGNAL(clicked()), this, SLOT(clickedOKBt()));
    m_268 = new QPushButton(this);
    m_268->setText(tr("取消"));
    connect(m_268, SIGNAL(clicked()), this, SLOT(reject ()));
    layout->addStretch();
    layout->addWidget(m_264);
    layout->addStretch();
    layout->addWidget(m_268);
    layout->addStretch();
    QBoxLayout *layout2 = new QVBoxLayout();
    QLabel *label = new QLabel(this);
    layout2->addWidget(label);
    label->setFrameStyle(50);
    label->setText(tr("主动点"));
    m_272 = new QLineEdit(this);
    layout2->addWidget(m_272);
    m_272->setText("");
    m_272->setReadOnly(true);
    QPushButton *btn = new QPushButton(this);
    btn->setText(tr("删除"));
    layout2->addWidget(btn);
    connect(btn, SIGNAL(clicked()), this, SLOT(clickedmoveBt()));
    btn = new QPushButton(this);
    layout2->addWidget(btn);
    btn->setText(tr("添加"));
    connect(btn, SIGNAL(clicked()), this, SLOT(clickedmoveokBt()));
    layout2->addStretch();
    QBoxLayout *layout3 = new QVBoxLayout();
    label = new QLabel(this);
    layout3->addWidget(label);
    label->setFrameStyle(50);
    label->setText(tr("从动点"));
    m_276 = new QLineEdit(this);
    layout3->addWidget(m_276);
    m_276->setText("");
    m_276->setReadOnly(true);
    btn = new QPushButton(this);
    layout3->addWidget(btn);
    btn->setText(tr("删除"));
    connect(btn, SIGNAL(clicked()), this, SLOT(clickedrelateBt()));
    btn = new QPushButton(this);
    layout3->addWidget(btn);
    btn->setText(tr("添加"));
    connect(btn, SIGNAL(clicked()), this, SLOT(clickedrelateokBt()));
    layout3->addStretch();
    QBoxLayout *layout4 = new QVBoxLayout();
    label = new QLabel(this);
    layout4->addWidget(label);
    label->setFrameStyle(50);
    label->setText(tr("跟踪点"));
    m_280 = new QLineEdit(this);
    layout4->addWidget(m_280);
    m_280->setText("");
    m_280->setReadOnly(true);
    btn = new QPushButton(this);
    layout4->addWidget(btn);
    btn->setText(tr("删除"));
    connect(btn, SIGNAL(clicked()), this, SLOT(clickedtraceBt()));
    btn = new QPushButton(this);
    layout4->addWidget(btn);
    btn->setText(tr("添加"));
    connect(btn, SIGNAL(clicked()), this, SLOT(clickedtraceokBt()));
    layout4->addStretch();
    QBoxLayout *layout5 = new QHBoxLayout();
    layout5->addWidget(m_212);
    layout5->addLayout(layout2);
    layout5->addLayout(layout3);
    layout5->addWidget(m_216);
    layout5->addLayout(layout4);
    layout2 = new QVBoxLayout(this);
    layout2->addLayout(layout5);
    layout2->addLayout(layout);
}

void DMSMoveControlDlg::clickedOKBt()
{
    m_220 = m_272->text();
    m_224 = m_276->text();
    QString str(m_280->text());
    DMSBaseAttribute *attr;
    DMSBaseAttribute *attr1 = 0;
    DMSBaseAttribute *attr2 = 0;
    DMSBaseAttribute *attr3 = 0;
    QListIterator<DMSBaseAttribute> it(m_228);
    for (attr = it.toFirst(); attr; attr = ++it) {
        if (QString(attr->m_124) == m_220)
            attr1 = attr;
        else if (QString(attr->m_124) == m_224)
            attr2 = attr;
    }
    QListIterator<DMSBaseAttribute> it2(DMSBaseAttribute::m_ItemIdList);
    for (attr = it2.toFirst(); attr; attr = ++it2) {
        if (QString(attr->m_124) == str) {
            attr3 = attr;
            break;
        }
    }
    if (!attr1 || !attr2 || !attr3) {
        QMessageBox::warning(0, tr("警告"), tr("请给所有对象赋值!"));
        return;
    }
    if (attr2->getRTTI() != 0x305)
        attr2->getRTTI();
    accept();
}

void DMSMoveControlDlg::clickedmoveBt()
{
    if (!(m_272->text() != ""))
        return;
    m_212->insertItem(m_272->text());
    m_272->clear();
}

void DMSMoveControlDlg::clickedrelateBt()
{
    if (!(m_276->text() != ""))
        return;
    m_212->insertItem(m_276->text());
    m_276->clear();
}

void DMSMoveControlDlg::clickedtraceBt()
{
    if (!(m_280->text() != ""))
        return;
    m_216->insertItem(m_280->text());
    m_280->clear();
}

void DMSMoveControlDlg::clickedtraceokBt()
{
    if (m_280->text() != "") {
        m_216->insertItem(m_280->text());
        m_280->clear();
    }
    m_280->setText(m_216->text(m_216->currentItem()));
    m_216->removeItem(m_216->currentItem());
}

void DMSMoveControlDlg::clickedmoveokBt()
{
    if (m_272->text() != "") {
        m_212->insertItem(m_272->text());
        m_272->clear();
    }
    m_272->setText(m_212->text(m_212->currentItem()));
    m_212->removeItem(m_212->currentItem());
}

void DMSMoveControlDlg::clickedrelateokBt()
{
    if (m_276->text() != "") {
        m_212->insertItem(m_276->text());
        m_276->clear();
    }
    m_276->setText(m_212->text(m_212->currentItem()));
    m_212->removeItem(m_212->currentItem());
}

void DMSMoveControlDlg::displayDLG()
{
    QString str;
    qDebug("count is %d", m_228.count());
    for (int i = 0; i < (int)m_228.count(); i++) {
        DMSBaseAttribute *attr = m_228.at(i);
        str = "";
        int n = attr->getRTTI() & 0xff00;
        switch (n) {
        case 0x300:
            m_260 = attr;
            str += QTextCodec::codecForName("GBK")->toUnicode(QString(m_260->m_124).latin1());
            m_212->insertItem(str);
            break;
        case 0x500:
            str += QTextCodec::codecForName("GBK")->toUnicode("§±");
            m_260 = (DMSLine *)attr;
            str += QTextCodec::codecForName("GBK")->toUnicode(QString(m_260->m_124).latin1());
            m_212->insertItem(str);
            break;
        }
    }
    QListIterator<DMSBaseAttribute> it(DMSBaseAttribute::m_ItemIdList);
    for (DMSBaseAttribute *attr = it.toFirst(); attr; attr = ++it) {
        if (QString(attr->m_124) != "")
            m_216->insertItem(QTextCodec::codecForName("GBK")->toUnicode(QString(attr->m_124).latin1()));
    }
}

DMSMoveControlDlg::~DMSMoveControlDlg()
{
}
