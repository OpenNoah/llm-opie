/*
 * extmsg.cpp: XHSYExtMsg, the query-service receiver (see extmsg.h).
 *
 * Reconstructed from the vendor binary.
 */
#include "extmsg.h"
#include "display.h"

XHSYExtMsg::XHSYExtMsg(QObject *parent, const char *name)
    : QObject(parent, name), m_pDisplay(0)
{
    connect(DictQueryServer::Instance(DICT_MODERNCHI), SIGNAL(ReceiveMessage(E_NM_DICTNAME &, UINT32& )),
            this, SLOT(procReceiveMessage(E_NM_DICTNAME &, UINT32& )));
}

XHSYExtMsg::~XHSYExtMsg()
{
    if (m_pDisplay) {
        delete m_pDisplay;
        m_pDisplay = 0;
    }
}

void XHSYExtMsg::procReceiveMessage(E_NM_DICTNAME &, UINT32 &index)
{
    if (!m_pDisplay)
        m_pDisplay = new XHSYDisplay(0, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
    m_pDisplay->displayWidget(index);
}
