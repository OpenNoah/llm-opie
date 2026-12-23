/*
 * cextmsg.cpp: CExtMsg (see cextmsg.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include "cextmsg.h"
#include "cexplainwnd.h"
#include "metaengine.h"

CExtMsg::CExtMsg(QObject *parent, const char *name)
    : QObject(parent, name)
{
    m_dict = DICT_MULTINATIONAL;
    m_bUnused = FALSE;
    connect(DictQueryServer::Instance(m_dict), SIGNAL(ReceiveMessage(const QString &)),
            this, SLOT(procReceiveMessage(const QString &)));
    connect(DictQueryServer::Instance(m_dict), SIGNAL(ReceiveMessage(E_NM_DICTNAME &,UINT32 &,const QString &)),
            this, SLOT(procReceiveMessage(E_NM_DICTNAME &,UINT32 &,const QString &)));
    m_pExplain = 0;
}

CExtMsg::~CExtMsg()
{
    if (m_pExplain) {
        delete m_pExplain;
        m_pExplain = 0;
    }
    Mul_EngineUninit();
}

/* Words and indexes without a data file are ignored. */
void CExtMsg::procReceiveMessage(const QString &)
{
}

void CExtMsg::procReceiveMessage(E_NM_DICTNAME &, UINT32 &)
{
}

void CExtMsg::procReceiveMessage(E_NM_DICTNAME &, UINT32 &index, const QString &path)
{
    path.ascii();                   /* not used (vendor) */
    if (Mul_EngineInit(path.ascii()) != 0) {
        printf("====多国语AP====该路径下的词典库不存在!========%s======\n", path.ascii());
        return;
    }
    if (!m_pExplain)
        m_pExplain = new CExplainWnd(0, "WordDetail", Qt::WType_TopLevel | Qt::WStyle_Dialog, FALSE);
    m_pExplain->show(index, Mul_GetDictID());
    m_pExplain->raise();
}
