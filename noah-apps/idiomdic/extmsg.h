/*
 * extmsg.h: IDIOMEXTMSG, the receiver of the dictionary query service: a
 * query for 成语 (idiomdic started with -EXT) opens an entry window on the
 * entry index.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 40); names are ours.
 */
#ifndef EXTMSG_H
#define EXTMSG_H

#include <qobject.h>
#include "dictquery.h"
#include "idiomglobal.h"

class IdiomDisplay;

class IDIOMEXTMSG : public QObject
{
    Q_OBJECT
public:
    IDIOMEXTMSG(QObject *parent = 0, const char *name = 0);
    ~IDIOMEXTMSG();

public slots:
    void procReceiveMessage(E_NM_DICTNAME &dict, UINT32 &index);

private:
    IdiomDisplay *m_pDisplay;       /* +0x24 a new one for every query */
};

#endif
