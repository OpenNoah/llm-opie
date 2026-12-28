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
        ret = system(m_strCommand);
    } else if (".avi" == ext) {
        if (know && know->loadNwfFile(m_strCommand))
            ret = system(QString("cinema ") + m_strCommand);
        else
            printf("-------Button::read nwf file fail!!!\n");
    } else if (".cas" == ext) {
        ret = system(QString("cas ") + m_strCommand);
    } else if (".dst" == ext) {
        ret = system(QString("mathstat ") + m_strCommand);
    } else if (".prg" == ext) {
        ret = system(QString("prg ") + m_strCommand);
    } else if (".swf" == ext) {
        ret = system(QString("flash ") + m_strCommand);
    } else if (".nwf" == ext || ".nwo" == ext) {
        if (know && know->loadNwfFile(m_strCommand))
            ret = system(QString("neplayer ") + m_strCommand);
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

void MSMultDocButton::timerEvent(QTimerEvent *)
{
    killTimers();
    playSound("points_background.mp3");
    setEnabled(true);
}
