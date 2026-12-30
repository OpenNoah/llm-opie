/*
 * dmextmsg.cpp: DMExtMsg (see dmextmsg.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qtextcodec.h>
#include "dmextmsg.h"
#include "dmexplainwnd.h"
#include "nmdengine.h"

DMExtMsg::DMExtMsg(QObject *parent, const char *name)
    : QObject(parent, name)
{
    m_dict = DICT_CARTON;
    m_bUnused = FALSE;
    m_pExplain = 0;
    if (!connect(DictQueryServer::Instance(m_dict), SIGNAL(ReceiveMessage(const QString &)),
                 this, SLOT(procReceiveMessage(const QString &))))
        printf("=====WARNING!!!:DictQueryServer::ReceiveMessage(const QString &):signal-slot connected failed.======\n");
    if (!connect(DictQueryServer::Instance(m_dict), SIGNAL(ReceiveMessage(E_NM_DICTNAME &, UINT32 &)),
                 this, SLOT(procReceiveMessage(E_NM_DICTNAME &, UINT32& ))))
        printf("=====WARNING!!!:DictQueryServer::ReceiveMessage(E_NM_DICTNAME &, UINT32 &):signal-slot connected failed.======\n");
}

DMExtMsg::~DMExtMsg()
{
    if (m_pExplain) {
        delete m_pExplain;
        m_pExplain = 0;
    }
}

/* Vendor quirk: a word that is not in the dictionary ends the program. */
void DMExtMsg::procReceiveMessage(const QString &word)
{
    printf("===DMExtMsg::procReceiveMessage=====%s=======\n",
           QTextCodec::codecForName("gbk")->fromUnicode(word).data());
    UINT32 dwIndex = 0;
    char buf[256];
    memset(buf, 0, sizeof(buf));
    strcpy(buf, QTextCodec::codecForName("gbk")->fromUnicode(word.stripWhiteSpace()).data());
    dwIndex = NMD_GetIndexByWordHead(buf, 1);
    printf("=11111111==DMExtMsg::procReceiveMessage=dwIndex==%d======\n", dwIndex);
    if (dwIndex == (UINT32)-1)
        exit(0);
    else
        procReceiveMessage(m_dict, dwIndex);
}

void DMExtMsg::procReceiveMessage(E_NM_DICTNAME &, unsigned int &index)
{
    /* Vendor quirk: %d for a string; the index is never printed. */
#if defined(__LP64__) || defined(_WIN64) // RE: the name and the index
    printf("==22222222222====%s===%u===\n", __PRETTY_FUNCTION__, index);
#else
    printf("==22222222222====DMExtMsg::procReceiveMessage===%d===\n", __PRETTY_FUNCTION__, index);
#endif
    if (!m_pExplain)
        m_pExplain = new DMExplainWnd(0, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
    m_pExplain->show();
    m_pExplain->raise();
    m_pExplain->init(index);
}
