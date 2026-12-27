// Battery voltage and charger, read once a second.
#include "electricdlg.h"
#include <qlabel.h>
#include <qlayout.h>
#include "../../noah-libs/libnp1000_test_lib/np1x00_test_lib.h"
#include "deletepointer.h"

ElectricDlg::ElectricDlg(QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    setCaption(tr("充电测试"));
    setBackgroundMode(PaletteBase);
    clearWFlags(WStyle_ContextHelp | WStyle_Minimize);
    startTimer(1000);
    m_voltage = 3.1415;
    m_charging = true;

    m_voltageName = new QLabel(tr("当前电量："), this);
    m_voltageText = new QLabel("", this);
    m_stateName = new QLabel(tr("充电器状态："), this);
    m_stateText = new QLabel("", this);
    readTestItems();

    m_grid = new QGridLayout(2, 2);
    m_grid->addWidget(m_voltageName, 0, 0);
    m_grid->addWidget(m_voltageText, 0, 1);
    m_grid->addWidget(m_stateName, 1, 0);
    m_grid->addWidget(m_stateText, 1, 1);
    m_grid->setAlignment(AlignLeft);

    m_layout = new QHBoxLayout(this, 4, 10);
    m_layout->addLayout(m_grid);
    m_layout->setAlignment(AlignTop);
    showMaximized();
}

ElectricDlg::~ElectricDlg()
{
    DELETE(m_grid);
    DELETE(m_layout);
    DELETE(m_stateName);
    DELETE(m_stateText);
    DELETE(m_voltageName);
    DELETE(m_voltageText);
}

void ElectricDlg::timerEvent(QTimerEvent *)
{
    readTestItems();
}

void ElectricDlg::readTestItems()
{
    m_voltage = readVoltageV();
    if (readVoltageStatus() == 1)
        m_charging = true;
    else
        m_charging = false;

    QString voltage;
    voltage.setNum(m_voltage);
    m_voltageText->setText(voltage + "mv");
    if (m_charging)
        m_stateText->setText(tr("充电中"));
    else
        m_stateText->setText(tr("未充电"));
}
