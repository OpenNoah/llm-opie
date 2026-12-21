/*
 * necextmsg.h: NECExtMsg, the receiver of the dictionary query server's
 * messages (another dictionary asks 新英汉 to show an entry).
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 40); names are ours.
 */
#ifndef NECEXTMSG_H
#define NECEXTMSG_H

#include <qobject.h>
#include "dictquery.h"
#include "necfont.h"

class NECDetailWnd;

class NECExtMsg : public QObject
{
    Q_OBJECT
public:
    NECExtMsg(QObject *parent = 0, const char *name = 0);
    ~NECExtMsg();

private:
    NECDetailWnd *m_pDetail;        /* +0x24 the entry window of the last message */

public slots:
    void procReceiveMessage(E_NM_DICTNAME &dict, UINT32 &index);
};

#endif
