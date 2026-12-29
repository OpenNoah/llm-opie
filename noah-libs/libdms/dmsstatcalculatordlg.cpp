// The pocket calculator of the statistics.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include <string.h>

#include <qcstring.h>
#include <qhbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qregexp.h>
#include <qtextcodec.h>

#include "dmsgeometry.h"
#include "dmsgiacfunction.h"
#include "dmsglobals.h"
#include "dmsstatcalculatordlg.h"
#include "nmqdialog.h"
#include "dmshostinit.h"

void DMSStatCalculatordlg::closeEvent(QCloseEvent *closeEvent2)
{
    closeEvent2->accept();
}

DMSStatCalculatordlg::~DMSStatCalculatordlg()
{
}

void DMSStatCalculatordlg::initUI()
{
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("数值计算"));
    setFont(QFont("times", 14, 50));
    m_212 = new QGridLayout(this, 3, 2, 5, 5, "Layout");
    m_216 = new QLabel(tr("输入:"), this);
    m_212->addWidget(m_216, 0, 0);
    m_220 = new QLineEdit(this);
    m_220->setDefInputMethods(519, 0);
    m_220->setFixedWidth(150);
    m_212->addWidget(m_220, 0, 1);
    m_240 = new QHBox(this);
    m_212->addMultiCellWidget(m_240, 1, 1, 0, 1);
    m_232 = new QPushButton(tr("计算"), m_240);
    connect(m_232, SIGNAL(clicked()), this, SLOT(clickedOK()));
    m_236 = new QPushButton(tr("清空"), m_240);
    connect(m_236, SIGNAL(clicked()), this, SLOT(clickedEN()));
    m_224 = new QLabel(tr("结果:"), this);
    m_212->addWidget(m_224, 2, 0);
    m_228 = new QLineEdit(this);
    m_228->setReadOnly(true);
    m_212->addWidget(m_228, 2, 1);
}

DMSStatCalculatordlg::DMSStatCalculatordlg(QWidget *parent, const char *name, bool ok, WFlags wFlags)
    : NMQDialog(parent, name, true, wFlags, true)
{
    initUI();
}

void DMSStatCalculatordlg::clickedEN()
{
    m_220->setText("");
    m_228->setText("");
}

void DMSStatCalculatordlg::clickedOK()
{
    QString str("");
    str = QTextCodec::codecForName("GBK")->fromUnicode(m_220->text()).replace(QRegExp(QString("×")), "*");
    str = str.replace(QRegExp(QString("÷")), "/");
    if (str.utf8().length() != str.length()) {
        m_220->setText("");
        m_228->setText("");
        QMessageBox::warning(0, tr("警告"), tr("输入内容非法,请重新输入!"));
        return;
    }
    char buf[str.isNull() ? 1 : strlen(str.latin1()) + 1];
    HOST_COPY(buf, str.latin1(), sizeof(buf));
    int ret = TestFunction(buf);
    if (ret == 0) {
        m_220->setText("");
        m_228->setText("");
        QMessageBox::warning(0, tr("警告"), tr("输入内容非法,请重新输入!"));
    } else if (ret == 3) {
        m_220->setText("");
        m_228->setText("");
        QMessageBox::warning(0, tr("警告"), tr("输入内容非法,请重新输入!"));
    } else if (str.find("%") != -1) {
        m_220->setText("");
        m_228->setText("");
        QMessageBox::warning(0, tr("警告"), tr("输入内容非法,请重新输入!"));
    } else {
        QString result(DMSGiacFunction::ComputeStatFloatingPoint(str));
        if (result.find("x") != -1) {
            m_220->setText("");
            m_228->setText("");
            QMessageBox::warning(0, tr("警告"), tr("输入内容非法,请重新输入!"));
        } else if (result == "infinity") {
            m_220->setText("");
            m_228->setText("");
            QMessageBox::warning(0, tr("警告"), tr("计算结果太大,请重新输入!"));
        } else {
            m_228->setText(result);
        }
    }
}
