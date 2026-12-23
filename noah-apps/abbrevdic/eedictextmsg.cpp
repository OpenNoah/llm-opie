/*
 * eedictextmsg.cpp: EEDictExtMsg (see eedictextmsg.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qtextcodec.h>
#include "eedictextmsg.h"
#include "wndcontroller.h"
#include "abbrevengine.h"

/* A word: the entry nearest to it. Not connected to anything. */
void EEDictExtMsg::procReceiveMessage(const QString &word)
{
    engineInit();
    char buf[128] = "";
    strcpy(buf, QTextCodec::codecForName("gbk")->fromUnicode(word.stripWhiteSpace()).data());
    unsigned int index;
    ABBREV_GetIndexByHeadword(buf, 1, &index);
    if (index == (unsigned int)-1) {
        ABBREV_EngineUninit();
        exit(0);
    }
    E_NM_DICTNAME dict = DICT_ABBREV;
    procReceiveMessage(dict, index);
}

/* An entry index: the entry window. An index out of range ends abbrevdic. */
void EEDictExtMsg::procReceiveMessage(E_NM_DICTNAME &, UINT32 &index)
{
    engineInit();
    if (index >= ABBREV_GetWordCount()) {
        ABBREV_EngineUninit();
        exit(0);
    }
    BaseParameter p(0, FALSE, QString(0), -1, -1, (unsigned int)-1, FALSE, FALSE, FALSE);
    p.m_index = index;
    p.m_bSingle = TRUE;
    WndController::Instance(TRUE)->SetActiveWnd(WND_DETAIL, &p);
}

EEDictExtMsg::EEDictExtMsg(QObject *parent, const char *name)
    : QObject(parent, name), m_bInit(FALSE)
{
    connect(DictQueryServer::Instance(DICT_ABBREV), SIGNAL(ReceiveMessage(E_NM_DICTNAME& ,UINT32 &)),
            this, SLOT(procReceiveMessage(E_NM_DICTNAME& ,UINT32& )));
}

EEDictExtMsg::~EEDictExtMsg()
{
    ABBREV_EngineUninit();
}

void EEDictExtMsg::engineInit()
{
    if (m_bInit)
        return;
    char path[128] = "";
    strcpy(path, getenv("OPIEDIR"));
    strcat(path, "/data/");
    strcat(path, "breviary.bin");
    if (ABBREV_EngineInit(path) == 0)
        m_bInit = TRUE;
    else
        m_bInit = FALSE;
}
