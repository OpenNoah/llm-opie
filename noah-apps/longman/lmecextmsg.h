/*
 * lmecextmsg.h: LmecExtMsg, the receiver of the dictionary query server's
 * messages (another dictionary asks 朗文双解 to show an entry).
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 40); names are ours.
 */
#ifndef LMECEXTMSG_H
#define LMECEXTMSG_H

#include <qobject.h>
#include "dictquery.h"
#include "lmecfont.h"

class LmecDetailWnd;

class LmecExtMsg : public QObject
{
    Q_OBJECT
public:
    LmecExtMsg(QObject *parent = 0, const char *name = 0);
    ~LmecExtMsg();

private:
    LmecDetailWnd *m_pDetail;       /* +0x24 the entry window of the last message */

public slots:
    void procReceiveMessage(E_NM_DICTNAME &dict, UINT32 &index);
};

#endif
