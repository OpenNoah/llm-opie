#include <qpe/noahfileops.h>
#include <qstringlist.h>
#include "msmultdocbutton.h"
#include "msglobal.h"
#include "mathsyncdriver.h"
#include "nmqdialog.h"
#include <qpe/applnk.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <qlabel.h>
#include <qtextcodec.h>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef NOAH_HOST_PORT
// Starts the program without a shell; it does not wait for its end
static int runProgram(const char *program, const QString &file, const QString &after = QString::null)
{
    if (noahCanExecute(program))
        noahLaunch(program, file, after);
    return 0;
}
#define RUN(program, file) runProgram(program, file)
#else
#define RUN(program, file) system(QString(program " ") + file)
#endif

MSMultDocButton::MSMultDocButton(QString text, QString pic, QWidget *parent, const char *name)
    : MSFontButton(text, pic, parent, name)
{
    m_pWait = 0;
}

MSMultDocButton::~MSMultDocButton()
{
}

void MSMultDocButton::LinkCommand(QString command)
{
    if (command != "") {
        m_strCommand = command;
        connect(this, SIGNAL(clicked()), this, SLOT(onclick()));
    }
}

void MSMultDocButton::onclick()
{
    setEnabled(false);
    stopSound();
    QString ext = m_strCommand.right(4).lower();
    if (m_pWait) {
        delete m_pWait;
        m_pWait = 0;
    }
    m_pWait = new NMQDialog(this, "", true, WType_TopLevel | WStyle_Customize);
    QPixmap pm = ::getLocalImg("themeTypeBox");
    QLabel *label = new QLabel("", m_pWait);
    label->setFont(QFont("times", 16));
    label->setAlignment(AlignCenter);
    label->setBackgroundMode(FixedPixmap);
    label->setBackgroundPixmap(pm);
    label->setFixedSize(pm.width(), pm.height());
    QPalette pal = m_pWait->palette();
    pal.setColor(QColorGroup::Foreground, white);
    label->setPalette(pal);
    label->setText(tr("请稍候..."));
    m_pWait->setFixedSize(pm.width(), pm.height());
    m_pWait->setBackgroundPixmap(pm);
    m_pWait->show();
    qApp->processEvents();
    DMSTechKnowledge *know = m_pDriver->m_pKnow;
    int ret = 0;
    if (m_strCommand.find(".dms ") > 0) {
#ifdef NOAH_HOST_PORT           // "dms FILE STEP  0"
        const QStringList args = QStringList::split(' ', m_strCommand);
        ret = runProgram("dms", args[1], args[2] + " " + args[3]);
#else
        ret = system(m_strCommand);
#endif
    } else if (".avi" == ext) {
        if (know && know->loadNwfFile(m_strCommand))
            ret = RUN("cinema", m_strCommand);
        else
            printf("-------Button::read nwf file fail!!!\n");
    } else if (".cas" == ext) {
        ret = RUN("cas", m_strCommand);
    } else if (".dst" == ext) {
        ret = RUN("mathstat", m_strCommand);
    } else if (".prg" == ext) {
        ret = RUN("prg", m_strCommand);
    } else if (".swf" == ext) {
        ret = RUN("flash", m_strCommand);
    } else if (".nwf" == ext || ".nwo" == ext) {
        if (know && know->loadNwfFile(m_strCommand))
            ret = RUN("neplayer", m_strCommand);
        else
            printf("-------Button::read nwf file fail!!!\n");
    } else {
        if (m_pWait) {
            delete m_pWait;
            m_pWait = 0;
        }
        showMSG(this, tr("不支持此文件播放:\n") + tr(m_strCommand), 0);
    }
    if (ret != 0) {
        if (m_pWait) {
            delete m_pWait;
            m_pWait = 0;
        }
        showMSG(this, tr("执行命令失败。"), 0);
    }
    if (m_pWait) {
        delete m_pWait;
        m_pWait = 0;
    }
    startTimer(100);
}

#ifdef NOAH_HOST_PORT
void MSMultDocButton::playNEPlayer(const char *file)
{
    runProgram("neplayer", QTextCodec::codecForName("gbk")->toUnicode(file));
}

void MSMultDocButton::playDMS(const char *file)
{
    runProgram("dms", QTextCodec::codecForName("gbk")->toUnicode(file));
}

void MSMultDocButton::playSWF(const char *file)
{
    runProgram("flash", QTextCodec::codecForName("gbk")->toUnicode(file));
}

#else
void MSMultDocButton::playNEPlayer(const char *file)
{
    AppLnk lnk(QPEApplication::qpeDir() + "apps2/undisplay/" + "neplayer.desktop");
    if (lnk.isValid()) {
        Global::terminate(&lnk);
        QString cmd = QString("%1######%2").arg(lnk.exec()).arg(QTextCodec::codecForName("gbk")->toUnicode(file));
        Global::xxExecute(cmd, QString::null);
    } else {
        char cmd[500];
        memset(cmd, 0, sizeof(cmd));
        sprintf(cmd, "neplayer######%s", file);
        Global::xxExecute(QTextCodec::codecForName("gbk")->toUnicode(cmd), QString::null);
    }
}

void MSMultDocButton::playDMS(const char *file)
{
    AppLnk lnk(QPEApplication::qpeDir() + "apps2/dynamaths/00dms.desktop");
    if (lnk.isValid()) {
        Global::terminate(&lnk);
        QString cmd = QString("%1######%2").arg(lnk.exec()).arg(QTextCodec::codecForName("gbk")->toUnicode(file));
        Global::xxExecute(cmd, QString::null);
    } else {
        char cmd[500];
        memset(cmd, 0, sizeof(cmd));
        sprintf(cmd, "dms######%s", file);
        Global::xxExecute(QTextCodec::codecForName("gbk")->toUnicode(cmd), QString::null);
    }
}

void MSMultDocButton::playSWF(const char *file)
{
    AppLnk lnk(QPEApplication::qpeDir() + "apps2/undisplay/" + "neplayer.desktop");
    if (lnk.isValid()) {
        Global::terminate(&lnk);
        QString cmd = QString("%1######%2").arg(lnk.exec()).arg(QTextCodec::codecForName("gbk")->toUnicode(file));
        Global::xxExecute(cmd, QString::null);
    } else {
        char cmd[500];
        memset(cmd, 0, sizeof(cmd));
        sprintf(cmd, "flash######%s", file);
        Global::xxExecute(QTextCodec::codecForName("gbk")->toUnicode(cmd), QString::null);
    }
}

#endif

void MSMultDocButton::timerEvent(QTimerEvent *)
{
    killTimers();
    playSound("points_background.mp3");
    setEnabled(true);
}
