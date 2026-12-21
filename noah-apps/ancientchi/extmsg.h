/*
 * extmsg.h: GCExtMsg, ancientchi's receiver of the dictionary query
 * service (DictQueryServer, DICT_ANCIENTCHI): a query by entry index opens
 * the entry window maximised.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 40); names are ours.
 */
#ifndef EXTMSG_H
#define EXTMSG_H

#include <qobject.h>
#include "dictquery.h"
#include "gcglobal.h"

class GCDisplay;

class GCExtMsg : public QObject
{
    Q_OBJECT
public:
    GCExtMsg(QObject *parent = 0, const char *name = 0);
    ~GCExtMsg();

public slots:
    void procReceiveMessage(E_NM_DICTNAME &dict, UINT32 &index);

private:
    GCDisplay *m_pDisplay;          /* +0x24 never deleted (vendor) */
};

#endif
