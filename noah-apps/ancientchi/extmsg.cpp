/*
 * extmsg.cpp: GCExtMsg, the query-service receiver (see extmsg.h).
 *
 * Reconstructed from the vendor binary.
 */
#include "extmsg.h"
#include "display.h"

GCExtMsg::GCExtMsg(QObject *parent, const char *name)
    : QObject(parent, name)
{
    connect(DictQueryServer::Instance(DICT_ANCIENTCHI), SIGNAL(ReceiveMessage(E_NM_DICTNAME &,UINT32 &)),
            this, SLOT(procReceiveMessage(E_NM_DICTNAME &,UINT32 &)));
}

GCExtMsg::~GCExtMsg()
{
}

void GCExtMsg::procReceiveMessage(E_NM_DICTNAME &, UINT32 &index)
{
    g_GC_dwWordIndex = index;
    m_pDisplay = new GCDisplay(0, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
    m_pDisplay->initData();
    m_pDisplay->showMaximized();
}
