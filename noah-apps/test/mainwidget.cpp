// The menu of the factory test: one button per test.
#include "mainwidget.h"
#include <qpushbutton.h>
#include <qbuttongroup.h>
#include <qlayout.h>
#include <opie2/odebug.h>
#include "electricdlg.h"
#include "frequencydlg.h"
#include "editiondlg.h"
#include "sdcarddlg.h"
#include "wifidlg.h"
#include "lcddlg.h"
#include "clickdlg.h"
#include "sninputdlg.h"
#include "keytstdlg.h"
#include "checksumdlg.h"
#include "deletepointer.h"

using namespace Opie::Core;

MainWidget::MainWidget(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    setCaption(tr("常规项目测试"));
    setBackgroundMode(PaletteBase);
    clearWFlags(WStyle_ContextHelp | WStyle_Minimize);

    m_group = new QButtonGroup(tr(""), this);
    m_group->setBackgroundMode(PaletteBase);
    m_electric = new QPushButton(tr("充电测试"), m_group);
    m_frequency = new QPushButton(tr("主频检测"), m_group);
    m_edition = new QPushButton(tr("版本测试"), m_group);
    m_checkSum = new QPushButton(tr("checksum"), m_group);
    m_key = new QPushButton(tr("按键测试"), m_group);
    m_click = new QPushButton(tr("点触测试"), m_group);
    m_sdcard = new QPushButton(tr("TF卡测试"), m_group);
    m_lcd = new QPushButton(tr("LCD测试"), m_group);
    m_wifi = new QPushButton(tr("WiFi测试"), m_group);
    m_sn = new QPushButton(tr("序列号输入"), m_group);
    m_sn->hide();       // RE: the serial number test cannot be reached from here

    m_electric->setMinimumWidth(100);
    m_frequency->setMinimumWidth(100);
    m_edition->setMinimumWidth(100);
    m_checkSum->setMinimumWidth(100);
    m_key->setMinimumWidth(100);
    m_click->setMinimumWidth(100);
    m_sdcard->setMinimumWidth(100);
    m_lcd->setMinimumWidth(100);
    m_wifi->setMinimumWidth(100);
    m_sn->setMinimumWidth(100);

    m_grid = new QGridLayout(m_group, 5, 2, 4, 6);
    m_grid->addWidget(m_electric, 0, 0);
    m_grid->addWidget(m_frequency, 1, 0);
    m_grid->addWidget(m_edition, 2, 0);
    m_grid->addWidget(m_checkSum, 3, 0);
    m_grid->addWidget(m_key, 4, 0);
    m_grid->addWidget(m_click, 0, 1);
    m_grid->addWidget(m_sdcard, 1, 1);
    m_grid->addWidget(m_lcd, 2, 1);
    m_grid->addWidget(m_wifi, 3, 1);
    m_grid->addWidget(m_sn, 4, 1);
    m_grid->setAlignment(AlignLeft);

    m_layout = new QHBoxLayout(this, 2, 2);
    m_layout->addWidget(m_group);

    showMaximized();
    connect(m_group, SIGNAL(clicked(int)), this, SLOT(respondButton(int)));
}

MainWidget::~MainWidget()
{
    DELETE(m_group);
    DELETE(m_grid);
    DELETE(m_layout);
    DELETE(m_electric);
    DELETE(m_frequency);
    DELETE(m_edition);
    DELETE(m_checkSum);
    DELETE(m_key);
    DELETE(m_click);
    DELETE(m_sdcard);
    DELETE(m_lcd);
    DELETE(m_wifi);
    DELETE(m_sn);
}

// RE: the numbers are the order in which the buttons were made.
void MainWidget::respondButton(int id)
{
    switch (id) {
    case 0: {
        ElectricDlg dlg(this, 0, TRUE, 0, true);
        dlg.exec(false);
        break;
    }
    case 1: {
        FrequencyDlg dlg(this, 0, TRUE, 0, true);
        dlg.exec(false);
        break;
    }
    case 2: {
        EditionDlg dlg(this, 0, TRUE, 0, true);
        dlg.exec(false);
        break;
    }
    case 3: {
        CheckSumDlg dlg(this, 0, TRUE, 0, true);
        dlg.exec(false);
        break;
    }
    case 4: {
        KeyTstDlg dlg(this, 0, TRUE, WStyle_Customize);
        dlg.exec(false);
        break;
    }
    case 5: {
        ClickDlg dlg(this, 0, TRUE, WStyle_Customize);
        dlg.exec(false);
        break;
    }
    case 6: {
        SdcardDlg dlg(this, 0, TRUE, 0, true);
        dlg.exec(false);
        break;
    }
    case 7: {
        LcdDlg dlg(this, 0, TRUE, WStyle_Customize);
        dlg.exec(false);
        break;
    }
    case 8: {
        WiFiDlg dlg(this, 0, TRUE, 0, true);
        dlg.exec(false);
        break;
    }
    case 9: {
        SnInputDlg dlg(this, 0, TRUE, 0, true);
        dlg.exec(false);
        break;
    }
    default:
#line 169 "mainwidget.cpp"
        onp1000debug << "the noah mobile debug string" << oendl;
        break;
    }
}

void MainWidget::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape)
        close();
    else
        QWidget::keyPressEvent(e);
}
