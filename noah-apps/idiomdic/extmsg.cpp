/*
 * extmsg.cpp: IDIOMEXTMSG, the query-service receiver (see extmsg.h).
 *
 * Reconstructed from the vendor binary.
 */
#include "extmsg.h"
#include "display.h"

IDIOMEXTMSG::IDIOMEXTMSG(QObject *parent, const char *name)
    : QObject(parent, name), m_pDisplay(0)
{
    connect(DictQueryServer::Instance(DICT_IDIOM), SIGNAL(ReceiveMessage(E_NM_DICTNAME &, UINT32& )),
            this, SLOT(procReceiveMessage(E_NM_DICTNAME &, UINT32& )));
}

IDIOMEXTMSG::~IDIOMEXTMSG()
{
    if (m_pDisplay) {
        delete m_pDisplay;
        m_pDisplay = 0;
    }
}

void IDIOMEXTMSG::procReceiveMessage(E_NM_DICTNAME &, UINT32 &index)
{
    if (m_pDisplay) {
        delete m_pDisplay;
        m_pDisplay = 0;
    }
    m_pDisplay = new IdiomDisplay(QString(""), 0, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
    m_pDisplay->displayWidget(index);
}
