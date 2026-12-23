/*
 * wbextmsg.cpp: WBExtMsg (see wbextmsg.h). The slot is empty: the
 * dictionaries save words with libDictQueryClient's own dialog.
 *
 * Reconstructed from the vendor binary.
 */
#include "wbextmsg.h"
#include "../../noah-libs/libDictQueryServer/dictqueryserver.h"

WBExtMsg::WBExtMsg(QObject *parent, const char *name)
    : QObject(parent, name)
{
    connect(DictQueryServer::Instance(DICT_NEWWORD), SIGNAL(ReceiveMessage(UINT16 &,UINT32 &,E_NM_DICTNAME &)),
            this, SLOT(procReceiveMessage(UINT16 &,UINT32 &,E_NM_DICTNAME &)));
}

WBExtMsg::~WBExtMsg()
{
}

void WBExtMsg::procReceiveMessage(UINT16 &, UINT32 &, E_NM_DICTNAME &)
{
}
