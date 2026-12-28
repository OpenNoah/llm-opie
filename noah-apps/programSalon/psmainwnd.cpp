#include <qcheckbox.h>
#include <qfile.h>
#include <qlabel.h>
#include <qtextcodec.h>

#include "psmainwnd.h"
#include "macstylebutton.h"
#include "nk2messagebox.h"
#include "nk2skinbutton.h"
#include "programsalon.h"
#include "pssourcemainwnd.h"
#include "psstudymainwnd.h"

int g_iPlayHead = 1;        // the guide is shown at the start

static const char *const s_names[] = { "NOAH-IDE", "编程学院", "源码宝典", "" };

PSMainWnd::PSMainWnd(QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    initUI();
}

void PSMainWnd::initUI()
{
    setCaption(tr("编程天地"));
#ifdef NOAH_HOST_RESIZE
    resize(320, 214);
#else
    setGeometry(0, 0, 320, 240);
#endif
    QFont f = font();
    f.setPointSize(16);
    setFont(f);

    QString text;
    QImage img = psLoadImage(BUTTON_STYLE);
    for (int i = 0; i < 3; i++) {
        text = tr(s_names[i]);
        m_button[i] = new MacStyleButton(text, this);
        m_button[i]->setStyleImage(img);
    }
    m_button[0]->setGeometry(30, 0, 261, 60);
    m_button[1]->setGeometry(30, 60, 261, 60);
    m_button[2]->setGeometry(30, 120, 261, 60);
    connect(m_button[0], SIGNAL(clicked()), this, SLOT(procExecIDE()));
    connect(m_button[1], SIGNAL(clicked()), this, SLOT(procStudy()));
    connect(m_button[2], SIGNAL(clicked()), this, SLOT(procSource()));

    QLabel *label = new QLabel(tr("使用向导"), this);
    if (backgroundPixmap()) {
        label->setBackgroundOrigin(ParentOrigin);
        label->setBackgroundPixmap(*backgroundPixmap());
    }
    QString pic("play");
    m_play = new NK2SkinButton(this, psLoadPixmap(pic), psLoadPixmap(pic + "_clk"),
                               psLoadPixmap(pic + "_gry"), psLoadPixmap(pic + "_fcs"), "", false, 0);
    connect(m_play, SIGNAL(clicked()), this, SLOT(procPlayHead()));
    m_play->setFocusPolicy(NoFocus);
    m_noPlay = new QCheckBox(tr("下次进入不再播放"), this);
    if (backgroundPixmap()) {
        m_noPlay->setBackgroundOrigin(ParentOrigin);
        m_noPlay->setBackgroundPixmap(*backgroundPixmap());
    }
    m_noPlay->setFocusPolicy(NoFocus);
    m_noPlay->setChecked(g_iPlayHead == 0);
    label->setGeometry(20, 180, 60, 20);
    m_play->setGeometry(85, 180, 35, 35);
    m_noPlay->setGeometry(160, 180, 150, 20);
}

void PSMainWnd::procPlayHead()
{
    qDebug("%s", __PRETTY_FUNCTION__);
    if (QFile::exists(HEAD_LEAD_FILENAME)) {
        execNEPlayer(QTextCodec::codecForName("GBK")->fromUnicode(HEAD_LEAD_FILENAME));
    } else {
        QString file = HEAD_LEAD_FILENAME;
        file = logicDiskFileName(file);
        NK2MessageBox::setCloseTime(5000);
        NK2MessageBox::warning(this, "", tr("“") + file + tr("”文件不存在"));
        NK2MessageBox::setCloseTime(2000);
    }
}

PSMainWnd::~PSMainWnd()
{
    g_iPlayHead = !m_noPlay->isChecked();
}

void PSMainWnd::procExecIDE()
{
    qDebug("%s", __PRETTY_FUNCTION__);
    execIDE(0, 0);
}

void PSMainWnd::procStudy()
{
    qDebug("%s", __PRETTY_FUNCTION__);
    PSStudyMainWnd wnd(this, "vlmainwnd");
    wnd.exec(true);
}

void PSMainWnd::procSource()
{
    qDebug("%s", __PRETTY_FUNCTION__);
    PSSourceMainWnd wnd(this, "vlmainwnd");
    wnd.exec(true);
}
