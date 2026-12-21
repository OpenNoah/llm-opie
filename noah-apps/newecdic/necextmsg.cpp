/*
 * necextmsg.cpp: NECExtMsg (see necextmsg.h). With -EXT, newecdic has no
 * window of its own: the other dictionaries send an entry index through the
 * query server and each message replaces the entry window.
 *
 * Reconstructed from the vendor binary.
 */
#include "necextmsg.h"
#include "necdetailwnd.h"

NECExtMsg::NECExtMsg(QObject *parent, const char *name)
    : QObject(parent, name), m_pDetail(0)
{
    qDebug("*********come wbextmsg********************\n");
    connect(DictQueryServer::Instance(DICT_NEC), SIGNAL(ReceiveMessage(E_NM_DICTNAME &,UINT32 &)),
            this, SLOT(procReceiveMessage(E_NM_DICTNAME &,UINT32 &)));
}

NECExtMsg::~NECExtMsg()
{
    if (m_pDetail) {
        delete m_pDetail;
        m_pDetail = 0;
    }
}

/* One query message (the vendor wrote "unsigned int &" here, as in
   cedict). */
void NECExtMsg::procReceiveMessage(E_NM_DICTNAME &, unsigned int &index)
{
    qDebug("*****%d*******\n", index);
    if (m_pDetail)
        delete m_pDetail;
    m_pDetail = new NECDetailWnd(0, "WordDetail", Qt::WType_TopLevel | Qt::WStyle_Dialog, FALSE);
    m_pDetail->m_index = index;
    m_pDetail->m_savedIndex = index;
    m_pDetail->initTextView();
    m_pDetail->show();
}
