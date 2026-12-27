// The clock of the CPU.
#include "frequencydlg.h"
#include <qlabel.h>
#include <qlayout.h>
#include <stdio.h>
#include "../../noah-libs/libnp1000_test_lib/np1x00_test_lib.h"
#include "deletepointer.h"

FrequencyDlg::~FrequencyDlg()
{
    DELETE(m_row);
    DELETE(m_layout);
    DELETE(m_name);
    DELETE(m_text);
}

FrequencyDlg::FrequencyDlg(QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    setCaption(tr("主频检测"));
    setBackgroundMode(PaletteBase);
    clearWFlags(WStyle_ContextHelp | WStyle_Minimize);

    m_name = new QLabel(tr("机器主频："), this);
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

void FrequencyDlg::readTestItem()
{
    m_frequency = tr(readBaseFrequency());
    printf("===============machine frequency is %s\n", readBaseFrequency());
    m_text->setText(m_frequency);
}
