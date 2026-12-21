/*
 * extmsg.cpp: NTExtMsg, the query-service receiver (see extmsg.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qtextcodec.h>
#include "extmsg.h"
#include "dictengine.h"
#include "display.h"
#include "cedisplay.h"

NTExtMsg::NTExtMsg(QObject *parent, const char *name)
    : QObject(parent, name), m_pDisplay(0), m_pCEDisplay(0)
{
    connect(DictQueryServer::Instance(DICT_NEWTECH), SIGNAL(ReceiveMessage(const QString &)),
            this, SLOT(procReceiveMessage(const QString &)));
    connect(DictQueryServer::Instance(DICT_NEWTECH), SIGNAL(ReceiveMessage(E_NM_DICTNAME &,UINT32 &)),
            this, SLOT(procReceiveMessage(E_NM_DICTNAME &,UINT32 &)));
}

NTExtMsg::~NTExtMsg()
{
    if (m_pDisplay) {
        delete m_pDisplay;
        m_pDisplay = 0;
    }
    if (m_pCEDisplay) {
        delete m_pCEDisplay;
        m_pCEDisplay = 0;
    }
}

/* The previous window is deleted (the pointer is not cleared, vendor). */
void NTExtMsg::procReceiveMessage(E_NM_DICTNAME &dict, UINT32 &index)
{
    g_NT_ptGlobalVar->dwWordIndex = index;
    if (m_pDisplay)
        delete m_pDisplay;
    if (m_pCEDisplay)
        delete m_pCEDisplay;
    if (dict == DICT_NEWTECH) {
        m_pDisplay = new NTDisplay(0, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
        m_pDisplay->initData();
        m_pDisplay->showMaximized();
    } else {
        m_pCEDisplay = new NTCEDisplay(0, "AttList", WType_TopLevel | WStyle_Dialog, FALSE);
        m_pCEDisplay->initData();
        m_pCEDisplay->showMaximized();
    }
}

/* A found word opens its entry window; unlike the index query, initData()
   is not called here (vendor). */
void NTExtMsg::procReceiveMessage(const QString &word)
{
    if (m_pDisplay)
        delete m_pDisplay;
    if (m_pCEDisplay)
        delete m_pCEDisplay;
    if (word.unicode()->unicode() < 0x80) {
        if (NTSearchWordIndexByEnter(QTextCodec::codecForName("gbk")->fromUnicode(word).data(), 0,
                                     &g_NT_ptGlobalVar->dwWordIndex) == 1) {
            m_pDisplay = new NTDisplay(0, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
            m_pDisplay->showMaximized();
        }
    } else {
        if (NTCESearchWordIndexByEnter(QTextCodec::codecForName("gbk")->fromUnicode(word).data(), 0,
                                       &g_NT_ptGlobalVar->dwWordIndex) == 1) {
            m_pCEDisplay = new NTCEDisplay(0, "AttList", WType_TopLevel | WStyle_Dialog, FALSE);
            m_pCEDisplay->showMaximized();
        }
    }
}
