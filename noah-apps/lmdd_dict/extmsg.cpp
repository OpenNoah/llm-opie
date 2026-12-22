/*
 * extmsg.cpp: LmddExtMsg (see extmsg.h).
 *
 * Reconstructed from the vendor binary.
 */
#include "extmsg.h"
#include "display.h"

LmddExtMsg::LmddExtMsg(QObject *parent, const char *name)
    : QObject(parent, name), m_pDisplay(0)
{
    qDebug("*********come wbextmsg********************\n");
    connect(DictQueryServer::Instance(DICT_LMDD), SIGNAL(ReceiveMessage(E_NM_DICTNAME &,UINT32 &)),
            this, SLOT(procReceiveMessage(E_NM_DICTNAME &,UINT32 &)));
}

LmddExtMsg::~LmddExtMsg()
{
    if (m_pDisplay) {
        delete m_pDisplay;
        m_pDisplay = 0;
    }
}

/* The previous window is deleted (the pointer is not cleared, vendor). */
void LmddExtMsg::procReceiveMessage(E_NM_DICTNAME &dict, UINT32 &index)
{
    g_LMDD_GlobalVar->dwWordIndex = index;
    qDebug("*****%d*******\n", index);
    if (m_pDisplay)
        delete m_pDisplay;
    m_pDisplay = new LmddDisplay(0, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
    m_pDisplay->initData();
    m_pDisplay->showMaximized();
}
