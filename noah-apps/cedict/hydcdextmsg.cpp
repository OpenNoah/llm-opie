/*
 * hydcdextmsg.cpp: HYDCDExtMsg (see hydcdextmsg.h). With -EXT, cedict has
 * no window of its own: the other dictionaries send an entry index through
 * the query server and each message opens an entry window. The process
 * exits when nothing arrives within 8 s of start-up.
 *
 * Reconstructed from the vendor binary.
 *
 * The definition order below is not the natural one: it makes g++ 4.1
 * emit the functions (and lay out the file statics) in the vendor's order
 * (unit-at-a-time; see notes 19).
 */
#include <stdio.h>
#include <stdlib.h>
#include <semaphore.h>
#include <qtimer.h>
#include "hydcdextmsg.h"
#include "hydcddetailwnd.h"

static sem_t udssem;

void init_udssem()
{
    sem_init(&udssem, 0, 1);
}

void destory_udssem()
{
    sem_destroy(&udssem);
}

void HYDCDExtMsg::startTimer()
{
    if (m_pTimer->isActive())
        m_pTimer->stop();
    m_pTimer->start(8000, TRUE);
}

/* One query message: open the entry window for index (the vendor wrote
   "unsigned int &" here, as __PRETTY_FUNCTION__ shows). A message while the
   500 ms interval timer runs, or a repeat of the last index, is dropped. */
void HYDCDExtMsg::procReceiveMessage(E_NM_DICTNAME &, unsigned int &index)
{
    qDebug("1111");
    wait_udssem();
    if (m_b030) {
        /* 114 is the vendor's __LINE__ */
        printf("======%s, %d====\n", __PRETTY_FUNCTION__, 114);
        post_udssem();
        return;
    }
    if (index != (UINT32)-1 && index == (UINT32)m_i034) {
        post_udssem();
        return;
    }
    m_i034 = index;
    m_b030 = TRUE;
    m_pIntervalTimer->start(500, TRUE);
    if (m_pTimer->isActive())
        m_pTimer->stop();
    qDebug("*****%d*******\n", index);
    HYDCDDetailWnd *w = new HYDCDDetailWnd(0, "WordDetail", Qt::WType_TopLevel | Qt::WStyle_Dialog, FALSE);
    w->m_index = index;
    w->m_savedIndex = index;
    w->initTextView();
    w->show();
    post_udssem();
}

void wait_udssem()
{
    sem_wait(&udssem);
}

void HYDCDExtMsg::procMsgIntervalExpired()
{
    m_b030 = FALSE;
}

HYDCDExtMsg::HYDCDExtMsg(QObject *parent, const char *name)
    : QObject(parent, name), m_bExtEntry(FALSE), m_pTimer(0), m_pIntervalTimer(0),
      m_b030(FALSE), m_i034(-1)
{
    qDebug("*********come wbextmsg********************\n");
    connect(DictQueryServer::Instance(DICT_HYDCD), SIGNAL(ReceiveMessage(E_NM_DICTNAME &,UINT32 &)),
            this, SLOT(procReceiveMessage(E_NM_DICTNAME &,UINT32 &)));
    init_udssem();
    m_pTimer = new QTimer(this);
    connect(m_pTimer, SIGNAL(timeout()), this, SLOT(procTimeout()));
    m_pIntervalTimer = new QTimer(this);
    connect(m_pIntervalTimer, SIGNAL(timeout()), this, SLOT(procMsgIntervalExpired()));
}

void post_udssem()
{
    sem_post(&udssem);
}

void HYDCDExtMsg::procTimeout()
{
    exit(0);
}

HYDCDExtMsg::~HYDCDExtMsg()
{
    destory_udssem();
}
