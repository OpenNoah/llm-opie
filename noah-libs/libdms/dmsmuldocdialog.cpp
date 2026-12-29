// Dialog: the pages of a document.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <stdio.h>

#include <qgroupbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qlistbox.h>
#include <qmap.h>
#include <qmessagebox.h>
#include <qpushbutton.h>

#include "dmsglobals.h"
#include "dmsmuldocdialog.h"
#include "nmqdialog.h"
#include <qmultilineedit.h>  // not needed; with it the compiler makes the same code as the vendor's

void DMSMulDocDialog::setLineEdit(const QString &str)
{
    m_212->setText(str);
}

void DMSMulDocDialog::initUI()
{
    QLabel *label = new QLabel(tr("页名称:"), this);
    m_212 = new QLineEdit(this);
    QPushButton *btn = new QPushButton(tr("确定"), this);
    connect(btn, SIGNAL(clicked()), this, SLOT(renameItem()));
    m_216 = new QListBox(this);
    connect(m_216, SIGNAL(highlighted( const QString & )), this, SLOT(setLineEdit( const QString & )));
    QGroupBox *groupBox = new QGroupBox(this);
    groupBox->setFixedWidth(140);
    groupBox->setMargin(4);
    m_220 = new QPushButton(tr("添加"), groupBox);
    m_220->setFixedWidth(80);
    connect(m_220, SIGNAL(clicked()), this, SLOT(addItem()));
    m_228 = new QPushButton(tr("删除"), groupBox);
    m_228->setFixedWidth(80);
    m_228->setEnabled(false);
    connect(m_228, SIGNAL(clicked()), this, SLOT(delItem()));
    QBoxLayout *layout = new QVBoxLayout(groupBox);
    layout->addSpacing(5);
    layout->addWidget(m_220);
    layout->addWidget(m_228);
    layout->addSpacing(5);
    m_232 = new QPushButton(tr("确定"), this);
    m_232->setFixedWidth(80);
    connect(m_232, SIGNAL(clicked()), this, SLOT(accept()));
    m_236 = new QPushButton(tr("取消"), this);
    m_236->setFixedWidth(80);
    connect(m_236, SIGNAL(clicked()), this, SLOT(reject()));
    layout = new QHBoxLayout();
    layout->addWidget(m_212);
    layout->addWidget(btn);
    QBoxLayout *layout2 = new QVBoxLayout();
    layout2->addWidget(label);
    layout2->addLayout(layout);
    layout2->addSpacing(5);
    layout2->addWidget(m_216);
    layout = new QVBoxLayout();
    layout->addStretch();
    layout->addWidget(groupBox);
    layout->addSpacing(10);
    layout->addWidget(m_232);
    layout->addWidget(m_236);
    layout->addStretch();
    QBoxLayout *layout3 = new QHBoxLayout(this);
    layout3->addStretch();
    layout3->addLayout(layout2);
    layout3->addSpacing(10);
    layout3->addLayout(layout);
    layout3->addStretch();
}

DMSMulDocDialog::DMSMulDocDialog(QWidget *parent, const char *name, WFlags f)
    : NMQDialog(parent, name, true)
{
    QFont font(this->font());
    font.setPointSize(16);
    setFont(font);
    clearWFlags(WStyle_ContextHelp);
    m_244 = 1;
    initUI();
    if (gScreenWidth == 320) {
        showMaximized();
    } else {
        setFixedSize(320, 220);
        move((gScreenWidth - 320) / 2, (gScreenHeight - 240) / 2);
    }
}

DMSMulDocDialog::~DMSMulDocDialog()
{
}

void DMSMulDocDialog::delItem()
{
    QString str(m_216->text(m_216->currentItem()));
    uint n = m_216->currentItem();
    if (m_240.contains(str)) {
        QMap<QString, QString>::Iterator it = m_240.find(str);
        m_240.remove(it);
        m_216->removeItem(n);
        if (n >= m_216->count())
            n--;
        m_216->setCurrentItem(n);
        m_216->setSelected(n, true);
        m_212->setText(m_216->text(n));
    } else {
        printf("--------currentItem text not find!!!!! \n");
    }
    if (m_216->count() <= 1)
        m_228->setEnabled(false);
}

void DMSMulDocDialog::addItem()
{
    while (m_240.contains(QString::number(m_244)))
        m_244++;
    QString str(QString::number(m_244));
    m_240.insert(str, "");
    m_216->insertItem(str, m_244);
    uint n = m_216->count() - 1;
    m_216->setCurrentItem(n);
    m_216->setSelected(n, true);
    m_212->setText(str);
    if (m_216->count() > 1)
        m_228->setEnabled(true);
    m_244++;
}

void DMSMulDocDialog::renameItem()
{
    QString str(m_212->text());
    QString old(m_216->text(m_216->currentItem()));
    if (str == old)
        return;
    if (m_240.contains(str)) {
        QMessageBox::warning(0, tr("警告"), tr("文档重名!!!"));
        return;
    }
    int index = m_216->currentItem();
    m_216->changeItem(str, index);
    if (m_240.contains(old)) {
        QMap<QString, QString>::Iterator it = m_240.find(old);
        m_240.insert(str, it.data());
        m_240.remove(it);
    } else {
        printf("--------currentItem text not find!!!!! \n");
    }
}

void DMSMulDocDialog::loadDoc(QMap<QString, QString> &map)
{
    int n = map.count();
    if (n > 0) {
        QMap<QString, QString>::Iterator it;
        for (it = map.begin(); it != map.end(); it++) {
            m_240.insert(it.key(), it.data());
            m_216->insertItem(it.key(), m_244++);
        }
        if (n > 1)
            m_228->setEnabled(true);
    } else {
        m_240.insert("1", "");
        m_216->insertItem("1", m_244++);
    }
    m_216->setCurrentItem(0);
    m_216->setSelected(0, true);
    m_212->setText(m_216->text(0));
}
