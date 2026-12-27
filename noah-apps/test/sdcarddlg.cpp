// Is there a TF card? Read once a second.
#include "sdcarddlg.h"
#include <qlabel.h>
#include <qlayout.h>
#ifdef NOAH_HOST_PORT
#include <qdir.h>
// as the port's file manager: a card is there when /mnt/mmc has something in it
static int readSdcState()
{
    return QDir("/mnt/mmc").count() > 2;
}
#else
#include "../../noah-libs/libnp1000_test_lib/np1x00_test_lib.h"
#endif
#include "deletepointer.h"

SdcardDlg::SdcardDlg(QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    setCaption(tr("TF卡检测"));
    setBackgroundMode(PaletteBase);
    clearWFlags(WStyle_ContextHelp | WStyle_Minimize);
    startTimer(1000);

    m_name = new QLabel(tr("TF卡状态："), this);
    m_text = new QLabel("", this);
    readTestItem();

    m_row = new QHBoxLayout(5);
    m_row->addWidget(m_name);
    m_row->addWidget(m_text);
    m_row->setAlignment(AlignLeft);

    m_layout = new QHBoxLayout(this, 4, 10);
    m_layout->addLayout(m_row);
    m_layout->setAlignment(AlignTop);
    showMaximized();
}

SdcardDlg::~SdcardDlg()
{
    DELETE(m_row);
    DELETE(m_layout);
    DELETE(m_name);
    DELETE(m_text);
}

void SdcardDlg::readTestItem()
{
    if (readSdcState() == 1)
        m_connected = true;
    else
        m_connected = false;
    if (m_connected)
        m_text->setText(tr("连接"));
    else
        m_text->setText(tr("断开"));
}

void SdcardDlg::timerEvent(QTimerEvent *)
{
    readTestItem();
}
