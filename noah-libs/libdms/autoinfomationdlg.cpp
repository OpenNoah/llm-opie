// A message that closes itself after a while.

#include <qdialog.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qtimer.h>

#include "autoinfomationdlg.h"

void AutoInfomationDlg::setWaitingTime(int n)
{
    m_168->start(n * 1000);
}

void AutoInfomationDlg::setInfomation(const QString &str)
{
    m_172->setText(str);
    m_172->setFixedSize(m_172->sizeHint());
    setFixedSize(m_172->sizeHint().width() + 4, m_172->sizeHint().height() + 4);
}

void AutoInfomationDlg::timeout()
{
    qDebug("AutoInfomationDlg::timeout");
    close(false);
    QWidget *dlg = this;
    delete dlg;
}

void AutoInfomationDlg::mousePressEvent(QMouseEvent *e)
{
    timeout();
}

void AutoInfomationDlg::initUI()
{
    QFont font2(font());
    font2.setPointSize(9);
    setFont(font2);
    QVBoxLayout *layout = new QVBoxLayout(this);
    m_172 = new QLabel(this);
    m_172->setAlignment(36);
    layout->addWidget(m_172);
    m_168 = new QTimer(this);
    connect(m_168, SIGNAL(timeout()), this, SLOT(timeout()));
}

AutoInfomationDlg::~AutoInfomationDlg()
{
}

AutoInfomationDlg::AutoInfomationDlg(QWidget *parent, const char *name)
    : QDialog(parent, name, false, 0x8011)
{
    initUI();
}
