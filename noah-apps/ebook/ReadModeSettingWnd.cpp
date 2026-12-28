/*
 * ReadModeSettingWnd.cpp: ReadModeSettingWnd (see ReadModeSettingWnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qbuttongroup.h>
#include <qimage.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qradiobutton.h>
#include <qapplication.h>
#include "ReadModeSettingWnd.h"
#include "ReadOperationWnd.h"
#include "WndController.h"

ReadModeSettingWnd::ReadModeSettingWnd(QWidget *parent) : AbstractWnd(parent)
{
    m_mode = EB_READ_COMMON;
    m_cfg = 0;
    m_group = 0;
    m_common = 0;
    m_scroll = 0;
    m_jump = 0;
    m_openCurtain = 0;
    m_closeCurtain = 0;
    m_btnOK = 0;
    m_layout = 0;
    m_btnCancel = 0;
    InitConstructData();
}

ReadModeSettingWnd::~ReadModeSettingWnd()
{
}

int ReadModeSettingWnd::InitConstructData()
{
    setCaption(QObject::tr("Reading Method"));
    setBackgroundColor(white);
    setWFlags(WRepaintNoErase);
    setWFlags(WResizeNoErase);
    setName("ReadModeSettingWnd");
    setGeometry(0, 0, 320, 240);
    clearWFlags(WStyle_Minimize);
    QFont font;
    font.setPointSize(16);
    setFont(font);
    if (!m_group) {
        m_group = new QButtonGroup(this);
        m_group->setGeometry(10, 10, 200, 180);
        m_group->setBackgroundColor(white);
        m_group->setFrameShape(QFrame::Box);
        connect(m_group, SIGNAL(pressed(int)), this, SLOT(SelectMode(int)));
        connect(m_group, SIGNAL(clicked (int)), this, SLOT(SelectMode(int)));
    }
    if (!m_layout) {
        m_layout = new QVBoxLayout(m_group);
        m_layout->setSpacing(3);
        m_layout->setMargin(10);
    }
    if (!m_common) {
        m_common = new QRadioButton(m_group);
        m_common->setText(QObject::tr("Common Reading"));
        m_common->setBackgroundColor(white);
        m_common->setChecked(TRUE);
        m_layout->addWidget(m_common);
    }
    if (!m_scroll) {
        m_scroll = new QRadioButton(m_group);
        m_scroll->setText(QObject::tr("Scrolling Reading"));
        m_scroll->setBackgroundColor(white);
        m_layout->addWidget(m_scroll);
    }
    if (!m_jump) {
        m_jump = new QRadioButton(m_group);
        m_jump->setText(QObject::tr("Jumping Reading"));
        m_jump->setBackgroundColor(white);
        m_layout->addWidget(m_jump);
    }
    if (!m_openCurtain) {
        m_openCurtain = new QRadioButton(m_group);
        m_openCurtain->setText(QObject::tr("Open Curtain Reading"));
        m_openCurtain->setBackgroundColor(white);
        m_layout->addWidget(m_openCurtain);
    }
    if (!m_closeCurtain) {
        m_closeCurtain = new QRadioButton(m_group);
        m_closeCurtain->setText(QObject::tr("Close Curtain Reading"));
        m_closeCurtain->setBackgroundColor(white);
        m_layout->addWidget(m_closeCurtain);
    }
    if (!m_btnOK) {
        QPixmap down;
        down.convertFromImage(QImage(QString(EB_PICTURES) + "btn_bg_mac_clk.png"));
        QPixmap gray;
        gray.convertFromImage(QImage(QString(EB_PICTURES) + "btn_bg_mac_gry.png"));
        m_btnOK = new NMQPushButton(this);
        m_btnOK->SetPixmap(down, gray);
        m_btnOK->setText(QObject::tr("Comfirm"));
        m_btnOK->setGeometry(240, 40, 50, 25);
        connect(m_btnOK, SIGNAL(clicked()), this, SLOT(procOk()));
    }
    if (!m_btnCancel) {
        QPixmap down;
        down.convertFromImage(QImage(QString(EB_PICTURES) + "btn_bg_mac_clk.png"));
        QPixmap gray;
        gray.convertFromImage(QImage(QString(EB_PICTURES) + "btn_bg_mac_gry.png"));
        m_btnCancel = new NMQPushButton(this);
        m_btnCancel->SetPixmap(down, gray);
        m_btnCancel->setText(QObject::tr("Concel"));
        m_btnCancel->setGeometry(240, 90, 50, 25);
        connect(m_btnCancel, SIGNAL(clicked()), this, SLOT(close()));
    }
    return 0;
}

int ReadModeSettingWnd::FreeConstructData()
{
    return 0;
}

E_WndFlag ReadModeSettingWnd::Flag()
{
    return WND_READMODE;
}

int ReadModeSettingWnd::Activate()
{
    E_ReadMode mode = m_cfg->mode;
    m_group->setButton(mode);
    m_mode = mode;
    showMaximized();
    return 0;
}

int ReadModeSettingWnd::Unactivate()
{
    hide();
    return 0;
}

/* Not called */
int ReadModeSettingWnd::SetReadCfg(T_ReadCfg *cfg)
{
    m_cfg = cfg;
    return 1;
}

void ReadModeSettingWnd::SelectMode(int mode)
{
    m_mode = (E_ReadMode)mode;
}

void ReadModeSettingWnd::ReturnFileOperationWnd()
{
    WndController::Instance()->returnWnd();
}

void ReadModeSettingWnd::procBack()
{
    if (WndController::Instance()->GetWnd(WND_READ))
        ReturnFileOperationWnd();
}

void ReadModeSettingWnd::procOk()
{
    ReadOperationWnd *w = (ReadOperationWnd *)WndController::Instance()->GetWnd(WND_READ);
    if (w) {
        w->SetReadMode(m_mode);
        procBack();
    }
}

void ReadModeSettingWnd::keyPressEvent(QKeyEvent *e)
{
    int id = m_group->id(m_group->selected());
    switch (e->key()) {
    case Key_Down:
        if (id == 4) {
            m_group->setButton(0);
            m_mode = EB_READ_COMMON;
        } else {
            id++;
            m_group->setButton(id);
            m_mode = (E_ReadMode)id;
        }
        break;
    case Key_Up:
        if (id == 0) {
            m_group->setButton(4);
            m_mode = (E_ReadMode)4;
        } else {
            id--;
            m_group->setButton(id);
            m_mode = (E_ReadMode)id;
        }
        break;
    case Key_Return:
    case Key_Enter:
        procOk();
        break;
    case Key_Escape:
        close();
        break;
    case Key_F6:
        delete WndController::Instance();
        break;
    }
}
