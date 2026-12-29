// Dialog: the pairs of points of an iteration.

#include "dmsnames.h"
#include <iostream>     // vendor: not used
#include "dmscolortable.h"

#include <qlabel.h>
#include <qlistbox.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qtextcodec.h>

#include "dmsglobals.h"
#include "dmsgroup.h"
#include "dmspoint.h"
#include "dmssetmapdlg.h"
#include "nmqdialog.h"

void DMSSetMapDlg::ShowMatch()
{
    m_220->setCurrentItem(m_216->currentItem());
}

DMSSetMapDlg::~DMSSetMapDlg()
{
}

DMSSetMapDlg::DMSSetMapDlg(QWidget *parent, const char *name, bool ok, WFlags wFlags)
    : NMQDialog(parent, name, ok, wFlags)
{
    clearWFlags(WStyle_ContextHelp);
    m_216 = new QListBox(this);
    m_216->setFixedSize(60, 140);
    m_216->move(15, 10);
    m_220 = new QListBox(this);
    m_220->setFixedSize(60, 140);
    m_220->move(90, 10);
    m_212 = new QLabel(tr("先在左列选中一项,后在右\n列任选一项,点击\"选定映射\"。"), this);
    m_212->setFont(QFont("", 14, 50));
    m_212->setFixedSize(163, 30);
    m_212->move(1, 153);
    m_224 = new QPushButton(tr("选定映射"), this);
    m_228 = new QPushButton(tr("生成表"), this);
    m_228->setFixedSize(70, 25);
    m_228->move(85, 185);
    m_224->setFixedSize(70, 25);
    m_224->move(5, 185);
    connect(m_224, SIGNAL(clicked()), this, SLOT(OnOK()));
    connect(m_228, SIGNAL(clicked()), this, SLOT(OnBegin()));
    connect(m_216, SIGNAL(selectionChanged()), this, SLOT(ShowMatch()));
    setFixedSize(165, gScreenHeight);
    setCaption(tr("映射(左->右)"));
}

void DMSSetMapDlg::OnOK()
{
    int n2;
    int n = m_216->text(m_216->currentItem()).find(tr("(*)"));
    if (n == -1) {
        n = m_216->currentItem();
        n2 = m_220->currentItem();
        QString str(m_220->text(n));
        m_220->changeItem(m_220->text(n2), n);
        m_220->changeItem(str, n2);
        m_220->setCurrentItem(n);
        m_232->Swap(n, n2);
    } else {
        QMessageBox::warning(0, tr("提示"), tr("不可对非自由点(带*的项)进行\n设置，它们的位置已被约束。"));
    }
}

void DMSSetMapDlg::OnBegin()
{
    m_232->SetMapString();
    QString str = tr("已记录:") + QTextCodec::codecForName("GBK")->toUnicode(QString::number(((QCollection &)m_232->m_588).count()).latin1()) + tr(" 组映射表。\n需要再设置一组吗？");
    if (QMessageBox::information(0, tr("提示"), str, tr("是"), tr("否"), "", 0, 2) != 0)
        accept();
}

void DMSSetMapDlg::FillData(DMSGroup *group)
{
    m_232 = group;
    QList<DMSPoint> *list = &group->m_460;
    for (int i = 0; i < (int)list->count(); i++) {
        if (m_232->IsFree(list->at(i)))
            m_216->insertItem(QTextCodec::codecForName("GBK")->toUnicode(QString(list->at(i)->m_124).latin1()));
        else
            m_216->insertItem(QTextCodec::codecForName("GBK")->toUnicode(QString(list->at(i)->m_124).latin1()) + tr("(*)"));
        m_220->insertItem(QTextCodec::codecForName("GBK")->toUnicode(QString(list->at(i)->m_124).latin1()));
    }
    m_216->setCurrentItem(0);
    m_220->setCurrentItem(0);
}
