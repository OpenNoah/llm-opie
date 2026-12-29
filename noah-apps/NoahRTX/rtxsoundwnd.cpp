#include "nk2pub.h"
#include "rtxsoundwnd.h"

#include <nmradiobutton.h>
#include <qfile.h>
#include <qlabel.h>
#include <qpalette.h>

#include "nk2mp3.h"
#include "noahrtx.h"

int g_iMessageSound = 1;                // 1: on, 2: off
static NK2Mp3 s_mp3;

RTXSoundWnd::RTXSoundWnd(QWidget *parent, const char *name)
    : NK2Dialog(parent, "RTXSoundWnd", 1, TRUE)
{
    initUI();
}

RTXSoundWnd::~RTXSoundWnd()
{
}

void RTXSoundWnd::initUI()
{
    setCaption(tr("声音设置"));
    QWidget *panel = new QWidget(this);
    panel->setBackgroundPixmap(rtxLoadPixmap("soundset_bg"));
    panel->setGeometry(3, 3, 313, 207);
    QLabel *label = new QLabel(tr("消息提示音设置 :"), panel);
    PARENT_BACKGROUND(label, panel)
    label->setGeometry(10, 6, 280, 18);
    setFixedSize(320, 240);
    m_group = new QButtonGroup(panel);
    m_group->hide();
    m_group->setRadioButtonExclusive(TRUE);

    NMRadioButton *radio = new NMRadioButton(tr("开启 （默认）"), panel, 0);
    QPalette pal = radio->palette();
    pal.setColor(QColorGroup::Foreground, Qt::black);
    radio->setPalette(pal);
    radio->setGeometry(50, 85, 100, 20);
    PARENT_BACKGROUND(radio, panel)
    m_group->insert(radio);

    radio = new NMRadioButton(tr("关闭"), panel, 0);
    radio->setPalette(pal);
    radio->setGeometry(200, 85, 60, 20);
    PARENT_BACKGROUND(radio, panel)
    m_group->insert(radio);

    m_ok = new QPushButton(tr("确定"), panel);
    m_cancel = new QPushButton(tr("取消"), panel);
    m_ok->setGeometry(80, 170, 50, 23);
    m_cancel->setGeometry(180, 170, 50, 23);
    connect(m_ok, SIGNAL(clicked()), this, SLOT(procOkClicked()));
    connect(m_cancel, SIGNAL(clicked()), this, SLOT(reject()));
    loadData();
}

void RTXSoundWnd::loadData()
{
    m_group->setButton(g_iMessageSound - 1);
}

int RTXSoundWnd::saveData()
{
    g_iMessageSound = m_group->id(m_group->selected()) + 1;
    return 1;
}

void RTXSoundWnd::procOkClicked()
{
    if (saveData())
        accept();
}

void RTXSoundWnd::procTestSoundClicked()
{
}

void playMessageSound()
{
    if (g_iMessageSound == 1) {
        QString file = SOUND_PATH;
        file += QString("message%1.mp3").arg(g_iMessageSound);
        QCString path = GBK_CSTRING(file);
        if (QFile::exists(file))
            s_mp3.play(path.data(), 0);
        else
            printf("Error: lost sound file %s\n", path.data());
    }
}
