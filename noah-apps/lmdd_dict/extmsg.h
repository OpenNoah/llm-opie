/*
 * extmsg.h: LmddExtMsg, the receiver of the dictionary query service
 * (DictQueryServer): another application asks for an entry of 朗文当代 by
 * index (the history, the new-word book) and the entry window opens.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's;
 * names are ours.
 */
#ifndef EXTMSG_H
#define EXTMSG_H

#include <qobject.h>
#include "dictquery.h"
#include "lmddglobal.h"

class LmddDisplay;

class LmddExtMsg : public QObject
{
    Q_OBJECT
public:
    LmddExtMsg(QObject *parent = 0, const char *name = 0);
    ~LmddExtMsg();

public slots:
    void procReceiveMessage(E_NM_DICTNAME &dict, UINT32 &index);

private:
    LmddDisplay *m_pDisplay;        /* +0x24 */
};

#endif
