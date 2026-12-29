// Dialog: a sequence of points by its rule.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <qcheckbox.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qspinbox.h>
#include <qtextcodec.h>

#include "dmsgeometry.h"
#include "dmspntitrdlg.h"
#include "dmspoint.h"
#include "nmqdialog.h"

DMSPntItrDlg::~DMSPntItrDlg()
{
    qDebug("DMSPntItrDlg deleted.");
}

void DMSPntItrDlg::OnOK()
{
    if (m_228->text() == "" || m_232->text() == "") {
        QMessageBox::warning(0, tr("注意"), tr("Xn,Yn初值都不能为空"));
        return;
    }
    if (m_224->text().toInt() != m_224->value()) {
        QMessageBox::warning(0, tr("注意"), tr("迭代次数应在1～999之间!"));
        return;
    }
    accept();
}

void DMSPntItrDlg::languageChange()
{
    setCaption(tr("点列设置"));
    m_212->setText(tr("Xn初值:"));
    m_216->setText(tr("Yn初值:"));
    m_220->setText(tr("迭代次数:"));
    m_236->setText(tr("确定"));
}

DMSPntItrDlg::DMSPntItrDlg(QWidget *parent, const char *name, bool ok, WFlags wFlags)
    : NMQDialog(parent, "DMSPntItrDlg", true, 0, true)
{
    if (!name)
        setName("DMSPntItrDlg");
    clearWFlags(WStyle_ContextHelp);
    m_212 = new QLabel(this, "textLabel1");
    m_212->setGeometry(QRect(20, 10, 71, 21));
    m_216 = new QLabel(this, "textLabel1_2");
    m_216->setGeometry(QRect(20, 40, 71, 21));
    m_220 = new QLabel(this, "textLabel1_2_2");
    m_220->setGeometry(QRect(20, 70, 71, 21));
    m_224 = new QSpinBox(this, "spinBox1_2_2");
    m_224->setGeometry(QRect(105, 70, 60, 20));
    m_224->setMinValue(1);
    m_224->setMaxValue(999);
    m_240 = new QCheckBox(tr("生成对象"), this);
    m_240->setGeometry(QRect(20, 90, 80, 20));
    m_240->setChecked(true);
    m_228 = new QLineEdit(this, "lineEdit1");
    m_228->setGeometry(QRect(90, 10, 90, 22));
    m_228->setMaximumSize(0x7fff, 0x7fff);
    m_228->setMaxLength(6);
    m_228->setText("1");
    m_232 = new QLineEdit(this, "lineEdit1_2");
    m_232->setGeometry(QRect(90, 40, 90, 22));
    m_232->setMaxLength(6);
    m_232->setText("1");
    m_236 = new QPushButton(this, "pushButton1");
    m_236->setGeometry(QRect(160, 91, 61, 25));
    languageChange();
    m_228->setDefInputMethods(2, 2);
    m_232->setDefInputMethods(2, 2);
    m_228->setCursorPosition(0);
    m_224->setValue(10);
    connect(m_236, SIGNAL(clicked()), this, SLOT(OnOK()));
}

void DMSPntItrDlg::setPoint(DMSPoint *point)
{
    if (point) {
        m_228->setText(QTextCodec::codecForName("GBK")->toUnicode(QString::number(ScreenXtoX(point->m_368), 'g').latin1()));
        m_228->setEnabled(false);
        m_232->setText(QTextCodec::codecForName("GBK")->toUnicode(QString::number(ScreenYtoY(point->m_376), 'g').latin1()));
        m_232->setEnabled(false);
    }
}
