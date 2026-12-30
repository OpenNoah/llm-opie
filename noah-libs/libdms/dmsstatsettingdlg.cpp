// Dialog: which variables the table for statistics collects.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <qbutton.h>
#include <qcheckbox.h>
#include <qcombobox.h>
#include <qhbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qlistbox.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qtextcodec.h>
#include <qvgroupbox.h>
#include <stdio.h>

#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsnumberlineedit.h"
#include "dmsstatsettingdlg.h"
#include "dmsvariables.h"
#include "nmqdialog.h"

void DMSStatSettingDlg::StatOption(int n)
{
    m_264 = (char)n;
    if (n == 0) {
        m_260 = -1;
    } else if (n > 0) {
        m_260 = m_212->currentItem();
    }
}

void DMSStatSettingDlg::setStatCB()
{
    int index = m_212->currentItem();
    if (index != -1) {
        if (m_240[index]) {
            if (index == m_260) {
                m_236->setCurrentItem(m_264);
                m_236->setEnabled(true);
            } else if (m_260 == -1) {
                m_236->setCurrentItem(0);
                m_236->setEnabled(true);
            } else {
                m_236->setCurrentItem(0);
                m_236->setEnabled(false);
            }
            return;
        }
        m_236->setCurrentItem(-1);
    }
    m_236->setEnabled(false);
}

DMSStatSettingDlg::~DMSStatSettingDlg()
{
}

void DMSStatSettingDlg::StatEnable(bool ok)
{
    m_240[m_212->currentItem()] = ok;
    if (!ok && m_212->currentItem() == m_260) {
        m_260 = -1;
        m_264 = 0;
    }
    setStatCB();
}

void DMSStatSettingDlg::ClearVarData()
{
    m_212->currentItem();
    for (int i = 0; i < variablelist.count(); i++) {
        DMSVariables *var = variablelist.at(i);
        var->m_420.clear();
        m_232->setText(QString("%1").arg((uint)var->m_420.size()));
    }
}

void DMSStatSettingDlg::initVariaInfo(int n)
{
    if (n < (int)m_240.size())
        m_224->setChecked(m_240[n]);
    setStatCB();
    if (n < (int)variablelist.count()) {
        DMSVariables *var = variablelist.at(n);
        QString str("");
        if (var->m_408)
            str += "(常量)";
        else
            str += QString(var->m_396);
        int count = var->m_420.size();
        m_232->setText(QString("%1").arg(count));
    }
}

void DMSStatSettingDlg::VarListboxSelected(int n)
{
    qDebug("DMSStatSettingDlg::VarListboxSelected");
    initVariaInfo(n);
}

void DMSStatSettingDlg::clickedOK()
{
    if (m_216->text().length() == 0) {
        StatValueCount = 0;
    } else {
        bool ok = false;
        StatValueCount = m_216->text().toInt(&ok);
        if (!ok)
            StatValueCount = 0;
    }
    for (int i = 0; i < (int)m_240.size(); i++) {
        if (m_240[i] && StatValueCount == 0) {
            QMessageBox::warning(0, tr("警告"), tr("统计次数不能为0!"));
            return;
        }
    }
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *var = variablelist.at(i);
        var->m_416 = m_240[i];
        var->m_417 = m_260 == i ? m_264 : 0;
        if (var->m_420.size() < StatValueCount)
            var->m_433 = false;
        else
            var->m_433 = true;
    }
    needShow = 1;
    accept();
}

void DMSStatSettingDlg::initData()
{
    m_260 = -1;
    m_264 = 0;
    m_212->clear();
    m_240.clear();
    m_216->setText(QString("%1").arg(StatValueCount));
    int n = variablelist.count();
    for (int i = 0; i < n; i++) {
        DMSVariables *var = variablelist.at(i);
        if (var) {
            m_212->insertItem(QTextCodec::codecForName("GBK")->toUnicode(var->variableName().latin1()));
            m_240.push_back(var->m_416);
            if (var->m_416 && var->m_417) {
                puts("eeeeeeeeeeeee");
                m_260 = i;
                int option = var->m_417;
                m_264 = option;
            }
        }
    }
    if (m_212->count() != 0) {
        m_212->setSelected(0, true);
        m_224->setEnabled(true);
    } else {
        m_224->setEnabled(false);
    }
}

void DMSStatSettingDlg::initUI()
{
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("导入变量"));
    setFont(QFont("times", 14, 50));
    QHBoxLayout *hbox = new QHBoxLayout(this, 2, 6, "mainLay");
    QBoxLayout *layout = new QVBoxLayout(hbox, -1, "leftLayout");
    QLabel *label = new QLabel(tr("变量名称"), this);
    m_212 = new QListBox(this);
    m_212->setFixedWidth(100);
    connect(m_212, SIGNAL(highlighted (int)), this, SLOT(VarListboxSelected(int)));
    layout->addWidget(label);
    layout->addWidget(m_212);
    layout = new QVBoxLayout(hbox, -1, "rightLayout");
    layout->addSpacing(20);
    QHBox *hBox = new QHBox(this);
    new QLabel(tr("统计次数:"), hBox);
    m_216 = new DMSNumberLineEdit(hBox);
    m_216->m_218 = false;
    m_216->setMaxValue(500.0);
    m_216->setDefInputMethods(514, 2);
    layout->addWidget(hBox);
    QVGroupBox *widget = new QVGroupBox(tr("状态"), this, 0);
    layout->addWidget(widget);
    hBox = new QHBox(widget);
    QButton *button_ = new QCheckBox(hBox);
    m_224 = (QCheckBox *)button_;
    button_->setText(tr("需要统计"));
    connect(m_224, SIGNAL(toggled(bool)), this, SLOT(StatEnable(bool)));
    m_236 = new QComboBox(hBox, "StatOption");
    m_236->insertItem(tr("无搜索"));
    m_236->insertItem(tr("搜索[最小值]"));
    m_236->insertItem(tr("搜索[最大值]"));
    m_236->setCurrentItem(0);
    m_236->setEnabled(false);
    connect(m_236, SIGNAL(activated ( int)), this, SLOT(StatOption(int)));
    QVGroupBox *box = new QVGroupBox("", widget, 0);
    hBox = new QHBox(box);
    new QLabel(tr("已记录"), hBox);
    m_232 = new QLineEdit(hBox);
    m_232->setReadOnly(true);
    m_228 = new QPushButton(hBox);
    m_228->setText(tr("清除数据"));
    m_228->setFixedSize(m_228->sizeHint());
    connect(m_228, SIGNAL(clicked()), this, SLOT(ClearVarData()));
    hBox = new QHBox(this);
    QPushButton *btn = new QPushButton(hBox);
    btn->setText(tr("确定"));
    btn->setFixedSize(btn->sizeHint());
    connect(btn, SIGNAL(clicked()), this, SLOT(clickedOK()));
    QPushButton *btn2 = new QPushButton(hBox);
    btn2->setText(tr("取消"));
    btn2->setFixedSize(btn->sizeHint());
    connect(btn2, SIGNAL(clicked()), this, SLOT(reject()));
    layout->addStretch();
    layout->addWidget(hBox);
    layout->addSpacing(15);
    initData();
}

DMSStatSettingDlg::DMSStatSettingDlg(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true, 0, true)
{
    initUI();
}
