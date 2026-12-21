/*
 * hydcdextmsg.h: HYDCDExtMsg, the receiver of the other dictionaries'
 * query messages (cedict started with -EXT by the dictionary query server).
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 56); names are ours.
 */
#ifndef HYDCDEXTMSG_H
#define HYDCDEXTMSG_H

#include <qobject.h>
#include "dictquery.h"

class QTimer;

void init_udssem();
void post_udssem();
void wait_udssem();
void destory_udssem();

class HYDCDExtMsg : public QObject
{
    Q_OBJECT
public:
    HYDCDExtMsg(QObject *parent = 0, const char *name = 0);
    ~HYDCDExtMsg();
    void startTimer();

    bool m_bExtEntry;               /* +0x24 set by main for -EXT */
private:
    QTimer *m_pTimer;               /* +0x28 */
    QTimer *m_pIntervalTimer;       /* +0x2c */
    bool m_b030;                    /* +0x30 */
    int m_i034;                     /* +0x34 */

public slots:
    void procReceiveMessage(E_NM_DICTNAME &dict, UINT32 &index);
    void procTimeout();
    void procMsgIntervalExpired();
};

#endif
