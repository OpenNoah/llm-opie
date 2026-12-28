#include <qpe/config.h>
#include <qfile.h>
#include <stdio.h>
#include <stdlib.h>
#include "dictqueryserver.h"
#include "jzsxextmsg.h"
#include "wdjktip.h"
#include "cmsgwindow.h"
#include "wdjkglobal.h"

JZSXExtMsg::JZSXExtMsg(QObject *parent, const char *name)
    : QObject(parent, name)
{
    m_tip = 0;
    connect(DictQueryServer::Instance((E_NM_DICTNAME)60), SIGNAL(ReceiveMessage(const QString &)), this,
            SLOT(procReceiveMessage(const QString &)));
}

JZSXExtMsg::~JZSXExtMsg()
{
    if (m_tip) {
        delete m_tip;
        m_tip = 0;
    }
}

void JZSXExtMsg::procReceiveMessage(const QString &keyword)
{
    QString path;
    Config cfg("wdjk");
    cfg.setGroup("wdjkpath");
    QString saved = cfg.readEntry("path");
    if (!saved.isEmpty()) {
        path = cfg.readEntry("path");
    } else {
        cfg.writeEntry("path", DICTPATH);
        cfg.write();
        cfg.write("/Settings/wdjk.conf");
#ifndef NOAH_HOST_PORT
        system("sync");
#endif
        path = cfg.readEntry("path");
    }
    if (!QFile::exists(path)) {
        CMsgWindow msg(0);
        if (msg.exec() != QDialog::Accepted)
            exit(0);
    } else {
        DICTPATH = path;
    }
    m_tip = new WDJKTip(0, "tip");
    if (m_tip == 0) {
        printf("allot memory failed~\n");
        exit(0);
    }
    m_tip->setTipInfo(keyword, DICTPATH);
    m_tip->show();
}
