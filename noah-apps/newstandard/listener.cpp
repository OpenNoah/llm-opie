/*
 * listener.cpp: NKBListener, the query service's receiver (see
 * listener.h).
 *
 * Reconstructed from the vendor binary.
 */
#include "nkbglobal.h"
#include "listener.h"
#include "display.h"

/* Declared int here though it is one byte (vendor): the load reads the three
   bytes after it too. They are zero: nothing else is in .data. */
#ifdef __mips__
extern int g_bInitEngine;
#else
extern bool g_bInitEngine;
#endif

/* Never called: the connection below names the slot without "()" (vendor),
   so connect() fails. */
void NKBListener::slot_closeDisplay()
{
    if (m_pDisplay) {
        delete m_pDisplay;
        m_pDisplay = 0;
    }
}

NKBListener::NKBListener()
    : QObject(0, 0)
{
    connect(DictQueryServer::Instance(DICT_NEWSTANDARD), SIGNAL(ReceiveMessage(E_NM_DICTNAME &,UINT32 &)),
            this, SLOT(procReceiveMessage(E_NM_DICTNAME &,UINT32 &)));
}

void NKBListener::procReceiveMessage(E_NM_DICTNAME &, UINT32 &index)
{
    g_NKB_dwWordIndex = index;
    if (g_pDisplay) {
        g_pDisplay->move(-1, -1);
        g_pDisplay->show();
        g_pDisplay->getDisplayContext(g_NKB_dwWordIndex);
    } else {
        m_pDisplay = new NKBDisplay(g_bInitEngine, 0, "WordDetail", 0);
        connect(m_pDisplay, SIGNAL(signal_close()), this, SLOT(slot_closeDisplay));
        m_pDisplay->move(-1, -1);
        m_pDisplay->show();
    }
}

NKBListener::~NKBListener()
{
}
