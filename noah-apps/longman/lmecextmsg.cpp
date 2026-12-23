/*
 * lmecextmsg.cpp: LmecExtMsg (see lmecextmsg.h). With -EXT, longman has no
 * window of its own: the other dictionaries send an entry index through the
 * query server and each message replaces the entry window.
 *
 * Reconstructed from the vendor binary.
 */
#include "lmecextmsg.h"
#include "lmecdetailwnd.h"

LmecExtMsg::LmecExtMsg(QObject *parent, const char *name)
    : QObject(parent, name), m_pDetail(0)
{
    qDebug("*********come wbextmsg********************\n");
    connect(DictQueryServer::Instance(DICT_LONGMAN), SIGNAL(ReceiveMessage(E_NM_DICTNAME &,UINT32 &)),
            this, SLOT(procReceiveMessage(E_NM_DICTNAME &,UINT32 &)));
}

LmecExtMsg::~LmecExtMsg()
{
    if (m_pDetail) {
        delete m_pDetail;
        m_pDetail = 0;
    }
}

/* One query message (the vendor wrote "unsigned int &" here, as in
   cedict). */
void LmecExtMsg::procReceiveMessage(E_NM_DICTNAME &, unsigned int &index)
{
    qDebug("1111");
    qDebug("*****%d*******\n", index);
    if (m_pDetail)
        delete m_pDetail;
    m_pDetail = new LmecDetailWnd(0, "WordDetail", Qt::WType_TopLevel | Qt::WStyle_Dialog, FALSE);
    m_pDetail->m_index = index;
    m_pDetail->m_savedIndex = index;
    m_pDetail->initTextView();
    m_pDetail->show();
}
