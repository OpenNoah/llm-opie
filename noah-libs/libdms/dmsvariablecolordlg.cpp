// Dialog: a colour for each range of a value.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <qheader.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlistview.h>
#include <qmessagebox.h>
#include <qpushbutton.h>

#include "dmsbaseattribute.h"
#include "dmsexpressiontext.h"
#include "dmsformulaimage.h"
#include "dmsglobals.h"
#include "dmsvariablecolordlg.h"
#include "dmsvariables.h"
#include "nmqdialog.h"

bool DMSVariableColorDlg::ifchech(DMSVariables *variables)
{
    QList<DMSVariables> *list = &m_216->m_248;
    for (DMSVariables *v = list->first(); v; v = list->next()) {
        if (variables == v)
            return true;
    }
    return false;
}

void DMSVariableColorDlg::getvarList()
{
    m_220.clear();
    for (DMSVariables *v = variablelist.first(); v; v = variablelist.next()) {
        if (v->rtti() == 2561)
            m_220.append(v);
    }
}

void DMSVariableColorDlg::initUI()
{
    QVBoxLayout *layout = new QVBoxLayout(this, 6);
    QLabel *label = new QLabel(tr("参数表:"), this);
    layout->addWidget(label);
    layout->addSpacing(10);
    m_212 = new QListView(this);
    m_212->addColumn("");
    m_212->setColumnWidthMode(0, QListView::Maximum);
    m_212->setSorting(-1);
    m_212->header()->hide();
    layout->addWidget(m_212);
    QHBoxLayout *layout2 = new QHBoxLayout(this, 6);
    QPushButton *btn = new QPushButton(tr("确定"), this);
    connect(btn, SIGNAL(clicked()), this, SLOT(clickedOK()));
    QPushButton *btn2 = new QPushButton(tr("取消"), this);
    connect(btn2, SIGNAL(clicked()), this, SLOT(reject ()));
    layout2->addStretch();
    layout2->addWidget(btn);
    layout2->addSpacing(100);
    layout2->addWidget(btn2);
    layout2->addStretch();
    layout->addLayout(layout2);
}

void DMSVariableColorDlg::clickedOK()
{
    QCheckListItem *item = (QCheckListItem *)m_212->firstChild();
    int n = 0;
    for (; item; item = (QCheckListItem *)item->nextSibling()) {
        if (item->isOn())
            n++;
    }
    if (n > 3) {
        QMessageBox::warning(this, tr("警告"), tr("请选择1~3个的参数!"), tr("确定"), QString::null, QString::null);
        return;
    }
    QList<DMSVariables> *list = &m_216->m_248;
    list->clear();
    item = (QCheckListItem *)m_212->firstChild();
    int i = 0;
    while (item) {
        if (item->isOn())
            list->append(m_220.at(i));
        i++;
        item = (QCheckListItem *)item->nextSibling();
    }
    m_216->m_245 = i > 0 && i <= 3;
    accept();
}

void DMSVariableColorDlg::initData()
{
    getvarList();
    for (DMSVariables *v = m_220.last(); v; v = m_220.prev()) {
        QCheckListItem *item = new QCheckListItem(m_212, tr(QString(v->m_376).latin1()), QCheckListItem::CheckBox);
        item->setOn(ifchech(v));
    }
}

DMSVariableColorDlg::DMSVariableColorDlg(DMSBaseAttribute *attr, QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    setCaption(tr("选择颜色的参数"));
    clearWFlags(WStyle_ContextHelp);
    m_216 = attr;
    initUI();
    initData();
}

DMSVariableColorDlg::~DMSVariableColorDlg()
{
}
