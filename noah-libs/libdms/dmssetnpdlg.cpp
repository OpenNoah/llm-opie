// Dialog: the number of corners of a regular polygon.

#include "dmsnames.h"
#include "dmscolortable.h"

#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpushbutton.h>

#include "dmsdialog.h"
#include "dmsglobals.h"
#include "dmssetnpdlg.h"
#include "nmqdialog.h"

DMSSetNPDlg::~DMSSetNPDlg()
{
}

void DMSSetNPDlg::iniUI()
{
    m_212 = new QLineEdit(this);
    m_212->setText("5");
    m_212->show();
    m_216 = new QPushButton(this);
    m_216->setText(tr("确定"));
    m_216->setFixedSize(50, 25);
    connect(m_216, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    showMaximized();
    setFixedSize(QSize(width(), height()));
    setCaption(tr("正多边形边数:"));
    m_212->setFixedSize(100, 30);
    m_216->move(105, 5);
    connect(m_216, SIGNAL(clicked()), this, SLOT(setNPLineNum()));
    m_212->setMaxLength(3);
    if (gScreenFlag == 1) {
        setFixedSize(320, 220);
        move(80, 16);
        return;
    }
    showMaximized();
}

DMSSetNPDlg::DMSSetNPDlg(QWidget *parent)
    : NMQDialog(parent, "DMSSetNPDlg", true, 0, true)
{
    clearWFlags(WStyle_ContextHelp);
    iniUI();
    m_212->setDefInputMethods(2, 2);
    m_224 = false;
}

void DMSSetNPDlg::setParameterNum()
{
    DMSDialog *dialog = new DMSDialog(0);
    dialog->setLabelText(tr("请输入正N边形的边数："));
    if (dialog->exec(false) == 1)
        m_212->setText(dialog->getValueVal());
}

void DMSSetNPDlg::setNPLineNum()
{
    int n2 = m_212->text().toInt();
    if (!m_224) {
        if (n2 < 3) {
            QMessageBox::warning(this, tr("警告"), tr("输入不正确!") + "\n" + tr("请输入不小于3的整数。"));
            return;
        }
    } else if (n2 < 1) {
        QMessageBox::warning(this, tr("警告"), tr("输入不正确!") + "\n" + tr("请输入正整数。"));
        return;
    }
    if (n2 < 101) {
        accept();
        return;
    }
    QMessageBox::warning(this, tr("警告"), tr("输入过大!") + "\n" + tr("请输入不大于100的整数。"));
}

void DMSSetNPDlg::enterBtnClicked()
{
    setNPLineNum();
}
