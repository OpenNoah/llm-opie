/*
 * extmsg.cpp: OXExtMsg, the query-service receiver (see extmsg.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <qtimer.h>
#include <qtextcodec.h>
#include "extmsg.h"
#include "dictengine.h"
#include "display.h"

/* The receiver registers under newtech's id, DICT_NEWTECH (vendor). */
OXExtMsg::OXExtMsg(QObject *parent, const char *name)
    : QObject(parent, name), m_bUnused(FALSE), m_pTimer(0)
{
    m_pTimer = new QTimer(this);
    connect(m_pTimer, SIGNAL(timeout()), this, SLOT(procTimeout()));
    connect(DictQueryServer::Instance(DICT_NEWTECH), SIGNAL(ReceiveMessage(const QString &)),
            this, SLOT(procReceiveMessage(const QString &)));
    connect(DictQueryServer::Instance(DICT_NEWTECH), SIGNAL(ReceiveMessage(E_NM_DICTNAME &,UINT32 &)),
            this, SLOT(procReceiveMessage(E_NM_DICTNAME &,UINT32 &)));
}

OXExtMsg::~OXExtMsg()
{
}

void OXExtMsg::procTimeout()
{
    exit(0);
}

/* Never called (vendor): procTimeout would end the program 8 seconds
   later. */
void OXExtMsg::restartTimer()
{
    if (m_pTimer->isActive())
        m_pTimer->stop();
    m_pTimer->start(8000, TRUE);
}

/* The dictionary is not opened here (vendor). */
void OXExtMsg::procReceiveMessage(const QString &word)
{
    if (m_pTimer->isActive())
        m_pTimer->stop();
    if (word.unicode()->unicode() < 0x80) {
        if (OXSearchWordIndexByEnter(QTextCodec::codecForName("gbk")->fromUnicode(word).data(), 0,
                                     &g_OX_ptGlobalVar->dwWordIndex) == 1) {
            m_pDisplay = new OXDisplay(0, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
            m_pDisplay->showMaximized();
        }
    }
}

void OXExtMsg::procReceiveMessage(E_NM_DICTNAME &dict, UINT32 &index, const QString file)
{
    if (OX_Init(QString(file)) == 0)
        exit(0);
    if (m_pTimer->isActive())
        m_pTimer->stop();
    g_OX_ptGlobalVar->dwWordIndex = index;
    if (dict == DICT_NEWTECH) {
        m_pDisplay = new OXDisplay(0, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
        m_pDisplay->initData();
        m_pDisplay->showMaximized();
    }
}
