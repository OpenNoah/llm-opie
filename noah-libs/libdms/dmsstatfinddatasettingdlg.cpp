// Dialog: look for a value in the table.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <qhbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qpushbutton.h>

#include "dmsstatfinddatasettingdlg.h"
#include "nmqdialog.h"

void DMSStatFindDataSettingDlg::clickedNO()
{
    reject();
}

void DMSStatFindDataSettingDlg::closeEvent(QCloseEvent *closeEvent2)
{
    closeEvent2->accept();
}

DMSStatFindDataSettingDlg::~DMSStatFindDataSettingDlg()
{
}

void DMSStatFindDataSettingDlg::clickedOK()
{
    if (!(m_212->text() == ""))
        accept();
}

void DMSStatFindDataSettingDlg::initUI()
{
    setFont(QFont("times", 14, 50));
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("查找选项"));
    QBoxLayout *layout = new QVBoxLayout(this);
    QHBox *hBox = new QHBox(this);
    layout->addWidget(hBox);
    new QLabel(tr("查找数据:"), hBox);
    m_212 = new QLineEdit(hBox);
    m_212->setMaxLength(50);
    m_212->setFixedWidth(100);
    m_212->setDefInputMethods(543, 2);
    hBox = new QHBox(this);
    layout->addWidget(hBox);
    QPushButton *btn = new QPushButton(tr("确定"), hBox);
    connect(btn, SIGNAL(clicked()), this, SLOT(clickedOK()));
    btn = new QPushButton(tr("取消"), hBox);
    connect(btn, SIGNAL(clicked()), this, SLOT(clickedNO()));
}

DMSStatFindDataSettingDlg::DMSStatFindDataSettingDlg(QWidget *parent, const char *name, bool ok, WFlags wFlags)
    : NMQDialog(parent, name, true, wFlags, true)
{
    initUI();
}
