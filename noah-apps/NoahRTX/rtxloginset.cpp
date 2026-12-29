#include "nk2pub.h"
#include "rtxloginset.h"

#include <nmradiobutton.h>
#include <qlabel.h>
#include <qpalette.h>

#include "noahrtx.h"

const char *RADIO_TEXTS[] = { "正常", "离开", "忙碌", "隐身", "" };
int g_iDefaultState;

RTXLoginSet::RTXLoginSet(QWidget *parent, const char *name)
    : NK2Dialog(parent, "RTXLoginSet", 1, TRUE)
{
    initUI();
}

RTXLoginSet::~RTXLoginSet()
{
}

void RTXLoginSet::initUI()
{
    setCaption(tr("登录设置"));
    QWidget *panel = new QWidget(this);
    panel->setBackgroundPixmap(rtxLoadPixmap("loginset_bg"));
    panel->setGeometry(7, 3, 313, 207);
    QLabel *label = new QLabel(tr("请选择登录默认状态 :"), panel);
    PARENT_BACKGROUND(label, panel)
    label->setGeometry(10, 6, 280, 18);
    setFixedSize(320, 240);
    m_group = new QButtonGroup(panel);
    m_group->hide();
    m_group->setRadioButtonExclusive(TRUE);
    // vendor: the end is found by the address of "", which the linker makes one
#ifdef __mips__
    for (int i = 0; RADIO_TEXTS[i] != ""; i++) {
#else
    for (int i = 0; RADIO_TEXTS[i][0] != 0; i++) {
#endif
        NMRadioButton *radio = new NMRadioButton(tr(RADIO_TEXTS[i]), panel, 0);
        QPalette pal = radio->palette();
        pal.setColor(QColorGroup::Foreground, Qt::black);
        radio->setPalette(pal);
        radio->setGeometry(65 + i % 2 * 110, 60 + i / 2 * 50, 60, 20);
        PARENT_BACKGROUND(radio, panel)
        m_group->insert(radio);
    }
    m_ok = new QPushButton(tr("确定"), panel);
    m_cancel = new QPushButton(tr("取消"), panel);
    m_ok->setGeometry(80, 170, 50, 23);
    m_cancel->setGeometry(180, 170, 50, 23);
    connect(m_ok, SIGNAL(clicked()), this, SLOT(procOkClicked()));
    connect(m_cancel, SIGNAL(clicked()), this, SLOT(reject()));
    loadData();
}

void RTXLoginSet::loadData()
{
    m_group->setButton(g_iDefaultState);
}

int RTXLoginSet::saveData()
{
    g_iDefaultState = m_group->id(m_group->selected());
    return 1;
}

void RTXLoginSet::procOkClicked()
{
    if (saveData())
        accept();
}
